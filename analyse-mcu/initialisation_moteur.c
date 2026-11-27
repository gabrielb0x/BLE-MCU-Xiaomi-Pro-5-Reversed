#include "initialisation_moteur.h"

#include <string.h>

/* Le parcours à 0x09A8 passe à Thumb avant d'appeler chaque routine. */
const DescripteurRam descripteurs_secondaires[2] = {
    {0x0000AB34, 0x20000000, 0x0838, 0x000009CC},
    {0x0000AE90, 0x20000838, 0x1370, 0x000083D4},
};

/*
 * 0x09CC. Chaque enregistrement contient des littéraux puis des zéros ou
 * une copie depuis la sortie déjà produite. La copie avance octet par octet,
 * y compris lorsque la source et la destination se chevauchent.
 * Les bornes et la longueur consommée appartiennent au modèle hors cible.
 */
bool decomprimer_initialisation_ram(const uint8_t *compacte, size_t taille_compacte,
                                    uint8_t *ram, size_t taille_ram,
                                    size_t *taille_consommee)
{
    size_t entree = 0;
    size_t sortie = 0;

    while (sortie < taille_ram) {
        if (entree == taille_compacte) {
            return false;
        }
        const uint8_t tag = compacte[entree++];
        size_t litteraux_codes = tag & 7u;
        size_t repetitions = tag >> 4;

        if (litteraux_codes == 0) {
            if (entree == taille_compacte) {
                return false;
            }
            litteraux_codes = compacte[entree++];
            if (litteraux_codes == 0) {
                return false;
            }
        }
        if (repetitions == 0) {
            if (entree == taille_compacte) {
                return false;
            }
            repetitions = compacte[entree++];
        }

        const size_t litteraux = litteraux_codes - 1;
        if (litteraux > taille_compacte - entree || litteraux > taille_ram - sortie) {
            return false;
        }
        memcpy(ram + sortie, compacte + entree, litteraux);
        entree += litteraux;
        sortie += litteraux;

        if (tag & 8u) {
            if (entree == taille_compacte) {
                return false;
            }
            const size_t distance = compacte[entree++];
            repetitions += 2;
            if (distance == 0 || distance > sortie || repetitions > taille_ram - sortie) {
                return false;
            }
            for (size_t i = 0; i < repetitions; ++i, ++sortie) {
                ram[sortie] = ram[sortie - distance];
            }
        } else {
            if (repetitions > taille_ram - sortie) {
                return false;
            }
            memset(ram + sortie, 0, repetitions);
            sortie += repetitions;
        }
    }

    *taille_consommee = entree;
    return true;
}

/* 0x09A8. Effets des deux rappels sur un tampon représentant la RAM. */
bool preparer_ram_secondaire(const uint8_t *image, size_t taille_image,
                            uint8_t *ram, size_t taille_ram, size_t *octets_consommes)
{
    const DescripteurRam *compacte = &descripteurs_secondaires[0];
    const DescripteurRam *zero = &descripteurs_secondaires[1];
    const size_t debut_zero = zero->adresse_ram - compacte->adresse_ram;

    if (compacte->adresse_source >= taille_image ||
        taille_ram < debut_zero + zero->taille) {
        return false;
    }
    if (!decomprimer_initialisation_ram(image + compacte->adresse_source,
                                        taille_image - compacte->adresse_source,
                                        ram, compacte->taille, octets_consommes)) {
        return false;
    }
    memset(ram + debut_zero, 0, zero->taille);
    return true;
}

static uint8_t compter_jours_du_mois(uint8_t mois, uint16_t annee)
{
    if (mois == 2) {
        const bool bissextile = annee % 4 == 0 && (annee % 100 != 0 || annee % 400 == 0);
        return bissextile ? 29 : 28;
    }
    return mois == 4 || mois == 6 || mois == 9 || mois == 11 ? 30 : 31;
}

void actualiser_horloge_secondaire(HorlogeLogicielle *horloge)
{
    if (horloge->ticks < 1000) {
        return;
    }
    horloge->ticks = 0;
    if (++horloge->secondes < 60) {
        return;
    }
    horloge->secondes = 0;
    if (++horloge->minutes < 60) {
        return;
    }
    horloge->minutes = 0;

    const bool mode_24_heures = horloge->mode_24_heures == 1;
    if (++horloge->heures < (mode_24_heures ? 24 : 12)) {
        return;
    }
    horloge->heures = 0;
    if (!mode_24_heures) {
        horloge->demi_journee = (horloge->demi_journee + 1u) & 1u;
    }
    if (mode_24_heures || horloge->demi_journee == 0) {
        ++horloge->jour;
        if (++horloge->jour_semaine > 7) {
            horloge->jour_semaine = 1;
        }
    }
    if (horloge->jour > compter_jours_du_mois(horloge->mois, horloge->annee)) {
        horloge->jour = 1;
        ++horloge->mois;
    }
    if (horloge->mois >= 13) {
        horloge->mois = 1;
        ++horloge->annee;
    }
}
