"""Comparer les aides temporelles Thumb aux états et traces du C compilé."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, unpack

from verifier_pilote_acquisition_moteur import fonction, image_moteur
from verifier_routines import DONNEES, RoutineThumb
from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_WRITE


TICK = 0xE000E000
COURANT = TICK + 0x18
VARIABLE = 0x2000001C
FIXE = 0x20000010
LIRE = c.CFUNCTYPE(c.c_uint32, c.c_void_p)
ECRIRE = c.CFUNCTYPE(None, c.c_void_p, c.c_uint32)


class Etat(c.Structure):
    _fields_ = [
        ("coefficients", c.c_uint32 * 3),
        ("commande", c.c_uint32),
        ("recharge", c.c_uint32),
        ("courant", c.c_uint32),
    ]


def lire_etat(cpu, a):
    return bytes(cpu.mem_read(a, 12)) + bytes(cpu.mem_read(TICK + 0x10, 12))


def verifier_coefficients(thumb, dll, rng):
    preparer = fonction(dll, "moteur_delai_depuis_horloge", None, c.POINTER(Etat),
                        c.c_uint32, c.c_uint32, c.c_uint32, c.c_uint8, c.c_uint8)
    fixe = fonction(dll, "moteur_delai_initialiser_fixe", None, c.POINTER(Etat))
    comptes = {0x90B4: 0, 0x9114: 0}
    for horloge, source, options in product(
        (0, 999, 1000, 7999, 8000, 10000, 100000, 4000000, 72000000, 0xFFFFFFFF),
        (0, 1, 2, 255), (0, 1, 3, 4, 0x80, 0xFF),
    ):
        etat = Etat.from_buffer_copy(rng.randbytes(c.sizeof(Etat)))
        initial = bytes(etat)
        thumb.cpu.mem_write(VARIABLE, initial[:12])
        thumb.cpu.mem_write(TICK + 0x10, initial[12:])
        thumb.cpu.mem_write(0x20000008, pack("<I", horloge))
        recharge, courant = rng.getrandbits(32), rng.getrandbits(32)
        thumb.cpu.mem_write(DONNEES, pack("<IIBB", recharge, courant, source, options))
        thumb.executer(0x90B4, 0x9100, DONNEES, appels=((0x00E8, 0x0114),))
        preparer(c.byref(etat), horloge, recharge, courant, source, options)
        assert lire_etat(thumb.cpu, VARIABLE) == bytes(etat)
        comptes[0x90B4] += 1

    for _ in range(512):
        etat = Etat.from_buffer_copy(rng.randbytes(c.sizeof(Etat)))
        initial = bytes(etat)
        thumb.cpu.mem_write(FIXE, initial[:12])
        thumb.cpu.mem_write(TICK + 0x10, initial[12:])
        thumb.executer(0x9114, 0x9148)
        fixe(c.byref(etat))
        assert lire_etat(thumb.cpu, FIXE) == bytes(etat)
        comptes[0x9114] += 1
    return comptes


class CompteurFictif:
    def __init__(self, initial, echeance, init_lectures):
        self.valeur = initial
        self.echeance = echeance
        self.init_lectures = init_lectures
        self.a_lire = -1
        self.trace = []

    def lire(self):
        if self.a_lire >= 0:
            niveau = min(0xffffff, self.echeance + (self.a_lire != 0))
            self.valeur = (0xA5000000 if self.a_lire % 2 else 0x5A000000) | niveau
            self.a_lire -= 1
        self.trace.append(("lecture", self.valeur))
        return self.valeur

    def ecrire(self, mot):
        self.valeur = mot
        self.a_lire = self.init_lectures if self.echeance < 0xffffff else 0
        self.trace.append(("écriture", mot))


def verifier_attente(thumb, dll, rng):
    comptes = {0x9154: 0, 0x918C: 0}
    u32 = c.c_uint32
    cas = tuple(product((0, 1, 40, 4000, 0x1000000, 0xffffffff),
                        (0, 1, 0x10, 4096, 0x1000000, 0xffffffff),
                        (0, 1, 2, 9, 0x10001), (0, 1, 7)))
    for adresse, fin, nom, coefficient_ram, lectures in (
        (0x9154, 0x9180, "moteur_delai_attendre_variable", VARIABLE + 8, (0x916A,)),
        (0x918C, 0x91BC, "moteur_delai_attendre_fixe", FIXE, (0x91A0, 0x91A6)),
    ):
        attendre = fonction(dll, nom, None, u32, u32, u32, LIRE, ECRIRE, c.c_void_p)
        for coefficient, valeur, repetitions, nombre_lectures in cas:
            seuil = (0x1000000 - coefficient * valeur) & 0xffffffff
            initial = rng.getrandbits(32)
            natif = CompteurFictif(initial, seuil, nombre_lectures)
            calcul = CompteurFictif(initial, seuil, nombre_lectures)
            thumb.cpu.mem_write(COURANT, pack("<I", initial))
            thumb.cpu.mem_write(coefficient_ram, pack("<I", coefficient))

            def lire_instruction(cpu, pc, taille, contexte):
                if pc in lectures:
                    cpu.mem_write(COURANT, pack("<I", natif.lire()))

            def ecrire_mot(cpu, acces, mot, taille, donnee, contexte):
                natif.ecrire(donnee & 0xffffffff)

            garde = thumb.cpu.hook_add(UC_HOOK_CODE, lire_instruction, begin=adresse, end=fin)
            ecrit = thumb.cpu.hook_add(UC_HOOK_MEM_WRITE, ecrire_mot, begin=COURANT, end=COURANT + 3)
            try:
                thumb.executer(adresse, fin, valeur, repetitions)
            finally:
                thumb.cpu.hook_del(ecrit)
                thumb.cpu.hook_del(garde)
            lire = LIRE(lambda _: calcul.lire())
            ecrire = ECRIRE(lambda _, mot: calcul.ecrire(mot))
            attendre(valeur, repetitions, coefficient, lire, ecrire, None)
            assert natif.trace == calcul.trace, (hex(adresse), valeur, repetitions, seuil)
            assert unpack("<I", thumb.cpu.mem_read(COURANT, 4))[0] == calcul.valeur
            comptes[adresse] += 1
    return comptes


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    options = parser.parse_args()
    dll = c.CDLL(str(options.bibliotheque.resolve()))
    thumb = RoutineThumb(image_moteur(), 0)
    thumb.cpu.mem_map(TICK, 0x1000)
    rng = Random(0x90B4)
    comptes = verifier_coefficients(thumb, dll, rng) | verifier_attente(thumb, dll, rng)
    for adresse, nombre in comptes.items():
        print(f"0x{adresse:04X} : {nombre} états et traces concordants")
    print(f"Total : {sum(comptes.values())}")


if __name__ == "__main__":
    main()
