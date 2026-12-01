#include <stdbool.h>
#include <stdint.h>

enum { TAILLE_EMPLACEMENT = 150 };

typedef struct {
    uint64_t horodatage;
    uint64_t espacement;
    uint64_t temporisation_alternative;
    uint8_t index_lecture;
    uint8_t index_ecriture;
    uint8_t position;
    uint8_t longueur_lue;
} FileTelemetrieMoteur;

/* 0x5940 et 0x796C. Les deux façades déposent le mot entier. */
void moteur_relais_voie_29(uint32_t *sortie_simulee, uint32_t mot)
{
    *sortie_simulee = mot;
}

void moteur_relais_voie_30(uint32_t *sortie_simulee, uint32_t mot)
{
    *sortie_simulee = mot;
}

/* 0x5D80. Les emplacements contiennent leur longueur au premier octet
   et les données immédiatement après. Le modèle prend l’instant et
   l’état de disponibilité du banc à la place des lectures matérielles. */
bool moteur_avancer_file_29(FileTelemetrieMoteur *file, const uint8_t *blocs,
                            uint64_t instant, bool sortie_occupee, uint32_t *sortie)
{
    if (file->index_lecture == file->index_ecriture || instant - file->horodatage <= 432)
        return false;

    const uint8_t *bloc = blocs + file->index_lecture * TAILLE_EMPLACEMENT;
    file->longueur_lue = bloc[0];
    if (file->position > file->longueur_lue) {
        file->position = 1;
        file->espacement = 11;
        file->horodatage = instant;
        file->index_lecture = (uint8_t)(file->index_lecture + 1);
        if (file->index_lecture >= 3)
            file->index_lecture = 0;
        return false;
    }

    if (file->espacement <= 8) {
        ++file->espacement;
        return false;
    }
    if (sortie_occupee)
        return false;
    moteur_relais_voie_29(sortie, bloc[file->position]);
    ++file->position;
    file->espacement = 0;
    return true;
}

/* 0x7E64. Le mode choisit la base de temps. La fin de bloc remet
   l’espacement à zéro après avoir reçu la valeur temporaire 11. */
bool moteur_avancer_file_30(FileTelemetrieMoteur *file, const uint8_t *blocs,
                            uint64_t instant, uint8_t base_de_temps,
                            bool sortie_occupee, uint32_t *sortie)
{
    if (file->index_lecture == file->index_ecriture)
        return false;
    if (base_de_temps == 0) {
        if (instant - file->horodatage <= 432)
            return false;
    } else if (base_de_temps == 1) {
        if (file->temporisation_alternative <= 80)
            return false;
    } else {
        return false;
    }

    const uint8_t *bloc = blocs + file->index_lecture * TAILLE_EMPLACEMENT;
    file->longueur_lue = bloc[0];
    if (file->position > file->longueur_lue) {
        file->position = 1;
        file->espacement = 0;
        if (base_de_temps == 0)
            file->horodatage = instant;
        else
            file->temporisation_alternative = 0;
        file->index_lecture = (uint8_t)(file->index_lecture + 1);
        if (file->index_lecture >= 8)
            file->index_lecture = 0;
        return false;
    }

    if (file->espacement <= 8) {
        ++file->espacement;
        return false;
    }
    if (sortie_occupee)
        return false;
    moteur_relais_voie_30(sortie, bloc[file->position]);
    ++file->position;
    file->espacement = 0;
    return true;
}
