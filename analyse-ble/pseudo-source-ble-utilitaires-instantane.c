#include <stdint.h>

/* 0x00827162. Le résultat est une plage de caractères de longueur fixe. */
void ble_instantane_hexadecimal(const uint8_t *source, uint16_t longueur, uint8_t *destination)
{
    static const uint8_t chiffres[] = "0123456789ABCDEF";
    for (uint32_t i = 0; i < longueur; ++i) {
        const uint8_t octet = source[i];
        destination[2 * i] = chiffres[octet >> 4];
        destination[2 * i + 1] = chiffres[octet & 15];
    }
}

/* 0x00827220. Le pointeur de retour désigne toujours le début de la destination. */
uint8_t *ble_instantane_concatener(uint8_t *destination, const uint8_t *source)
{
    uint8_t *curseur = destination;
    while (*curseur != 0)
        ++curseur;
    while (*source != 0)
        *curseur++ = *source++;
    *curseur = 0;
    return destination;
}

/* 0x0081778A. Variante à deux divisions entières, puis conversion vers binary32. */
float ble_trajet_estimation_entiere(uint8_t niveau)
{
    const uint32_t quotient = (uint32_t)niveau * 5000 / 3750;
    return (float)(quotient * 15 / 100);
}

/* 0x008138BE. Compose deux glyphes dans la vue RAM de l'afficheur. */
void ble_afficheur_deux_chiffres(uint8_t *vue, const uint8_t *table,
                                uint16_t mesure, uint32_t facteur_unitaire)
{
    const float facteur = facteur_unitaire != 0 ? 1.0f : 0x1.3df3b6p-1f;
    const float convertie = (float)mesure * facteur;
    const uint8_t gauche = (uint8_t)(uint32_t)(convertie / 100.0f);
    const uint8_t dizaines = (uint8_t)(uint32_t)(convertie / 10.0f);
    const uint8_t droite = dizaines % 10;

    /* Les instructions flottantes et la réduction modulo 10 gardent les
     * drapeaux du test de l'argument qui sélectionne l'échelle. */
    vue[0x91] = facteur_unitaire != 0;
    vue[0x99] = facteur_unitaire == 0;
    vue[0x98] = 0x80;
    vue[0x90] = 0x80;
    vue[0x70] = gauche != 0 ? table[gauche] : 0;
    vue[0x68] = table[droite];
}

/* 0x00813B14. Initialise la vue de deux glyphes fixes lors de sa sélection. */
void ble_afficheur_motif_deux_glyphes(uint8_t *vue, uint8_t *mode,
                                    uint8_t gauche, uint8_t droite)
{
    if (*mode == 4)
        return;
    *mode = 4;
    for (unsigned i = 0; i < 21; ++i)
        vue[8 * i + 1] = 0;
    vue[0x09] = 1;
    vue[0x71] = 1;
    vue[0x69] = 1;
    vue[0x70] = gauche;
    vue[0x68] = droite;
}
