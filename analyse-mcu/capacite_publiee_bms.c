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
