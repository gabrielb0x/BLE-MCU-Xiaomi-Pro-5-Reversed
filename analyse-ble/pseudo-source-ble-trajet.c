#include <stddef.h>
#include <stdint.h>

#include "trajectoires.h"

/* États de calcul de l'AppPatch 2.7.0_0015, dans l'ordre des accès Thumb.
 * Les fonctions travaillent sur des états locaux et appellent une interface
 * d'observation des sauvegardes. Elles n'accèdent pas à du matériel. */
typedef struct {
    uint8_t reference_initialisee;
    uint8_t cadence;
    uint8_t sauvegarde_differee;
    uint8_t rotation_faite;
    uint16_t capacite_precedente;
    uint16_t capacite_courante;
    uint16_t difference_capacite;
    uint16_t distance_precedente;
    uint16_t distance_courante;
    uint16_t difference_distance;
    uint8_t reserve_10[2];
    uint16_t ratio_lisse;
    uint16_t ratio_recent;
    uint8_t reserve_16[2];
    float vitesse_derivee;
    float distance;
    float secondes;
} SuiviTrajetBle;

typedef struct {
    uint8_t cadence;
    uint8_t nombre_echantillons;
    uint8_t position_echantillon;
    uint8_t reserve_03;
    float echantillons[5];
    uint16_t distance_residuelle;
    uint8_t centaines_km;
    uint8_t km;
    uint8_t dixiemes_km;
    uint8_t reserve_1d[2];
    uint8_t jours;
    uint8_t heures;
    uint8_t minutes;
    uint8_t reserve_22[8];
    uint8_t secondes;
    uint8_t reserve_2b;
    float maxspeed;
    uint16_t maxspeed_entier;
    uint8_t reserve_32[2];
    float autonomie;
    uint16_t instantane_dixiemes_km;
    uint16_t instantane_km;
    uint16_t instantane_minutes;
    uint8_t reserve_3e[2];
    uint16_t vitesse_entier;
    uint16_t vitesse_publiee;
    uint8_t reserve_44[8];
    uint32_t champ_efface_a_publication;
    uint8_t reserve_50[4];
    float cumul_km;
    float numero_historique;
    float distance_centiemes_km;
    float duree_secondes;
    uint8_t sauvegarde;
    uint8_t reserve_65;
    uint16_t ratio_publie;
} StatistiquesTrajetBle;

typedef struct {
    uint16_t centaines_km;
    uint16_t km;
    uint16_t dixiemes_km;
} CumulTrajetBle;

typedef enum {
    TRAJET_ACTUALISER_HISTORIQUE,
    TRAJET_ROTATION_HISTORIQUE,
    TRAJET_SAUVEGARDER_RESUME,
    TRAJET_SAUVEGARDER_CUMUL,
    TRAJET_SAUVEGARDER_RATIO,
} EffetTrajetBle;

/* Un observateur peut mettre à jour le numéro d'historique pendant la rotation. */
typedef void (*ObserverTrajetBle)(EffetTrajetBle effet, StatistiquesTrajetBle *trajet);

_Static_assert(offsetof(StatistiquesTrajetBle, ratio_publie) == 0x66, "état du trajet");
_Static_assert(offsetof(SuiviTrajetBle, vitesse_derivee) == 0x18, "état du suivi");

extern float ble_estimer_autonomie(uint8_t niveau_batterie);
extern float ble_actualiser_statistique_maxspeed(float precedent, uint16_t echantillon);

/* VCVT.U32.F32, puis le mot bas est conservé par les appelants. */
static uint32_t entier_non_signe(float mesure)
{
    if (!(mesure > 0.0f)) {
        return 0;
    }
    return mesure >= 0x1p32f ? UINT32_MAX : (uint32_t)mesure;
}

/* 0x00817C84, également intégré à la branche inactive de 0x00817898. */
void ble_reinitialiser_reference_trajet(SuiviTrajetBle *suivi)
{
    suivi->reference_initialisee = 0;
    suivi->cadence = 0;
    suivi->sauvegarde_differee = 0;
    suivi->capacite_precedente = 0;
    suivi->capacite_courante = 0;
    suivi->difference_capacite = 0;
    suivi->distance_precedente = 0;
    suivi->distance_courante = 0;
    suivi->difference_distance = 0;
}

/* 0x00817824. Variation de capacité par variation de distance, suivie d'un
 * lissage avec la dernière valeur non nulle. */
void ble_suivre_ratio_trajet(SuiviTrajetBle *suivi, StatistiquesTrajetBle *trajet,
                            uint16_t capacite)
{
    if (suivi->cadence < 2) {
        ++suivi->cadence;
        return;
    }

    suivi->cadence = 0;
    suivi->capacite_courante = capacite;
    suivi->distance_courante = (uint16_t)entier_non_signe(trajet->distance_centiemes_km);
    suivi->difference_distance = (uint16_t)(suivi->distance_courante - suivi->distance_precedente);
    suivi->difference_capacite = (uint16_t)(suivi->capacite_precedente - capacite);
    suivi->distance_precedente = suivi->distance_courante;
    suivi->capacite_precedente = capacite;

    if (suivi->difference_capacite != 0) {
        /* UDIV donne zéro avec le bit de piège de division désactivé. */
        uint16_t ratio = suivi->difference_distance == 0 ? 0 :
            (uint16_t)((unsigned)suivi->difference_capacite * 100 / suivi->difference_distance);
        suivi->ratio_recent = ratio;
        if (suivi->ratio_lisse != 0) {
            ratio = (uint16_t)(((unsigned)ratio + suivi->ratio_lisse) / 2);
        }
        trajet->ratio_publie = ratio;
        suivi->ratio_lisse = ratio;
    }
}

static void normaliser_compteurs(StatistiquesTrajetBle *trajet)
{
    if (trajet->dixiemes_km >= 10) {
        trajet->km = (uint8_t)(trajet->km + trajet->dixiemes_km / 10);
        trajet->dixiemes_km %= 10;
    }
    if (trajet->km >= 100) {
        trajet->centaines_km = (uint8_t)(trajet->centaines_km + trajet->km / 100);
        trajet->km %= 100;
        if (trajet->centaines_km >= 100) {
            trajet->centaines_km = 99;
            trajet->km = 99;
            trajet->dixiemes_km = 9;
        }
    }

    if (trajet->secondes >= 60) {
        trajet->secondes = 0;
        ++trajet->minutes;
        if (trajet->minutes >= 60) {
            trajet->heures = (uint8_t)(trajet->heures + trajet->minutes / 60);
            trajet->minutes %= 60;
            if (trajet->heures >= 24) {
                trajet->jours = (uint8_t)(trajet->heures / 24);
                trajet->heures %= 24;
            }
            if (trajet->jours >= 100) {
                trajet->jours = 99;
                trajet->heures = 59;
                trajet->minutes = 59;
            }
        }
    }
}

static void demander_sauvegarde(SuiviTrajetBle *suivi, StatistiquesTrajetBle *trajet,
                                ObserverTrajetBle observer)
{
    if (suivi->rotation_faite == 0) {
        suivi->rotation_faite = 1;
        observer(TRAJET_ROTATION_HISTORIQUE, trajet);
    }
    observer(TRAJET_SAUVEGARDER_RESUME, trajet);
    observer(TRAJET_SAUVEGARDER_CUMUL, trajet);
    observer(TRAJET_SAUVEGARDER_RATIO, trajet);
}

/* 0x00817898. Le code suppose l'index d'échantillon produit par ce même
 * traitement, compris entre 0 et 4 à chaque acquisition. */
void ble_actualiser_trajet(SuiviTrajetBle *suivi, StatistiquesTrajetBle *trajet,
                          const CumulTrajetBle *depart, uint8_t marche, uint8_t pause,
                          uint8_t batterie, uint16_t vitesse, uint16_t capacite,
                          ObserverTrajetBle observer)
{
    trajet->autonomie = ble_estimer_autonomie(batterie);
    if (marche != 1 || pause != 0) {
        ble_reinitialiser_reference_trajet(suivi);
        return;
    }

    if (++trajet->cadence > 100) {
        trajet->cadence = 0;
        if (vitesse >= 3) {
            ++trajet->secondes;
            trajet->echantillons[trajet->position_echantillon++] = (float)vitesse;
            ++trajet->nombre_echantillons;
            trajet->maxspeed = ble_actualiser_statistique_maxspeed(trajet->maxspeed, vitesse);
        }
    }
    if (trajet->nombre_echantillons >= 5) {
        float total = trajet->echantillons[0] + trajet->echantillons[1]
                    + trajet->echantillons[2] + trajet->echantillons[3]
                    + trajet->echantillons[4];
        trajet->distance_residuelle += (uint16_t)entier_non_signe(total) / 36;
        trajet->position_echantillon = 0;
        trajet->nombre_echantillons = 0;
        if (!suivi->reference_initialisee) {
            suivi->capacite_precedente = capacite;
            suivi->distance_precedente = (uint16_t)entier_non_signe(trajet->distance_centiemes_km);
            suivi->reference_initialisee = 1;
        }
    }

    if (trajet->distance_residuelle >= 100) {
        trajet->dixiemes_km = (uint8_t)(trajet->dixiemes_km + trajet->distance_residuelle / 100);
        trajet->distance_residuelle %= 100;
        trajet->champ_efface_a_publication = 0;
        trajet->instantane_km = (uint16_t)(trajet->centaines_km * 100 + trajet->km);
        trajet->instantane_dixiemes_km = trajet->dixiemes_km;
        const double km = trajet->instantane_km + trajet->instantane_dixiemes_km * 0.1;
        suivi->distance = (float)((km + trajet->distance_residuelle * 0.001) * 100.0);
        trajet->distance_centiemes_km = suivi->distance;
        trajet->maxspeed_entier = (uint16_t)entier_non_signe(trajet->maxspeed);

        trajet->instantane_minutes = (uint16_t)((24 * trajet->jours + trajet->heures) * 60
                                                + trajet->minutes);
        suivi->secondes = (float)((unsigned)trajet->instantane_minutes * 60 + trajet->secondes);
        trajet->duree_secondes = suivi->secondes;
        suivi->vitesse_derivee = (suivi->distance * 36.0f) / suivi->secondes;
        trajet->vitesse_entier = (uint16_t)entier_non_signe(suivi->vitesse_derivee * 10.0f);
        trajet->vitesse_publiee = trajet->vitesse_entier;
        trajet->cumul_km = (float)((depart->centaines_km * 100u + depart->km + trajet->instantane_km)
                                    + (depart->dixiemes_km + trajet->instantane_dixiemes_km) * 0.1);
        observer(TRAJET_ACTUALISER_HISTORIQUE, trajet);
        ble_suivre_ratio_trajet(suivi, trajet, capacite);

        if (trajet->sauvegarde == 0) {
            if (suivi->sauvegarde_differee == 0) {
                suivi->sauvegarde_differee = 1;
            } else {
                suivi->sauvegarde_differee = 0;
                trajet->sauvegarde = 1;
            }
        }
        if (trajet->sauvegarde == 1) {
            demander_sauvegarde(suivi, trajet, observer);
            trajet->sauvegarde = 0;
        }
    }
    normaliser_compteurs(trajet);
}

/* 0x00817D10, résultat natif sur 16 bits. */
uint16_t ble_trajet_metres_entiers(const StatistiquesTrajetBle *trajet)
{
    return (uint16_t)(1000u * trajet->instantane_km + 100u * trajet->instantane_dixiemes_km);
}

/* 0x00817C9C, appel de fin de trajet. */
void ble_clore_trajet(SuiviTrajetBle *suivi, StatistiquesTrajetBle *trajet,
                    ObserverTrajetBle observer)
{
    if (ble_trajet_metres_entiers(trajet) >= 200) {
        demander_sauvegarde(suivi, trajet, observer);
    }
}

/* 0x00817D2E. Retour en dixièmes après troncature au km entier. */
uint32_t ble_reprendre_cumul_trajet(const StatistiquesTrajetBle *trajet,
                                   const CumulTrajetBle *depart)
{
    unsigned km = 100u * depart->centaines_km + depart->km;
    unsigned dixiemes = depart->dixiemes_km;
    if (ble_trajet_metres_entiers(trajet) >= 300) {
        km += trajet->instantane_km;
        dixiemes += trajet->instantane_dixiemes_km;
    }
    return (uint32_t)((double)km + dixiemes * 0.1) * 10u;
}

/* 0x0081887A. Conversion d'une ligne du bloc de départ vers la vue RAM. */
void ble_convertir_enregistrement_trajet(LigneHistoriqueBle *ligne,
                                         const EnregistrementTrajetBle *enregistrement)
{
    ligne->minutes = (float)enregistrement->minutes;
    ligne->km = (float)(enregistrement->km + enregistrement->dixiemes_km * 0.1);
    ligne->vitesse = (float)(enregistrement->vitesse_dixiemes * 0.1);
    ligne->maxspeed = (float)enregistrement->maxspeed_entier;
}

/* 0x00818F54. La vue de dix lignes est reconstruite depuis ses sources à chaque
 * appel utile. Les emplacements après le trajet courant restent intacts. */
void ble_actualiser_historique_trajet(uint8_t *historique_actif, uint16_t nombre,
                                      const EnregistrementTrajetBle precedents[10],
                                      const StatistiquesTrajetBle *trajet,
                                      LigneHistoriqueBle vue[10])
{
    if (trajet->instantane_dixiemes_km >= 2) {
        *historique_actif = 1;
    } else if (*historique_actif != 1) {
        return;
    }

    const unsigned premier = nombre >= 10 ? 1 : 0;
    const unsigned a_copier = nombre >= 10 ? 9 : nombre;
    for (unsigned i = 0; i < a_copier; ++i) {
        ble_convertir_enregistrement_trajet(&vue[i], &precedents[premier + i]);
    }
    const EnregistrementTrajetBle courant = {
        .minutes = trajet->instantane_minutes,
        .km = trajet->instantane_km,
        .dixiemes_km = trajet->instantane_dixiemes_km,
        .vitesse_dixiemes = trajet->vitesse_entier,
        .maxspeed_entier = trajet->maxspeed_entier,
    };
    ble_convertir_enregistrement_trajet(&vue[a_copier], &courant);
}
