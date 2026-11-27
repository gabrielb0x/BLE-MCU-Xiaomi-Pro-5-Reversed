#include <stdint.h>

typedef struct {
    int32_t secondes;
    int32_t minutes;
    int32_t heures;
    int32_t jour;
    int32_t mois_depuis_janvier;
    int32_t annee_depuis_1900;
    int32_t jour_semaine;
    int32_t jour_annee;
    int32_t heure_ete;
} CalendrierBle;

static int32_t entier_signe(uint32_t mot)
{
    return mot <= INT32_MAX ? (int32_t)mot : -(int32_t)(UINT32_MAX - mot) - 1;
}

/* 0x00829500. La base est positive. Le découpage en demi-mots
   conserve la somme lorsqu'elle ne tient pas dans un mot signé. */
int32_t ble_normaliser_unite(int32_t *unite, int32_t retenue, int32_t base)
{
    const uint32_t entree = (uint32_t)*unite;
    const uint32_t ajout = (uint32_t)retenue;
    const int32_t hauts = entier_signe(entree & UINT32_C(0xFFFF0000)) / 65536
                        + entier_signe(ajout & UINT32_C(0xFFFF0000)) / 65536;
    const uint32_t bas = (entree & UINT32_C(0xFFFF)) + (ajout & UINT32_C(0xFFFF));
    const int32_t partielle = entier_signe(bas + ((uint32_t)(hauts % base) << 16));
    int32_t quotient = partielle / base;
    int32_t reste = partielle % base;
    if (reste < 0) {
        reste += base;
        --quotient;
    }
    *unite = reste;
    return entier_signe((uint32_t)quotient + ((uint32_t)(hauts / base) << 16));
}

/* 0x0082953E. Les débordements des champs sont acceptés et normalisés.
   Les années divisibles par quatre sont bissextiles, y compris 2100. */
uint32_t ble_convertir_calendrier(CalendrierBle *calendrier)
{
    static const uint8_t jours_mois[] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    CalendrierBle date = *calendrier;
    int32_t annee = date.annee_depuis_1900;
    if (annee < -1073741824 || annee > 1073741824)
        return UINT32_MAX;

    const int32_t retenue_minutes = ble_normaliser_unite(&date.secondes, 0, 60);
    const int32_t retenue_heures = ble_normaliser_unite(&date.minutes, retenue_minutes, 60);
    const int32_t retenue_jours = ble_normaliser_unite(&date.heures, retenue_heures, 24);
    const int32_t cycles = ble_normaliser_unite(&date.jour, retenue_jours - 1, 1461);
    annee += 4 * cycles + ble_normaliser_unite(&date.mois_depuis_janvier, 0, 12);
    int32_t mois = date.mois_depuis_janvier;
    while (date.jour >= jours_mois[mois]) {
        date.jour -= jours_mois[mois++];
        if (mois == 2 && annee % 4 != 0)
            ++date.jour;
        if (mois == 12) {
            ++annee;
            mois = 0;
        }
    }
    if (mois == 1 && date.jour == 28 && annee % 4 != 0) {
        mois = 2;
        date.jour = 0;
    }
    if (annee < 70 || annee > 208)
        return UINT32_MAX;

    int32_t dans_annee = date.jour;
    for (int32_t i = 0; i < mois; ++i)
        dans_annee += jours_mois[i];
    if (mois > 1 && annee % 4 != 0)
        --dans_annee;
    const int32_t total_jours = (annee / 4) * 1461 + (annee % 4) * 365
                               + dans_annee - (annee % 4 == 0);
    const uint64_t secondes = (uint64_t)(total_jours - 25567) * 86400
                              + (uint32_t)date.heures * 3600
                              + (uint32_t)date.minutes * 60 + (uint32_t)date.secondes;
    if (secondes > UINT32_MAX)
        return UINT32_MAX;

    ++date.jour;
    date.mois_depuis_janvier = mois;
    date.annee_depuis_1900 = annee;
    date.jour_semaine = (total_jours + 1) % 7;
    date.jour_annee = dans_annee;
    date.heure_ete = -1;
    *calendrier = date;
    return (uint32_t)secondes;
}

/* 0x0081120E. Même valeur dans le retour et, sur demande, en mémoire. */
uint32_t ble_lire_temps_rtc(uint32_t base_secondes, uint32_t debordements,
                          uint32_t compteur, uint32_t *copie)
{
    const uint32_t secondes = base_secondes + (compteur + (debordements << 24)) / 1000;
    if (copie != 0)
        *copie = secondes;
    return secondes;
}

/* 0x0081131C. Le compteur courant et l'extension restent indépendants de la base. */
uint32_t ble_recaler_base_rtc(uint32_t instant, uint32_t base_secondes,
                            uint32_t debordements, uint32_t compteur)
{
    return base_secondes + instant - ble_lire_temps_rtc(base_secondes, debordements, compteur, 0);
}

/* 0x00811232. Le journal et les acquittements précèdent cette mise à jour. */
uint32_t ble_compter_debordement_rtc(uint32_t debordements, uint32_t statut)
{
    return debordements + (statut == 1);
}

/* 0x00811268. Le pseudo-C représente la base calculée avant configuration
   matérielle. Le chemin à pointeur nul utilise la date compilée de cette image. */
uint32_t ble_initialiser_base_rtc(CalendrierBle *date, uint32_t base_secondes,
                                 uint32_t debordements, uint32_t compteur)
{
    if (date != 0) {
        const uint32_t courant = ble_lire_temps_rtc(base_secondes, debordements, compteur, 0);
        const uint32_t cible = ble_convertir_calendrier(date);
        return base_secondes + cible - courant;
    }
    CalendrierBle compilation = {
        .secondes = 25, .minutes = 35, .heures = 14, .jour = 24,
        .mois_depuis_janvier = 9, .annee_depuis_1900 = 124,
    };
    return ble_convertir_calendrier(&compilation) - 28800;
}
