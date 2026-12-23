#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Reconstruction des calculs de télémétrie de l'AppPatch 2.7.0_0015.
 * Les arguments représentent des mesures déjà décodées. Les structures
 * de lecture ne reproduisent pas l'agencement complet des zones RAM. */

/* 0x008135AC. Somme des octets utilisée par la télémétrie série ordinaire. */
uint8_t ble_somme_telemetrie(const uint8_t *octets, uint16_t longueur)
{
    uint8_t somme = 0;
    for (uint16_t i = 0; i < longueur; ++i) {
        somme = (uint8_t)(somme + octets[i]);
    }
    return somme;
}

/* 0x00827590–0x008275A8. État de mouvement publié dans l'instantané.
 * La mesure instantanée est exprimée en dixièmes de km/h. */
uint8_t ble_etat_mouvement(uint16_t vitesse_instantanee)
{
    return vitesse_instantanee > 3u ? 2u : 0u;
}

/* 0x00812458–0x00812474. L'unité du cache est le dixième de km/h. */
uint16_t ble_corriger_vitesse_remontee(uint16_t mesure, uint16_t seuil_variante)
{
    if (mesure >= 50 && mesure < seuil_variante) {
        return (uint16_t)(mesure + 5);
    }
    return mesure;
}

/* 0x00817898. Ce calcul intervient avant le test d'activité du trajet. */
float ble_estimer_autonomie(uint8_t niveau_batterie)
{
    return ((float)niveau_batterie * 60.0f) / 100.0f + 0.5f;
}

/* 0x0082752C–0x0082754C. Deux multiplications binary64, puis binary32. */
float ble_convertir_duree_trajet(float secondes)
{
    const double minutes = (double)secondes * 0.0167;
    return (float)(minutes * 0.0167);
}

/* 0x00827512–0x0082752A. Distance interne en centièmes de km. */
float ble_convertir_distance_trajet(float distance_centiemes)
{
    return (float)((double)distance_centiemes * 0.01);
}

/* Échelle commune du cache pour les mesures finies dans sa plage signée. */
int32_t ble_cache_centiemes(float valeur)
{
    return (int32_t)(valeur * 100.0f);
}

/* 0x00812152–0x00812160. Le second demi-mot de la charge utile est
 * transmis par le BMS en dizaines d'unités. L'AppPatch rétablit l'échelle. */
uint16_t ble_decoder_capacite_restante(uint8_t octet_haut, uint8_t octet_bas)
{
    const uint16_t dizaines = (uint16_t)(((uint16_t)octet_haut << 8) | octet_bas);
    return (uint16_t)((uint32_t)dizaines * 10u);
}

/* 0x00827242, puis projection dans le cache à 0x008268AC.
 * Le MCU transmet la magnitude du courant et un indicateur de sens.
 * Le bit posé pour une moyenne négative du BMS donne un courant positif
 * dans le BLE. Le signe est celui de la mesure BLE. */
typedef struct {
    float tension_v;
    float courant_a;
    float puissance_w;
} MesuresElectriquesBle;

typedef struct {
    int32_t tension_en_centiemes;
    int32_t courant_en_centiemes;
    int32_t puissance_en_centiemes;
} CacheElectriqueBle;

MesuresElectriquesBle ble_convertir_mesures_electriques(
    uint16_t tension_brute, uint16_t courant_magnitude, bool sens_courant_positif
)
{
    const double coefficient = 0.001;
    const double tension = tension_brute * coefficient;
    const int32_t courant_brut = (int32_t)courant_magnitude * 10;
    const int32_t courant_signe = sens_courant_positif ? courant_brut : -courant_brut;
    const MesuresElectriquesBle mesures = {
        .tension_v = (float)tension,
        .courant_a = (float)(courant_signe * coefficient),
        .puissance_w = (float)((tension * courant_brut) * coefficient),
    };
    return mesures;
}

CacheElectriqueBle ble_alimenter_cache_electrique(MesuresElectriquesBle mesures)
{
    const CacheElectriqueBle cache = {
        .tension_en_centiemes = ble_cache_centiemes(mesures.tension_v),
        .courant_en_centiemes = ble_cache_centiemes(mesures.courant_a),
        .puissance_en_centiemes = ble_cache_centiemes(mesures.puissance_w),
    };
    return cache;
}

/* 0x00817940–0x00817958, après sélection d'un échantillon de trajet.
 * Le comparand lu en RAM n'est pas remis à l'échelle avant comparaison. */
float ble_actualiser_statistique_maxspeed(float precedent, uint16_t vitesse_brute)
{
    const float echantillon = (float)vitesse_brute;
    if (echantillon > precedent) {
        return echantillon / 10.0f;
    }
    return precedent;
}

typedef struct {
    float duree_minutes;
    float distance;
    float vitesse_moyenne;
    float statistique_vitesse_max;
} TrajetBle;

typedef struct {
    uint16_t duree;
    uint16_t distance;
    uint16_t vitesse_moyenne;
    uint16_t statistique_vitesse_max;
} TrajetCacheBle;

static uint16_t convertir_dixieme_en_demi_mot(float mesure)
{
    const float echelle = mesure * 10.0f;
    /* VCVT.U32.F32 tronque et borne avant le stockage du demi-mot bas. */
    if (!(echelle > 0.0f)) {
        return 0;
    }
    if (echelle >= 4294967296.0f) {
        return UINT16_MAX;
    }
    return (uint16_t)(uint32_t)echelle;
}

/* Début de 0x008268AC. Ordre de lecture de 0x0081C084. */
void ble_alimenter_cache_trajets(const TrajetBle trajets[10], TrajetCacheBle cache[10])
{
    for (size_t index = 0; index < 10; ++index) {
        cache[index].duree = convertir_dixieme_en_demi_mot(trajets[index].duree_minutes);
        cache[index].distance = convertir_dixieme_en_demi_mot(trajets[index].distance);
        cache[index].vitesse_moyenne = convertir_dixieme_en_demi_mot(trajets[index].vitesse_moyenne);
        cache[index].statistique_vitesse_max = convertir_dixieme_en_demi_mot(
            trajets[index].statistique_vitesse_max
        );
    }
}

/* 0x0081BA80. Les blocs confirmés utilisent des zones disjointes.
 * Pour une longueur positive, la sortie contient au moins 2*n + 1 octets. */
void ble_formater_metadonnees_hex(const uint8_t *donnees, size_t n, char *sortie)
{
    static const char chiffres[] = "0123456789abcdef";
    for (size_t i = 0; i < n; ++i) {
        sortie[2 * i] = chiffres[donnees[i] >> 4];
        sortie[2 * i + 1] = chiffres[donnees[i] & 0x0f];
    }
    if (n != 0) {
        sortie[2 * n] = '\0';
    }
}

/* 0x0081CD0C. La soumission et l'actualisation du cache suivent ce test. */
bool ble_propriete_a_publier(bool abonnement_actif, bool valeur_changee, bool deja_soumise)
{
    return abonnement_actif && (valeur_changee || !deja_soumise);
}

bool ble_defaut_a_publier(bool abonnement_actif, bool valeur_changee, bool renvoi_demande)
{
    return abonnement_actif && (valeur_changee || renvoi_demande);
}

typedef enum {
    BLE_VERIFIER_RAPPORTS,
    BLE_ARRETER_TEMPORISATEUR_RAPPORTS,
} ActionTemporisateurRapports;

/* 0x00817F28, rappel retrouvé dans la table du répartiteur d'événements. */
ActionTemporisateurRapports ble_traiter_evenement_verification(
    uint16_t identifiant_connexion_application, bool *temporisateur_demarre
)
{
    if (identifiant_connexion_application == 0) {
        return BLE_VERIFIER_RAPPORTS;
    }
    *temporisateur_demarre = false;
    return BLE_ARRETER_TEMPORISATEUR_RAPPORTS;
}

/* 0x00813FE0. Les trois compteurs se trouvent dans des régions RAM distinctes. */
typedef struct {
    uint8_t attente_initiale;
    uint8_t phase_initiale;
    uint16_t clignotement_batterie_faible;
} EtatJaugeTableauBord;

uint8_t ble_calculer_jauge_tableau_bord(uint8_t batterie, EtatJaugeTableauBord *etat)
{
    unsigned groupe = 0;
    if (batterie >= 81 && batterie <= 100) {
        groupe = 4;
    } else if (batterie >= 61 && batterie <= 80) {
        groupe = 3;
    } else if (batterie >= 41 && batterie <= 60) {
        groupe = 2;
    } else if (batterie >= 21 && batterie <= 40) {
        groupe = 1;
    } else if (batterie <= 10) {
        groupe = 5;
    }

    if (etat->phase_initiale == 0) {
        if (etat->attente_initiale >= 25) {
            etat->attente_initiale = 0;
            etat->phase_initiale = 1;
        } else {
            etat->attente_initiale++;
        }
    }
    if (etat->phase_initiale != 1) {
        groupe = 4;
    }

    if (groupe == 5) {
        if (etat->clignotement_batterie_faible < 35) {
            ++etat->clignotement_batterie_faible;
            return etat->clignotement_batterie_faible <= 14 ? 2 : 0;
        }
        etat->clignotement_batterie_faible = 0;
        return 2;
    }
    static const uint8_t masques[] = {2, 5, 13, 29, 61};
    return masques[groupe];
}

/* 0x0081A6B2–0x0081A718. Chaque emplacement occupe huit octets. */
typedef struct {
    uint8_t segments;
    uint8_t etat;
    uint8_t limite_cycles;
    uint8_t cycles_ecoules;
    uint8_t duree_visible;
    uint8_t duree_masquee;
    uint16_t compteur;
} IndicateurTableauBord;

/* 0x00813846. Seul l'état de chaque emplacement est remplacé. */
void ble_selectionner_groupe_afficheur(IndicateurTableauBord indicateurs[21], uint32_t groupe)
{
    for (unsigned i = 0; i < 21; ++i) {
        indicateurs[i].etat = groupe == 0 || (groupe == 2 && i >= 12)
                                         || (groupe == 3 && i < 11);
    }
}

/* 0x008138A0. Les segments restent disponibles pour le rendu courant. */
void ble_programmer_indicateur(IndicateurTableauBord indicateurs[21], uint32_t index,
                              uint8_t etat, uint8_t cycles, uint8_t visible, uint8_t masque)
{
    if (index < 21) {
        IndicateurTableauBord *indicateur = &indicateurs[index];
        indicateur->etat = etat;
        indicateur->limite_cycles = cycles;
        indicateur->cycles_ecoules = 0;
        indicateur->duree_visible = visible;
        indicateur->duree_masquee = masque;
        indicateur->compteur = 0;
    }
}

void ble_traiter_clignotement_tableau_bord(IndicateurTableauBord indicateurs[21])
{
    for (size_t index = 0; index < 21; ++index) {
        IndicateurTableauBord *indicateur = &indicateurs[index];
        if (indicateur->etat == 0) {
            indicateur->segments = 0;
            indicateur->compteur = 0;
            continue;
        }
        if (indicateur->etat != 2) {
            continue;
        }

        const unsigned periode = indicateur->duree_visible + indicateur->duree_masquee;
        ++indicateur->compteur;
        if (indicateur->compteur < periode) {
            if (indicateur->compteur >= indicateur->duree_visible) {
                indicateur->segments = 0;
            }
            continue;
        }
        indicateur->compteur = 0;
        if (indicateur->limite_cycles != 0) {
            ++indicateur->cycles_ecoules;
            if (indicateur->cycles_ecoules >= indicateur->limite_cycles) {
                *indicateur = (IndicateurTableauBord){0};
            }
        }
    }
}

/* 0x0081A71A et suite. Sept groupes de segments envoyés au pilote de l'écran. */
void ble_regrouper_segments_tableau_bord(
    const IndicateurTableauBord indicateurs[21], uint8_t groupes[7]
)
{
    groupes[0] = indicateurs[17].segments | indicateurs[19].segments;
    groupes[1] = indicateurs[14].segments | indicateurs[9].segments;
    groupes[2] = indicateurs[16].segments | indicateurs[18].segments;
    groupes[3] = indicateurs[13].segments | indicateurs[10].segments;
    groupes[4] = indicateurs[8].segments | indicateurs[1].segments
        | indicateurs[6].segments | indicateurs[11].segments
        | indicateurs[7].segments | indicateurs[12].segments;
    groupes[5] = indicateurs[5].segments | indicateurs[4].segments | indicateurs[20].segments;
    groupes[6] = indicateurs[3].segments | indicateurs[2].segments
        | indicateurs[15].segments | indicateurs[20].segments;
}

/* 0x0081A858. Animation par classe de charge. Les cinq compteurs sont en RAM. */
uint8_t ble_animer_jauge_charge(unsigned classe, uint16_t compteurs[5])
{
    static const uint8_t debut_cycle[5] = {1, 5, 13, 29, 29};
    static const uint8_t fin_cycle[5] = {0, 1, 5, 13, 61};
    if (classe > 5) {
        return 0;
    }
    for (unsigned i = 0; i < 5; ++i) {
        /* La classe fixe 5 conserve le compteur de la classe 4. */
        if (i != classe && !(classe == 5 && i == 4)) {
            compteurs[i] = 0;
        }
    }
    if (classe == 5) {
        return 61;
    }
    uint16_t phase = compteurs[classe];
    phase = phase < 150 ? (uint16_t)(phase + 1) : 0;
    compteurs[classe] = phase;
    return phase < 60 ? debut_cycle[classe] : fin_cycle[classe];
}

/* 0x0081A44A avec ses aides 0x0080ED9E et 0x0081A926.
 * Transcrit les écritures successives du registre GPIO dans un tableau.
 * Les autres bits gardent leur valeur initiale en l'absence de concurrence. */
void ble_transcrire_gpio_afficheur(uint8_t octet, uint32_t registre, uint32_t trace[26])
{
    const uint32_t horloge = UINT32_C(1) << 26;
    const uint32_t donnees = UINT32_C(1) << 27;
    size_t n = 0;
    for (unsigned bit = 0; bit < 8; ++bit) {
        registre &= ~horloge;
        trace[n++] = registre;
        registre = (octet & 1) ? registre | donnees : registre & ~donnees;
        trace[n++] = registre;
        registre |= horloge;
        trace[n++] = registre;
        octet >>= 1;
    }
    trace[n++] = registre & ~horloge;
    trace[n] = registre & ~(horloge | donnees);
}

/* Échanges locaux au niveau des appels du pilote de l'écran.
 * Le modèle conserve l'ordre commande/donnée et les fins explicites de séquence. */
typedef enum { ECRAN_COMMANDE, ECRAN_DONNEE, ECRAN_FIN } OperationEcran;
typedef void (*SortieEcran)(OperationEcran operation, uint8_t valeur);

/* 0x0081413C. L'adresse désigne la préparation de la vue dans l'AppPatch.
 * Zéro signifie que le pilote présente les indicateurs déjà préparés. */
uint32_t ble_preparation_vue_tableau_bord(uint8_t vue)
{
    static const uint32_t preparations[] = {
        0, 0, 0x00813984, 0, 0x00813B14,
        0x00813B48, 0x00813F72, 0x00813E3E, 0x00813C18,
    };
    return vue < sizeof preparations / sizeof preparations[0] ? preparations[vue] : 0;
}

/* 0x0081A78A–0x0081A814. Les segments ont déjà été regroupés.
 * L'indicateur d'index 8 reçoit l'état du phare avant le rendu. */
void ble_envoyer_segments_tableau_bord(const uint8_t groupes[7], uint8_t etat_phare,
                                     SortieEcran emettre)
{
    emettre(ECRAN_COMMANDE, 0x40);
    for (unsigned i = 0; i < 7; ++i) {
        emettre(ECRAN_COMMANDE, (uint8_t)(0xC0 + 2 * i));
        emettre(ECRAN_DONNEE, groupes[i]);
    }
    emettre(ECRAN_COMMANDE, etat_phare == 0 ? 0x8F : 0x89);
    emettre(ECRAN_FIN, 0);
}

/* 0x0081A514. Sept paires d'octets consécutifs. */
void ble_effacer_afficheur(SortieEcran emettre)
{
    emettre(ECRAN_COMMANDE, 0x40);
    emettre(ECRAN_COMMANDE, 0xC0);
    for (unsigned i = 0; i < 14; ++i) {
        emettre(ECRAN_DONNEE, 0);
    }
    emettre(ECRAN_COMMANDE, 0x8F);
    emettre(ECRAN_FIN, 0);
}

typedef enum { MOTIF_A552, MOTIF_A5C8, MOTIF_A62A, MOTIF_A668 } MotifFixeEcran;

void ble_afficher_motif_fixe(MotifFixeEcran motif, SortieEcran emettre)
{
    /* Une valeur négative signifie que le pilote saute cet emplacement. */
    static const int16_t segments[4][7] = {
        {0x80, 0xFF, 0x80, 0xFF, 0xFF, 0xFD, 0x0F}, /* 0x0081A552 */
        {0x80, 0x7F, 0x80, 0x7F, 0x10, 0xBD, 0x03}, /* 0x0081A5C8 */
        {0x7F,   -1, 0x7F,   -1, 0xE0, 0x02,   -1}, /* 0x0081A62A */
        {  -1, 0x80,   -1, 0x80, 0x0F, 0x40, 0x0C}, /* 0x0081A668 */
    };
    if ((unsigned)motif >= 4) {
        return;
    }
    if (motif != MOTIF_A552) {
        ble_effacer_afficheur(emettre);
    }
    emettre(ECRAN_COMMANDE, 0x40);
    for (unsigned i = 0; i < 7; ++i) {
        if (segments[motif][i] >= 0) {
            emettre(ECRAN_COMMANDE, (uint8_t)(0xC0 + 2 * i));
            emettre(ECRAN_DONNEE, (uint8_t)segments[motif][i]);
        }
    }
    if (motif == MOTIF_A552) {
        emettre(ECRAN_COMMANDE, 0x8F);
        emettre(ECRAN_FIN, 0);
    }
}
