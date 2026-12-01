"""Comparer les lectures et la préparation des mesures BMS au Thumb isolé."""

import argparse
from bisect import bisect_right
import ctypes as c
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import unpack_from

from verifier_grilles_mesures_bms import (
    BASE, DONNEES, EMPREINTE, MASQUE_U32, QUOTIENT, RACINE, SOURCE,
    I16, I32, RoutineThumb, U8, U32, interface, valeurs_entree,
)


MIROIRS = (
    (0x0800AE50, 0x0800AE68, 0x20000FC9, 0x2000300F, 1, 2),
    (0x0800AE70, 0x0800AE88, 0x20000FC8, 0x20003011, 1, 2),
    (0x0800AEB4, 0x0800AEC2, 0x20000A4C, 0x20001379, 4, 4),
    (0x0800AECC, 0x0800AEDE, 0x20000F9D, 0x2000135A, 2, 2),
    (0x0800AEE8, 0x0800AEFA, 0x20000F9B, 0x2000135C, 2, 2),
    (0x0800AF24, 0x0800AF36, 0x20000FBB, 0x20001374, 4, 4),
)


def verifier_miroirs(thumb, dll, rng):
    p = c.POINTER(U8)
    mesures = {
        1: interface(dll, "bms_thermique_dixieme", I32, c.POINTER(c.c_int8), p),
        2: interface(dll, "bms_copier_mesure_u16", U32, p, p),
        4: interface(dll, "bms_copier_mesure_u32", U32, p, p),
    }
    domaines = {
        1: range(256),
        2: range(65536),
        4: [0, 1, 0x7FFFFFFF, 0x80000000, 0x80000001, 0xFFFFFFFE, 0xFFFFFFFF] +
           [rng.getrandbits(32) for _ in range(4096)],
    }
    comptes = {}
    for debut, fin, adr_source, adr_miroir, largeur, sortie in MIROIRS:
        domaine = domaines[largeur]
        for mot in domaine:
            octets = mot.to_bytes(largeur, "little")
            source = (U8 * largeur).from_buffer_copy(octets)
            zone = (U8 * (sortie + 2))(*([0xA5] * (sortie + 2)))
            arg = c.cast(source, c.POINTER(c.c_int8)) if largeur == 1 else source
            attendu = mesures[largeur](arg, c.cast(c.byref(zone, 1), p)) & MASQUE_U32
            thumb.cpu.mem_write(adr_source, octets)
            thumb.cpu.mem_write(adr_miroir - 1, b"\xA5" * len(zone))
            natif = thumb.executer(debut, fin)
            assert natif == attendu, (hex(debut), mot, natif, attendu)
            assert bytes(zone) == bytes(thumb.cpu.mem_read(adr_miroir - 1, len(zone))), (hex(debut), mot)
            assert octets == bytes(thumb.cpu.mem_read(adr_source, largeur)), (hex(debut), mot)
        comptes[debut] = len(domaine)
    return comptes


def verifier_seuils(thumb, dll, rng):
    frontieres = (-0x80000000, -0x7FFFFFFF, -32769, -32768, -9, -8, -7, -1, 0,
                  1, 7, 8, 9, 32767, 32768, 0x7FFFFFF6, 0x7FFFFFF7, 0x7FFFFFFF)
    cas = list(product(frontieres, repeat=2))
    for _ in range(4096):
        x = rng.randint(-0x80000000, 0x7FFFFFFF)
        cas.append((x, I32(x + rng.randint(-10, 10)).value))
    comptes = {}
    for debut, fin, sens in ((0x08011010, 0x08011024, "hausse"),
                             (0x08011024, 0x08011038, "baisse")):
        appel = interface(dll, f"bms_retenir_thermique_{sens}_reference", None, I32, I32, c.POINTER(U8))
        for mesure, reference in cas:
            zone = (U8 * 4)(0xAA, 0x55, 0x55, 0xBB)
            thumb.cpu.mem_write(DONNEES, bytes(zone))
            appel(mesure, reference, c.cast(c.byref(zone, 1), c.POINTER(U8)))
            thumb.executer(debut, fin, mesure & MASQUE_U32, reference & MASQUE_U32, DONNEES + 1)
            assert bytes(zone) == bytes(thumb.cpu.mem_read(DONNEES, 4)), (hex(debut), mesure, reference)
        comptes[debut] = len(cas)
    return comptes


def verifier_recherches(thumb, dll, rng):
    comptes = {}
    for debut, fin, taille, type_noeud in ((0x08018176, 0x0801819E, 16, I16),
                                          (0x0801819E, 0x080181C6, 32, I32)):
        appel = interface(dll, f"bms_intervalle_axe_i{taille}", U32, I32, c.POINTER(type_noeud), U32, U32)
        domaine = range(-(1 << (taille - 1)), 1 << (taille - 1))
        compte = 0
        for essai in range(120):
            noeuds = sorted(rng.sample(domaine, 2 + essai % 31))
            axe = (type_noeud * len(noeuds))(*noeuds)
            haut = len(axe) - 1
            thumb.cpu.mem_write(DONNEES, bytes(axe))
            valeurs = valeurs_entree(rng, noeuds, I32)
            for valeur in valeurs:
                indice_python = min(haut - 1, max(0, bisect_right(noeuds, valeur) - 1))
                for milieu in {haut // 2, 1, max(1, haut - 1)}:
                    natif = thumb.executer(debut, fin, valeur & MASQUE_U32, DONNEES, milieu, haut)
                    assert natif == appel(valeur, axe, milieu, haut) == indice_python, (
                        hex(debut), valeur, noeuds, milieu, natif)
                    compte += 1
        comptes[debut] = compte
    return comptes


def verifier_indice(image, thumb, dll, rng):
    appel = interface(dll, "bms_indice_ecart_thermique", None, I32, I32, I32, c.POINTER(U8),
                      c.POINTER(I32), c.POINTER(I32), c.POINTER(U8), c.POINTER(U32))
    table, = unpack_from("<I", image, 0x080102F8 - BASE)
    tailles = (U32 * 2)(*unpack_from("<2I", image, table - BASE))
    assert tuple(tailles) == (11, 3)
    axe_x = (I32 * 12)(*unpack_from("<12i", image, table - 0x60 - BASE))
    axe_y = (I32 * 4)(*unpack_from("<4i", image, table - 0x30 - BASE))
    grille = (U8 * 48).from_buffer_copy(image, table + 0x59F - BASE)
    cas = [(x + 4000, 4000, y) for x, y in product(valeurs_entree(rng, list(axe_x), I32),
                                                  valeurs_entree(rng, list(axe_y), I32))
           if -0x80000000 <= x + 4000 <= 0x7FFFFFFF]
    cas.extend((rng.randint(-0x80000000, 0x7FFFFFFF), rng.randint(-0x80000000, 0x7FFFFFFF),
                rng.randint(-20, 40)) for _ in range(512))
    for mesure, reference, temperature in cas:
        zone = (U8 * 3)(0xEC, 0x55, 0xED)
        thumb.cpu.mem_write(DONNEES, bytes(zone))
        appel(mesure, reference, temperature, c.cast(c.byref(zone, 1), c.POINTER(U8)),
              axe_x, axe_y, grille, tailles)
        thumb.executer(0x080102CC, 0x080102F8, mesure & MASQUE_U32, reference & MASQUE_U32,
                       temperature & MASQUE_U32, DONNEES + 1,
                       appels=((0x08018D8E, 0x08018F42), QUOTIENT))
        assert bytes(zone) == bytes(thumb.cpu.mem_read(DONNEES, 3)), (mesure, reference, temperature)
    return {0x080102CC: len(cas)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("modele", type=Path, help="Bibliothèque C des mesures et des grilles BMS")
    args = parser.parse_args()
    image = (RACINE / SOURCE).read_bytes()[:0x19800]
    if sha256(image).hexdigest() != EMPREINTE:
        parser.error("Le SHA-256 de l'image principale diffère de la référence.")
    dll = c.CDLL(str(args.modele.resolve()))
    thumb, rng = RoutineThumb(image, BASE), Random(0x0800AE50)
    comptes = (verifier_miroirs(thumb, dll, rng) | verifier_seuils(thumb, dll, rng) |
               verifier_recherches(thumb, dll, rng) | verifier_indice(image, thumb, dll, rng))
    for adresse, compte in sorted(comptes.items()):
        print(f"{adresse:#010x} · {compte} cas concordants")
    print(f"{sum(comptes.values())} comparaisons C/Thumb")


if __name__ == "__main__":
    main()
