"""Vérifier la copie et le diagnostic des mesures batterie sur les instructions Thumb."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from random import Random
from struct import pack_into

from verifier_pilote_acquisition_moteur import DONNEES, RAM, RoutineThumb, fonction, image_moteur
from unicorn import UC_HOOK_CODE
from unicorn.arm_const import (UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R3,
                               UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_SP)


SORTIE = DONNEES + 0x200
MASQUE64 = (1 << 64) - 1


class Mesures(c.Structure):
    _fields_ = [
        ("tension", c.c_uint16), ("courant", c.c_uint16), ("valeur_annexe", c.c_uint16),
        ("etat", c.c_uint8), ("niveau", c.c_uint8), ("temperature", c.c_uint8),
    ]

    def ecrire_ram(self, ram):
        ram[0x2E6] = self.etat
        ram[0x306] = self.niveau
        pack_into("<HH", ram, 0x308, self.tension, self.courant)
        ram[0x30C] = self.temperature
        pack_into("<H", ram, 0x30E, self.valeur_annexe)


def executer(thumb, debut, fin_principale, fins, registres):
    def controler(cpu, adresse, taille, donnees):
        if adresse in fins:
            cpu.emu_stop()
        else:
            assert debut <= adresse and adresse + taille <= fin_principale, hex(adresse)

    for registre, valeur in registres.items():
        thumb.cpu.reg_write(registre, valeur)
    hook = thumb.cpu.hook_add(UC_HOOK_CODE, controler)
    try:
        thumb.cpu.emu_start(debut | 1, 0x002F0000, count=256)
        assert thumb.cpu.reg_read(UC_ARM_REG_PC) in fins
    finally:
        thumb.cpu.hook_del(hook)


def verifier_mesures(thumb, dll, rng):
    lire = fonction(dll, "moteur_lire_mesures_batterie", None, c.POINTER(Mesures), c.c_void_p)
    reprendre = fonction(dll, "moteur_reprendre_mesures_batterie", None,
                         c.POINTER(Mesures), c.c_void_p)
    ram = bytearray(rng.randbytes(0x320))
    for niveau, _ in product(range(256), range(16)):
        champs = bytearray(rng.randbytes(9))
        champs[1] = niveau
        entree = (c.c_uint8 * 9).from_buffer_copy(champs)
        mesures = Mesures()
        lire(c.byref(mesures), entree)
        initial = rng.randbytes(16)
        thumb.cpu.mem_write(RAM, bytes(ram))
        thumb.cpu.mem_write(DONNEES, initial[:3] + champs + initial[12:])
        executer(thumb, 0x5634, 0x5686, (0x5686,), {UC_ARM_REG_R1: DONNEES})
        mesures.ecrire_ram(ram)
        assert bytes(thumb.cpu.mem_read(RAM, len(ram))) == ram, niveau

        # Le niveau en RAM peut provenir d’un autre producteur. Cette lecture
        # d’un nouveau contenu vérifie l’absence d’un second bornage.
        mesures.niveau = niveau
        mesures.ecrire_ram(ram)
        thumb.cpu.mem_write(RAM, bytes(ram))
        thumb.cpu.mem_write(SORTIE, initial)
        executer(thumb, 0x7C56, 0x7C88, (0x7C88,), {UC_ARM_REG_R0: SORTIE})
        sortie = (c.c_uint8 * len(initial)).from_buffer_copy(initial)
        reprendre(c.byref(mesures), c.byref(sortie, 4))
        champs[1] = niveau
        attendu = initial[:4] + champs + initial[13:]
        assert bytes(sortie) == bytes(thumb.cpu.mem_read(SORTIE, len(initial))) == attendu
    return 256 * 16


def verifier_sonde(thumb, dll):
    lire = fonction(dll, "moteur_octet_sonde_finale", c.c_uint8, c.c_int16)
    for motif in range(65536):
        temperature = c.c_int16(motif).value
        thumb.cpu.mem_write(RAM + 0x2A8, motif.to_bytes(2, "little"))
        thumb.cpu.mem_write(SORTIE, b"\xAA\xAA\xAA")
        # R0 + R4 pointe sur la fin du bloc déjà copié.
        executer(thumb, 0x57F2, 0x57FA, (0x57FA,),
                 {UC_ARM_REG_R0: SORTIE - 9, UC_ARM_REG_R4: 6})
        assert bytes(thumb.cpu.mem_read(SORTIE, 3)) == bytes((0xAA, lire(temperature), 0xAA))
    return 65536


def verifier_metadonnees(thumb, dll, rng):
    reprendre = fonction(dll, "moteur_reprendre_metadonnees_batterie", None,
                         c.c_void_p, c.c_void_p, c.c_uint8)
    for debut, fin, longueur in ((0x5862, 0x5870, 10), (0x58AA, 0x58B8, 8)):
        for _ in range(2048):
            source = rng.randbytes(20)
            initial = rng.randbytes(20)
            entree = (c.c_uint8 * len(source)).from_buffer_copy(source)
            sortie = (c.c_uint8 * len(initial)).from_buffer_copy(initial)
            thumb.cpu.mem_write(DONNEES, source)
            thumb.cpu.mem_write(SORTIE, initial)
            executer(thumb, debut, fin, (fin,), {UC_ARM_REG_R0: SORTIE, UC_ARM_REG_R1: DONNEES,
                                                UC_ARM_REG_R3: 0, UC_ARM_REG_R4: longueur})
            reprendre(c.byref(sortie, 4), c.byref(entree, 3), longueur)
            assert bytes(sortie) == bytes(thumb.cpu.mem_read(SORTIE, len(initial)))
            assert bytes(thumb.cpu.mem_read(DONNEES, len(source))) == source
    return 2048


def verifier_diagnostic(thumb, dll, rng):
    calculer = fonction(dll, "moteur_diagnostiquer_mesure_batterie", c.c_bool,
                         c.POINTER(c.c_uint64), c.c_uint64, c.c_int16, c.c_uint16)
    cas = tuple(product((-32768, 0, 103, 104, 105, 32767),
                        (0, 1, 15999, 16000, 16001, 1 << 32, MASQUE64),
                        (0, 1, 31, 32, 63, 64, 0x2000, 0x2020, 0xFFFF)))
    for mesure, age, annexe in cas:
        instant = rng.choice((0, 1, 0xFFFFFFFF, 1 << 32, MASQUE64, rng.getrandbits(64)))
        ancien = (instant - age) & MASQUE64
        ram = bytearray(rng.randbytes(0x500))
        pack_into("<Q", ram, 0x1E0, instant)
        pack_into("<H", ram, 0x30E, annexe)
        pack_into("<Q", ram, 0x438, ancien)
        thumb.cpu.mem_write(RAM, bytes(ram))
        thumb.cpu.mem_write(RAM + 0x1770, mesure.to_bytes(2, "little", signed=True))
        executer(thumb, 0x44B8, 0x44FE, (0x44D0, 0x44D4, 0x44FC),
                 {UC_ARM_REG_R4: RAM + 0x3C8, UC_ARM_REG_R5: RAM + 0x1E0, UC_ARM_REG_R6: 0,
                  UC_ARM_REG_SP: RAM + 0x7FF0})
        ref_c = c.c_uint64(ancien)
        ram[0x311] = calculer(c.byref(ref_c), instant, mesure, annexe)
        pack_into("<Q", ram, 0x438, ref_c.value)
        assert bytes(thumb.cpu.mem_read(RAM, len(ram))) == ram, (mesure, age, annexe)
    return len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    thumb = RoutineThumb(image_moteur(), 0)
    rng = Random(0x56347C56)
    mesures = verifier_mesures(thumb, dll, rng)
    metadonnees = verifier_metadonnees(thumb, dll, rng)
    comptes = {
        0x5634: mesures, 0x7C56: mesures, 0x5862: metadonnees, 0x58AA: metadonnees,
        0x57F2: verifier_sonde(thumb, dll), 0x44B8: verifier_diagnostic(thumb, dll, rng),
    }
    for adresse, nombre in comptes.items():
        print(f"0x{adresse:04X} : {nombre} cas concordants")
    print("Total :", sum(comptes.values()))


if __name__ == "__main__":
    main()
