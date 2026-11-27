"""Comparer les calculs de grilles BMS du C et de l'image Thumb locale."""

import argparse
import ctypes as c
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import unpack, unpack_from
import sys

RACINE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(RACINE))
from verifier_routines import DONNEES, MASQUE_U32, RoutineThumb  # noqa: E402

BASE = 0x08002000
SOURCE = "xiaomi.scooter.5pro-mcu-0007.bin"
EMPREINTE = "f60ef240f120317a2b9c02515ed3393a395e378ca039a7d86c0715a9533a46e3"
QUOTIENT = (0x080181EA, 0x08018222)
PRODUIT = (0x080192B8, 0x08019306)
PRODUIT_DECALE = (0x0801912C, 0x08019150)
PRODUIT_SATURE = (0x08019150, 0x08019170)

U32 = c.c_uint32
I32 = c.c_int32
U16 = c.c_uint16
I16 = c.c_int16
U8 = c.c_uint8
TYPES = {U32: (0, 0xFFFFFFFF), I32: (-0x80000000, 0x7FFFFFFF),
         U16: (0, 65535), I16: (-32768, 32767), U8: (0, 255)}


def interface(dll, nom, retour, *types):
    f = getattr(dll, nom)
    f.restype = retour
    f.argtypes = types
    return f


def verifier_entiers(thumb, dll, rng):
    produit = interface(dll, "bms_produit_deux_mots", None, U32, U32, c.POINTER(U32), c.POINTER(U32))
    decaler = interface(dll, "bms_produit_decale", U32, U32, U32, U32)
    saturer = interface(dll, "bms_produit_sature", U32, U32, U32)
    quotient = interface(dll, "bms_quotient_fractionnaire", U32, U32, U32, U32)
    frontieres = (0, 1, 2, 0xFF, 0x100, 0xFFFF, 0x10000, 0x10001, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF)
    decalages = (0, 1, 7, 8, 15, 16, 31, 32, 33, 63, 64, 224, 255, 256, 287, 0xFFFFFFFF)
    paires = list(product(frontieres, repeat=2))
    paires += [(rng.getrandbits(32), rng.getrandbits(32)) for _ in range(4096)]
    haut, bas = U32(), U32()
    for i, (a, b) in enumerate(paires):
        produit(a, b, c.byref(haut), c.byref(bas))
        thumb.executer(*PRODUIT, a, b, DONNEES, DONNEES + 4)
        assert unpack("<2I", thumb.cpu.mem_read(DONNEES, 8)) == (haut.value, bas.value), (a, b)
        s = decalages[i % len(decalages)] if i % 2 else rng.getrandbits(32)
        assert thumb.executer(*PRODUIT_DECALE, a, b, s, appels=(PRODUIT,)) == decaler(a, b, s), (a, b, s)
        assert thumb.executer(*PRODUIT_SATURE, a, b, appels=(PRODUIT,)) == saturer(a, b), (a, b)
        bits = (i % 9, 0, 8, 15, 16, 31, 32, 64)[i % 8]
        attendu = quotient(a, b, bits)
        assert thumb.executer(*QUOTIENT, a, b, bits) == attendu, (a, b, bits)
        mathematique = ((a << bits) // b if b else (1 << bits) - 1) & MASQUE_U32
        assert attendu == mathematique, (a, b, bits)
    return {p[0]: len(paires) for p in (PRODUIT, PRODUIT_DECALE, PRODUIT_SATURE, QUOTIENT)}


def noeuds(rng, type_axe, taille):
    minimale, maximale = TYPES[type_axe]
    valeurs = sorted(rng.sample(range(minimale, maximale + 1), taille))
    if rng.randrange(2):
        valeurs[0], valeurs[-1] = minimale, maximale
    return valeurs


def valeurs_entree(rng, axe, type_entree):
    minimale, maximale = TYPES[type_entree]
    valeurs = {minimale, maximale, rng.randint(minimale, maximale)}
    for a, b in zip(axe, axe[1:]):
        valeurs.update((a, (a + b) // 2, a - 1, a + 1, b - 1))
    valeurs.update((axe[-1], axe[-1] + 1))
    return sorted(v for v in valeurs if minimale <= v <= maximale)


def verifier_une_dimension(thumb, dll, rng):
    descriptions = (
        (0x080187B6, 0x08018880, "bms_interpoler_i16_u8", I32, I16, U8, ()),
        (0x08018880, 0x08018938, "bms_interpoler_i16_i32", I32, I16, I32,
         (QUOTIENT, PRODUIT_DECALE, PRODUIT)),
        (0x08018938, 0x080189F0, "bms_interpoler_i16_u32", I32, I16, U32,
         (QUOTIENT, PRODUIT_DECALE, PRODUIT)),
        (0x080189F0, 0x08018AA2, "bms_interpoler_i32_u16", I32, I32, U16, (QUOTIENT,)),
        (0x08018B22, 0x08018BD4, "bms_interpoler_u32_u16", U32, U32, U16, (QUOTIENT,)),
    )
    comptes = {}
    for adresse, fin, nom, entree, axe, sortie, appels in descriptions:
        f = interface(dll, nom, sortie, entree, c.POINTER(axe), c.POINTER(sortie), U32)
        cas = 0
        for i in range(200):
            n = 2 + i % 15
            points = noeuds(rng, axe, n)
            x = (axe * n)(*points)
            y = (sortie * n)(*(rng.randint(*TYPES[sortie]) for _ in points))
            thumb.cpu.mem_write(DONNEES, bytes(x))
            thumb.cpu.mem_write(DONNEES + 0x80, bytes(y))
            for valeur in valeurs_entree(rng, points, entree):
                attendu = f(valeur, x, y, n - 1) & MASQUE_U32
                obtenu = thumb.executer(adresse, fin, valeur & MASQUE_U32, DONNEES,
                                        DONNEES + 0x80, n - 1, appels=appels)
                assert obtenu == attendu, (hex(adresse), points, valeur, list(y), attendu, obtenu)
                cas += 1
        comptes[adresse] = cas
    return comptes


def verifier_deux_dimensions(image, dll, rng):
    descriptions = (
        (0x08018BD4, 0x08018D8E, "bms_grille_i16_i32_u16", I16, I32, U16, (QUOTIENT,)),
        (0x08018D8E, 0x08018F42, "bms_grille_i32_i32_u8", I32, I32, U8, (QUOTIENT,)),
        (0x08018F42, 0x08018FDE, "bms_grille_i32_i16_u8", I32, I16, U8, ()),
        (0x08018FDE, 0x0801907A, "bms_grille_u16_i16_i16", U16, I16, I16, ()),
    )
    comptes = {}
    for adresse, fin, nom, type_x, type_y, type_case, appels in descriptions:
        thumb = RoutineThumb(image, BASE)
        f = interface(dll, nom, type_case, I32, I32, c.POINTER(type_x), c.POINTER(type_y),
                      c.POINTER(type_case), c.POINTER(U32), U32)
        cas = 0
        for essai in range(48):
            nx, ny = 2 + essai % 7, 2 + essai % 5
            px, py = noeuds(rng, type_x, nx), noeuds(rng, type_y, ny)
            axe_x, axe_y = (type_x * nx)(*px), (type_y * ny)(*py)
            pas = nx + essai % 4
            cases = (type_case * (pas * ny))(*(rng.randint(*TYPES[type_case]) for _ in range(pas * ny)))
            tailles = (U32 * 2)(nx - 1, ny - 1)
            for offset, data in ((0, axe_x), (0x80, axe_y), (0x100, cases), (0x240, tailles)):
                thumb.cpu.mem_write(DONNEES + offset, bytes(data))
            for x, y in product(valeurs_entree(rng, px, I32), valeurs_entree(rng, py, I32)):
                attendu = f(x, y, axe_x, axe_y, cases, tailles, pas) & MASQUE_U32
                try:
                    obtenu = thumb.executer(adresse, fin, x & MASQUE_U32, y & MASQUE_U32,
                                            DONNEES, DONNEES + 0x80, appels=appels,
                                            pile=(DONNEES + 0x100, DONNEES + 0x240, pas))
                except OSError as erreur:
                    raise RuntimeError((hex(adresse), essai, cas, px, py, x, y)) from erreur
                assert obtenu == attendu, (hex(adresse), px, py, x, y, attendu, obtenu)
                cas += 1
        comptes[adresse] = cas
    return comptes


def verifier_tables_image(image, dll, rng):
    thumb = RoutineThumb(image, BASE)

    def pointeur(litteral):
        return unpack_from("<I", image, litteral - BASE)[0]

    def table(adresse, type_element, n):
        return (type_element * n).from_buffer_copy(image, adresse - BASE)

    tables = (
        (0x080187B6, 0x08018880, "bms_interpoler_i16_u8", I32, I16, U8, (),
         0x08010A60, -0x474, 0x52, 3),
        (0x08018880, 0x08018938, "bms_interpoler_i16_i32", I32, I16, I32,
         (QUOTIENT, PRODUIT_DECALE, PRODUIT), 0x08010178, 0x140, 0, 7),
        (0x08018938, 0x080189F0, "bms_interpoler_i16_u32", I32, I16, U32,
         (QUOTIENT, PRODUIT_DECALE, PRODUIT), 0x080102C8, 0x70, 0, 7),
        (0x080189F0, 0x08018AA2, "bms_interpoler_i32_u16", I32, I32, U16, (QUOTIENT,),
         0x08010A60, -0x5D6, 0, 11),
        (0x08018B22, 0x08018BD4, "bms_interpoler_u32_u16", U32, U32, U16, (QUOTIENT,),
         0x08009490, -0x554, 0, 10),
    )
    comptes = {}
    for debut, fin, nom, type_entree, type_axe, type_sortie, appels, lit, off_x, off_y, n in tables:
        base = pointeur(lit)
        axe = table(base + off_x, type_axe, n)
        ordonnees = table(base + off_y, type_sortie, n)
        assert all(a < b for a, b in zip(axe, axe[1:]))
        f = interface(dll, nom, type_sortie, type_entree, c.POINTER(type_axe), c.POINTER(type_sortie), U32)
        valeurs = valeurs_entree(rng, list(axe), type_entree)
        for valeur in valeurs:
            r = thumb.executer(debut, fin, valeur & MASQUE_U32, base + off_x, base + off_y, n - 1, appels=appels)
            assert r == f(valeur, axe, ordonnees, n - 1) & MASQUE_U32
        comptes[debut] = len(valeurs)

    grilles = (
        (0x08018BD4, 0x08018D8E, "bms_grille_i16_i32_u16", I16, I32, U16, (QUOTIENT,),
         0x08008CBC, 0xBC, -0xAC, 0x550, 0, 5),
        (0x08018D8E, 0x08018F42, "bms_grille_i32_i32_u8", I32, I32, U8, (QUOTIENT,),
         0x080102F8, -0x60, -0x30, 0x59F, 0, 12),
        (0x08018F42, 0x08018FDE, "bms_grille_i32_i16_u8", I32, I16, U8, (),
         0x08008CBC, -0x30, 0xCC, 0x5BF, -8, 5),
        (0x08018FDE, 0x0801907A, "bms_grille_u16_i16_i16", U16, I16, I16, (),
         0x08009930, 0xE0, 0xCE, 8, 0, 11),
    )
    for debut, fin, nom, type_x, type_y, type_case, appels, lit, ox, oy, oc, on, pas in grilles:
        base = pointeur(lit)
        tailles = table(base + on, U32, 2)
        axe_x, axe_y = table(base + ox, type_x, tailles[0] + 1), table(base + oy, type_y, tailles[1] + 1)
        cases = table(base + oc, type_case, (tailles[1] + 1) * pas)
        assert all(a < b for a, b in zip(axe_x, axe_x[1:]))
        assert all(a < b for a, b in zip(axe_y, axe_y[1:]))
        f = interface(dll, nom, type_case, I32, I32, c.POINTER(type_x), c.POINTER(type_y),
                      c.POINTER(type_case), c.POINTER(U32), U32)
        cas = 0
        for x, y in product(valeurs_entree(rng, list(axe_x), I32), valeurs_entree(rng, list(axe_y), I32)):
            r = thumb.executer(debut, fin, x & MASQUE_U32, y & MASQUE_U32, base + ox, base + oy,
                               appels=appels, pile=(base + oc, base + on, pas))
            assert r == f(x, y, axe_x, axe_y, cases, tailles, pas) & MASQUE_U32
            cas += 1
        comptes[debut] = cas
    return comptes


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("modele", type=Path, help="Bibliothèque compilée de grilles_mesures_bms.c")
    args = parser.parse_args()
    image = (RACINE / SOURCE).read_bytes()[:0x19800]
    if sha256(image).hexdigest() != EMPREINTE:
        parser.error("Le SHA-256 de l'image principale diffère de la référence.")
    dll = c.CDLL(str(args.modele.resolve()))
    rng = Random(0x187B6)
    comptes = (verifier_entiers(RoutineThumb(image, BASE), dll, rng)
               | verifier_une_dimension(RoutineThumb(image, BASE), dll, rng)
               | verifier_deux_dimensions(image, dll, rng))
    comptes_image = verifier_tables_image(image, dll, rng)
    for adresse, cas in sorted(comptes.items()):
        print(f"{adresse:#010x} · {cas} cas synthétiques et {comptes_image.get(adresse, 0)} sur tables de l'image")
    print(f"{sum(comptes.values()) + sum(comptes_image.values())} comparaisons C/Thumb")


if __name__ == "__main__":
    main()
