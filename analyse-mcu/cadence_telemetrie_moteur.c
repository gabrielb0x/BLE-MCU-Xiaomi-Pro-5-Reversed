#include <stdint.h>

typedef struct {
    uint64_t age;
    uint32_t decalage_emplacement;
    uint8_t prochain_index_brut;
} PositionTelemetrieMoteur;

/* 0x594C–0x597E. Ces valeurs précèdent la sélection de la branche. */
void mcu_mesurer_position_file(PositionTelemetrieMoteur *position, uint64_t instant,
                              uint64_t horodatage, uint8_t index)
{
    position->age = instant - horodatage;
    position->decalage_emplacement = 150u * index;
    position->prochain_index_brut = (uint8_t)(index + 1u);
}

/* 0x4814 et 0x4836. Chacune des voies possède son âge et son état. */
void mcu_qualifier_fraicheur_telemetrie(uint16_t *age, uint8_t *etat)
{
    if (*etat == 0)
        *age = 0;
    else if (*age > 1600)
        *etat = 0;
}

/* 0x4854–0x4884. Le bit d’état dépend des deux témoins. */
void mcu_actualiser_statut_periodique(uint32_t *compteur, uint16_t *statut,
                                     uint8_t temoin_a, uint8_t temoin_b)
{
    if (*compteur < 120010)
        ++*compteur;
    if (*compteur >= 1000) {
        *statut &= (uint16_t)~UINT16_C(0x20);
        if (temoin_a != 1 || temoin_b != 1)
            *statut |= UINT16_C(0x20);
    }
}

/* 0x7BEA, 0x7C88 et 0x7E20. Somme additive des octets déjà préparés en RAM. */
uint8_t mcu_somme_octets_telemetrie(const uint8_t *octets, unsigned nombre, uint8_t initial)
{
    for (unsigned i = 0; i < nombre; ++i)
        initial = (uint8_t)(initial + octets[i]);
    return initial;
}
