#include <stdint.h>
#include <string.h>

/* 0x00829390. Les tampons correspondent aux chaînes disjointes des appelants. */
uint8_t *ble_copier_chaine(uint8_t *destination, const uint8_t *source)
{
    uint8_t *const debut = destination;
    while ((*destination++ = *source++) != 0) {
    }
    return debut;
}

/* 0x008293EC. Les deux pointeurs alignés sélectionnent le traitement par mots.
   Lorsqu'un mot contient un zéro, les trois premiers retours soustraient les
   préfixes encodés en little-endian. Le dernier soustrait les octets seuls. */
int32_t ble_comparer_chaines(const uint8_t *a, const uint8_t *b, uint32_t limite)
{
    if ((((uintptr_t)a | (uintptr_t)b) & 3) == 0) {
        while (limite >= 4) {
            unsigned i;
            for (i = 0; i < 4 && a[i] != 0; ++i) {
            }
            if (i < 4) {
                for (unsigned j = 0; j <= i; ++j) {
                    const int32_t difference = (int32_t)a[j] - b[j];
                    if (difference != 0)
                        return j < 3 ? difference * (INT32_C(1) << (8 * j)) : difference;
                }
                return 0;
            }
            for (i = 0; i < 4; ++i) {
                if (a[i] != b[i])
                    return a[i] < b[i] ? -1 : 1;
            }
            a += 4;
            b += 4;
            limite -= 4;
        }
    }
    for (uint32_t i = 0; i < limite; ++i) {
        const int32_t difference = (int32_t)a[i] - b[i];
        if (difference != 0 || a[i] == 0)
            return difference;
    }
    return 0;
}

/* 0x008294A8. La fin d'une chaîne courte laisse un tampon complété par des zéros. */
uint8_t *ble_copier_chaine_bornee(uint8_t *destination, const uint8_t *source, int32_t limite)
{
    uint8_t *const debut = destination;
    while (limite > 0 && *source != 0) {
        *destination++ = *source++;
        --limite;
    }
    while (limite > 0) {
        *destination++ = 0;
        --limite;
    }
    return debut;
}

/* 0x00829482. Le binaire fait la copie en ROM et restaure la destination. */
uint8_t *ble_copier_octets(uint8_t *destination, const uint8_t *source, uint32_t longueur)
{
    memcpy(destination, source, longueur);
    return destination;
}

/* 0x0082A0D0. La branche locale copie depuis la fin des tampons.
   La copie en ROM est modélisée dans le sens croissant en RAM. */
void ble_deplacer_octets_interne(uint8_t *destination, const uint8_t *source, uint32_t longueur)
{
    const uintptr_t adresse_dest = (uintptr_t)destination;
    const uintptr_t adresse_source = (uintptr_t)source;

    if (adresse_dest >= adresse_source && adresse_dest - adresse_source < longueur) {
        while (longueur != 0) {
            --longueur;
            destination[longueur] = source[longueur];
        }
    } else {
        for (uint32_t i = 0; i < longueur; ++i)
            destination[i] = source[i];
    }
}

/* 0x0082948A. Le rappel peut modifier r0, que l'enveloppe restaure. */
uint8_t *ble_deplacer_octets(uint8_t *destination, const uint8_t *source, uint32_t longueur)
{
    ble_deplacer_octets_interne(destination, source, longueur);
    return destination;
}

/* 0x00829492. En Thumb, la ROM reçoit l'octet répliqué dans les quatre voies du mot. */
uint8_t *ble_remplir_octets(uint8_t *destination, uint32_t valeur, uint32_t longueur)
{
    memset(destination, (uint8_t)valeur, longueur);
    return destination;
}
