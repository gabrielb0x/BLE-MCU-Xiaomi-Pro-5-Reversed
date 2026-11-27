#ifndef PRO5_INITIALISATION_MOTEUR_H
#define PRO5_INITIALISATION_MOTEUR_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Amorçage et initialisation RAM (0x09A8, 0x09CC, 0x83D4). */

typedef struct {
    uint32_t adresse_source;
    uint32_t adresse_ram;
    uint32_t taille;
    uint32_t adresse_routine;
} DescripteurRam;

extern const DescripteurRam descripteurs_secondaires[2];

bool decomprimer_initialisation_ram(const uint8_t *compacte, size_t taille_compacte,
                                    uint8_t *ram, size_t taille_ram,
                                    size_t *taille_consommee);

bool preparer_ram_secondaire(const uint8_t *image, size_t taille_image,
                            uint8_t *ram, size_t taille_ram, size_t *octets_consommes);

/* Traitement du calendrier et tâches SysTick (0x4758, 0x7FEC). */

typedef struct {
    uint16_t ticks;
    uint8_t secondes;
    uint8_t minutes;
    uint8_t heures;
    uint8_t mode_24_heures;
    uint8_t demi_journee;
    uint8_t jour;
    uint8_t jour_semaine;
    uint8_t mois;
    uint16_t annee;
} HorlogeLogicielle;

void actualiser_horloge_secondaire(HorlogeLogicielle *horloge);

#endif
