#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* 0x080192B8. Le natif décompose le produit en quatre produits de demi-mots
 * et propage les retenues dans le mot haut. */
void bms_produit_deux_mots(uint32_t a, uint32_t b, uint32_t *haut, uint32_t *bas)
{
    const uint64_t produit = (uint64_t)a * b;
    *haut = (uint32_t)(produit >> 32);
    *bas = (uint32_t)produit;
}

/* 0x0801912C. Les deux décalages sur mots suivent les règles du Thumb.
 * Pour un décalage de 0 à 32, c'est le mot bas du produit décalé à droite. */
uint32_t bms_produit_decale(uint32_t a, uint32_t b, uint32_t decalage)
{
    uint32_t haut, bas;
    bms_produit_deux_mots(a, b, &haut, &bas);
    const uint8_t gauche = (uint8_t)(32u - decalage);
    const uint8_t droite = (uint8_t)decalage;
    return (gauche < 32 ? haut << gauche : 0u) | (droite < 32 ? bas >> droite : 0u);
}

/* 0x08019150. La présence d'un mot haut non nul sature le résultat. */
uint32_t bms_produit_sature(uint32_t a, uint32_t b)
{
    const uint64_t produit = (uint64_t)a * b;
    return produit > UINT32_MAX ? UINT32_MAX : (uint32_t)produit;
}

/* 0x080181EA. Le quotient est d'abord entier. Chaque passage ajoute un bit
 * de fraction. Le résultat conserve uniquement son mot bas. */
uint32_t bms_quotient_fractionnaire(uint32_t numerateur, uint32_t denominateur, uint32_t bits)
{
    uint32_t quotient = denominateur ? numerateur / denominateur : 0;
    uint32_t reste = numerateur - quotient * denominateur;
    for (uint32_t i = 0; i < bits; ++i) {
        const bool retenue = (reste >> 31) != 0;
        reste <<= 1;
        quotient <<= 1;
        if (retenue || reste >= denominateur) {
            ++quotient;
            reste -= denominateur;
        }
    }
    return quotient;
}

typedef enum { AXE_I16, AXE_U16, AXE_I32, AXE_U32 } FormatAxe;

typedef struct {
    size_t noeud;
    uint32_t fraction;
} PositionAxe;

static int64_t lire_axe(const void *axe, FormatAxe format, size_t i)
{
    switch (format) {
    case AXE_I16: return ((const int16_t *)axe)[i];
    case AXE_U16: return ((const uint16_t *)axe)[i];
    case AXE_I32: return ((const int32_t *)axe)[i];
    case AXE_U32: return ((const uint32_t *)axe)[i];
    }
    return 0;
}

/* Le tableau contient intervalles + 1 nœuds strictement croissants.
 * La fraction n'est calculée que pour l'interpolation. Une consultation
 * directe choisit le nœud inférieur, y compris le dernier à la borne haute. */
static PositionAxe localiser(const void *axe, FormatAxe format, size_t intervalles,
                             int64_t valeur, unsigned bits)
{
    if (valeur <= lire_axe(axe, format, 0)) {
        return (PositionAxe){0, 0};
    }
    if (valeur >= lire_axe(axe, format, intervalles)) {
        if (bits == 0) {
            return (PositionAxe){intervalles, 0};
        }
        return (PositionAxe){intervalles - 1, UINT32_C(1) << bits};
    }
    size_t bas = 0;
    size_t haut = intervalles;
    while (haut - bas > 1) {
        const size_t milieu = bas + (haut - bas) / 2;
        if (valeur < lire_axe(axe, format, milieu)) {
            haut = milieu;
        } else {
            bas = milieu;
        }
    }
    if (!bits) {
        return (PositionAxe){bas, 0};
    }
    const int64_t gauche = lire_axe(axe, format, bas);
    const uint64_t distance = (uint64_t)(valeur - gauche);
    const uint64_t longueur = (uint64_t)(lire_axe(axe, format, haut) - gauche);
    return (PositionAxe){bas, (uint32_t)((distance << bits) / longueur)};
}

static uint32_t interpoler(uint32_t debut, uint32_t fin, bool descend, uint32_t fraction,
                           unsigned bits)
{
    const uint32_t ecart = descend ? debut - fin : fin - debut;
    const uint32_t part = (uint32_t)(((uint64_t)ecart * fraction) >> bits);
    return descend ? debut - part : debut + part;
}

/* 0x080187B6, axe i16 et ordonnées u8, interpolation Q8. */
uint8_t bms_interpoler_i16_u8(int32_t entree, const int16_t *axe, const uint8_t *ordonnees,
                            uint32_t intervalles)
{
    const PositionAxe p = localiser(axe, AXE_I16, intervalles, entree, 8);
    const uint8_t a = ordonnees[p.noeud], b = ordonnees[p.noeud + 1];
    return (uint8_t)interpoler(a, b, b < a, p.fraction, 8);
}

/* 0x08018880, axe i16 et ordonnées i32, interpolation Q31. */
int32_t bms_interpoler_i16_i32(int32_t entree, const int16_t *axe, const int32_t *ordonnees,
                              uint32_t intervalles)
{
    const PositionAxe p = localiser(axe, AXE_I16, intervalles, entree, 31);
    const int32_t a = ordonnees[p.noeud], b = ordonnees[p.noeud + 1];
    const uint32_t mot = interpoler((uint32_t)a, (uint32_t)b, b < a, p.fraction, 31);
    return mot <= INT32_MAX ? (int32_t)mot : (int32_t)((int64_t)mot - INT64_C(0x100000000));
}

/* 0x08018938, axe i16 et ordonnées u32, interpolation Q31. */
uint32_t bms_interpoler_i16_u32(int32_t entree, const int16_t *axe, const uint32_t *ordonnees,
                              uint32_t intervalles)
{
    const PositionAxe p = localiser(axe, AXE_I16, intervalles, entree, 31);
    const uint32_t a = ordonnees[p.noeud], b = ordonnees[p.noeud + 1];
    return interpoler(a, b, b < a, p.fraction, 31);
}

/* 0x080189F0 et 0x08018B22, axes i32 ou u32 et ordonnées u16. */
uint16_t bms_interpoler_i32_u16(int32_t entree, const int32_t *axe, const uint16_t *ordonnees,
                              uint32_t intervalles)
{
    const PositionAxe p = localiser(axe, AXE_I32, intervalles, entree, 16);
    const uint16_t a = ordonnees[p.noeud], b = ordonnees[p.noeud + 1];
    return (uint16_t)interpoler(a, b, b < a, p.fraction, 16);
}

uint16_t bms_interpoler_u32_u16(uint32_t entree, const uint32_t *axe, const uint16_t *ordonnees,
                              uint32_t intervalles)
{
    const PositionAxe p = localiser(axe, AXE_U32, intervalles, entree, 16);
    const uint16_t a = ordonnees[p.noeud], b = ordonnees[p.noeud + 1];
    return (uint16_t)interpoler(a, b, b < a, p.fraction, 16);
}

static uint32_t interpoler_quatre(uint32_t a, uint32_t b, uint32_t c, uint32_t d,
                                PositionAxe x, PositionAxe y, unsigned bits)
{
    const uint32_t bas = interpoler(a, b, b < a, x.fraction, bits);
    const uint32_t haut = interpoler(c, d, d < c, x.fraction, bits);
    return interpoler(bas, haut, haut < bas, y.fraction, bits);
}

/* 0x08018BD4, deux axes i16 / i32, cellules u16 et interpolation Q16. */
uint16_t bms_grille_i16_i32_u16(int32_t x, int32_t y, const int16_t *axe_x,
                              const int32_t *axe_y, const uint16_t *grille,
                              const uint32_t intervalles[2], uint32_t pas)
{
    const PositionAxe px = localiser(axe_x, AXE_I16, intervalles[0], x, 16);
    const PositionAxe py = localiser(axe_y, AXE_I32, intervalles[1], y, 16);
    const size_t i = py.noeud * pas + px.noeud;
    return (uint16_t)interpoler_quatre(grille[i], grille[i + 1], grille[i + pas],
                                     grille[i + pas + 1], px, py, 16);
}

/* 0x08018D8E, deux axes i32, cellules u8 et interpolation Q8. */
uint8_t bms_grille_i32_i32_u8(int32_t x, int32_t y, const int32_t *axe_x,
                            const int32_t *axe_y, const uint8_t *grille,
                            const uint32_t intervalles[2], uint32_t pas)
{
    const PositionAxe px = localiser(axe_x, AXE_I32, intervalles[0], x, 8);
    const PositionAxe py = localiser(axe_y, AXE_I32, intervalles[1], y, 8);
    const size_t i = py.noeud * pas + px.noeud;
    return (uint8_t)interpoler_quatre(grille[i], grille[i + 1], grille[i + pas],
                                    grille[i + pas + 1], px, py, 8);
}

/* 0x08018F42, lecture directe dans une grille d'octets. */
uint8_t bms_grille_i32_i16_u8(int32_t x, int32_t y, const int32_t *axe_x,
                            const int16_t *axe_y, const uint8_t *grille,
                            const uint32_t intervalles[2], uint32_t pas)
{
    const PositionAxe px = localiser(axe_x, AXE_I32, intervalles[0], x, 0);
    const PositionAxe py = localiser(axe_y, AXE_I16, intervalles[1], y, 0);
    return grille[py.noeud * pas + px.noeud];
}

/* 0x08018FDE, lecture directe et signée dans une grille de demi-mots. */
int16_t bms_grille_u16_i16_i16(int32_t x, int32_t y, const uint16_t *axe_x,
                              const int16_t *axe_y, const int16_t *grille,
                              const uint32_t intervalles[2], uint32_t pas)
{
    const PositionAxe px = localiser(axe_x, AXE_U16, intervalles[0], x, 0);
    const PositionAxe py = localiser(axe_y, AXE_I16, intervalles[1], y, 0);
    return grille[py.noeud * pas + px.noeud];
}
