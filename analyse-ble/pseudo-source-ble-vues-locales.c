#include <stdint.h>

/* La table de 21 emplacements est commune avec le rendu du pilote. */
typedef struct {
    uint8_t segments;
    uint8_t etat;
    uint8_t limite_cycles;
    uint8_t cycles_ecoules;
    uint8_t duree_visible;
    uint8_t duree_masquee;
    uint16_t compteur;
} IndicateurTableauBord;

void ble_selectionner_groupe_afficheur(IndicateurTableauBord indicateurs[21], uint32_t groupe);
void ble_programmer_indicateur(IndicateurTableauBord indicateurs[21], uint32_t index,
                              uint8_t etat, uint8_t cycles, uint8_t visible, uint8_t masque);
uint8_t ble_animer_jauge_charge(unsigned classe, uint16_t compteurs[5]);
void ble_afficheur_deux_chiffres(uint8_t *vue, const uint8_t *table,
                                uint16_t mesure, uint32_t facteur_unitaire);

/* 0x0081394E. Une transition d'unité programme une présentation temporaire. */
void ble_afficheur_transition_unite(IndicateurTableauBord indicateurs[21],
                                   uint8_t *memorisee, uint8_t nouvelle)
{
    if (*memorisee == nouvelle)
        return;
    *memorisee = nouvelle;
    const unsigned index = nouvelle == 0 ? 19 : 18;
    indicateurs[nouvelle == 0 ? 18 : 19].etat = 0;
    ble_programmer_indicateur(indicateurs, index, 2, 1, 100, 0);
}

/* 0x00813984. Initialisation de la vue ordinaire et préparation des glyphes. */
void ble_afficheur_vue_ordinaire(IndicateurTableauBord indicateurs[21], uint8_t *vue,
                                const uint8_t unites[2], uint8_t variante, uint8_t animation,
                                uint8_t contexte, uint16_t mesure, const uint8_t *glyphes)
{
    if (*vue != 2) {
        ble_selectionner_groupe_afficheur(indicateurs, 0);
        indicateurs[7].etat = 0;
        indicateurs[15].etat = 0;
        indicateurs[20].etat = 0;
        indicateurs[16].etat = 0;
        indicateurs[17].etat = 0;
        indicateurs[11].etat = 0;
        if (animation != 0)
            ble_programmer_indicateur(indicateurs, 6, 2, 0, 15, 20);
        *vue = 2;
    }
    indicateurs[12].etat = contexte == 0;
    ble_afficheur_deux_chiffres((uint8_t *)indicateurs, glyphes, mesure, unites[variante == 4]);
}

/* 0x00813E3E. Les chiffres et l'icône de batterie sont préparés en RAM. */
void ble_afficheur_vue_charge(IndicateurTableauBord indicateurs[21], uint8_t *vue,
                             uint8_t memorisees[2], const uint8_t unites[2], uint8_t variante,
                             uint8_t niveau, const uint8_t *glyphes, uint8_t centaine,
                             uint16_t compteurs[5], uint8_t *animation)
{
    if (*vue != 7) {
        *vue = 7;
        ble_selectionner_groupe_afficheur(indicateurs, 3);
        indicateurs[7].etat = 0;
        indicateurs[13].etat = 1;
        indicateurs[14].etat = 1;
        indicateurs[15].etat = 1;
        indicateurs[20].etat = 1;
        indicateurs[20].segments = 0x80;
        memorisees[0] = unites[0];
        memorisees[1] = unites[1];
    }
    const unsigned valeur = niveau >= 100 ? 100 : niveau;
    indicateurs[13].segments = glyphes[valeur % 10];
    indicateurs[14].segments = glyphes[(valeur / 10) % 10];
    indicateurs[15].segments = valeur == 100 ? centaine : 0;
    indicateurs[18].segments = 0x80;
    indicateurs[19].segments = 0x80;
    indicateurs[4].segments = ble_animer_jauge_charge(valeur / 20, compteurs);

    if (*animation != 0) {
        *animation = 0;
        ble_programmer_indicateur(indicateurs, 12, 2, 1, 100, 0);
    }
    const unsigned choix = variante == 4;
    ble_afficheur_transition_unite(indicateurs, &memorisees[choix], unites[choix]);
}

/* 0x00813F72. Vue locale au glyphe fixe et aux deux unités mémorisées. */
void ble_afficheur_vue_temporaire(IndicateurTableauBord indicateurs[21], uint8_t *vue,
                                 uint8_t memorisees[2], const uint8_t unites[2],
                                 uint8_t variante, uint8_t glyphe)
{
    if (*vue != 6) {
        *vue = 6;
        ble_selectionner_groupe_afficheur(indicateurs, 3);
        indicateurs[7].etat = 0;
        indicateurs[14].etat = 1;
        indicateurs[14].segments = glyphe;
        memorisees[0] = unites[0];
        memorisees[1] = unites[1];
    }
    indicateurs[18].segments = 0x80;
    indicateurs[19].segments = 0x80;
    const unsigned choix = variante == 4;
    ble_afficheur_transition_unite(indicateurs, &memorisees[choix], unites[choix]);
}
