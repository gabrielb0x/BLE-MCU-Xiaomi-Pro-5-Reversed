#include <stdint.h>

typedef struct {
    uint64_t ticks;
    uint16_t age;
    uint16_t concordances;
    int16_t precedent_a;
    int16_t precedent_b;
    int16_t delta_a;
    int16_t delta_b;
    int16_t mesure_b_initiale;
    uint8_t evenement;
} EtatSurveillanceMoteur;

static int16_t difference_demi_mot(int16_t mesure, int16_t precedente)
{
    const uint16_t mot = (uint16_t)((int32_t)mesure - precedente);
    if (mot <= INT16_MAX) {
        return (int16_t)mot;
    }
    return (int16_t)((int32_t)mot - 65536);
}

/* 0x4920. La routine native lit les entrées dans plusieurs zones de RAM. */
void moteur_surveillance_periodique(EtatSurveillanceMoteur *etat,
                                    int16_t mesure_a, int16_t mesure_b,
                                    uint32_t actif, uint8_t inhibition,
                                    int16_t amplitude_reference)
{
    ++etat->ticks;
    if (etat->ticks == 0) {
        etat->ticks = 1;
    }
    ++etat->age;

    if (etat->ticks % 10 == 0) {
        etat->delta_a = difference_demi_mot(mesure_a, etat->precedent_a);
        etat->delta_b = difference_demi_mot(mesure_b, etat->precedent_b);
        etat->precedent_a = mesure_a;
        etat->precedent_b = mesure_b;

        if (actif == 0 || inhibition != 0) {
            etat->concordances = 0;
        } else {
            if (etat->delta_a >= -3 * (int32_t)amplitude_reference &&
                etat->delta_a <= 2 * (int32_t)amplitude_reference &&
                etat->delta_b > 8) {
                ++etat->concordances;
                etat->age = 0;
                if (etat->concordances == 1) {
                    etat->mesure_b_initiale = mesure_b;
                    return;
                }
            }
            if (etat->concordances > 3) {
                etat->concordances = 0;
                etat->evenement = 1;
            }
        }
    }

    if (etat->age > 1500) {
        etat->age = 1500;
        etat->concordances = 0;
    }
}

typedef struct {
    uint16_t compteur_bas;
    uint16_t compteur_haut;
    uint8_t attente;
    uint32_t acquittement;
} EtatInterruptionAcquisition;

/* 0x0FDC. Le statut lu du périphérique devient le mot d'acquittement. */
void moteur_compter_interruption_acquisition(EtatInterruptionAcquisition *etat,
                                            uint32_t statut)
{
    ++etat->compteur_bas;
    if (etat->compteur_bas == 0) {
        ++etat->compteur_haut;
    }
    etat->attente = 1;
    etat->acquittement = statut;
}

/* 0x8304 et 0x8348 sont deux copies du même calcul.
   Les opérations suivantes décrivent les valeurs d'un registre simulé. */
uint32_t moteur_adresse_priorite(uint32_t vecteur)
{
    if ((vecteur & UINT32_C(0x80000000)) == 0) {
        return UINT32_C(0xE000E400) + (vecteur & ~UINT32_C(3));
    }
    const uint32_t index = (vecteur & UINT32_C(15)) - UINT32_C(8);
    return UINT32_C(0xE000ED1C) + (index & ~UINT32_C(3));
}

uint32_t moteur_calculer_priorite(uint32_t vecteur, uint32_t priorite, uint32_t registre)
{
    const unsigned decalage = (vecteur & 3u) * 8u;
    const uint32_t masque = UINT32_C(0xFF) << decalage;
    const uint32_t champ = ((priorite & 3u) << 6) << decalage;
    return (registre & ~masque) | champ;
}

typedef struct {
    uint32_t commande;
    uint32_t recharge;
    uint32_t courant;
    uint32_t priorites;
} RegistresTickMoteur;

/* 0x4A48. Un intervalle nul donne aussi un résultat d'erreur après soustraction. */
uint32_t moteur_initialiser_tick(RegistresTickMoteur *registres, uint32_t intervalle)
{
    const uint32_t recharge = intervalle - 1u;
    if (recharge > UINT32_C(0x00FFFFFF)) {
        return 1;
    }
    registres->recharge = recharge;
    registres->priorites = moteur_calculer_priorite(UINT32_MAX, 3, registres->priorites);
    registres->courant = 0;
    registres->commande = 7;
    return 0;
}

/* 0x8398. Le second choix de priorité a lieu même si le résultat de
   l'initialisation du tick était une erreur. */
void moteur_tick_depuis_frequence(RegistresTickMoteur *registres,
                                 uint32_t frequence, uint32_t priorite)
{
    moteur_initialiser_tick(registres, frequence / 10000u);
    if (priorite != 3) {
        registres->priorites = moteur_calculer_priorite(UINT32_MAX, priorite, registres->priorites);
    }
}
