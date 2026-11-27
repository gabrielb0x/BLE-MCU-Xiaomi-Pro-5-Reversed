#ifndef PRO5_TRAJECTOIRES_H
#define PRO5_TRAJECTOIRES_H

#include <stdint.h>

typedef struct {
    uint16_t minutes;
    uint16_t km;
    uint16_t dixiemes_km;
    uint16_t vitesse_dixiemes;
    uint16_t maxspeed_entier;
    uint16_t reserve;
} EnregistrementTrajetBle;

typedef struct {
    float minutes;
    float km;
    float vitesse;
    float maxspeed;
} LigneHistoriqueBle;

void ble_convertir_enregistrement_trajet(LigneHistoriqueBle *ligne,
                                         const EnregistrementTrajetBle *enregistrement);

#endif
