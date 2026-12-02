#include <stdint.h>

/* La tranche de démarrage s’arrête au premier saut vers l’application. */
uint32_t moteur_destination_reinitialisation(void) /* 0x00D4 */
{
    return UINT32_C(0x000000C1);
}

uint32_t moteur_pile_amorce(void) /* 0x00C0, avant la préparation de la RAM. */
{
    return UINT32_C(0x20001BA8);
}

uint32_t moteur_destination_application(void) /* 0x00C8 */
{
    return UINT32_C(0x00009C01);
}

typedef struct {
    uint64_t ticks_acquisition;
    uint64_t ticks_expiration;
    uint64_t ticks_auxiliaires;
    uint16_t compteur_acquisition;
    uint16_t ages[5];
} CompteursAcquisitionMoteur;

/* 0x0C22–0x0C94, bloc interne de l’IRQ 12 à 0x0A9C. */
void moteur_avancer_compteurs_acquisition(CompteursAcquisitionMoteur *etat)
{
    static const uint16_t plafonds[5] = {16000, 16000, 64000, 64000, 16000};

    ++etat->compteur_acquisition;
    ++etat->ticks_acquisition;
    ++etat->ticks_expiration;
    ++etat->ticks_auxiliaires;
    for (unsigned i = 0; i < 5; ++i) {
        if (etat->ages[i] < plafonds[i])
            ++etat->ages[i];
    }
}

typedef struct {
    uint32_t duree_precedente;
    uint32_t duree_courante;
    uint32_t seuil;
    uint16_t classe_groupe_zero;
    uint16_t classe_autre_groupe;
    uint16_t groupe;
    uint16_t observation;
    uint16_t resultat;
} ClassementMesureMoteur;

typedef struct {
    uint8_t sortie_duree_basse;
    uint8_t sortie_duree_haute;
} RegleClassement;

/* Une paire identique donne une classe fixe. Une paire distincte
   enregistre la moyenne et choisit la classe selon le seuil. */
static const RegleClassement groupe_zero[3][8] = {
    [0] = {[1] = {1, 1}, [3] = {3, 2}, [5] = {4, 5}, [7] = {6, 6}},
    [1] = {[2] = {2, 2}, [3] = {1, 3}, [6] = {6, 4}, [7] = {5, 5}},
    [2] = {[4] = {4, 4}, [5] = {5, 1}, [6] = {2, 6}, [7] = {3, 3}},
};

static const RegleClassement autre_groupe[3][8] = {
    [0] = {[0] = {4, 4}, [1] = {5, 1}, [2] = {2, 6}, [3] = {3, 3}},
    [1] = {[0] = {2, 2}, [1] = {1, 3}, [4] = {6, 4}, [5] = {5, 5}},
    [2] = {[0] = {1, 1}, [2] = {3, 2}, [4] = {4, 5}, [6] = {6, 6}},
};

/* 0x9AF4. Les durées et la classe en RAM sont des entrées locales du modèle. */
uint16_t moteur_classer_mesure(ClassementMesureMoteur *etat, uint16_t classe_repli)
{
    const uint16_t observation = etat->observation;
    const RegleClassement (*regles)[8];
    unsigned ligne;

    if (etat->groupe == 0) {
        regles = groupe_zero;
        switch (etat->classe_groupe_zero) {
        case 0:
            etat->resultat = classe_repli;
            return etat->resultat;
        case 1: ligne = 0; break;
        case 2: ligne = 1; break;
        case 4: ligne = 2; break;
        default: return etat->resultat;
        }
    } else {
        regles = autre_groupe;
        switch (etat->classe_autre_groupe) {
        case 3: ligne = 0; break;
        case 5: ligne = 1; break;
        case 6: ligne = 2; break;
        case 7:
            etat->resultat = classe_repli;
            return etat->resultat;
        default: return etat->resultat;
        }
    }

    const RegleClassement regle = observation < 8 ? regles[ligne][observation] : (RegleClassement){0, 0};
    if (regle.sortie_duree_basse == 0) {
        etat->resultat = observation;
    } else if (regle.sortie_duree_basse == regle.sortie_duree_haute) {
        etat->resultat = regle.sortie_duree_basse;
    } else {
        etat->duree_precedente = (etat->duree_precedente + etat->duree_courante) >> 1;
        if (etat->duree_precedente < etat->seuil)
            etat->resultat = regle.sortie_duree_basse;
        else
            etat->resultat = regle.sortie_duree_haute;
    }
    return etat->resultat;
}
