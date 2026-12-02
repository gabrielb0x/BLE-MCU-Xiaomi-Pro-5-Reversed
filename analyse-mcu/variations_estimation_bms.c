#include <stdint.h>

uint32_t bms_division_plancher(int32_t numerateur, int32_t denominateur);
int32_t bms_produit_signe_sature(int32_t a, int32_t b);
uint8_t bms_interpoler_i16_u8(int32_t entree, const int16_t *axe, const uint8_t *ordonnees,
                              uint32_t dernier);
uint16_t bms_interpoler_i32_u16(int32_t entree, const int32_t *axe, const uint16_t *ordonnees,
                               uint32_t dernier);

typedef struct {
    uint32_t compteur_stabilite;
    int32_t maximum_tension_corrigee;
    uint16_t ancienne_tension;
    uint16_t age_tension;
    uint8_t score_stabilite;
} SuiviTensionBms;

typedef struct {
    uint16_t mesure_non_signee;
    int16_t estimation_signee;
    uint8_t initialise;
    uint8_t phase;
    uint8_t publication_en_cours;
    uint8_t variation;
    uint8_t demande;
} SuiviVariationBms;

/* 0x080184F8, 0x08018504, 0x0801854C et 0x08018570 sont les lecteurs du bloc. */
int32_t bms_lire_estimation_signee(const uint8_t octets[2])
{
    const uint16_t bits = (uint16_t)octets[0] | ((uint16_t)octets[1] << 8);
    return bits <= INT16_MAX ? bits : (int32_t)bits - 65536;
}

uint32_t bms_lire_mesure_non_signee(const uint8_t octets[2])
{
    return (uint32_t)octets[0] | ((uint32_t)octets[1] << 8);
}

int32_t bms_lire_courant_estimation(const uint8_t octets[4])
{
    const uint32_t bits = (uint32_t)octets[0] | ((uint32_t)octets[1] << 8) |
                          ((uint32_t)octets[2] << 16) | ((uint32_t)octets[3] << 24);
    return bits <= INT32_MAX ? (int32_t)bits : (int32_t)((int64_t)bits - INT64_C(0x100000000));
}

/* 0x08010740. Avec un instantané stable, les relectures donnent la même valeur. */
uint8_t bms_detecter_variation(SuiviVariationBms *suivi, uint16_t mesure, int16_t estimation)
{
    int32_t ecart_mesure = (int32_t)mesure - suivi->mesure_non_signee;
    int32_t ecart_estimation = (int32_t)estimation - suivi->estimation_signee;
    if (ecart_mesure < 0)
        ecart_mesure = -ecart_mesure;
    if (ecart_estimation < 0)
        ecart_estimation = -ecart_estimation;
    if (ecart_estimation > INT16_MAX)
        ecart_estimation = INT16_MAX;

    if (ecart_mesure < 500 && ecart_estimation <= 500)
        return 0;
    suivi->mesure_non_signee = mesure;
    suivi->estimation_signee = estimation;
    return 1;
}

/* 0x08012FC8 et 0x08012F88. Les deux sorties de publication restent dans la RAM. */
void bms_marquer_publication(SuiviVariationBms *suivi, uint8_t valeur)
{
    suivi->publication_en_cours = valeur;
}

void bms_publier_variation(SuiviVariationBms *suivi, uint8_t valeur)
{
    suivi->variation = valeur;
    if (valeur == 1)
        suivi->demande = 1;
}

/* 0x08008978. L'initialisation prend le premier instantané et publie zéro. */
void bms_actualiser_variation(SuiviVariationBms *suivi, uint16_t mesure, int16_t estimation)
{
    uint8_t resultat = 0;
    bms_marquer_publication(suivi, 1);
    if (!suivi->initialise) {
        suivi->initialise = 1;
        suivi->phase = 2;
        suivi->mesure_non_signee = mesure;
        suivi->estimation_signee = estimation;
    } else {
        if (suivi->phase != 1)
            suivi->phase = 1;
        resultat = bms_detecter_variation(suivi, mesure, estimation);
    }
    bms_marquer_publication(suivi, 0);
    bms_publier_variation(suivi, resultat);
}

/* 0x08014650. Garde du rappel périodique. */
void bms_rappel_variation(SuiviVariationBms *suivi, uint16_t mesure, int16_t estimation,
                          uint8_t mode, uint8_t suivi_actif)
{
    if (mode <= 2 && suivi_actif == 1)
        bms_actualiser_variation(suivi, mesure, estimation);
}

/* 0x08010704. La magnitude de la valeur signée extrême est saturée. */
void bms_invalider_suivi_courant(int32_t courant, uint8_t *indicateur)
{
    int32_t magnitude = courant;
    if (courant == INT32_MIN)
        magnitude = INT32_MAX;
    else if (courant < 0)
        magnitude = -courant;
    if (magnitude > 200)
        *indicateur = 0;
}

/* 0x08018328. Le quotient positif hors plage et le zéro sont traités à part. */
int32_t bms_quotient_signe_sature(int32_t numerateur, int32_t denominateur)
{
    if (denominateur == 0)
        return numerateur < 0 ? INT32_MIN : INT32_MAX;
    if (numerateur == INT32_MIN && denominateur == -1)
        return INT32_MAX;
    return numerateur / denominateur;
}

static int32_t demi_mot_signe(int32_t valeur)
{
    const uint16_t bits = (uint16_t)valeur;
    return bits <= INT16_MAX ? bits : (int32_t)bits - 65536;
}

/* 0x08010808. Les quatre pointeurs donnent les tables lues dans l'image. */
uint8_t bms_calculer_pas_estimation(SuiviTensionBms *suivi, uint16_t tension, int32_t courant,
                                    int16_t estimation, const int32_t *axe_tension,
                                    const uint16_t *table_tension, const int16_t *axe_ecart,
                                    const uint8_t *table_ecart)
{
    if (suivi->compteur_stabilite == 500) {
        suivi->compteur_stabilite = 0;
        const int32_t variation = (int32_t)tension - suivi->ancienne_tension;
        suivi->ancienne_tension = tension;
        if (variation >= -1 && variation <= 1) {
            if (suivi->score_stabilite < 12)
                suivi->score_stabilite += 2;
            if (suivi->score_stabilite >= 12 && courant <= 200) {
                suivi->score_stabilite = 0;
                suivi->maximum_tension_corrigee = (int32_t)tension - 14;
            }
        } else if (suivi->score_stabilite != 0) {
            --suivi->score_stabilite;
        }
    } else if (suivi->compteur_stabilite != UINT32_MAX) {
        ++suivi->compteur_stabilite;
    }
    if (suivi->age_tension <= 3000)
        ++suivi->age_tension;

    int32_t corrigee = (int32_t)tension - bms_produit_signe_sature(courant, 50) / 1000;
    if (suivi->maximum_tension_corrigee < corrigee)
        suivi->maximum_tension_corrigee = corrigee;
    if (corrigee > 3900) {
        const int32_t produit = bms_produit_signe_sature(corrigee - 3900, 291);
        const int32_t quotient = bms_quotient_signe_sature(produit,
                                                            suivi->maximum_tension_corrigee - 3900);
        corrigee = quotient > INT32_MAX - 3900 ? INT32_MAX : quotient + 3900;
    }

    if (estimation < 9850 &&
        ((corrigee > 4185 && courant <= 100) || (corrigee > 4170 && courant <= 60)))
        return 100;
    if (corrigee < 3987)
        return 10;

    int32_t cible = bms_interpoler_i32_u16(corrigee, axe_tension, table_tension, 10);
    if (cible > INT16_MAX)
        cible = INT16_MAX;
    int32_t ecart = cible - estimation;
    if (ecart > INT16_MAX)
        ecart = INT16_MAX;
    const uint8_t pas = bms_interpoler_i16_u8(demi_mot_signe(ecart), axe_ecart, table_ecart, 2);
    if (pas <= 10)
        return pas;
    if (suivi->age_tension < 3000)
        return (uint8_t)(10 + (pas - 10) / 5);

    const int32_t courant_borne = courant < 500 ? 500 : courant > 3000 ? 3000 : courant;
    const uint8_t diviseur = (uint8_t)(1 + bms_division_plancher(courant_borne - 500, 625));
    return diviseur == 0 ? 9 : (uint8_t)(10 + (pas - 10) / diviseur);
}
