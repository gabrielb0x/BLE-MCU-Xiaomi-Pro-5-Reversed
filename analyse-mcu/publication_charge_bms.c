#include <stdint.h>

void bms_lisser_estimation(int32_t actuelle, int32_t cible, int32_t contribution,
                           int32_t courant, uint32_t coefficient,
                           uint16_t *estimation, uint8_t *compteur);
void bms_invalider_suivi_courant(int32_t courant, uint8_t *indicateur);

typedef struct {
    uint32_t capacite_de_reference;
    uint32_t capacite_estimee;
    uint16_t estimation_centiemes;
    uint8_t estimation_entiere;
} InstantaneChargeBms;

typedef struct {
    uint32_t cumul_precedent;
    uint32_t cumul_actuel;
    int32_t courant;
    int16_t cible_corrigee;
    uint16_t estimation_interne;
    uint16_t estimation_courante;
    uint16_t estimation_initiale;
    uint16_t estimation_de_repli;
    uint8_t coefficient;
    uint8_t reprendre_cumul;
    uint8_t initialise;
    uint8_t phase;
    uint8_t compteur_confirmation;
    uint8_t compteur_lissage;
    uint8_t condition_haute;
    uint8_t condition_basse;
    uint8_t attente;
    uint8_t publication_en_cours;
    InstantaneChargeBms instantane;
} SuiviChargeBms;

/* 0x0800AD9C et 0x08012F18 relisent et écrivent le même demi-mot. */
uint16_t bms_lire_charge_courante(const SuiviChargeBms *suivi)
{
    return suivi->estimation_courante;
}

void bms_ecrire_charge_courante(SuiviChargeBms *suivi, uint16_t estimation)
{
    suivi->estimation_courante = estimation;
}

/* 0x0800AE14 et 0x0800AE20 lisent les octets entiers, bit de poids fort inclus. */
uint8_t bms_lire_condition_charge_haute(const SuiviChargeBms *suivi)
{
    return suivi->condition_haute;
}

uint8_t bms_lire_condition_charge_basse(const SuiviChargeBms *suivi)
{
    return suivi->condition_basse;
}

/* 0x08018510 et 0x0801857C sont des lectures du bloc de publication. */
uint8_t bms_lire_attente_charge(const SuiviChargeBms *suivi)
{
    return suivi->attente;
}

uint16_t bms_lire_charge_initiale(const SuiviChargeBms *suivi)
{
    return suivi->estimation_initiale;
}

/* 0x0801301C. */
void bms_marquer_publication_charge(SuiviChargeBms *suivi, uint8_t publication)
{
    suivi->publication_en_cours = publication;
}

/* 0x08012ED0. Une demi-unité exacte reste au quotient tronqué. Le
   chemin périodique transmet toujours un demi-mot élargi sans signe. */
void bms_publier_instantane_charge(InstantaneChargeBms *instantane, int32_t estimation)
{
    instantane->estimation_entiere = (uint8_t)(estimation / 100 + (estimation % 100 > 50));
    instantane->capacite_estimee =
        instantane->estimation_entiere * (instantane->capacite_de_reference / 100);
    instantane->estimation_centiemes = (uint16_t)estimation;
}

static void publier_charge_courante(SuiviChargeBms *suivi, uint16_t estimation)
{
    bms_ecrire_charge_courante(suivi, estimation);
    suivi->estimation_interne = bms_lire_charge_courante(suivi);
}

static void actualiser_charge_lissee(SuiviChargeBms *suivi, int32_t contribution)
{
    bms_lisser_estimation(bms_lire_charge_courante(suivi), suivi->cible_corrigee,
                          contribution, suivi->courant, suivi->coefficient,
                          &suivi->estimation_interne, &suivi->compteur_lissage);
    bms_ecrire_charge_courante(suivi, suivi->estimation_interne);
    bms_invalider_suivi_courant(suivi->courant, &suivi->compteur_confirmation);
}

/* 0x08009A30. Instantané de RAM stable pendant l'appel, avec les mêmes
   valeurs lors des relectures d'un mot ou demi-mot. */
void bms_actualiser_publication_charge(SuiviChargeBms *suivi)
{
    bms_marquer_publication_charge(suivi, 1);
    if (suivi->reprendre_cumul != 0)
        suivi->cumul_precedent = suivi->cumul_actuel;

    const uint32_t ecart = suivi->cumul_actuel - suivi->cumul_precedent;
    int32_t contribution = 0;
    if (ecart < 50)
        contribution = (int32_t)ecart;
    else if (ecart > UINT32_MAX - 49)
        contribution = -(int32_t)(0u - ecart);

    if (suivi->initialise == 0) {
        suivi->initialise = 1;
        suivi->phase = 4;
        publier_charge_courante(suivi, bms_lire_charge_initiale(suivi));
    } else {
        switch (suivi->phase) {
        case 1:
            if (bms_lire_condition_charge_basse(suivi) == 1) {
                suivi->phase = 3;
                publier_charge_courante(suivi, 0);
            } else if (bms_lire_attente_charge(suivi) == 1) {
                const int32_t distance = (int32_t)bms_lire_charge_courante(suivi)
                                         - suivi->estimation_de_repli;
                const int confirmation = (-1000 <= distance && distance < 0)
                                         || (0 < distance && distance <= 500);
                if (confirmation && suivi->compteur_confirmation < UINT8_MAX)
                    ++suivi->compteur_confirmation;
                if (confirmation && suivi->compteur_confirmation < 120) {
                    suivi->phase = 6;
                } else {
                    suivi->phase = 5;
                    suivi->compteur_confirmation = 0;
                    publier_charge_courante(suivi, suivi->estimation_de_repli);
                }
            } else if (bms_lire_condition_charge_haute(suivi) == 1) {
                suivi->phase = 2;
                publier_charge_courante(suivi, 10000);
            } else {
                actualiser_charge_lissee(suivi, contribution);
            }
            break;
        case 2:
            if (bms_lire_condition_charge_haute(suivi) == 0) {
                suivi->phase = 1;
                actualiser_charge_lissee(suivi, contribution);
            }
            break;
        case 3:
            if (bms_lire_condition_charge_basse(suivi) == 0) {
                suivi->phase = 1;
                actualiser_charge_lissee(suivi, contribution);
            }
            break;
        case 4:
            suivi->phase = 1;
            actualiser_charge_lissee(suivi, contribution);
            break;
        default:
            if (bms_lire_attente_charge(suivi) == 0) {
                suivi->phase = 1;
                actualiser_charge_lissee(suivi, contribution);
            }
            break;
        }
    }

    suivi->reprendre_cumul = 0;
    suivi->cumul_precedent = suivi->cumul_actuel;
    bms_marquer_publication_charge(suivi, 0);
    bms_publier_instantane_charge(&suivi->instantane, suivi->estimation_interne);
}

typedef struct {
    uint32_t estimation_precedente;
    uint32_t total_initial;
    uint32_t total_courant;
    uint32_t total_publie;
    uint16_t total_publie_court;
    uint16_t cumul_initial;
    uint16_t cumul_courant;
    uint16_t cumul_publie;
    uint16_t estimation_initiale;
    uint16_t estimation_centiemes;
    uint8_t reprendre_estimation;
    uint8_t initialise;
    uint8_t phase;
    uint8_t publication_en_cours;
} SuiviCyclesBms;

/* 0x0800ADB4 et 0x08012F30 accèdent au même mot. */
uint32_t bms_lire_total_cycles(const SuiviCyclesBms *suivi)
{
    return suivi->total_courant;
}

void bms_ecrire_total_cycles(SuiviCyclesBms *suivi, uint32_t total)
{
    suivi->total_courant = total;
}

/* 0x08012E8C publie le compteur aux deux largeurs. */
void bms_publier_total_cycles(SuiviCyclesBms *suivi, uint32_t total)
{
    suivi->total_publie_court = (uint16_t)total;
    suivi->total_publie = total;
}

/* 0x08012FBC et 0x08012EA0. */
void bms_marquer_publication_cycles(SuiviCyclesBms *suivi, uint8_t publication)
{
    suivi->publication_en_cours = publication;
}

void bms_publier_cumul_cycles(SuiviCyclesBms *suivi, uint16_t cumul)
{
    suivi->cumul_publie = cumul;
}

/* 0x08008838. Le cumul est remis à zéro au seuil, excédent compris. */
void bms_actualiser_publication_cycles(SuiviCyclesBms *suivi)
{
    bms_marquer_publication_cycles(suivi, 1);
    if (suivi->reprendre_estimation != 0)
        suivi->estimation_precedente = suivi->estimation_initiale;

    uint32_t ecart = suivi->estimation_centiemes - suivi->estimation_precedente;
    if (ecart > INT32_MAX)
        ecart = 0u - ecart;
    if (suivi->initialise == 0) {
        suivi->initialise = 1;
        suivi->phase = 2;
        bms_ecrire_total_cycles(suivi, suivi->total_initial);
        bms_publier_total_cycles(suivi, bms_lire_total_cycles(suivi));
        suivi->cumul_courant = suivi->cumul_initial;
    } else {
        if (suivi->phase != 1)
            suivi->phase = 1;
        uint32_t cumul = suivi->cumul_courant;
        /* À INT32_MIN, le calcul ARM de la magnitude garde le signe. */
        if (ecart > INT32_MAX)
            cumul = 0;
        else if (ecart < 500)
            cumul += ecart;
        if (cumul >= 20000) {
            cumul = 0;
            const uint32_t total = bms_lire_total_cycles(suivi);
            bms_ecrire_total_cycles(suivi, total < UINT32_MAX ? total + 1 : total);
        }
        suivi->cumul_courant = (uint16_t)cumul;
        bms_publier_total_cycles(suivi, bms_lire_total_cycles(suivi));
    }

    suivi->reprendre_estimation = 0;
    suivi->estimation_precedente = suivi->estimation_centiemes;
    bms_marquer_publication_cycles(suivi, 0);
    bms_publier_cumul_cycles(suivi, suivi->cumul_courant);
}
