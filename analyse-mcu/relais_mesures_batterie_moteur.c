#include <stdbool.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    uint16_t tension;
    uint16_t courant;
    uint16_t valeur_annexe;
    uint8_t etat;
    uint8_t niveau;
    uint8_t temperature;
} MesuresBatterieMoteur;

uint8_t mcu_borner_niveau_batterie_recu(uint8_t niveau);

static uint16_t lire_demi_mot(const uint8_t octets[2])
{
    return (uint16_t)(((uint16_t)octets[0] << 8) | octets[1]);
}

static void deposer_demi_mot(uint8_t octets[2], uint16_t valeur)
{
    octets[0] = (uint8_t)(valeur >> 8);
    octets[1] = (uint8_t)valeur;
}

/* 0x5634–0x5686. Le tampon commence au premier champ de mesure. */
void moteur_lire_mesures_batterie(MesuresBatterieMoteur *mesures, const uint8_t champs[9])
{
    mesures->etat = champs[0];
    mesures->niveau = mcu_borner_niveau_batterie_recu(champs[1]);
    mesures->tension = lire_demi_mot(champs + 2);
    mesures->courant = lire_demi_mot(champs + 4);
    mesures->temperature = champs[6];
    mesures->valeur_annexe = lire_demi_mot(champs + 7);
}

/* 0x7C56–0x7C88. La publication reprend les champs actuellement en RAM. */
void moteur_reprendre_mesures_batterie(const MesuresBatterieMoteur *mesures, uint8_t champs[9])
{
    champs[0] = mesures->etat;
    champs[1] = mesures->niveau;
    deposer_demi_mot(champs + 2, mesures->tension);
    deposer_demi_mot(champs + 4, mesures->courant);
    champs[6] = mesures->temperature;
    deposer_demi_mot(champs + 7, mesures->valeur_annexe);
}

/* 0x57F2–0x57FA. L’octet bas du demi-mot lissé reste brut. */
uint8_t moteur_octet_sonde_finale(int16_t temperature_lissee)
{
    return (uint8_t)temperature_lissee;
}

/* 0x5862–0x5870 et 0x58AA–0x58B8. Deux copies de métadonnées. */
void moteur_reprendre_metadonnees_batterie(uint8_t *sortie, const uint8_t *entree, uint8_t longueur)
{
    memcpy(sortie, entree, longueur);
}

/* 0x44B8–0x44FE. Le mot annexe est aussi lu comme octet pour le diagnostic. */
bool moteur_diagnostiquer_mesure_batterie(uint64_t *instant_reference, uint64_t instant,
                                        int16_t mesure, uint16_t valeur_annexe)
{
    const bool indicateur = (valeur_annexe & UINT16_C(0x20)) != 0;
    if (mesure < 104)
        return indicateur;
    if (!indicateur) {
        *instant_reference = instant;
        return false;
    }
    return instant - *instant_reference > 16000;
}
