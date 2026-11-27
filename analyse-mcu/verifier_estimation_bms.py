"""Comparer le modèle C et le firmware BMS sur les calculs d'estimation."""

import argparse
import ctypes as c
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, unpack
import sys

RACINE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(RACINE))
from verifier_routines import DONNEES, MASQUE_U32, RoutineThumb  # noqa: E402

BASE = 0x08002000
MATRICE = 0x0801A062
EMPREINTE = "f60ef240f120317a2b9c02515ed3393a395e378ca039a7d86c0715a9533a46e3"


def verifier_lissage(thumb, modele):
    lisser = modele.bms_lisser_estimation
    lisser.argtypes = (
        c.c_int32, c.c_int32, c.c_int32, c.c_int32, c.c_uint32,
        c.POINTER(c.c_uint16), c.POINTER(c.c_uint8),
    )
    lisser.restype = None
    generateur = Random(10408)
    seuils = (-1, 0, 1, 99, 100, 101, 5010, 9939, 9940, 9941, 9999, 10000, 32767)
    ecarts = (-401, -400, -399, -200, -199, -9, -8, 0, 8, 9, 49, 50, 399, 400)
    courants = (-20, -19, -1, 0, 1, 19, 20)
    cas = [
        (actuelle, actuelle + ecart, generateur.randint(-49, 49), courant,
         generateur.choice((0, 9, 10, 19, 20, 50, 70, 255)), generateur.randrange(256))
        for actuelle, ecart, courant in product(seuils, ecarts, courants)
    ]
    for _ in range(4096):
        valeurs = [generateur.randint(-(1 << 31), (1 << 31) - 1) for _ in range(4)]
        cas.append((*valeurs, generateur.getrandbits(32), generateur.randrange(256)))
    for actuelle, cible, contribution, courant, coefficient, initial in cas:
        estimation, compteur = c.c_uint16(0xA5A5), c.c_uint8(initial)
        lisser(actuelle, cible, contribution, courant, coefficient,
               c.byref(estimation), c.byref(compteur))
        thumb.cpu.mem_write(DONNEES, pack("<HB", 0xA5A5, initial))
        arguments = tuple(v & MASQUE_U32 for v in (actuelle, cible, contribution, courant))
        thumb.executer(0x08010408, 0x0801063E, *arguments,
                       appels=((0x08010644, 0x08010656),),
                       pile=(coefficient, DONNEES, DONNEES + 2))
        obtenu = unpack("<HB", thumb.cpu.mem_read(DONNEES, 3))
        assert obtenu == (estimation.value, compteur.value), (
            actuelle, cible, contribution, courant, coefficient, initial, obtenu,
            (estimation.value, compteur.value),
        )
    return len(cas)


def verifier_interpolateur(thumb, modele):
    interpoler = modele.bms_interpoler_table_3d
    interpoler.argtypes = (c.POINTER(c.c_uint16),) + (c.POINTER(c.c_uint32),) * 3
    interpoler.restype = c.c_uint16
    generateur = Random(18588)
    mesures = (c.c_uint16 * 8)()
    origine = (c.c_uint32 * 3)(0, 0, 0)
    pas = (c.c_uint32 * 3)(1, 2, 4)
    bordures = (0, 1, 32768, 65535, 65536, 65537, 0xFFFFFFFF)
    cas = list(product(bordures, repeat=3))
    cas.extend(tuple(generateur.getrandbits(32) for _ in range(3)) for _ in range(4096))
    for trio in cas:
        mesures[:] = [generateur.randrange(65536) for _ in mesures]
        fractions = (c.c_uint32 * 3)(*trio)
        thumb.cpu.mem_write(DONNEES, bytes(origine) + bytes(fractions) + bytes(mesures) + bytes(pas))
        natif = thumb.executer(0x08018588, 0x080187B6,
                                DONNEES, DONNEES + 12, DONNEES + 24, DONNEES + 40)
        attendu = interpoler(mesures, origine, fractions, pas)
        assert natif == attendu, (trio, natif, attendu)
    return len(cas)


def verifier_position(thumb, modele):
    localiser = modele.bms_localiser_axe
    localiser.argtypes = (c.c_int32, c.POINTER(c.c_int32), c.c_uint32, c.POINTER(c.c_uint32))
    localiser.restype = c.c_uint32
    generateur = Random(19306)
    resultats = []
    for largeur, debut, fin, plages in (
        (16, 0x08019306, 0x0801936A, ((0x08018176, 0x0801819E),)),
        (32, 0x0801936A, 0x080193CA, ((0x0801819E, 0x080181C6), (0x080181EA, 0x08018222))),
    ):
        minimum = -(1 << (largeur - 1))
        maximum = -minimum - 1
        cas = 0
        for taille in (2, 5, 9, 27):
            for _ in range(15):
                axe = sorted(generateur.sample(range(minimum + 1, maximum), taille))
                valeurs = {minimum, maximum}
                for borne in axe:
                    valeurs.update((borne - 1, borne, borne + 1))
                valeurs.update(generateur.randrange(minimum, maximum) for _ in range(12))
                fmt = "h" if largeur == 16 else "i"
                thumb.cpu.mem_write(DONNEES, pack(f"<{taille}{fmt}", *axe))
                axe_c = (c.c_int32 * taille)(*axe)
                for valeur in valeurs:
                    fraction = c.c_uint32(0)
                    indice = localiser(valeur, axe_c, taille - 1, c.byref(fraction))
                    natif = thumb.executer(debut, fin, valeur & MASQUE_U32, DONNEES,
                                            taille - 1, DONNEES + 128, appels=plages)
                    fraction_native, = unpack("<I", thumb.cpu.mem_read(DONNEES + 128, 4))
                    assert (indice, fraction.value) == (natif, fraction_native), (
                        largeur, valeur, axe, (indice, fraction.value), (natif, fraction_native),
                    )
                    cas += 1
        resultats.append(cas)
    return tuple(resultats)


def verifier_reference(thumb, modele, image):
    reference = modele.bms_reference_cellule_3d
    reference.argtypes = (c.c_int32, c.c_int32, c.c_int32, c.POINTER(c.c_uint16))
    reference.restype = c.c_uint16
    depart = MATRICE - BASE
    table = (c.c_uint16 * 540).from_buffer_copy(image[depart:depart + 1080])
    appels = (
        (0x08018176, 0x0801819E), (0x0801819E, 0x080181C6),
        (0x080181EA, 0x08018222), (0x08018588, 0x080187B6),
        (0x08019306, 0x0801936A), (0x0801936A, 0x080193CA),
    )
    generateur = Random(102)
    noeuds = tuple(range(0, 2501, 100)) + (3000,)
    cas = list(product(noeuds, (-3000, -2250, -1500, -750, 0, 750, 1500, 2250, 3000),
                       (-10, 0, 10, 25, 40)))
    cas.extend((generateur.randint(-500, 3500), generateur.randint(-3500, 3500),
                generateur.randint(-30, 65)) for _ in range(4096))
    cas.extend((x, -(1 << 31), z) for x, z in product((0, 155, 2500, 3300), (-15, 0, 22, 80)))
    for mesures in cas:
        arguments = tuple(v & MASQUE_U32 for v in mesures)
        thumb.cpu.mem_write(DONNEES, b"\xa5\xa5")
        thumb.executer(0x080102FC, 0x08010364, *arguments, DONNEES, appels=appels)
        natif, = unpack("<H", thumb.cpu.mem_read(DONNEES, 2))
        attendu = reference(*mesures, table)
        assert natif == attendu, (mesures, natif, attendu)
    return len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path, help="Bibliothèque partagée du modèle estimation_bms.c")
    args = parser.parse_args()
    source = (RACINE / "xiaomi.scooter.5pro-mcu-0007.bin").read_bytes()
    image = source[:0x19800]
    if sha256(image).hexdigest() != EMPREINTE:
        parser.error("Le SHA-256 de l'image principale diffère de la référence.")
    thumb = RoutineThumb(image, BASE)
    modele = c.CDLL(str(args.bibliotheque.resolve()))
    print("Lissage et phase", verifier_lissage(thumb, modele))
    print("Interpolation avec sommets synthétiques", verifier_interpolateur(thumb, modele))
    print("Recherche de position native par taille d'axe", verifier_position(thumb, modele))
    print("Référence calculée avec la grille du firmware", verifier_reference(thumb, modele, image))


if __name__ == "__main__":
    main()
