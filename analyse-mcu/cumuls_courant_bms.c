#include <stdint.h>

void bms_coefficient_ecarts(uint32_t ancien_1, uint32_t ancien_2,
                           uint32_t nouveau_1, uint32_t nouveau_2,
                           uint32_t *coefficient, uint8_t *valide,
                           const int8_t *minimum_thermique, int16_t *miroir_thermique,
                           const int16_t *axe_thermique, const uint32_t *table);

typedef struct {
    uint32_t instantane;
    uint32_t precedent;
    uint32_t total_initial;
    uint32_t total;
    uint32_t total_publie;
    uint8_t initialise;
    uint8_t phase;
} CumulCourantBms;

typedef struct {
    CumulCourantBms charge;
    CumulCourantBms decharge;
    uint8_t publication_en_cours;
} CumulsCourantBms;

typedef struct {
    uint32_t ancien_charge;
    uint32_t ancien_decharge;
    uint32_t total_publie_charge;
    uint32_t total_publie_decharge;
    uint32_t compteur_attente;
    uint32_t coefficient;
    uint32_t coefficient_publie;
    int16_t miroir_thermique;
    int8_t minimum_thermique;
    uint8_t initialise;
    uint8_t phase;
    uint8_t delai;
    uint8_t condition_haute;
    uint8_t condition_basse;
    uint8_t valide;
    uint8_t publication_en_cours;
} SuiviCoefficientBms;

/* 0x08018534 et 0x08018540 prennent le cumul produit par l'intégrateur. */
uint32_t bms_lire_instantane_courant(const CumulCourantBms *cumul)
{
    return cumul->instantane;
}

/* 0x0800ADC0, 0x0800ADCC, 0x08012F3C et 0x08012F48 accèdent au total. */
uint32_t bms_lire_cumul_courant(const CumulCourantBms *cumul)
{
    return cumul->total;
}

void bms_ecrire_cumul_courant(CumulCourantBms *cumul, uint32_t total)
{
    cumul->total = total;
}

/* 0x08012E74 et 0x08012E80 écrivent les miroirs lus par le calcul d'écarts. */
void bms_publier_cumul_courant(CumulCourantBms *cumul, uint32_t total)
{
    cumul->total_publie = total;
}

/* 0x08012FEC. */
void bms_marquer_cumuls_courant(CumulsCourantBms *cumuls, uint8_t valeur)
{
    cumuls->publication_en_cours = valeur;
}

static void accumuler_courant(CumulCourantBms *cumul, uint32_t ecart)
{
    if (cumul->initialise == 0) {
        cumul->initialise = 1;
        cumul->phase = 1;
        bms_ecrire_cumul_courant(cumul, cumul->total_initial);
    } else {
        if (cumul->phase == 1)
            cumul->phase = 2;
        if (ecart >= 20)
            ecart = 0;
        const uint32_t total = bms_lire_cumul_courant(cumul);
        const uint32_t somme = total > UINT32_MAX - ecart ? UINT32_MAX : total + ecart;
        bms_ecrire_cumul_courant(cumul, somme);
    }
    bms_publier_cumul_courant(cumul, bms_lire_cumul_courant(cumul));
}

/* 0x08008E50. Les deux instantanés sont supposés stables pendant l'appel. */
void bms_actualiser_cumuls_courant(CumulsCourantBms *cumuls)
{
    bms_marquer_cumuls_courant(cumuls, 1);
    const uint32_t charge = bms_lire_instantane_courant(&cumuls->charge);
    const uint32_t ecart_charge = charge - cumuls->charge.precedent;
    accumuler_courant(&cumuls->charge, ecart_charge > charge ? 0 : ecart_charge);

    const uint32_t decharge = bms_lire_instantane_courant(&cumuls->decharge);
    accumuler_courant(&cumuls->decharge, decharge - cumuls->decharge.precedent);

    cumuls->charge.precedent = charge;
    cumuls->decharge.precedent = decharge;
    bms_marquer_cumuls_courant(cumuls, 0);
}

/* 0x080184D4 et 0x080184E0 reçoivent les deux mots de la publication des cumuls. */
uint32_t bms_lire_cumul_publie_charge(const SuiviCoefficientBms *suivi)
{
    return suivi->total_publie_charge;
}

uint32_t bms_lire_cumul_publie_decharge(const SuiviCoefficientBms *suivi)
{
    return suivi->total_publie_decharge;
}

/* 0x08012FE0 et 0x08012F7C. */
void bms_marquer_suivi_coefficient(SuiviCoefficientBms *suivi, uint8_t valeur)
{
    suivi->publication_en_cours = valeur;
}

void bms_publier_coefficient(SuiviCoefficientBms *suivi, uint32_t coefficient)
{
    suivi->coefficient_publie = coefficient;
}

static void attendre_condition_haute(SuiviCoefficientBms *suivi)
{
    suivi->phase = 2;
    suivi->valide = 0;
    suivi->coefficient = UINT32_C(0xFFFFFFFE);
    suivi->compteur_attente = 0;
}

static void memoriser_cumuls(SuiviCoefficientBms *suivi)
{
    suivi->phase = 3;
    suivi->compteur_attente = 0;
    suivi->coefficient = UINT32_C(0xFFFFFFE0);
    suivi->ancien_charge = bms_lire_cumul_publie_charge(suivi);
    suivi->ancien_decharge = bms_lire_cumul_publie_decharge(suivi);
}

/* 0x08008CCC. Les indicateurs et cumuls proviennent de la RAM. */
void bms_actualiser_suivi_coefficient(SuiviCoefficientBms *suivi,
                                     const int16_t axe_thermique[7], const uint32_t table[7])
{
    bms_marquer_suivi_coefficient(suivi, 1);
    if (suivi->delai < 31)
        ++suivi->delai;

    if (suivi->initialise == 0) {
        suivi->initialise = 1;
        attendre_condition_haute(suivi);
    } else if (suivi->phase == 1) {
        if (suivi->delai >= 20)
            attendre_condition_haute(suivi);
    } else if (suivi->phase == 2) {
        if (suivi->condition_haute == 1)
            memoriser_cumuls(suivi);
    } else if (suivi->condition_basse == 1) {
        suivi->phase = 1;
        suivi->delai = 0;
        bms_coefficient_ecarts(suivi->ancien_charge, suivi->ancien_decharge,
                               bms_lire_cumul_publie_charge(suivi),
                               bms_lire_cumul_publie_decharge(suivi), &suivi->coefficient,
                               &suivi->valide, &suivi->minimum_thermique, &suivi->miroir_thermique,
                               axe_thermique, table);
    } else if (suivi->compteur_attente >= 43200) {
        attendre_condition_haute(suivi);
    } else if (suivi->condition_haute == 1) {
        memoriser_cumuls(suivi);
    } else {
        ++suivi->compteur_attente;
    }

    bms_marquer_suivi_coefficient(suivi, 0);
    bms_publier_coefficient(suivi, suivi->coefficient);
}

/* 0x08014598. Garde du rappel périodique. */
void bms_rappel_suivi_coefficient(SuiviCoefficientBms *suivi, uint8_t mode, uint8_t actif,
                                 const int16_t axe_thermique[7], const uint32_t table[7])
{
    if (mode <= 2 && actif == 1)
        bms_actualiser_suivi_coefficient(suivi, axe_thermique, table);
}
