#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* Calculs et ordonnancement de la télémétrie du moteur, MCU 0007.
 * Les structures servent à la lecture du comportement. */

typedef enum {
    MCU_EMISSION_AUCUNE,
    MCU_EMISSION_MOTEUR,
    MCU_EMISSION_BATTERIE,
} EmissionTelemetrieMcu;

typedef struct {
    uint64_t derniere_emission_moteur;
    uint64_t derniere_emission_batterie;
    uint8_t phase;
    uint8_t index_producteur;
} EtatTelemetrieMcu;

/* 0x7978. Les durées sont exprimées dans les unités du compteur natif. */
EmissionTelemetrieMcu mcu_ordonner_telemetrie(
    EtatTelemetrieMcu *etat, uint64_t maintenant, bool emission_suspendue
)
{
    EmissionTelemetrieMcu emission = MCU_EMISSION_AUCUNE;
    if (emission_suspendue) {
        return emission;
    }

    switch (etat->phase) {
    case 0:
        etat->derniere_emission_moteur = maintenant;
        etat->derniere_emission_batterie = maintenant;
        etat->phase = 1;
        emission = MCU_EMISSION_MOTEUR;
        break;
    case 1:
        if (maintenant - etat->derniere_emission_batterie > 3200) {
            etat->derniere_emission_batterie = maintenant;
            emission = MCU_EMISSION_BATTERIE;
        }
        etat->phase = 2;
        break;
    case 2:
        if (maintenant - etat->derniere_emission_moteur > 1600) {
            etat->derniere_emission_moteur = maintenant;
            emission = MCU_EMISSION_MOTEUR;
        }
        etat->phase = 1;
        break;
    }

    if (emission != MCU_EMISSION_AUCUNE) {
        const uint8_t suivant = (uint8_t)(etat->index_producteur + 1u);
        etat->index_producteur = suivant > 7 ? 0 : suivant;
    }
    return emission;
}

/* 0x3830–0x384A. Mesure filtrée vers le champ de télémétrie en dixièmes. */
uint16_t mcu_convertir_vitesse_mesuree(int16_t vitesse_filtree)
{
    const int32_t vitesse_positive = vitesse_filtree > 0 ? vitesse_filtree : 0;
    return (uint16_t)((vitesse_positive * 100) / 208);
}

/* 0x4758 et suite. La valeur ADC filtrée est déjà dans l'échelle interne. */
uint8_t mcu_estimer_niveau_batterie(int16_t valeur_adc_convertie)
{
    if (valeur_adc_convertie <= 415) {
        return 0;
    }
    if (valeur_adc_convertie >= 535) {
        return 100;
    }
    return (uint8_t)(((valeur_adc_convertie - 415) * 100) / 120);
}

typedef struct {
    uint16_t age_reception;
    uint8_t indicateur_estimation;
    uint8_t niveau;
} EtatNiveauBatterieMcu;

/* 0x47BC–0x4814. L'interruption de réception réinitialise l'âge séparément. */
void mcu_actualiser_niveau_estime(
    EtatNiveauBatterieMcu *etat, uint64_t compteur, int16_t valeur_adc_convertie
)
{
    if (etat->age_reception >= 30000) {
        etat->indicateur_estimation = 1;
    } else {
        ++etat->age_reception;
    }
    if (etat->indicateur_estimation == 1 || compteur < 1600) {
        etat->niveau = mcu_estimer_niveau_batterie(valeur_adc_convertie);
    }
}

/* 0x5160. Le niveau reçu du BMS est borné avant la publication. */
uint8_t mcu_borner_niveau_batterie_recu(uint8_t niveau)
{
    return niveau > 100 ? 100 : niveau;
}

/* 0x7978. L'octet est conservé tel quel dans la sortie de la seconde sonde. */
uint8_t mcu_compacter_temperature(int16_t valeur)
{
    return valeur < 0 ? (uint8_t)((-valeur) | 0x80) : (uint8_t)valeur;
}

/* Tables de résistances décroissantes développées par l'initialisation RAM. */
static const uint32_t resistances_premiere_sonde[] = {
    188442, 152154, 123457, 100652, 82444, 67838, 58779, 46539, 38794, 32470,
    27285, 23017, 19490, 16564, 14127, 12091, 10383, 8945, 7731, 6702,
    5828, 5082, 4445, 3898, 3427, 3021, 2670, 2366, 2101, 1870,
    1669, 1492, 1337, 1200, 1080, 974, 880, 796, 722, 655, 596, 543,
};

static const uint32_t resistances_seconde_sonde[] = {
    289300, 226520, 180452, 144862, 116647, 94042, 75886, 61316, 49641, 40298,
    32371, 26833, 22028, 18162, 15040, 12511, 10452, 8770, 7389, 6251,
    5309, 4526, 3873, 3326, 2866, 2477, 2148, 1869, 1631, 1427,
    1253, 1103, 973, 861, 764, 677, 606, 541, 485, 435,
    391, 353, 319, 289, 262, 238,
};

static const uint32_t resistances_troisieme_sonde[] = {
    108681, 97906, 88322, 79783, 72166, 65383, 59310, 53865, 48977, 44584,
    40623, 37055, 33837, 30931, 28305, 25904, 23734, 21771, 19992, 18379,
    16914, 15581, 14369, 13264, 12256, 11335, 10493, 9731, 9032, 8392,
    7806, 7266, 6771, 6315, 5895, 5508, 5150, 4820, 4515, 4233,
    3968, 3722, 3493, 3281, 3084, 2900, 2729, 2570, 2421, 2282,
    2152, 2031, 1918, 1812,
};

/* 0x45DE. La pente est calculée en entier avant les opérations binary32.
 * Chaque opération flottante est arrondie séparément par le runtime. */
#pragma STDC FP_CONTRACT OFF
static float interpoler_thermistance(
    int32_t degres, unsigned pas, uint32_t resistance_haute, uint32_t resistance_basse,
    uint32_t resistance
)
{
    const float pente = (float)((resistance_haute - resistance_basse) / pas);
    const float terme_temperature = (float)degres * pente;
    const float ordonnee = terme_temperature + (float)resistance_haute;
    return (ordonnee - (float)resistance) / pente;
}

static float lire_temperature_sonde(
    const uint32_t *table, size_t taille, int32_t degres_min, int32_t pas, uint32_t resistance
)
{
    const float minimum = (float)degres_min;
    uint32_t motif_minimum;
    memcpy(&motif_minimum, &minimum, sizeof(motif_minimum));

    for (size_t i = 0; i + 1 < taille; ++i) {
        if (resistance > table[i + 1]) {
            const float temperature = interpoler_thermistance(
                degres_min + pas * (int32_t)i, (unsigned)pas, table[i], table[i + 1], resistance
            );
            uint32_t motif;
            memcpy(&motif, &temperature, sizeof(motif));
            /* Le binaire compare les motifs de la température et de la borne froide. */
            return motif > motif_minimum ? minimum : temperature;
        }
    }
    return (float)(degres_min + pas * (int32_t)(taille - 1));
}

/* 0x4704 puis 0x458C. L'argument est dans l'échelle de résistance interne. */
float mcu_temperature_premiere_sonde(uint32_t resistance)
{
    const size_t nombre = sizeof(resistances_premiere_sonde) / sizeof(resistances_premiere_sonde[0]);
    return lire_temperature_sonde(resistances_premiere_sonde, nombre, -40, 4, resistance);
}

float mcu_temperature_seconde_sonde(uint32_t resistance)
{
    const size_t nombre = sizeof(resistances_seconde_sonde) / sizeof(resistances_seconde_sonde[0]);
    return lire_temperature_sonde(resistances_seconde_sonde, nombre, -40, 4, resistance);
}

/* 0x0DB8. La troisième table couvre -28 à +78 °C par pas de deux. */
float mcu_temperature_troisieme_sonde(uint32_t resistance)
{
    const size_t nombre = sizeof(resistances_troisieme_sonde) / sizeof(resistances_troisieme_sonde[0]);
    return lire_temperature_sonde(resistances_troisieme_sonde, nombre, -28, 2, resistance);
}

typedef struct {
    uint32_t accumulateur;
    int16_t sortie;
} FiltreEntreeMoteur;

typedef struct {
    int16_t adc_sonde[3];
    int16_t entree_annexe;
} MesuresAcquisesMoteur;

static int16_t interpreter_demi_mot_signe(uint16_t bits)
{
    return bits <= INT16_MAX ? (int16_t)bits : (int16_t)((int32_t)bits - 65536);
}

/* IRQ 12, phase 5, copies à 0x0BFC–0x0C1C. */
MesuresAcquisesMoteur mcu_relever_tampon_analogique(const uint16_t tampon[5])
{
    const MesuresAcquisesMoteur mesures = {
        .adc_sonde = {
            interpreter_demi_mot_signe(tampon[3]),
            interpreter_demi_mot_signe(tampon[4]),
            interpreter_demi_mot_signe(tampon[0]),
        },
        .entree_annexe = interpreter_demi_mot_signe(tampon[1]),
    };
    return mesures;
}

static void mcu_integrer_echantillon(FiltreEntreeMoteur *filtre, int16_t mesure, unsigned decalage)
{
    filtre->accumulateur += (uint32_t)((int32_t)mesure - filtre->sortie);
    uint32_t quotient = filtre->accumulateur >> decalage;
    if ((filtre->accumulateur >> 31) != 0) {
        quotient |= UINT32_MAX << (32 - decalage);
    }
    filtre->sortie = interpreter_demi_mot_signe((uint16_t)quotient);
}

/* 0x0BA0–0x0BE0. L’écart centré est réduit à un demi-mot avant le filtre. */
void mcu_filtrer_mesures_acquisition(FiltreEntreeMoteur filtres[2], int16_t mesures_brutes[2],
                                    uint32_t mesure, uint16_t reference, uint16_t autre_mesure)
{
    mesures_brutes[0] = interpreter_demi_mot_signe((uint16_t)(mesure - reference));
    mesures_brutes[1] = interpreter_demi_mot_signe(autre_mesure);
    mcu_integrer_echantillon(&filtres[0], mesures_brutes[0], 3);
    mcu_integrer_echantillon(&filtres[1], mesures_brutes[1], 8);
}

/* La sortie est formée des bits 10 à 25 de l’accumulateur. */
uint16_t mcu_reduire_somme_acquisition(uint32_t somme)
{
    return (uint16_t)(somme >> 10);
}

/* 0x0AF0–0x0B18. Le modèle expose la mise à jour des données d’échantillonnage. */
void mcu_accumuler_reference_acquisition(uint32_t *somme, uint16_t *compte, uint16_t *reference,
                                          uint16_t *miroir, uint32_t echantillon, uint16_t mesure_miroir)
{
    *somme += echantillon;
    *miroir = mesure_miroir;
    ++*compte;
    if (*compte == 1024) {
        *compte = 0;
        *reference = mcu_reduire_somme_acquisition(*somme);
    }
}

/* 0x0B1C–0x0B4A. Trois accumulateurs et un seul compte de mesures. */
void mcu_accumuler_triplet_acquisition(uint32_t sommes[3], const uint32_t echantillons[3],
                                        uint16_t *compte)
{
    for (unsigned i = 0; i < 3; ++i)
        sommes[i] += echantillons[i];
    ++*compte;
}

/* Trois filtres analogiques contigus dans le traitement SysTick (0x476A–0x47BA). */
void mcu_filtrer_entrees_thermiques(FiltreEntreeMoteur filtres[3], const MesuresAcquisesMoteur *mesures)
{
    for (size_t i = 0; i < 3; ++i) {
        mcu_integrer_echantillon(&filtres[i], mesures->adc_sonde[i], 5);
    }
}

typedef struct {
    uint32_t resistance[3];
    int16_t temperature[3];
    uint16_t adc_normalise_premiere;
    FiltreEntreeMoteur temperature_lissee[2];
    FiltreEntreeMoteur mesure_centree_lissee;
} EtatTemperaturesMoteur;

static uint32_t convertir_en_resistance(unsigned mesure, unsigned reference, unsigned facteur)
{
    /* La division du runtime sur un dénominateur nul retourne le motif -1. */
    if (mesure == reference) {
        return UINT32_MAX;
    }
    return (uint32_t)((int32_t)(mesure * facteur) / ((int32_t)reference - (int32_t)mesure));
}

/* Début de 0x4018. Les voies 2 et 3 relisent un demi-mot non signé.
 * Sur la voie 1, la multiplication puis le décalage logique précèdent la division. */
void mcu_convertir_entrees_thermiques(
    EtatTemperaturesMoteur *etat, const FiltreEntreeMoteur filtres[3], int16_t mesure_centree
)
{
    etat->adc_normalise_premiere = (uint16_t)((uint32_t)((int32_t)filtres[0].sortie * 8000) >> 16);
    etat->resistance[0] = convertir_en_resistance(etat->adc_normalise_premiere, 500, 10000);
    etat->temperature[0] = (int16_t)mcu_temperature_premiere_sonde(etat->resistance[0]);
    mcu_integrer_echantillon(&etat->mesure_centree_lissee, mesure_centree, 10);

    etat->resistance[1] = convertir_en_resistance((uint16_t)filtres[1].sortie, 4096, 5100);
    etat->temperature[1] = (int16_t)mcu_temperature_seconde_sonde(etat->resistance[1]);
    mcu_integrer_echantillon(&etat->temperature_lissee[0], etat->temperature[1], 6);

    etat->resistance[2] = convertir_en_resistance((uint16_t)filtres[2].sortie, 4096, 10000);
    etat->temperature[2] = (int16_t)mcu_temperature_troisieme_sonde(etat->resistance[2]);
    mcu_integrer_echantillon(&etat->temperature_lissee[1], etat->temperature[2], 6);
}

/* 0x7978. Priorité des causes retenues pour le statut publié. */
typedef struct {
    bool bit_etat_moteur;
    bool loquet_irq13;
    bool defaut_echantillon_capteur;
    bool bit_supervision_mesure_bus;
    bool premier_bit_irq13;
    bool deuxieme_bit_irq13;
    bool estimation_batterie_active;
    bool etat_code_deux;
    int16_t premiere_temperature;
} EntreesStatutMoteur;

uint8_t mcu_choisir_statut_brut(EntreesStatutMoteur etat)
{
    if (etat.bit_etat_moteur) return 16;
    if (etat.loquet_irq13) return 17;
    if (etat.defaut_echantillon_capteur) return 24;
    if (etat.bit_supervision_mesure_bus) return 36;
    if (etat.premier_bit_irq13) return 40;
    if (etat.deuxieme_bit_irq13) return 41;
    if (etat.premiere_temperature < -39 || etat.premiere_temperature > 110) return 69;
    if (etat.estimation_batterie_active) return 33;
    return etat.etat_code_deux ? 2 : 1;
}

typedef struct {
    uint8_t cause_memorisee;
    uint8_t attente_confirmation;
} EtatStatutMoteur;

/* 0x7978. Une cause nouvelle est précédée de deux sorties du statut de base.
 * Sur un état inattendu, le binaire ne remplace pas l'octet déjà en file. */
bool mcu_actualiser_statut_publie(
    EtatStatutMoteur *etat, uint8_t cause, bool etat_code_deux, uint8_t *sortie
)
{
    const uint8_t statut_de_base = etat_code_deux ? 2 : 1;
    switch (etat->attente_confirmation) {
    case 0:
        if (etat->cause_memorisee == cause) {
            *sortie = cause;
        } else {
            etat->cause_memorisee = cause;
            etat->attente_confirmation = 1;
            *sortie = statut_de_base;
        }
        return true;
    case 1:
        etat->attente_confirmation = 0;
        *sortie = statut_de_base;
        return true;
    default:
        return false;
    }
}
