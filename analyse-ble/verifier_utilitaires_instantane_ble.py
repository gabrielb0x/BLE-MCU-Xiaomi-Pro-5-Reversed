"""Comparer trois utilitaires passifs de l'AppPatch à leurs instructions Thumb."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from random import Random
from struct import pack

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import AppPatchNumerique


RAM = 0x00200000
SOURCE = RAM + 0x100
DESTINATION = RAM + 0x300
NIVEAU = 0x00208309
ESTIMATION = 0x00208754
VUE = 0x002088B0
TABLE = 0x00207E09
MESURE = 0x002082CE
MODE = 0x00207E06


def interface(dll, nom, resultat, *arguments):
    fonction = getattr(dll, "ble_" + nom)
    fonction.restype = resultat
    fonction.argtypes = arguments
    return fonction


def verifier_hexadecimal(thumb, dll):
    convertir = interface(dll, "instantane_hexadecimal", None, c.c_void_p, c.c_uint16, c.c_void_p)
    alea = Random(0x00827162)
    corpus = [(bytes([octet]), 1) for octet in range(256)]
    corpus.extend((alea.randbytes(taille), taille) for taille, _ in product(
        (0, 1, 2, 4, 8, 15, 16, 32, 63, 64, 127, 128), range(32)))
    nombre = 0
    for (source, taille), alignement in product(corpus, range(4)):
        adresse = DESTINATION + alignement
        initial = alea.randbytes(264)
        attendu = c.create_string_buffer(initial, len(initial))
        thumb.cpu.mem_write(SOURCE, source + b"\x00")
        thumb.cpu.mem_write(DESTINATION, initial)
        convertir(source, taille, c.byref(attendu, alignement))
        thumb.executer(0x00827162, False, SOURCE, taille, adresse, 0)
        ram = bytes(thumb.cpu.mem_read(DESTINATION, len(initial)))
        assert ram == bytes(attendu), (source, taille, alignement)
        assert ram[alignement:alignement + taille * 2] == source.hex().upper().encode()
        assert bytes(thumb.cpu.mem_read(SOURCE, len(source) + 1)) == source + b"\x00"
        nombre += 1
    return nombre


def verifier_concatener(thumb, dll):
    joindre = interface(dll, "instantane_concatener", c.c_void_p, c.c_void_p, c.c_void_p)
    alea = Random(0x00827220)
    longueurs = (0, 1, 2, 7, 15, 16, 31, 32, 63)
    nombre = 0
    for a, b, alignement, place in product(longueurs, longueurs, range(4), range(4)):
        debut = bytes(alea.randrange(1, 256) for _ in range(a))
        fin = bytes(alea.randrange(1, 256) for _ in range(b))
        initial = alea.randbytes(alignement) + debut + b"\x00" + alea.randbytes(136 - a - alignement)
        source = b"\xCC" * place + fin + b"\x00"
        attendu = c.create_string_buffer(initial, len(initial))
        suffixe = c.create_string_buffer(source, len(source))
        thumb.cpu.mem_write(SOURCE, source)
        thumb.cpu.mem_write(DESTINATION, initial)
        retour = joindre(c.byref(attendu, alignement), c.byref(suffixe, place))
        retour_natif = thumb.executer(0x00827220, False, DESTINATION + alignement, SOURCE + place, 0, 0)
        ram = bytes(thumb.cpu.mem_read(DESTINATION, len(initial)))
        assert retour == c.addressof(attendu) + alignement and retour_natif == DESTINATION + alignement
        assert ram == bytes(attendu) and ram[alignement:alignement + a + b + 1] == debut + fin + b"\x00"
        assert bytes(thumb.cpu.mem_read(SOURCE, len(source))) == source
        nombre += 1
    return nombre


def verifier_estimation(thumb, dll):
    estimer = interface(dll, "trajet_estimation_entiere", c.c_float, c.c_uint8)
    alea = Random(0x0081778A)
    for niveau in range(256):
        entourage = alea.randbytes(12)
        thumb.cpu.mem_write(NIVEAU, bytes([niveau]))
        thumb.cpu.mem_write(ESTIMATION - 4, entourage)
        thumb.executer(0x0081778A, False, 0, 0, 0, 0)
        attendu = entourage[:4] + pack("<f", estimer(niveau)) + entourage[8:]
        assert bytes(thumb.cpu.mem_read(ESTIMATION - 4, len(attendu))) == attendu, niveau
    return 256


def verifier_affichage(thumb, dll):
    ptr = c.c_void_p
    nombre = interface(dll, "afficheur_deux_chiffres", None, ptr, ptr, c.c_uint16, c.c_uint32)
    motif = interface(dll, "afficheur_motif_deux_glyphes", None, ptr, c.POINTER(c.c_uint8),
                      c.c_uint8, c.c_uint8)
    alea = Random(0x008138BE)
    valeurs = {0, 1, 0xFFFE, 0xFFFF}
    for seuil in range(0, 65001, 100):
        valeurs.update((seuil, seuil + 1, max(seuil - 1, 0)))
    valeurs.update(alea.randrange(65536) for _ in range(1024))
    for valeur, facteur in product(sorted(valeurs), (0, 1, 4, 0xFFFFFFFF)):
        initial = alea.randbytes(176)
        table = alea.randbytes(256)
        attendu = c.create_string_buffer(initial, len(initial))
        thumb.cpu.mem_write(VUE, initial)
        thumb.cpu.mem_write(TABLE, table)
        thumb.cpu.mem_write(MESURE, pack("<H", valeur))
        nombre(attendu, table, valeur, facteur)
        thumb.executer(0x008138BE, False, 0, facteur, 0, 0)
        resultat = bytes(thumb.cpu.mem_read(VUE, len(initial)))
        assert resultat == bytes(attendu), (valeur, facteur, [
            (hex(i), a, b) for i, (a, b) in enumerate(zip(resultat, bytes(attendu), strict=True)) if a != b
        ])
        assert bytes(thumb.cpu.mem_read(TABLE, len(table))) == table

    for indice, _ in product(range(256), range(6)):
        initial = alea.randbytes(176)
        glyphes = alea.randbytes(2)
        attendu = c.create_string_buffer(initial, len(initial))
        mode = c.c_uint8(indice)
        thumb.cpu.mem_write(VUE, initial)
        thumb.cpu.mem_write(MODE, bytes([indice]) + glyphes)
        motif(attendu, c.byref(mode), *glyphes)
        thumb.executer(0x00813B14, False, 0, 0, 0, 0)
        assert bytes(thumb.cpu.mem_read(VUE, len(initial))) == bytes(attendu), indice
        assert bytes(thumb.cpu.mem_read(MODE, 3)) == bytes([mode.value]) + glyphes
    return len(valeurs) * 4, 256 * 6


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    source = Path(__file__).resolve().parents[1] / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin"
    thumb = AppPatchNumerique(extract_app_patch(source.read_bytes()))
    thumb.cpu.mem_map(RAM, 0x10000)
    cas = {
        0x00827162: verifier_hexadecimal(thumb, dll),
        0x00827220: verifier_concatener(thumb, dll),
        0x0081778A: verifier_estimation(thumb, dll),
    }
    cas[0x008138BE], cas[0x00813B14] = verifier_affichage(thumb, dll)
    for adresse, total in cas.items():
        print(f"0x{adresse:08X} : {total} cas concordants")
    print("Total", sum(cas.values()))


if __name__ == "__main__":
    main()
