#include <stdbool.h>
#include <stdint.h>

typedef enum {
    BLE_ARRET_IGNORER,
    BLE_ARRET_SIGNALER_VERROU,
    BLE_ARRET_ENGAGER,
} DecisionArretBle;

/* AppPatch 0x00816374–0x008163B2. Le bouton a déjà été reconnu en appui long. */
DecisionArretBle ble_decider_arret(
    uint8_t marche, uint8_t verrou, uint8_t statut_moteur, uint16_t vitesse_dixiemes,
    uint16_t premiere_commande, uint16_t frein
)
{
    if ((statut_moteur == 2 && vitesse_dixiemes > 3) ||
        (premiere_commande > 1400 && frein > 1400)) {
        return BLE_ARRET_IGNORER;
    }
    if (verrou != 0) {
        return BLE_ARRET_SIGNALER_VERROU;
    }
    return marche == 1 ? BLE_ARRET_ENGAGER : BLE_ARRET_IGNORER;
}

/* AppPatch 0x00816336–0x00816362. Le nettoyage est armé par l’appui accepté. */
bool ble_peut_terminer_arret(
    uint8_t nettoyage_en_attente, uint8_t verrou, uint16_t premiere_commande, uint16_t frein
)
{
    return nettoyage_en_attente == 1 && verrou == 0 &&
           (premiere_commande <= 1400 || frein <= 1400);
}

typedef struct {
    uint16_t age_reception;
    uint16_t compteur_exception;
    uint8_t diagnostic_local;
    uint8_t traitement_differe;
    uint8_t etat_transport_repris;
} SurveillanceLiaisonBle;

/* AppPatch 0x00816A46. Les réceptions acceptées actualisent l'âge séparément. */
void ble_surveiller_liaison(
    SurveillanceLiaisonBle *etat, uint8_t marche, uint8_t etat_transport,
    uint8_t garde_transport
)
{
    etat->etat_transport_repris = etat_transport;
    if (marche != 1) {
        etat->age_reception = 0;
        etat->diagnostic_local = 0;
        return;
    }
    if (etat_transport != 0 && garde_transport != 1) {
        return;
    }
    if (etat->traitement_differe != 0) {
        ++etat->compteur_exception;
        if (etat->compteur_exception < 2000) {
            return;
        }
        etat->traitement_differe = 0;
        etat->compteur_exception = 0;
    }
    if (etat->diagnostic_local == 3 || etat->diagnostic_local == 4 ||
        etat->diagnostic_local == 6) {
        etat->age_reception = 0;
        return;
    }
    if (etat->diagnostic_local == 0x10) {
        if (etat->age_reception < 10) {
            etat->diagnostic_local = 0;
        }
    } else {
        ++etat->age_reception;
        if (etat->age_reception > 100) {
            etat->diagnostic_local = 0x10;
        }
    }
}

typedef struct {
    uint8_t diagnostic_local;
    uint8_t marche_verifiee;
    uint16_t compteur_frein;
} SurveillanceCommandesBle;

/* AppPatch 0x00815682. Les valeurs sont les demi-mots déjà filtrés. */
void ble_verifier_commandes_au_demarrage(
    SurveillanceCommandesBle *etat, uint8_t mesure_prete, uint8_t marche,
    uint16_t premiere_commande, uint16_t frein
)
{
    if (mesure_prete != 1 || marche != 1 || marche == etat->marche_verifiee) {
        return;
    }

    if (premiere_commande > 900) {
        etat->diagnostic_local = 3;
    } else if (frein > 900) {
        etat->diagnostic_local = 5;
    } else {
        etat->marche_verifiee = marche;
        etat->diagnostic_local = 0;
    }
}

/* AppPatch 0x00815922. Le compteur qualifie le défaut et son retour à la normale. */
void ble_surveiller_frein(
    SurveillanceCommandesBle *etat, uint8_t mesure_prete, uint16_t frein
)
{
    if (mesure_prete != 1) {
        return;
    }

    const bool dans_la_plage = frein > 100 && frein < 3200;
    if (etat->diagnostic_local == 6) {
        if (dans_la_plage) {
            --etat->compteur_frein;
            if (etat->compteur_frein == 0) {
                etat->diagnostic_local = 0;
            }
        } else {
            etat->compteur_frein = 400;
        }
        return;
    }

    if (dans_la_plage) {
        etat->compteur_frein = 0;
    } else {
        ++etat->compteur_frein;
        if (etat->compteur_frein > 400) {
            etat->diagnostic_local = 6;
            etat->compteur_frein = 400;
        }
    }
}
