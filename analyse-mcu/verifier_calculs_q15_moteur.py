"""Comparer les calculs Q15 et le quotient réduit du MCU moteur au Thumb."""

import argparse
import ctypes as c
from itertools import product
from math import pi, sin
from pathlib import Path
from random import Random
from struct import pack, unpack

from verifier_pilote_acquisition_moteur import RoutineThumb, fonction, image_moteur
from unicorn.arm_const import UC_ARM_REG_R1


TABLE = 0xA6C6
COEFFICIENTS = 0x2000010C
QUOTIENT = 0x20000104
DIVISION = ((0x00E8, 0x013C),)
LECTURE_TABLE = (0x4B90, 0x4BFA)
MASQUE_32 = 0xFFFFFFFF


def former_paire(bas, haut):
    return (bas & 0xFFFF) | ((haut & 0xFFFF) << 16)


def verifier_table(thumb, dll, rng, table):
    coefficients = fonction(dll, "moteur_coefficients_q15", c.c_uint32,
                            c.POINTER(c.c_uint16), c.c_uint32)
    for angle in range(1 << 16):
        phase = angle | (rng.getrandbits(16) << 16)
        natif = thumb.executer(*LECTURE_TABLE, phase)
        assert coefficients(table, phase) == natif, hex(phase)
    return 1 << 16


def verifier_application(thumb, dll, rng):
    appliquer = fonction(dll, "moteur_appliquer_coefficients_q15", c.c_uint32,
                         c.c_uint32, c.c_uint32)
    limites = (-32768, -32767, -16384, -1, 0, 1, 16384, 32767)
    paires = tuple(former_paire(a, b) for a, b in product(limites, repeat=2))
    cas = list(product(paires, repeat=2))
    cas.extend((rng.getrandbits(32), rng.getrandbits(32)) for _ in range(4096))
    for paire, coefficients in cas:
        etat = pack("<III", rng.getrandbits(32), coefficients, rng.getrandbits(32))
        thumb.cpu.mem_write(COEFFICIENTS - 4, etat)
        natif = thumb.executer(0x3F98, 0x3FEE, paire)
        assert appliquer(paire, coefficients) == natif, (hex(paire), hex(coefficients))
        assert bytes(thumb.cpu.mem_read(COEFFICIENTS - 4, len(etat))) == etat
    return len(cas)


def verifier_preparation(thumb, dll, rng, table):
    preparer = fonction(dll, "moteur_preparer_appliquer_q15", c.c_uint64,
                        c.c_uint32, c.c_uint32, c.POINTER(c.c_uint16),
                        c.POINTER(c.c_uint32))
    paires = (0, 0x00018000, 0x80007FFF, 0x7FFF7FFF, 0x80008000)
    cas = [(paire, indice << 6) for paire, indice in product(paires, range(1024))]
    cas.extend((rng.getrandbits(32), rng.getrandbits(32)) for _ in range(4096))
    for paire, phase in cas:
        voisins = rng.randbytes(12)
        thumb.cpu.mem_write(COEFFICIENTS - 4, voisins)
        bas = thumb.executer(0x3F2C, 0x3F92, paire, phase, appels=(LECTURE_TABLE,))
        haut = thumb.cpu.reg_read(UC_ARM_REG_R1)
        coefficient_c = c.c_uint32()
        resultat = preparer(paire, phase, table, c.byref(coefficient_c))
        assert resultat == bas | (haut << 32), (hex(paire), hex(phase))
        memoire = voisins[:4] + pack("<I", coefficient_c.value) + voisins[8:]
        assert bytes(thumb.cpu.mem_read(COEFFICIENTS - 4, len(memoire))) == memoire
    return len(cas)


def verifier_quotient(thumb, dll, rng):
    calculer = fonction(dll, "moteur_quotient_reduit", c.c_int32,
                         c.c_int32, c.c_uint32, c.POINTER(c.c_uint16))
    limites = (-2**31, -48001, -48000, -3, -2, -1, 0, 1, 2, 3, 48000, 48001, 2**31 - 1)
    cas = list(product(limites, (0, 1, 2, 0x80000000, MASQUE_32)))
    cas.extend((rng.randrange(-2**31, 2**31), rng.choice((0, rng.getrandbits(32))))
               for _ in range(2048))
    for diviseur, actif in cas:
        voisins = rng.randbytes(6)
        thumb.cpu.mem_write(QUOTIENT - 2, voisins)
        natif = thumb.executer(0x3FF4, 0x400E, diviseur & MASQUE_32, actif, appels=DIVISION)
        mot_c = c.c_uint16()
        resultat = calculer(diviseur, actif, c.byref(mot_c))
        assert resultat == c.c_int32(natif).value, (diviseur, actif)
        memoire = voisins[:2] + pack("<H", mot_c.value) + voisins[4:]
        assert bytes(thumb.cpu.mem_read(QUOTIENT - 2, len(memoire))) == memoire
    return len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    image = image_moteur()
    valeurs = unpack("<256H", image[TABLE:TABLE + 512])
    assert valeurs == tuple(round(32767 * sin(pi * i / 512)) for i in range(256))
    table = (c.c_uint16 * 256)(*valeurs)
    thumb = RoutineThumb(image, 0)
    rng = Random(0x3F2C4B90)
    comptes = {
        0x4B90: verifier_table(thumb, dll, rng, table),
        0x3F98: verifier_application(thumb, dll, rng),
        0x3F2C: verifier_preparation(thumb, dll, rng, table),
        0x3FF4: verifier_quotient(thumb, dll, rng),
    }
    for adresse, nombre in comptes.items():
        print(f"0x{adresse:04X} : {nombre} cas concordants")
    print("Total :", sum(comptes.values()))


if __name__ == "__main__":
    main()
