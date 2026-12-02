#include <stddef.h>
#include <stdint.h>

/* Les pointeurs Thumb sont représentés par les mots de l'image. */
typedef void (*RomPatchEcrireMot)(void *memoire, uint32_t adresse, uint32_t valeur);

struct EntreeRappel {
    uint32_t adresse_ram;
    uint32_t pointeur_thumb;
};

static void renseigner_table(const struct EntreeRappel *table, size_t taille,
                             RomPatchEcrireMot ecrire, void *memoire)
{
    for (size_t i = 0; i < taille; ++i)
        ecrire(memoire, table[i].adresse_ram, table[i].pointeur_thumb);
}

/* 0x00001814, 0x00001860 et 0x00001D20. Retour Thumb immédiat. */
void rompatch_rappel_vide(void)
{
}

/* 0x00001816. Les six écritures sont en RAM et les cibles restent symboliques
   pour l'hôte. La routine ne les appelle pas. */
void rompatch_renseigner_table_1816(RomPatchEcrireMot ecrire, void *memoire)
{
    static const struct EntreeRappel table[] = {
        {0x00201058, 0x00204085},
        {0x00201044, 0x00203FE5},
        {0x00200568, 0x00203FAB},
        {0x00200548, 0x00203F5F},
        {0x0020054C, 0x00203F15},
        {0x00200FE0, 0x00203EFD},
    };
    renseigner_table(table, sizeof table / sizeof table[0], ecrire, memoire);
}

/* 0x00001862. L'image fournie donne le pointeur RAM et son emplacement. */
void rompatch_renseigner_rappel_1862(RomPatchEcrireMot ecrire, void *memoire)
{
    ecrire(memoire, 0x00201100, 0x002041A5);
}

/* 0x00001D22. Le deuxième emplacement à un seul pointeur est indépendant. */
void rompatch_renseigner_rappel_1d22(RomPatchEcrireMot ecrire, void *memoire)
{
    ecrire(memoire, 0x002012C4, 0x00203899);
}

/* 0x00001A60. Le bit 2 de l'octet à 0x0020674C sélectionne deux écritures. */
void rompatch_renseigner_table_1a60(uint8_t options, RomPatchEcrireMot ecrire, void *memoire)
{
    static const struct EntreeRappel avant_option[] = {
        {0x002068FC, 0x00203A27},
        {0x002068F8, 0x00001991},
        {0x002004EC, 0x00203A15},
        {0x0020120C, 0x00203A07},
        {0x00200F70, 0x00001875},
        {0x00201200, 0x00203959},
        {0x002013C4, 0x0000189F},
        {0x002013A8, 0x00204B87},
        {0x00201228, 0x00204BE3},
        {0x002012E4, 0x000018CD},
        {0x002012F8, 0x0000196F},
        {0x002012F0, 0x00204C0F},
        {0x002012F4, 0x00204C23},
        {0x00201318, 0x00204C05},
        {0x0020011C, 0x00204F93},
        {0x002004F4, 0x00204C31},
    };
    static const struct EntreeRappel apres_option[] = {
        {0x00201258, 0x00204551},
        {0x00200AD4, 0x002043B7},
        {0x00200978, 0x0020559B},
        {0x0020077C, 0x0020551B},
        {0x00200118, 0x00205643},
        {0x00201210, 0x00205957},
        {0x00200528, 0x002056FD},
        {0x00200144, 0x002059B3},
        {0x002029C0, 0x002059FB},
        {0x002029CC, 0x00205B81},
        {0x002004E4, 0x002044FF},
        {0x00200A98, 0x00205CD1},
        {0x00200ACC, 0x00205F23},
    };
    renseigner_table(avant_option, sizeof avant_option / sizeof avant_option[0], ecrire, memoire);
    if (options & 4u) {
        ecrire(memoire, 0x002004F0, 0x0020527D);
        ecrire(memoire, 0x00200124, 0x0020527D);
    }
    renseigner_table(apres_option, sizeof apres_option / sizeof apres_option[0], ecrire, memoire);
}

/* 0x00001FB8. Onze pointeurs, dont trois vers les rappels déjà relus. */
void rompatch_renseigner_rappels_octets(RomPatchEcrireMot ecrire, void *memoire)
{
    static const struct EntreeRappel table[] = {
        {0x0020097C, 0x0021BB65},
        {0x002009C0, 0x00001E21},
        {0x002005F4, 0x0021BDCF},
        {0x002009C8, 0x00001E75},
        {0x002009D0, 0x00001F11},
        {0x002009B0, 0x00001EDF},
        {0x002009BC, 0x00001F4B},
        {0x00200954, 0x00001E37},
        {0x00200958, 0x0021BD45},
        {0x00201E0C, 0x0021BDC7},
        {0x002009B4, 0x00001EB7},
    };
    renseigner_table(table, sizeof table / sizeof table[0], ecrire, memoire);
}

/* 0x000024CE. Les quatre cibles se trouvent dans la même plage lisible. */
void rompatch_renseigner_table_24ce(RomPatchEcrireMot ecrire, void *memoire)
{
    static const struct EntreeRappel table[] = {
        {0x00201398, 0x000023F1},
        {0x0020139C, 0x0000245B},
        {0x002013A4, 0x000022F9},
        {0x00201394, 0x000024A5},
    };
    renseigner_table(table, sizeof table / sizeof table[0], ecrire, memoire);
}
