#include <stdint.h>

struct RomPatchSauvegarde {
    uint32_t r4;
    uint32_t r5;
    uint32_t retour_thumb;
};

struct RomPatchArguments {
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
};

struct RomPatchRegistres {
    struct RomPatchArguments arguments;
    uint32_t r4;
    uint32_t r5;
};

typedef void (*RomPatchRappelContexte)(struct RomPatchSauvegarde *sauvegarde,
                                     struct RomPatchArguments *arguments);

/* Entrées 0x0021800C, 0x00218038, 0x00218064, 0x00218090, 0x002180BC, 0x002180E8.
   voie désigne l'une des six entrées, de 0 à 5. Chaque entrée a sa propre sauvegarde
   et son propre pointeur de rappel. Les mots sont représentés dans la VM de l'analyse. */
void rompatch_relayer_contexte(unsigned voie, struct RomPatchSauvegarde *sauvegardes,
                              struct RomPatchRegistres *registres, uint32_t retour_thumb,
                              const RomPatchRappelContexte *rappels)
{
    struct RomPatchSauvegarde *const sauvegarde = &sauvegardes[voie];
    *sauvegarde = (struct RomPatchSauvegarde){registres->r4, registres->r5, retour_thumb};

    const RomPatchRappelContexte rappel = rappels[voie];
    if (rappel)
        rappel(sauvegarde, &registres->arguments);

    registres->arguments.r2 = 0x20201F20u + 0x10u * voie;
    registres->arguments.r3 = sauvegarde->retour_thumb;
    registres->r4 = sauvegarde->r4;
    registres->r5 = sauvegarde->r5;
}
