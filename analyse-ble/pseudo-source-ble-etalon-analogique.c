#include <stdbool.h>
#include <stdint.h>
#include <string.h>

enum {
    ETALON_QUADRATIQUE_1 = 0x22,
    ETALON_QUADRATIQUE_2 = 0x2E,
    ETALON_CENTRE_3 = 0x3A,
    ETALON_CENTRE_4 = 0x46
};

static uint16_t lire16(const uint8_t *octets)
{
    return octets[0] | (uint16_t)octets[1] << 8;
}

static uint32_t lire32(const uint8_t *octets)
{
    return lire16(octets) | (uint32_t)lire16(octets + 2) << 16;
}

static int32_t signe16(uint16_t valeur)
{
    return (int32_t)(valeur ^ UINT16_C(0x8000)) - INT32_C(0x8000);
}

static int64_t signe32(uint32_t valeur)
{
    return (int64_t)(valeur ^ UINT32_C(0x80000000)) - INT64_C(0x80000000);
}

static void ecrire16(uint8_t *octets, uint16_t valeur)
{
    octets[0] = (uint8_t)valeur;
    octets[1] = (uint8_t)(valeur >> 8);
}

static void ecrire32(uint8_t *octets, uint32_t valeur)
{
    ecrire16(octets, (uint16_t)valeur);
    ecrire16(octets + 2, (uint16_t)(valeur >> 16));
}

static void poser_lineaire(uint8_t *coefficient, uint32_t mots24)
{
    const uint8_t signe = (uint8_t)(mots24 >> 23);
    coefficient[10] = signe;
    ecrire32(coefficient + 4, signe ? mots24 | UINT32_C(0xFF000000) : mots24);
}

/* 0x0080FA5C. Lecture d'un demi-mot dans le tableau de résultats ADC.
   Le pointeur fourni au modèle vise le premier mot du tableau. */
uint16_t ble_adc_lire_demi_mot(const uint32_t *resultats, uint32_t indice)
{
    return (uint16_t)(resultats[indice >> 1] >> ((indice & 1u) * 16));
}

/* 0x00827DA4. Sept octets de coefficients s'étendent en un bloc de douze. */
void ble_etalon_decoder(uint8_t *coefficient, const uint8_t *source)
{
    ecrire16(coefficient, lire16(source));
    poser_lineaire(coefficient, lire16(source + 2) | (uint32_t)source[4] << 16);
    ecrire16(coefficient + 8, lire16(source + 5));
}

/* 0x00827DE2. Les multiplications entières ont lieu avant conversion en float.
   Compiler sans contraction flottante pour garder les arrondis intermédiaires. */
float ble_etalon_polynome(const uint8_t *coefficient, int32_t entree)
{
    const uint32_t x = (uint32_t)entree;
    const float carre = (float)signe32(x * x);
    const float produit = (float)signe32(x * lire32(coefficient + 4));
    const float quadratique = (carre / 100000000.0f) * (float)signe16(lire16(coefficient));
    const float lineaire = produit / 100000.0f;
    const float constante = (float)signe16(lire16(coefficient + 8)) / 10.0f;
    const float somme = lineaire + quadratique;

    return constante + somme;
}

static bool absent(const uint8_t *coefficient)
{
    return lire16(coefficient) == UINT16_MAX && lire32(coefficient + 4) == UINT32_MAX
           && lire16(coefficient + 8) == UINT16_MAX;
}

static void extrapoler(uint8_t *destination, const uint8_t *source)
{
    const float facteur = 0x1.e66666p+1f;
    const int32_t quadratique = (int32_t)((float)signe16(lire16(source)) / facteur);
    const int32_t lineaire = (int32_t)((float)signe32(lire32(source + 4)) / facteur);
    const int32_t constante = (int32_t)((float)signe16(lire16(source + 8)) / facteur);

    ecrire16(destination, (uint16_t)quadratique);
    ecrire32(destination + 4, (uint32_t)lineaire);
    ecrire16(destination + 8, (uint16_t)constante);
}

/* 0x00827E38. La source représente la copie lue par le firmware.
   La zone de travail est précédée du demi-mot associé à l'étalonnage. */
uint32_t ble_etalon_preparer(uint8_t *memoire, uint8_t *statut, const uint8_t *source)
{
    uint8_t *const bloc = memoire + 2;
    memcpy(bloc + 1, source, 31);
    bloc[0] = 0x55;
    bloc[0x20] = 0xAA;
    const uint8_t champ_bas = bloc[0x1D];
    const uint8_t champ_haut = bloc[0x1E];
    const uint8_t marque = bloc[0x1F];
    uint8_t format;

    if (champ_bas == 0xFF && champ_haut == 0xFF && marque == 0xFF) {
        format = 0xFD;
    } else if (champ_bas == 0xFF && champ_haut == 0 && marque == 0xFF) {
        format = 0xFE;
    } else if (champ_bas == 0xFF && champ_haut == 0xFF && marque == 0
               && lire32(bloc + 0x17) == UINT32_MAX) {
        format = 0xFF;
    } else {
        if (marque == 0xFF || marque == 'Z')
            return 0;
        if (bloc[1] == 0xFF && bloc[8] == 0xFF && bloc[0xF] == 0xFF && bloc[0x16] == 0xFF)
            return 0;
        format = marque;
    }

    *statut = format;
    uint8_t *const premier = bloc + ETALON_QUADRATIQUE_1;
    uint8_t *const second = bloc + ETALON_QUADRATIQUE_2;
    switch (format) {
    case 0xFE:
        ecrire16(second, (uint16_t)(bloc[9] << 8) | bloc[10]);
        poser_lineaire(second, (uint32_t)bloc[0xB] << 16 | bloc[0xD]
                               | (uint32_t)bloc[0xC] << 8);
        ecrire16(second + 8, (uint16_t)(bloc[0xE] << 8) | bloc[0xF]);
        return 1;
    case 0xFF:
        ble_etalon_decoder(second, bloc + 8);
        return 1;
    case 0:
    case 1:
        ble_etalon_decoder(premier, bloc + 1);
        ble_etalon_decoder(second, bloc + 8);
        if (!absent(premier) && absent(second))
            extrapoler(second, premier);
        ble_etalon_decoder(bloc + ETALON_CENTRE_3, bloc + 0xF);
        ble_etalon_decoder(bloc + ETALON_CENTRE_4, bloc + 0x16);
        ecrire16(memoire, lire16(bloc + 0x1D));
        return 1;
    default:
        *statut = 'Z';
        return 0;
    }
}

/* 0x00828004. Tests de disponibilité et choix du jeu de coefficients. */
float ble_etalon_convertir(const uint8_t *bloc, uint8_t statut, uint32_t voie,
                           int32_t acquisition, uint8_t *diagnostic)
{
    static const uint8_t coefficients[] = {
        ETALON_QUADRATIQUE_1, ETALON_QUADRATIQUE_2, ETALON_CENTRE_3, ETALON_CENTRE_4
    };

    *diagnostic = 0;
    if (voie - 1 >= 4 || acquisition < 0 || acquisition >= 4096) {
        *diagnostic = 0xFF;
        return 0.0f;
    }
    if (bloc[0] != 0x55 && bloc[0x20] != 0xAA) {
        *diagnostic = 0xFE;
        return 0.0f;
    }
    if (statut != 1) {
        *diagnostic = 0xFC;
        return 0.0f;
    }

    const bool entree_centree = voie > 2;
    const int32_t entree = entree_centree ? acquisition - 2048 : acquisition;
    const float resultat = ble_etalon_polynome(bloc + coefficients[voie - 1], entree);
    return entree_centree || resultat >= 0.0f ? resultat : 0.0f;
}

/* 0x0080FB10. Le diagnostic non nul est prioritaire sur le résultat converti. */
int32_t ble_etalon_convertir_entier(const uint8_t *bloc, uint8_t statut, int32_t acquisition,
                                    uint32_t voie)
{
    uint8_t diagnostic;
    const float valeur = ble_etalon_convertir(bloc, statut, voie, acquisition, &diagnostic);
    if (diagnostic != 0)
        return (int32_t)diagnostic - 256;
    return signe16((uint16_t)(int32_t)valeur);
}

/* 0x0082809A. Consultation du demi-mot associé à l'étalonnage. */
uint16_t ble_etalon_lire_demi_mot(const uint8_t *memoire, uint8_t statut)
{
    return statut == 1 ? lire16(memoire) : 0;
}

/* 0x0081597E. L'échelle est appliquée avant la troncature du résultat à 16 bits. */
uint16_t ble_mesure_echelonnee(uint16_t valeur, uint8_t qualifiee)
{
    return qualifiee == 1 ? (uint16_t)((uint32_t)valeur * 653 / 33) : 0;
}
