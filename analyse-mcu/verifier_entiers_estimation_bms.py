"""Comparer les opérations de l'estimation BMS au Thumb en RAM isolée."""

import argparse
import ctypes as c
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, unpack_from
import sys

from unicorn import UC_HOOK_MEM_WRITE

RACINE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(RACINE))
from verifier_routines import DONNEES, MASQUE_U32, RoutineThumb  # noqa: E402


BASE = 0x08002000
SOURCE = "xiaomi.scooter.5pro-mcu-0007.bin"
EMPREINTE = "f60ef240f120317a2b9c02515ed3393a395e378ca039a7d86c0715a9533a46e3"

DIVISION_PLANCHER = (0x080181C6, 0x080181EA)
DIVISION_U32_ARRONDIE = (0x08018266, 0x08018288)
DIVISION_SIGNEE_TRONQUEE = (0x08018288, 0x080182CE)
DIVISION_U32_AVEC_REPLI = (0x0801838A, 0x080183B4)
PRODUIT_A = (0x08019170, 0x08019214)
PRODUIT_B = (0x08019214, 0x080192B8)
PRODUIT_SATURE_A = (0x08019094, 0x080190E0)
PRODUIT_SATURE_B = (0x080190E0, 0x0801912C)

ACTUALISER_MINIMUM = (0x0800AF58, 0x0800AF72)
COEFFICIENT = (0x08010200, 0x080102C6)
ADRESSE_MINIMUM = 0x20000FC8
ADRESSE_MIROIR = 0x2000135E

U32 = c.c_uint32
I32 = c.c_int32
U8 = c.c_uint8
I8 = c.c_int8
I16 = c.c_int16
BORNE_I32 = (-0x80000000, 0x7FFFFFFF)


def interface(dll, nom, retour, *arguments):
    appel = getattr(dll, nom)
    appel.restype = retour
    appel.argtypes = arguments
    return appel


def verifier_arithmetique(thumb, dll, rng):
    divisions = (
        (DIVISION_PLANCHER, "bms_division_plancher", I32),
        (DIVISION_U32_ARRONDIE, "bms_division_u32_arrondie", U32),
        (DIVISION_SIGNEE_TRONQUEE, "bms_division_signee_tronquee", I32),
        (DIVISION_U32_AVEC_REPLI, "bms_division_u32_arrondie_avec_repli", U32),
    )
    points = (*BORNE_I32, -65536, -46341, -46340, -32768, -3, -2, -1, 0, 1, 2, 3,
              32767, 46340, 46341, 65535, 65536)
    couples = list(product(points, repeat=2))
    couples.extend((rng.randint(*BORNE_I32), rng.randint(*BORNE_I32)) for _ in range(4096))
    couples.extend((rng.randint(-65536, 65536), rng.randint(-65536, 65536)) for _ in range(1024))
    couples.extend((rng.randint(*BORNE_I32), rng.randint(-7, 7)) for _ in range(1024))

    comptes = {}
    for plage, nom, type_argument in divisions:
        appel = interface(dll, nom, U32, type_argument, type_argument)
        for a, b in couples:
            natif = thumb.executer(*plage, a & MASQUE_U32, b & MASQUE_U32)
            assert natif == appel(a, b), (hex(plage[0]), a, b, natif)
        comptes[plage[0]] = len(couples)

    calcul = interface(dll, "bms_produit_signe_deux_mots", None, I32, I32,
                       c.POINTER(U32), c.POINTER(U32))
    saturer = interface(dll, "bms_produit_signe_sature", I32, I32, I32)
    sentinelles = (0x12345678, 0xDEADBEEF, 0x87654321)
    for plage, saturante in ((PRODUIT_A, PRODUIT_SATURE_A), (PRODUIT_B, PRODUIT_SATURE_B)):
        for a, b in couples:
            tampon = (U32 * len(sentinelles))(*sentinelles)
            bas = c.cast(c.byref(tampon, 4), c.POINTER(U32))
            calcul(a, b, tampon, bas)
            thumb.cpu.mem_write(DONNEES, pack("<3I", *sentinelles))
            thumb.executer(*plage, a & MASQUE_U32, b & MASQUE_U32, DONNEES, DONNEES + 4)
            assert bytes(tampon) == bytes(thumb.cpu.mem_read(DONNEES, 12)), (hex(plage[0]), a, b)
            natif = thumb.executer(*saturante, a & MASQUE_U32, b & MASQUE_U32, appels=(plage,))
            assert I32(natif).value == saturer(a, b), (hex(saturante[0]), a, b, natif)
        for a, b in product(points, repeat=2):
            mot = U32(sentinelles[0])
            calcul(a, b, c.byref(mot), c.byref(mot))
            thumb.cpu.mem_write(DONNEES, pack("<I", sentinelles[0]))
            thumb.executer(*plage, a & MASQUE_U32, b & MASQUE_U32, DONNEES, DONNEES)
            assert bytes(mot) == bytes(thumb.cpu.mem_read(DONNEES, 4)), (hex(plage[0]), a, b)
        comptes[plage[0]] = len(couples) + len(points) ** 2
        comptes[saturante[0]] = len(couples)
    return comptes


def verifier_temperature(thumb, dll):
    lire = interface(dll, "bms_lire_minimum_thermique", I32, c.POINTER(I8), c.POINTER(I16))
    for temperature in range(-128, 128):
        minimum, miroir = I8(temperature), I16(0x1234)
        thumb.cpu.mem_write(ADRESSE_MINIMUM - 1, pack("<BbB", 0xAC, temperature, 0xAB))
        thumb.cpu.mem_write(ADRESSE_MIROIR - 1, bytes.fromhex("ae 34 12 ad"))
        attendu = lire(c.byref(minimum), c.byref(miroir))
        assert I32(thumb.executer(*ACTUALISER_MINIMUM)).value == attendu == temperature
        assert bytes(thumb.cpu.mem_read(ADRESSE_MIROIR - 1, 4)) == b"\xae" + bytes(miroir) + b"\xad"
        assert bytes(thumb.cpu.mem_read(ADRESSE_MINIMUM - 1, 3)) == pack("<BbB", 0xAC, temperature, 0xAB)
    return 256


def verifier_coefficient(image, thumb, dll, rng):
    calculer = interface(dll, "bms_coefficient_ecarts", None, U32, U32, U32, U32,
                         c.POINTER(U32), c.POINTER(U8), c.POINTER(I8), c.POINTER(I16),
                         c.POINTER(I16), c.POINTER(U32))
    table_base, = unpack_from("<I", image, 0x080102C8 - BASE)
    axe = (I16 * 7)(*unpack_from("<7h", image, table_base + 0x70 - BASE))
    table = (U32 * 7)(*unpack_from("<7I", image, table_base - BASE))
    assert all(a < b for a, b in zip(axe, axe[1:]))
    points = sorted({-128, -1, 0, 29, 30, 31, 127} | {p for x in axe for p in (x - 1, x, x + 1)
                                                       if -128 <= p <= 127})
    ecarts = (0, 1, 2, 3, 4, 5, 10, 100, 1000, 10000, 65535, 1000000, 10000000, 0xFFFFFFFF)
    cas = [(0, 0, ecart1, ecart2, t) for t, ecart1, ecart2 in product(points, ecarts[::2], ecarts)]
    cas += [(rng.getrandbits(32), rng.getrandbits(32), rng.getrandbits(32), rng.getrandbits(32),
             rng.randint(-128, 127)) for _ in range(1024)]
    cas += [(1, 0, 0, 9, 50), (0, 6, 9, 6, 50), (9, 0, 9, 9, 50), (0, 1, 9, 10, 50)]

    ecritures = []

    def tracer_miroir(_cpu, _type, adresse, taille, valeur, _):
        ecritures.append((adresse, taille, valeur))

    hook = thumb.cpu.hook_add(UC_HOOK_MEM_WRITE, tracer_miroir, begin=ADRESSE_MIROIR,
                              end=ADRESSE_MIROIR + 1)
    appels = (ACTUALISER_MINIMUM, (0x08018938, 0x080189F0), (0x080181EA, 0x08018222),
              (0x0801912C, 0x08019150), (0x08019150, 0x08019170), (0x080192B8, 0x08019306),
              DIVISION_U32_AVEC_REPLI, DIVISION_U32_ARRONDIE)
    resultats = set()
    try:
        for a, b, x, y, t in cas:
            resultat, valide = U32(0x55555555), U8(0x66)
            minimum, miroir = I8(t), I16(0x1234)
            thumb.cpu.mem_write(ADRESSE_MINIMUM, bytes(minimum))
            thumb.cpu.mem_write(ADRESSE_MIROIR, bytes(miroir))
            thumb.cpu.mem_write(DONNEES, bytes(resultat) + bytes(valide) + b"\xec\xed\xee")
            ecritures.clear()
            calculer(a, b, x, y, c.byref(resultat), c.byref(valide), c.byref(minimum), c.byref(miroir),
                     axe, table)
            thumb.executer(*COEFFICIENT, a, b, x, y, appels=appels, pile=(DONNEES, DONNEES + 4))
            assert bytes(thumb.cpu.mem_read(DONNEES, 8)) == (
                bytes(resultat) + bytes(valide) + b"\xec\xed\xee"), (a, b, x, y, t)
            assert bytes(thumb.cpu.mem_read(ADRESSE_MIROIR, 2)) == bytes(miroir), (a, b, x, y, t)
            lectures = 0 if x < a or y <= b or y - b <= x - a else 1 + (t > 30)
            assert ecritures == [(ADRESSE_MIROIR, 2, t & 0xFFFF)] * lectures

            if valide.value:
                resultats.add("minimum" if resultat.value == 1954 else
                              "maximum" if resultat.value == 19544 else "interieur")
            else:
                resultats.add(resultat.value)
    finally:
        thumb.cpu.hook_del(hook)
    assert resultats == {0xFFFFFFEA, 0xFFFFFFF4, "minimum", "maximum", "interieur"}
    return len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("modele", type=Path, help="Bibliothèque C des entiers et des grilles BMS")
    args = parser.parse_args()
    image = (RACINE / SOURCE).read_bytes()[:0x19800]
    if sha256(image).hexdigest() != EMPREINTE:
        parser.error("Le SHA-256 de l'image principale diffère de la référence.")
    dll = c.CDLL(str(args.modele.resolve()))
    rng = Random(0x19170)
    thumb = RoutineThumb(image, BASE)
    comptes = verifier_arithmetique(thumb, dll, rng)
    comptes[ACTUALISER_MINIMUM[0]] = verifier_temperature(thumb, dll)
    comptes[COEFFICIENT[0]] = verifier_coefficient(image, thumb, dll, rng)
    for adresse, compte in sorted(comptes.items()):
        print(f"{adresse:#010x} · {compte} cas concordants")
    print(f"{sum(comptes.values())} comparaisons C/Thumb")


if __name__ == "__main__":
    main()
