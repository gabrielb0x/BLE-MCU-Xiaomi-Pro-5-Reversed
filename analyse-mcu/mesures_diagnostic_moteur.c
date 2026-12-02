#include <stdint.h>

typedef struct {
    uint32_t duree_precedente;
    uint32_t duree_courante;
    uint16_t precedent;
    uint16_t intersection;
    uint16_t union_observee;
    uint8_t passages;
} FenetreObservationMoteur;

/* 0x0E08–0x0E62. Effets de la qualification de l’observation avant
   le traitement ultérieur du diagnostic. */
void moteur_qualifier_observation(FenetreObservationMoteur *etat, uint32_t observation,
                                  int16_t mesure)
{
    if (etat->duree_courante > 10000)
        etat->duree_courante = 10000;
    else
        ++etat->duree_courante;

    if (observation == etat->precedent)
        return;

    const uint32_t ancienne = etat->duree_precedente;
    const uint32_t nouvelle = etat->duree_courante;
    if ((nouvelle <= ancienne * 2u && nouvelle >= ancienne / 2u) || mesure < 30) {
        etat->duree_precedente = nouvelle;
        etat->duree_courante = 0;
        etat->precedent = (uint16_t)observation;
    }

    etat->intersection &= etat->precedent;
    etat->union_observee |= etat->precedent;
    ++etat->passages;
}

typedef struct {
    int32_t somme_durees;
    uint16_t durees[8];
    uint16_t duree_secteur;
    uint16_t age_fenetre;
    uint16_t transitions;
    uint8_t secteur_precedent;
    uint8_t concordance;
    uint8_t miroir_concordance;
    uint8_t age_actif;
} SuiviSecteursMoteur;

static int32_t signer_sur_16(uint32_t valeur)
{
    return (int32_t)((valeur & UINT32_C(0xFFFF)) ^ UINT32_C(0x8000)) - 32768;
}

/* 0x229C–0x2324. Le banc fournit les indices de secteur compris entre 0 et 7. */
void moteur_relever_transition(SuiviSecteursMoteur *etat, uint8_t secteur, const uint8_t suivant[8])
{
    etat->age_actif = etat->duree_secteur < 2000;
    if (etat->age_actif)
        ++etat->duree_secteur;
    if (etat->age_fenetre < 8000) {
        ++etat->age_fenetre;
    } else {
        etat->age_fenetre = 0;
        etat->transitions = 0;
    }

    if (secteur == etat->secteur_precedent)
        return;
    ++etat->transitions;
    etat->concordance = suivant[etat->secteur_precedent] == secteur;
    etat->miroir_concordance = etat->concordance;
    etat->secteur_precedent = secteur;
    etat->durees[secteur] = etat->duree_secteur;
    int32_t somme = 0;
    for (unsigned i = 1; i <= 6; ++i)
        somme += signer_sur_16(etat->durees[i]);
    etat->somme_durees = somme;
}

/* 0x1DFC–0x1E18. L’accumulateur est traité modulo 2³². */
int16_t moteur_filtrer_mesure_annexe(uint32_t *accumulateur, int16_t mesure, int16_t sortie_precedente)
{
    *accumulateur += (uint32_t)((int32_t)mesure - sortie_precedente);
    return (int16_t)signer_sur_16(*accumulateur >> 5);
}

typedef struct {
    uint16_t etat_associe;
    uint8_t evenement;
    uint8_t acquisition;
    uint8_t causes_detaillees;
} DiagnosticEvenementMoteur;

/* 0x0A4A–0x0A7E, écritures de diagnostic en RAM après le traitement du matériel. */
void moteur_relever_evenement(DiagnosticEvenementMoteur *etat, uint8_t phase)
{
    etat->evenement = 1;
    etat->acquisition = 0;
    if (phase == 0) {
        etat->causes_detaillees |= 1;
        etat->etat_associe |= 8;
    } else if (phase == 2) {
        etat->causes_detaillees |= 2;
        etat->etat_associe |= 8192;
    }
}

typedef struct {
    int16_t temperature_principale;
    int16_t temperature_secondaire;
    uint16_t vitesse_mesuree;
    uint8_t affichage_haut;
    uint8_t affichage_bas;
    uint8_t indicateur_option;
    uint8_t etat_7;
    uint8_t etat_6;
    uint8_t etat_5;
    uint8_t etat_3;
    uint8_t etat_1;
    uint8_t indicateur_2;
    uint8_t etat_base;
    uint8_t indicateur_annexe;
} ChampsMesureMoteur;

uint8_t mcu_compacter_temperature(int16_t valeur);

/* 0x7978. Copie passive des mesures et indicateurs dans les octets du bloc. */
void moteur_relever_champs_mesure(const ChampsMesureMoteur *mesures, uint8_t sortie[16])
{
    sortie[4] = (uint8_t)((mesures->affichage_haut & 15u) << 4) |
                 (uint8_t)(mesures->affichage_bas & 15u);
    sortie[5] = (uint8_t)((mesures->indicateur_option & 1u) << 2);
    sortie[6] = (uint8_t)(((mesures->etat_7 & 1u) << 7) | ((mesures->etat_6 & 1u) << 6) |
                           ((mesures->etat_5 & 1u) << 5) | ((mesures->etat_3 & 1u) << 3) |
                           ((mesures->etat_1 & 1u) << 1));
    if (mesures->indicateur_2 != 0 || (mesures->etat_6 == 1 && mesures->etat_base == 1))
        sortie[6] |= 4;
    sortie[7] = mcu_compacter_temperature(mesures->temperature_principale);
    sortie[8] = mcu_compacter_temperature(mesures->temperature_secondaire);
    sortie[10] = (uint8_t)(mesures->vitesse_mesuree >> 8);
    sortie[11] = (uint8_t)mesures->vitesse_mesuree;
    sortie[12] = 0;
    sortie[13] = (uint8_t)((mesures->indicateur_annexe & 1u) << 5);
}
