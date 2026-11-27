#include <stdint.h>

/* Calculs déjà recoupés dans image_principale_pseudo.c. */
void estimate_cell_scale(int32_t measurement, int16_t *estimate);
void combine_cell_estimates(int16_t first, int16_t second, int16_t *combined);
int16_t estimate_battery_at_temperature(int32_t prior, int32_t temperature);

typedef struct {
    uint16_t maximum_cellule;
    uint16_t minimum_cellule;
    int8_t temperature_minimale;
    uint8_t echec_mesures;
    uint8_t groupe_cumuls_invalide;
    uint8_t groupe_resume_invalide;
    uint8_t groupe_reference_invalide;
    uint32_t cumuls[2];
    uint32_t valeur_resume;
    uint16_t champ_resume;
    uint32_t valeur_associee;
    uint16_t reference;
    uint8_t indicateur_reference;
} SourceAmorceBms;

typedef struct {
    volatile uint8_t publication_en_cours;
    int16_t estimation_brute;
    uint16_t estimation_corrigee;
    uint16_t miroir_maximum;
    uint16_t miroir_minimum;
    int16_t miroir_temperature;
    uint32_t cumuls[2];
    uint32_t valeur_resume;
    uint16_t champ_resume;
    uint32_t valeur_associee;
    uint16_t reference;
    uint8_t indicateur_reference;
} EtatAmorceBms;

/* 0x08008FC0. Applique les mesures de démarrage et les valeurs disponibles
   dans le bloc RAM chargé avant cet appel. */
void bms_appliquer_amorce(const SourceAmorceBms *source, EtatAmorceBms *etat)
{
    etat->publication_en_cours = 1;
    if (source->echec_mesures == 0) {
        int16_t estimation_max;
        int16_t estimation_min;
        etat->miroir_maximum = source->maximum_cellule;
        estimate_cell_scale(etat->miroir_maximum, &estimation_max);
        etat->miroir_minimum = source->minimum_cellule;
        estimate_cell_scale(etat->miroir_minimum, &estimation_min);
        combine_cell_estimates(estimation_max, estimation_min, &etat->estimation_brute);
        etat->miroir_temperature = source->temperature_minimale;
        const int16_t correction = estimate_battery_at_temperature(etat->estimation_brute,
                                                                   etat->miroir_temperature);
        etat->estimation_corrigee = correction < 0 ? 0 : correction > 10000 ? 10000 : correction;
    } else {
        etat->estimation_brute = 5000;
        etat->estimation_corrigee = 5000;
    }

    const int cumuls_valides = source->groupe_cumuls_invalide != 1;
    etat->cumuls[0] = cumuls_valides ? source->cumuls[0] : 0;
    etat->cumuls[1] = cumuls_valides ? source->cumuls[1] : 0;

    const int resume_valide = source->groupe_resume_invalide != 1;
    etat->valeur_resume = resume_valide ? source->valeur_resume : 0;
    etat->champ_resume = resume_valide ? source->champ_resume : 0;
    etat->valeur_associee = resume_valide ? source->valeur_associee : 0;

    const int reference_valide = source->groupe_reference_invalide != 1;
    etat->reference = reference_valide ? source->reference : 1000;
    etat->indicateur_reference = reference_valide ? source->indicateur_reference : 0;
    etat->publication_en_cours = 0;
}

/* 0x08010A64. Les lectures successives du firmware désignent les mêmes
   champs. Le modèle calcule l'effet d'un passage à entrées stables. */
void bms_appliquer_contribution(int32_t valeur_precedente, int32_t contribution,
                                int32_t courant_filtre, int32_t *valeur_publiee,
                                uint32_t *compteur_courant_faible)
{
    const int64_t somme = (int64_t)valeur_precedente + contribution;
    int32_t valeur;
    if (valeur_precedente <= 99400 && somme > 99400)
        valeur = 99400;
    else if (somme < -50000)
        valeur = -50000;
    else if (somme >= 100000)
        valeur = 100000;
    else
        valeur = (int32_t)somme;
    *valeur_publiee = valeur;

    const uint32_t magnitude = courant_filtre < 0
        ? 0u - (uint32_t)courant_filtre : (uint32_t)courant_filtre;
    if (magnitude < 100) {
        if (*compteur_courant_faible != UINT32_MAX)
            ++*compteur_courant_faible;
    } else if (magnitude < 200) {
        *compteur_courant_faible = *compteur_courant_faible >= 100
            ? *compteur_courant_faible - 100 : 0;
    } else {
        *compteur_courant_faible = 0;
    }
}
