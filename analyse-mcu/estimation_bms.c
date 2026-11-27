#include <stddef.h>
#include <stdint.h>

static int32_t signed_word(uint32_t word)
{
    return word <= INT32_MAX ? (int32_t)word : -(int32_t)(UINT32_MAX - word) - 1;
}

static int32_t signed_half(uint32_t word)
{
    const uint16_t half = (uint16_t)word;
    return half <= INT16_MAX ? (int32_t)half : (int32_t)half - 65536;
}

static int32_t limit_half(int32_t value)
{
    if (value > INT16_MAX)
        return INT16_MAX;
    if (value < INT16_MIN)
        return INT16_MIN;
    return value;
}

/* 0x08010408. Les paramètres de 32 bits conservent les comparaisons de
   l'ABI native. La valeur précédente est ramenée à un demi-mot signé
   pour le calcul, et la sortie est toujours bornée à [0, 10000]. */
void bms_lisser_estimation(int32_t actuelle, int32_t cible, int32_t contribution,
                           int32_t courant, uint32_t coefficient,
                           uint16_t *estimation, uint8_t *compteur)
{
    const int32_t precedente = signed_half((uint32_t)actuelle);
    int32_t resultat;
    if (courant > 0 && actuelle < cible) {
        const int32_t ecart = signed_half((uint32_t)cible - (uint32_t)precedente);
        const uint32_t facteur = courant < 20 || ecart < 9 ? 1 : ecart < 50 ? 2 : 5;
        const int32_t correction = limit_half(signed_word((uint32_t)contribution * facteur));
        const int32_t proposition = limit_half(precedente + correction);
        resultat = signed_half((uint32_t)(proposition < cible ? proposition : cible));
        if (precedente > 9940)
            resultat = precedente;
        else if (resultat > 9940)
            resultat = 9940;
    } else if (courant < 0 && actuelle > cible) {
        int32_t ecart = signed_half((uint32_t)precedente - (uint32_t)cible);
        if (ecart < 0)
            ecart = limit_half(-ecart);
        int32_t facteur = 1;
        if (courant <= -20 && ecart >= 9)
            facteur = ecart < 200 ? 2 : ecart < 400 ? 3 : 7;
        const int32_t minimum = signed_half(coefficient / 10);
        if (facteur < minimum)
            facteur = minimum;
        const uint32_t ajout = (uint32_t)contribution * (uint16_t)facteur;
        const int32_t proposition = signed_half((uint32_t)precedente + ajout);
        const uint16_t borne = (uint16_t)(proposition > cible ? proposition : cible);
        resultat = actuelle >= 100 && borne < 100 ? 100 : signed_half(borne);
    } else {
        const uint32_t magnitude = contribution < 0 ? 0u - (uint32_t)contribution
                                                     : (uint32_t)contribution;
        const uint8_t avance = (uint8_t)(*compteur + (signed_half(magnitude) > 0));
        const uint32_t ajout = avance % 3 == 0 ? (uint32_t)contribution : 0;
        resultat = limit_half(signed_word((uint32_t)precedente + ajout));
        if (precedente >= 100 && resultat < 100)
            resultat = 100;
        else if (precedente > 9940)
            resultat = precedente;
        else if (resultat > 9940)
            resultat = 9940;
        *compteur = avance;
    }
    if (resultat < 0)
        resultat = 0;
    if (resultat > 10000)
        resultat = 10000;
    *estimation = (uint16_t)resultat;
}

/* 0x08019306 et 0x0801936A. La grille est strictement croissante et
   comporte au moins un intervalle. Le format retenu pour le wrapper
   élargit les deux axes de demi-mots en mots signés. */
uint32_t bms_localiser_axe(int32_t valeur, const int32_t *axe, uint32_t intervalles,
                         uint32_t *fraction)
{
    if (valeur <= axe[0]) {
        *fraction = 0;
        return 0;
    }
    if (valeur >= axe[intervalles]) {
        *fraction = 65536;
        return intervalles - 1;
    }

    uint32_t gauche = 0;
    uint32_t droite = intervalles;
    while (droite - gauche > 1) {
        const uint32_t milieu = gauche + (droite - gauche) / 2;
        if (axe[milieu] > valeur)
            droite = milieu;
        else
            gauche = milieu;
    }
    const uint32_t distance = (uint32_t)valeur - (uint32_t)axe[gauche];
    const uint32_t intervalle = (uint32_t)axe[droite] - (uint32_t)axe[gauche];
    *fraction = (uint32_t)(((uint64_t)distance << 16) / intervalle);
    return gauche;
}

static uint16_t interpolation_q16(uint16_t gauche, uint16_t droite, uint32_t fraction)
{
    if (droite < gauche)
        return (uint16_t)(gauche - (((uint32_t)(gauche - droite) * fraction) >> 16));
    return (uint16_t)(gauche + (((uint32_t)(droite - gauche) * fraction) >> 16));
}

/* 0x08018588. Les huit sommets sont agrégés sur x, y puis z, avec
   troncature à chaque interpolation et conservation du mot bas du produit. */
uint16_t bms_interpoler_table_3d(const uint16_t *table, const uint32_t origine[3],
                                const uint32_t fractions[3], const uint32_t pas[3])
{
    const size_t coin = (size_t)origine[0] + (size_t)origine[1] * pas[1]
                        + (size_t)origine[2] * pas[2];
    uint16_t plans[2];
    for (unsigned z = 0; z < 2; ++z) {
        const size_t z_base = coin + (size_t)z * pas[2];
        const size_t rangee_suivante = z_base + pas[1];
        const uint16_t bas = interpolation_q16(table[z_base], table[z_base + 1], fractions[0]);
        const uint16_t haut = interpolation_q16(table[rangee_suivante], table[rangee_suivante + 1],
                                                fractions[0]);
        plans[z] = interpolation_q16(bas, haut, fractions[1]);
    }
    return interpolation_q16(plans[0], plans[1], fractions[2]);
}

/* 0x080102FC. La matrice contient 27 × 4 × 5 demi-mots du binaire. */
uint16_t bms_reference_cellule_3d(int32_t estimation, int32_t courant, int32_t temperature,
                                 const uint16_t table[540])
{
    static const int32_t axe_estimation[] = {
        0, 100, 200, 300, 400, 500, 600, 700, 800, 900,
        1000, 1100, 1200, 1300, 1400, 1500, 1600, 1700, 1800, 1900,
        2000, 2100, 2200, 2300, 2400, 2500, 3000
    };
    static const int32_t axe_courant[] = {750, 1500, 2250, 3000};
    static const int32_t axe_temperature[] = {-10, 0, 10, 25, 40};
    static const uint32_t pas[] = {1, 27, 108};
    const int32_t courant_absolu = courant < 0 ? signed_word(0u - (uint32_t)courant) : courant;
    uint32_t fractions[3];
    uint32_t origine[3];
    origine[0] = bms_localiser_axe(estimation, axe_estimation, 26, &fractions[0]);
    origine[1] = bms_localiser_axe(courant_absolu, axe_courant, 3, &fractions[1]);
    origine[2] = bms_localiser_axe(temperature, axe_temperature, 4, &fractions[2]);
    return bms_interpoler_table_3d(table, origine, fractions, pas);
}
