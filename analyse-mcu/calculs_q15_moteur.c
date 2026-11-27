#include <stdint.h>

static uint32_t former_paire(int32_t bas, int32_t haut)
{
    return (uint32_t)(uint16_t)bas | ((uint32_t)(uint16_t)haut << 16);
}

static int32_t lire_demi_signe(uint32_t mot)
{
    return (int32_t)((mot & UINT32_C(0xFFFF)) ^ UINT32_C(0x8000)) - 32768;
}

/* 0x4B90. La table couvre un quart de tour et contient 256 demi-mots. */
uint32_t moteur_coefficients_q15(const uint16_t table[256], uint32_t phase)
{
    const unsigned indice = (phase >> 6) & 255u;
    const unsigned quadrant = (phase >> 14) & 3u;
    const int32_t direct = table[indice];
    const int32_t inverse = table[255u - indice];

    switch (quadrant) {
    case 0:
        return former_paire(-inverse, -direct);
    case 1:
        return former_paire(direct, -inverse);
    case 2:
        return former_paire(inverse, direct);
    default:
        return former_paire(-direct, inverse);
    }
}

/* 0x3F98. Les produits signés sont ramenés individuellement en Q15. */
uint32_t moteur_appliquer_coefficients_q15(uint32_t paire, uint32_t coefficients)
{
    const int32_t x = lire_demi_signe(paire);
    const int32_t y = lire_demi_signe(paire >> 16);
    const int32_t a = lire_demi_signe(coefficients);
    const int32_t b = lire_demi_signe(coefficients >> 16);
    const int32_t bas = (a * y) / 32768 - (b * x) / 32768;
    const int32_t haut = (a * x) / 32768 + (b * y) / 32768;
    return former_paire(bas, haut);
}

/* 0x3F2C. Les coefficients sont publiés en RAM avant le calcul.
   Le même mot est visible dans les deux registres de sortie Thumb. */
uint64_t moteur_preparer_appliquer_q15(uint32_t paire, uint32_t phase,
                                      const uint16_t table[256], uint32_t *coefficients)
{
    *coefficients = moteur_coefficients_q15(table, phase);
    const uint32_t sortie = moteur_appliquer_coefficients_q15(paire, *coefficients);
    return ((uint64_t)sortie << 32) | sortie;
}

/* 0x3FF4. La division logicielle donne tous les bits à un pour un diviseur nul. */
int32_t moteur_quotient_reduit(int32_t diviseur, uint32_t actif, uint16_t *memoire)
{
    int32_t quotient = 0;
    if (actif != 0)
        quotient = diviseur == 0 ? -1 : 48000 / diviseur;
    *memoire = (uint16_t)quotient;
    return lire_demi_signe(*memoire);
}
