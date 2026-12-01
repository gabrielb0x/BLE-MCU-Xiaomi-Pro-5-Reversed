#include <stdint.h>

uint8_t bms_grille_i32_i32_u8(int32_t x, int32_t y, const int32_t *axe_x,
                             const int32_t *axe_y, const uint8_t *grille,
                             const uint32_t *tailles, uint32_t pas);

static int32_t entier_signe(uint32_t mot)
{
    return mot <= INT32_MAX ? (int32_t)mot : (int32_t)((int64_t)mot - INT64_C(0x100000000));
}

static uint32_t lire_octets(const uint8_t *source, unsigned longueur)
{
    uint32_t resultat = 0;
    for (unsigned i = 0; i < longueur; ++i)
        resultat |= (uint32_t)source[i] << (8 * i);
    return resultat;
}

static void ecrire_octets(uint8_t *destination, unsigned longueur, uint32_t valeur)
{
    for (unsigned i = 0; i < longueur; ++i)
        destination[i] = (uint8_t)(valeur >> (8 * i));
}

/* 0x0800AE50 et 0x0800AE70 lisent chacun un octet signé. */
int32_t bms_thermique_dixieme(const int8_t *mesure, uint8_t miroir[2])
{
    const int32_t valeur = *mesure * 10;
    ecrire_octets(miroir, 2, (uint32_t)valeur);
    return valeur;
}

/* 0x0800AECC et 0x0800AEE8 copient chacun un extrême de cellule. */
uint32_t bms_copier_mesure_u16(const uint8_t source[2], uint8_t miroir[2])
{
    const uint32_t valeur = lire_octets(source, 2);
    ecrire_octets(miroir, 2, valeur);
    return valeur;
}

/* 0x0800AEB4 et 0x0800AF24 copient respectivement un compteur et le courant. */
uint32_t bms_copier_mesure_u32(const uint8_t source[4], uint8_t miroir[4])
{
    const uint32_t valeur = lire_octets(source, 4);
    ecrire_octets(miroir, 4, valeur);
    return valeur;
}

/* 0x08011010 et 0x08011024. Les additions de seuil suivent l'arithmétique 32 bits. */
void bms_retenir_thermique_hausse_reference(int32_t mesure, int32_t reference, uint8_t sortie[2])
{
    const int32_t haute = entier_signe((uint32_t)mesure + 8);
    const int32_t valeur = mesure < reference && reference < haute ? reference : mesure;
    ecrire_octets(sortie, 2, (uint32_t)valeur);
}

void bms_retenir_thermique_baisse_reference(int32_t mesure, int32_t reference, uint8_t sortie[2])
{
    const int32_t haute = entier_signe((uint32_t)reference + 8);
    const int32_t valeur = reference < mesure && mesure < haute ? reference : mesure;
    ecrire_octets(sortie, 2, (uint32_t)valeur);
}

/* 0x08018176. L'appelant donne normalement haut / 2 en premier. */
uint32_t bms_intervalle_axe_i16(int32_t valeur, const int16_t *axe, uint32_t milieu, uint32_t haut)
{
    uint32_t bas = 0;
    while (haut - bas > 1) {
        if (valeur < axe[milieu])
            haut = milieu;
        else
            bas = milieu;
        milieu = (haut + bas) >> 1;
    }
    return bas;
}

/* 0x0801819E. La comparaison emploie des nœuds signés sur 32 bits. */
uint32_t bms_intervalle_axe_i32(int32_t valeur, const int32_t *axe, uint32_t milieu, uint32_t haut)
{
    uint32_t bas = 0;
    while (haut - bas > 1) {
        if (valeur < axe[milieu])
            haut = milieu;
        else
            bas = milieu;
        milieu = (haut + bas) >> 1;
    }
    return bas;
}

/* 0x080102CC. La table de 12 × 4 nœuds est fournie par l'image. */
void bms_indice_ecart_thermique(int32_t mesure, int32_t reference, int32_t temperature,
                               uint8_t *sortie, const int32_t *axe_ecart,
                               const int32_t *axe_temperature, const uint8_t *grille,
                               const uint32_t *tailles)
{
    const int32_t ecart = entier_signe((uint32_t)mesure - (uint32_t)reference);
    *sortie = bms_grille_i32_i32_u8(ecart, temperature, axe_ecart, axe_temperature,
                                   grille, tailles, 12);
}
