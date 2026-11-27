#include <stdbool.h>
#include <stdint.h>

/* Modèle de 0x00814FE8 dans l'AppPatch 2.7.0_0015. Les états sont déjà
 * décodés par le firmware. Les compteurs s'expriment en appels du rappel. */

typedef struct {
    uint8_t code_memorise;
    uint8_t etat_maintenance_precedent;
    uint8_t maintien_actif;
    uint8_t delai_demarrage_ecoule;
    uint16_t compteur_maintien;
    uint16_t compteur_demarrage;
} EtatDefautsBle;

typedef struct {
    uint8_t fault;
    uint8_t premier_indicateur_local;
    uint8_t deuxieme_indicateur_local;
    uint8_t absence_indicateurs_batterie_qualifies;
    uint8_t statut_moteur;
    uint8_t etat_maintenance_repris;
} SortieDefautsBle;

typedef struct {
    uint8_t indicateur_28;
    uint8_t indicateur_27;
    uint8_t indicateur_21;
    uint8_t indicateur_20;
    uint8_t indicateur_1f;
    uint8_t indicateur_1e;
    uint8_t indicateur_1c;
    uint8_t qualification_24;
} IndicateursDefautsBatterie;

static uint8_t choisir_defaut_batterie(const IndicateursDefautsBatterie *batterie)
{
    if (batterie->indicateur_28 == 1) {
        return 0x39;
    }
    if (batterie->indicateur_27 == 1) {
        return 0x52;
    }
    if (batterie->qualification_24 == 1) {
        if (batterie->indicateur_21 == 1) {
            return 0x54;
        }
        if (batterie->indicateur_20 == 1) {
            return 0x55;
        }
    }
    if (batterie->indicateur_1f == 1) {
        return 0x56;
    }
    if (batterie->indicateur_1e == 1) {
        return 0x57;
    }
    return 0;
}

void ble_calculer_defaut(
    EtatDefautsBle *etat, SortieDefautsBle *sortie, uint8_t etat_marche,
    uint8_t etat_maintenance, uint8_t diagnostic_local, const IndicateursDefautsBatterie *batterie
)
{
    sortie->etat_maintenance_repris = etat_maintenance;
    if (etat_marche != 1) {
        sortie->fault = 0;
        sortie->statut_moteur = 0;
        sortie->premier_indicateur_local = 0;
        sortie->deuxieme_indicateur_local = 0;
        etat->code_memorise = 0;
        etat->maintien_actif = 0;
        etat->delai_demarrage_ecoule = 0;
        etat->compteur_maintien = 0;
        etat->compteur_demarrage = 0;
        return;
    }

    if (etat_maintenance == 1) {
        etat->etat_maintenance_precedent = 1;
        sortie->fault = etat->code_memorise == 0x10 ? 0 : etat->code_memorise;
        return;
    }
    if (etat_maintenance == 0 && etat->etat_maintenance_precedent != 0) {
        etat->etat_maintenance_precedent = 0;
        etat->maintien_actif = 1;
        etat->compteur_maintien = 0;
    }
    if (etat->maintien_actif == 1) {
        if (etat->compteur_maintien < 750) {
            ++etat->compteur_maintien;
            sortie->fault = etat->code_memorise == 0x10 ? 0 : etat->code_memorise;
            return;
        }
        etat->maintien_actif = 0;
        etat->compteur_maintien = 0;
    }

    if (etat->delai_demarrage_ecoule == 0) {
        if (etat->compteur_demarrage < 201) {
            ++etat->compteur_demarrage;
        } else {
            etat->delai_demarrage_ecoule = 1;
            etat->compteur_demarrage = 0;
        }
    }

    const uint8_t defaut_batterie = choisir_defaut_batterie(batterie);
    switch (diagnostic_local) {
    case 0: {
        const uint8_t moteur = sortie->statut_moteur;
        sortie->premier_indicateur_local = 0;
        sortie->deuxieme_indicateur_local = 0;
        if (moteur > 2) {
            const bool attendre = etat->delai_demarrage_ecoule == 0;
            sortie->fault = attendre && (moteur == 0x10 || moteur == 0x21) ? 0 : moteur;
        } else if (defaut_batterie != 0) {
            sortie->fault = defaut_batterie;
        } else if (batterie->indicateur_21 != 1 && batterie->indicateur_20 != 1
            && batterie->indicateur_1c != 1) {
            sortie->fault = 0;
        }
        break;
    }
    case 3:
    case 4:
        sortie->fault = 0x14;
        sortie->premier_indicateur_local = 1;
        sortie->deuxieme_indicateur_local = 0;
        break;
    case 5:
    case 6:
        sortie->fault = 0x15;
        sortie->premier_indicateur_local = 0;
        sortie->deuxieme_indicateur_local = 1;
        break;
    case 0x10:
        if (etat->delai_demarrage_ecoule == 0) {
            sortie->fault = 0;
        } else {
            sortie->fault = 0x10;
            sortie->premier_indicateur_local = 1;
            sortie->deuxieme_indicateur_local = 1;
        }
        break;
    }

    sortie->absence_indicateurs_batterie_qualifies = defaut_batterie == 0;
    etat->code_memorise = sortie->fault;
}

/* Sélection ordinaire de 0x0081404E pour un défaut déjà calculé. */
bool ble_defaut_a_afficher_en_chiffres(uint8_t code)
{
    return code != 0 && code != 0x45 && (code < 0x54 || code > 0x57);
}
