#include <float.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

_Static_assert(sizeof(float) == 4 && FLT_RADIX == 2 && FLT_MANT_DIG == 24,
               "binary32 requis pour les propriétés flottantes");

typedef uint8_t *(*AllouerOctets)(uint32_t nombre);
typedef void (*JournalNombre)(uint32_t brut);
typedef uint8_t *(*ConstruireTexte)(const char *texte);
typedef void (*JournalTexte)(const char *texte);
typedef void (*InspecterTexte)(const char *texte, uint32_t taille);

enum {
    TYPE_BOOLEEN = 0x01,
    TYPE_FLOTTANT = 0x02,
    TYPE_U8 = 0x80,
    TYPE_S8 = 0x81,
    TYPE_U16 = 0x82,
    TYPE_DEUX_MOTS_86 = 0x86,
    TYPE_DEUX_MOTS_87 = 0x87,
    TAILLE_VALEUR = 9
};

static uint32_t lire_little_endian(const uint8_t *octets, unsigned taille)
{
    uint32_t resultat = 0;
    for (unsigned i = 0; i < taille; ++i)
        resultat |= (uint32_t)octets[i] << (8 * i);
    return resultat;
}

/* 0x0082FC00. Le modèle reçoit le résultat de l'allocateur sous-jacent. */
uint8_t *ble_cache_allouer(AllouerOctets allouer)
{
    uint8_t *objet = allouer(TAILLE_VALEUR);
    if (objet != NULL) {
        memset(objet, 0, TAILLE_VALEUR - 1);
        objet[8] = 0xFF;
    }
    return objet;
}

static uint8_t *construire(AllouerOctets allouer, uint8_t type,
                           uint64_t bits, unsigned taille)
{
    uint8_t *objet = ble_cache_allouer(allouer);
    if (objet != NULL) {
        objet[8] = type;
        for (unsigned i = 0; i < taille; ++i)
            objet[i] = (uint8_t)(bits >> (8 * i));
    }
    return objet;
}

/* 0x0082FC54, 0x0082FDA8, 0x0082FEA8. Trois types distincts sur un octet. */
uint8_t *ble_cache_construire_booleen(AllouerOctets allouer, uint8_t valeur)
{
    return construire(allouer, TYPE_BOOLEEN, valeur, 1);
}

uint8_t *ble_cache_construire_s8(AllouerOctets allouer, uint8_t bits)
{
    return construire(allouer, TYPE_S8, bits, 1);
}

uint8_t *ble_cache_construire_u8(AllouerOctets allouer, uint8_t valeur)
{
    return construire(allouer, TYPE_U8, valeur, 1);
}

/* 0x0082FEE0, 0x0082FDBC. Demi-mot et motif binary32. */
uint8_t *ble_cache_construire_u16(AllouerOctets allouer, uint16_t valeur)
{
    return construire(allouer, TYPE_U16, valeur, 2);
}

uint8_t *ble_cache_construire_f32(AllouerOctets allouer, uint32_t bits)
{
    return construire(allouer, TYPE_FLOTTANT, bits, 4);
}

/* 0x0082FEBC et 0x0082FE14. Le rôle des deux types reste ouvert. */
uint8_t *ble_cache_construire_86(AllouerOctets allouer, uint32_t bas, uint32_t haut)
{
    return construire(allouer, TYPE_DEUX_MOTS_86, (uint64_t)haut << 32 | bas, 8);
}

uint8_t *ble_cache_construire_87(AllouerOctets allouer, uint32_t bas, uint32_t haut)
{
    return construire(allouer, TYPE_DEUX_MOTS_87, (uint64_t)haut << 32 | bas, 8);
}

typedef struct {
    uint8_t decalage;
    uint8_t type;
} LectureScalaire;

static const LectureScalaire mesures_generales[] = {
    {0x00, TYPE_U8}, {0x01, TYPE_U8}, {0x3A, TYPE_U16}, {0x3C, TYPE_FLOTTANT},
    {0x40, TYPE_FLOTTANT}, {0x44, TYPE_FLOTTANT}, {0x04, TYPE_FLOTTANT},
    {0x08, TYPE_U8}, {0x0C, TYPE_FLOTTANT},
};

static const LectureScalaire mesures_conduite[] = {
    {0x10, TYPE_FLOTTANT}, {0x14, TYPE_BOOLEEN}, {0x15, TYPE_BOOLEEN},
    {0x16, TYPE_BOOLEEN}, {0x20, TYPE_U8}, {0x24, TYPE_FLOTTANT}, {0x28, TYPE_U8},
    {0x2C, TYPE_FLOTTANT}, {0x30, TYPE_FLOTTANT}, {0x17, TYPE_BOOLEEN},
    {0x18, TYPE_BOOLEEN}, {0x19, TYPE_BOOLEEN}, {0x1A, TYPE_BOOLEEN},
    {0x1D, TYPE_BOOLEEN}, {0x1E, TYPE_BOOLEEN}, {0x1F, TYPE_U8},
    {0x1B, TYPE_BOOLEEN}, {0x1C, TYPE_BOOLEEN}
};

static const LectureScalaire mesures_batterie[] = {
    [1] = {0x34, TYPE_U8},
    [2] = {0x38, TYPE_S8},
    [3] = {0x39, TYPE_S8},
    [4] = {0x48, TYPE_BOOLEEN},
    [5] = {0x49, TYPE_U8},
    [10] = {0x35, TYPE_U8},
    [11] = {0x36, TYPE_U8},
    [12] = {0x37, TYPE_U8}
};

static void lire_scalaire(const uint8_t *cache, LectureScalaire mesure, uint8_t **sortie,
                          AllouerOctets allouer, JournalNombre journal)
{
    const unsigned taille = mesure.type == TYPE_FLOTTANT ? 4 : mesure.type == TYPE_U16 ? 2 : 1;
    const uint32_t brut = lire_little_endian(cache + mesure.decalage, taille);
    uint32_t representation = brut;
    if (mesure.type == TYPE_FLOTTANT) {
        const int64_t entier = (int64_t)(brut ^ UINT32_C(0x80000000)) - INT64_C(0x80000000);
        const float valeur = (float)entier;
        memcpy(&representation, &valeur, sizeof representation);
    }
    *sortie = construire(allouer, mesure.type, representation, taille);
    uint32_t journalise = lire_little_endian(cache + mesure.decalage, taille);
    if (mesure.type == TYPE_S8 && (journalise & 0x80) != 0)
        journalise |= UINT32_C(0xFFFFFF00);
    journal(journalise);
}

/* 0x0081B7C8. Le mot d'état préexistant est conservé sur les lectures reconnues. */
void ble_cache_lire_general(const uint8_t *cache, uint16_t indice, uint32_t *statut,
                            uint8_t **sortie, AllouerOctets allouer, JournalNombre journal)
{
    if (indice == 0 || indice > sizeof mesures_generales / sizeof mesures_generales[0]) {
        *statut = UINT32_C(0xFFFFF05F);
        return;
    }
    lire_scalaire(cache, mesures_generales[indice - 1], sortie, allouer, journal);
}

/* 0x0081B8C8. Une lecture pose un témoin local avant de construire la valeur. */
void ble_cache_lire_conduite(const uint8_t *cache, uint16_t indice, uint32_t *statut,
                             uint8_t **sortie, AllouerOctets allouer, JournalNombre journal,
                             uint8_t *temoin_lecture)
{
    if (indice == 0 || indice > sizeof mesures_conduite / sizeof mesures_conduite[0]) {
        *statut = UINT32_C(0xFFFFF05F);
        return;
    }
    if (indice == 3)
        *temoin_lecture = 1;
    lire_scalaire(cache, mesures_conduite[indice - 1], sortie, allouer, journal);
}

/* 0x0081BAC4. Valeurs et dates du cache. La branche d'appariement est laissée abstraite. */
void ble_cache_lire_batterie(const uint8_t *cache, uint16_t indice, uint32_t *statut,
                             uint8_t **sortie, AllouerOctets allouer, JournalNombre journal_nombre,
                             ConstruireTexte construire_texte, JournalTexte journal_texte,
                             InspecterTexte inspecter_texte)
{
    char texte[36] = {0};
    switch (indice) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 10:
    case 11:
    case 12:
        lire_scalaire(cache, mesures_batterie[indice], sortie, allouer, journal_nombre);
        return;
    case 7:
        snprintf(texte, sizeof texte, "%u%03u%03u", lire_little_endian(cache + 0x5A, 2),
                 lire_little_endian(cache + 0x5C, 2), lire_little_endian(cache + 0x5E, 2));
        journal_texte(texte);
        *sortie = construire_texte(texte);
        inspecter_texte(texte, 6);
        return;
    case 8:
        for (unsigned i = 0; i < 4; ++i) {
            const uint8_t valeur = cache[0x60 + i];
            texte[2 * i] = (char)('0' + (valeur >> 4));
            texte[2 * i + 1] = (char)('0' + (valeur & 15));
        }
        *sortie = construire_texte(texte);
        inspecter_texte(texte, 33);
        journal_texte(texte);
        return;
    case 6:
        return;
    default:
        *statut = UINT32_C(0xFFFFF05F);
    }
}

/* 0x0081BF86. Les terminateurs et témoins appartiennent au cache RAM simulé. */
void ble_cache_lire_metadonnees(uint8_t *cache, const uint8_t *bloc_version,
                                uint16_t indice, uint32_t *statut, uint8_t **sortie,
                                ConstruireTexte construire_texte, JournalTexte journal_texte,
                                InspecterTexte inspecter_texte,
                                uint8_t *temoin_lecture, uint8_t *temoin_bloc)
{
    const char *texte;
    switch (indice) {
    case 1:
        cache[0xBA] = 0;
        texte = (const char *)(cache + 0xB4);
        *sortie = construire_texte(texte);
        journal_texte(texte);
        return;
    case 2:
        *temoin_lecture = 1;
        cache[0xCD] = 0;
        texte = (const char *)(cache + 0xBB);
        *sortie = construire_texte(texte);
        inspecter_texte(texte, 19);
        journal_texte(texte);
        return;
    case 3:
        cache[0xD2] = 0;
        texte = (const char *)(cache + 0xCE);
        *sortie = construire_texte(texte);
        inspecter_texte(texte, 8);
        journal_texte(texte);
        return;
    case 4:
        cache[0xEA] = 0;
        texte = (const char *)(cache + 0xD6);
        journal_texte(texte);
        *sortie = construire_texte(texte);
        inspecter_texte(texte, 20);
        return;
    case 5:
        texte = (const char *)bloc_version;
        *sortie = construire_texte(texte);
        inspecter_texte(texte, 15);
        return;
    case 7:
    case 8: {
        static const char chiffres[] = "0123456789abcdef";
        const uint8_t *source = bloc_version + (indice == 7 ? 0xE8 : 0xF2);
        const unsigned longueur = indice == 7 ? 10 : 8;
        char tampon[21];
        for (unsigned i = 0; i < longueur; ++i) {
            tampon[2 * i] = chiffres[source[i] >> 4];
            tampon[2 * i + 1] = chiffres[source[i] & 15];
        }
        tampon[2 * longueur] = '\0';
        *sortie = construire_texte(tampon);
        *temoin_bloc = 1;
        return;
    }
    default:
        *statut = UINT32_C(0xFFFFF05F);
    }
}

/* 0x0081C084. Quatre valeurs décimales par ligne et deux lignes par page.
   Le banc vérifie les valeurs de 0 à 9999, dans les emplacements de quatre caractères. */
void ble_cache_lire_trajets(const uint8_t *cache, uint16_t page, uint32_t *statut,
                            uint8_t **sortie, ConstruireTexte construire_texte,
                            JournalTexte journal)
{
    if (page == 0 || page > 5) {
        *statut = UINT32_C(0xFFFFF05F);
        return;
    }

    char texte[37] = {0};
    const uint8_t *const debut = cache + 0x64 + (page - 1) * 16;
    for (unsigned ligne = 0; ligne < 2; ++ligne) {
        const uint8_t *const champs = debut + ligne * 8;
        snprintf(texte + ligne * 16, sizeof texte - ligne * 16, "%04u%04u%04u%04u",
                 lire_little_endian(champs, 2), lire_little_endian(champs + 2, 2),
                 lire_little_endian(champs + 4, 2), lire_little_endian(champs + 6, 2));
    }
    *sortie = construire_texte(texte);
    journal(texte);
}
