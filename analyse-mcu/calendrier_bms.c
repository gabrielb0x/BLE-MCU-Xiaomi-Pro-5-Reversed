#include <stdint.h>

static uint8_t annee_bissextile(int32_t annee)
{
    return annee % 4 == 0 && (annee % 100 != 0 || annee % 400 == 0);
}

/* 0x08018410. Les appelants bornent le mois entre 1 et 12. */
uint32_t bms_jour_dans_annee(int32_t annee, int32_t mois, int32_t jour)
{
    static const uint8_t jours_des_mois[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    uint32_t total = (uint32_t)jour;
    for (int32_t i = 1; i < mois; ++i)
        total += jours_des_mois[i - 1];
    if (mois > 2)
        total += annee_bissextile(annee);
    return total;
}

/* 0x0801847C. Le contrôle de l'année combine deux conditions incompatibles. */
uint32_t bms_heure_dans_annee(int32_t annee, int32_t mois, int32_t jour, int32_t heure)
{
    if (mois < 1 || mois > 12 || jour < 1 || jour > 31 || heure > 23)
        return 0;
    return (bms_jour_dans_annee(annee, mois, jour) - 1) * 24 + (uint32_t)heure;
}

/* 0x0800E9A8. Les appelants RTC fournissent une valeur contenue sur un octet. */
uint8_t bms_bcd_vers_octet(uint32_t bcd)
{
    return (uint8_t)((bcd >> 4) * 10 + (bcd & 15));
}

/* 0x0800AA90. Les deux mots représentent les lectures simulées de date et d'heure. */
void bms_lire_date_rtc(uint32_t date, uint32_t heure, uint8_t instantane[7])
{
    instantane[0] = bms_bcd_vers_octet(heure & 0x7f);
    instantane[1] = bms_bcd_vers_octet((heure >> 8) & 0x7f);
    instantane[2] = bms_bcd_vers_octet((heure >> 16) & 0x3f);
    instantane[3] = bms_bcd_vers_octet(date & 0x3f);
    instantane[4] = bms_bcd_vers_octet((date >> 8) & 0x1f);
    instantane[5] = bms_bcd_vers_octet((date >> 16) & 0xff);
    instantane[6] = (uint8_t)((date >> 13) & 7);
}

static uint32_t heures_depuis_2000(uint16_t annee)
{
    uint32_t heures = 0;
    for (int32_t a = 2000; a < annee; ++a)
        heures += (365u + annee_bissextile(a)) * 24;
    return heures;
}

/* 0x0800A938. La lecture RTC met d'abord à jour les sept octets en RAM. */
uint32_t bms_heures_depuis_reference(uint32_t date, uint32_t heure,
                                   uint16_t annee_ref, uint8_t mois_ref,
                                   uint8_t jour_ref, uint8_t heure_ref,
                                   uint8_t instantane[7])
{
    bms_lire_date_rtc(date, heure, instantane);
    const uint16_t annee = 2000 + instantane[5];
    const uint32_t courant = heures_depuis_2000(annee) +
                             bms_heure_dans_annee(annee, instantane[4], instantane[3], instantane[2]);
    const uint32_t reference = heures_depuis_2000(annee_ref) +
                               bms_heure_dans_annee(annee_ref, mois_ref, jour_ref, heure_ref);
    return courant > reference ? courant - reference : 0;
}
