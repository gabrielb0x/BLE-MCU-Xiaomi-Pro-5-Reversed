#include <stdbool.h>
#include <stdint.h>

/* Reconstruction des chemins de réglages de l'AppPatch 2.7.0_0015.
 * Les structures décrivent les champs utilisés, indépendamment de leur placement en RAM. */
typedef struct {
    uint8_t unite_vue_ordinaire;
    uint8_t unite_vue_variante_4;
    uint8_t etat_is_switch_mile;
} PreferencesUnitesBle;

typedef void (*EcrirePreferenceBle)(uint16_t cle, const uint8_t valeur[4]);

/* 0x0081AB44 (branche 5), 0x00818364 et 0x0081875E. */
void ble_regler_unite_afficheur(PreferencesUnitesBle *preferences, uint8_t unite,
                               EcrirePreferenceBle ecrire)
{
    preferences->unite_vue_ordinaire = unite;
    preferences->unite_vue_variante_4 = unite;
    const uint8_t enregistrement[4] = {unite != 0, 0, 0, 0};
    ecrire(0x0A60, enregistrement);
    ecrire(0x0A94, enregistrement);
}

/* 0x00826C48. La copie du cache applicatif est représentée par le champ RAM final. */
void ble_appliquer_indicateur_is_switch_mile(PreferencesUnitesBle *preferences,
                                            uint8_t indicateur)
{
    preferences->etat_is_switch_mile = indicateur;
}

/* 0x00813AF6 et sélection du facteur à 0x008138BE. */
float ble_facteur_unite_afficheur(const PreferencesUnitesBle *preferences,
                                 uint8_t variante_afficheur)
{
    const uint8_t unite = variante_afficheur == 4 ? preferences->unite_vue_variante_4
                                                  : preferences->unite_vue_ordinaire;
    return unite == 0 ? 0x1.3df3b6p-1f : 1.0f;
}

typedef struct {
    uint16_t periode_jours;
    uint8_t actif;
    uint8_t alerte;
    uint8_t redemarrer_depuis_aujourdhui;
} EntretienPneusBle;

/* 0x0081ABA2. Le modèle reçoit quatre chiffres ASCII valides, de forme XDDD. */
uint16_t ble_decoder_rappel_pneus(const char texte[4], uint16_t *demande)
{
    *demande = (uint16_t)(texte[0] - '0');
    return (uint16_t)(100 * (texte[1] - '0') + 10 * (texte[2] - '0') + texte[3] - '0');
}

/* 0x00826E0E. L'appelant a décodé les chiffres de la propriété.
 * Le stockage de la période est représenté comme une écriture du demi-mot utile. */
void ble_appliquer_rappel_pneus(EntretienPneusBle *etat, uint16_t demande,
                                uint16_t periode_jours)
{
    switch (demande) {
    case 0:
    case 1:
        etat->alerte = (uint8_t)demande;
        etat->actif = 1;
        break;
    case 2:
        etat->actif = 0;
        etat->alerte = 0;
        break;
    case 3:
        etat->redemarrer_depuis_aujourdhui = 1;
        etat->alerte = 0;
        break;
    default:
        break;
    }
    etat->periode_jours = periode_jours;
}

typedef struct {
    uint16_t etat;
    uint16_t periode_jours;
    uint16_t jours_restants;
} InstantaneEntretienPneusBle;

/* 0x0082733E et 0x008273F0, dans 0x00827242. */
InstantaneEntretienPneusBle ble_lire_rappel_pneus(const EntretienPneusBle *etat,
                                                uint16_t jours_ecoules)
{
    return (InstantaneEntretienPneusBle){
        etat->actif != 0 ? etat->alerte : 2,
        etat->periode_jours,
        (uint16_t)(etat->periode_jours - jours_ecoules),
    };
}
