#include <stdint.h>

uint32_t bms_interpoler_i16_u32(int32_t entree, const int16_t *axe,
                              const uint32_t *ordonnees, uint32_t dernier);
uint32_t bms_produit_sature(uint32_t a, uint32_t b);

/* 0x080181C6. SDIV avec DIV_0_TRP effacé, puis correction du quotient vers -infini. */
uint32_t bms_division_plancher(int32_t numerateur, int32_t denominateur)
{
    const int64_t quotient = denominateur == 0 ? 0 : (int64_t)numerateur / denominateur;
    const int64_t reste = (int64_t)numerateur - quotient * denominateur;
    return (uint32_t)(quotient - ((numerateur < 0) != (denominateur < 0) && reste != 0));
}

/* 0x08018266. UDIV donne zéro pour un diviseur nul avec DIV_0_TRP effacé. */
uint32_t bms_division_u32_arrondie(uint32_t numerateur, uint32_t denominateur)
{
    if (denominateur == 0)
        return 1;

    const uint32_t quotient = numerateur / denominateur;
    const uint32_t reste = numerateur % denominateur;
    return quotient + ((uint64_t)reste * 2 >= denominateur);
}

/* 0x08018288. Le cas INT32_MIN / -1 conserve le motif 0x80000000. */
uint32_t bms_division_signee_tronquee(int32_t numerateur, int32_t denominateur)
{
    if (denominateur == 0)
        return (uint32_t)(numerateur < 0 ? INT32_MIN : INT32_MAX);
    return (uint32_t)((int64_t)numerateur / denominateur);
}

/* 0x0801838A. Variante qui traite le diviseur nul avant UDIV. */
uint32_t bms_division_u32_arrondie_avec_repli(uint32_t numerateur, uint32_t denominateur)
{
    if (denominateur == 0)
        return UINT32_MAX;
    return bms_division_u32_arrondie(numerateur, denominateur);
}

/* 0x08019170 et 0x08019214. Écrit le mot haut avant le mot bas. */
void bms_produit_signe_deux_mots(int32_t a, int32_t b, uint32_t *haut, uint32_t *bas)
{
    const uint64_t bits = (uint64_t)((int64_t)a * b);
    *haut = (uint32_t)(bits >> 32);
    *bas = (uint32_t)bits;
}

/* 0x08019094 et 0x080190E0. Deux appels dupliqués dans l'image. */
int32_t bms_produit_signe_sature(int32_t a, int32_t b)
{
    const int64_t produit = (int64_t)a * b;
    if (produit > INT32_MAX)
        return INT32_MAX;
    if (produit < INT32_MIN)
        return INT32_MIN;
    return (int32_t)produit;
}

/* 0x0800AF58. La lecture du minimum thermique actualise aussi son miroir. */
int32_t bms_lire_minimum_thermique(const int8_t *minimum, int16_t *miroir)
{
    *miroir = *minimum;
    return *miroir;
}

/* 0x08010200. Les pointeurs représentent la mesure et la table déjà présentes. */
void bms_coefficient_ecarts(uint32_t ancien_1, uint32_t ancien_2,
                          uint32_t nouveau_1, uint32_t nouveau_2,
                          uint32_t *coefficient, uint8_t *valide,
                          const int8_t *minimum_thermique, int16_t *miroir_thermique,
                          const int16_t *axe_thermique, const uint32_t *table)
{
    if (nouveau_1 < ancien_1 || nouveau_2 <= ancien_2) {
        *coefficient = UINT32_C(0xffffffea);
        *valide = 0;
        return;
    }

    const uint32_t progression_1 = nouveau_1 - ancien_1;
    const uint32_t progression_2 = nouveau_2 - ancien_2;
    if (progression_2 <= progression_1 ||
        bms_lire_minimum_thermique(minimum_thermique, miroir_thermique) <= 30) {
        *coefficient = UINT32_C(0xfffffff4);
        *valide = 0;
        return;
    }

    const int32_t temperature = bms_lire_minimum_thermique(minimum_thermique, miroir_thermique);
    const uint32_t base = bms_interpoler_i16_u32(temperature, axe_thermique, table, 6);
    const uint32_t denominateur = bms_produit_sature(base, 4);
    const uint32_t difference = progression_2 - progression_1;
    const uint32_t calcul = bms_division_u32_arrondie_avec_repli(difference * UINT32_C(9772),
                                                               denominateur);
    const uint32_t minimum = bms_division_u32_arrondie(9772, 5);
    const uint32_t maximum = 19544;
    *coefficient = calcul < minimum ? minimum : calcul > maximum ? maximum : calcul;
    *valide = 1;
}
