#include <stdint.h>

/* Extrait de 0x080090D8. Le coefficient de capacité utilise le millième. */
uint32_t bms_reference_de_capacite(uint16_t coefficient)
{
    return (9772u * coefficient + 500u) / 1000u;
}

/* 0x08013034. Le firmware tronque la référence avant de la multiplier. */
uint32_t bms_capacite_restante(uint32_t reference, uint8_t pourcentage)
{
    return (reference / 100u) * pourcentage;
}

static void ecrire_demi_mot_be(uint8_t sortie[2], uint16_t valeur)
{
    sortie[0] = (uint8_t)(valeur >> 8);
    sortie[1] = (uint8_t)valeur;
}

/* Extrait de 0x0801537C. Les six premiers octets du bloc de mesures. */
void bms_projeter_extrait_capacite(uint8_t sortie[6], uint16_t cycles, uint32_t restante,
                                 uint32_t reference)
{
    ecrire_demi_mot_be(sortie, cycles);
    ecrire_demi_mot_be(sortie + 2, (uint16_t)(restante / 10u));
    ecrire_demi_mot_be(sortie + 4, (uint16_t)(reference / 10u));
}

static uint32_t borner_coefficient(uint32_t valeur)
{
    if (valeur < 300u) {
        return 300u;
    }
    return valeur > 1000u ? 1000u : valeur;
}

/* Fin de 0x080090D8. La perte provient de la grille de cycles.
 * Le poids est celui qui subsiste après la mise à jour de l'état. */
uint8_t bms_indice_capacite(uint16_t coefficient, uint16_t perte, uint8_t poids,
                           uint16_t *somme_brute, uint16_t *somme_corrigee)
{
    const uint16_t penalise = (uint16_t)(coefficient - perte);
    const uint32_t normalise = borner_coefficient(
        (borner_coefficient(coefficient) * 1000u + 460u) / 920u);
    const uint32_t ajuste = borner_coefficient((uint32_t)penalise + 80u);
    const uint32_t part = poids > 10u ? 10u : poids;

    *somme_brute = (uint16_t)(coefficient * part + penalise * (10u - part));
    *somme_corrigee = (uint16_t)(normalise * part + ajuste * (10u - part));
    return (uint8_t)(*somme_corrigee / 100u);
}
