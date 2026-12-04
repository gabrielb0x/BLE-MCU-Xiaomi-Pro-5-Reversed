"""Vérifier le calcul de cadence et la fin arithmétique des publications moteur."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from random import Random
from struct import pack_into, unpack

from verifier_pilote_acquisition_moteur import DONNEES, RAM, RETOUR, RoutineThumb, fonction, image_moteur
from unicorn import UC_HOOK_CODE
from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R4,
                               UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_PC,
                               UC_ARM_REG_SP)


PILE = RAM + 0x7FF0
MASQUE64 = (1 << 64) - 1


class Position(c.Structure):
    _fields_ = [("age", c.c_uint64), ("decalage_emplacement", c.c_uint32),
                ("prochain_index_brut", c.c_uint8)]


def tranche(thumb, debut, arret, plages, registres):
    def controler(cpu, adresse, taille, _):
        if adresse == arret:
            cpu.emu_stop()
        else:
            assert any(a <= adresse and adresse + taille <= b for a, b in plages), hex(adresse)

    thumb.cpu.reg_write(UC_ARM_REG_SP, PILE)
    for r, v in registres.items():
        thumb.cpu.reg_write(r, v)
    hook = thumb.cpu.hook_add(UC_HOOK_CODE, controler)
    try:
        thumb.cpu.emu_start(debut | 1, RETOUR, count=128)
        assert thumb.cpu.reg_read(UC_ARM_REG_PC) == arret
    finally:
        thumb.cpu.hook_del(hook)


def verifier_emplacement(thumb, dll, rng):
    calculer = fonction(dll, "mcu_mesurer_position_file", None,
                         c.POINTER(Position), c.c_uint64, c.c_uint64, c.c_uint8)
    temps = (0, 1, 0xFFFFFFFF, 1 << 32, MASQUE64)
    cas = tuple(product(range(256), temps, temps))
    for index, instant, ancien in cas:
        ram = bytearray(rng.randbytes(0x350))
        pack_into("<Q", ram, 0x1A8, ancien)
        pack_into("<Q", ram, 0x1E0, instant)
        ram[0x2C1] = index
        thumb.cpu.mem_write(RAM, bytes(ram))
        tranche(thumb, 0x594C, 0x597E, ((0x594C, 0x597E),), {})
        position = Position()
        calculer(c.byref(position), instant, ancien, index)
        age = thumb.cpu.reg_read(UC_ARM_REG_R2) | (thumb.cpu.reg_read(UC_ARM_REG_R5) << 32)
        adresse = thumb.cpu.reg_read(UC_ARM_REG_R7)
        courant = thumb.cpu.reg_read(UC_ARM_REG_R0) | (thumb.cpu.reg_read(UC_ARM_REG_R1) << 32)
        pile = thumb.cpu.reg_read(UC_ARM_REG_SP)
        dec, prochain = unpack("<II", thumb.cpu.mem_read(pile, 8))
        assert (age, dec, prochain) == (position.age, position.decalage_emplacement, position.prochain_index_brut)
        assert courant == instant and adresse == 0x20000A43 + dec
        assert bytes(thumb.cpu.mem_read(RAM, len(ram))) == ram
    return len(cas)


def verifier_fraicheur(thumb, dll, rng):
    qualifier = fonction(dll, "mcu_qualifier_fraicheur_telemetrie", None,
                          c.POINTER(c.c_uint16), c.POINTER(c.c_uint8))
    cas = tuple(product(range(256), (0, 1, 1599, 1600, 1601, 65535)))
    voies = ((0x4814, 0x482E, 0x2BE, 0x2BC), (0x4836, 0x484C, 0x2C6, 0x2C4))
    for debut, fin, etat_off, age_off in voies:
        for etat, age in cas:
            ram = bytearray(rng.randbytes(0x350))
            pack_into("<H", ram, age_off, age)
            ram[etat_off] = etat
            thumb.cpu.mem_write(RAM, bytes(ram))
            tranche(thumb, debut, fin, ((debut, fin),), {UC_ARM_REG_R4: 0, UC_ARM_REG_R6: 1600})
            type_age, type_etat = c.c_uint16(age), c.c_uint8(etat)
            qualifier(c.byref(type_age), c.byref(type_etat))
            pack_into("<H", ram, age_off, type_age.value)
            ram[etat_off] = type_etat.value
            assert bytes(thumb.cpu.mem_read(RAM, len(ram))) == ram
    return len(cas)


def verifier_statut(thumb, dll, rng):
    calculer = fonction(dll, "mcu_actualiser_statut_periodique", None,
                         c.POINTER(c.c_uint32), c.POINTER(c.c_uint16), c.c_uint8, c.c_uint8)
    compteurs = (0, 1, 998, 999, 1000, 119999, 120000, 120009, 120010, 120011, 0xFFFFFFFF)
    cas = tuple(product(compteurs, (0, 1, 2, 255), (0, 1, 2, 255), range(32)))
    for compteur, a, b, _ in cas:
        ram = bytearray(rng.randbytes(0x350))
        statut = rng.getrandbits(16)
        pack_into("<I", ram, 0x314, compteur)
        pack_into("<H", ram, 0x21E, statut)
        ram[0x339:0x33B] = bytes((a, b))
        thumb.cpu.mem_write(RAM, bytes(ram))
        tranche(thumb, 0x4854, 0x4884, ((0x4854, 0x4884), (0x4894, 0x489A)), {})
        mot_c, statut_c = c.c_uint32(compteur), c.c_uint16(statut)
        calculer(c.byref(mot_c), c.byref(statut_c), a, b)
        pack_into("<I", ram, 0x314, mot_c.value)
        pack_into("<H", ram, 0x21E, statut_c.value)
        assert bytes(thumb.cpu.mem_read(RAM, len(ram))) == ram
    return len(cas)


def verifier_sommes(thumb, dll, rng):
    sommer = fonction(dll, "mcu_somme_octets_telemetrie", c.c_uint8,
                       c.c_void_p, c.c_uint, c.c_uint8)
    cas = tuple(product((0, 1, 127, 128, 254, 255), range(256)))
    for debut, fin, nombre in ((0x7BEA, 0x7BFA, 13), (0x7C88, 0x7C98, 12), (0x7E20, 0x7E30, 13)):
        for initial, premier in cas:
            octets = bytes((premier,)) + rng.randbytes(nombre - 1)
            cadre = rng.randbytes(1) + octets + rng.randbytes(8)
            thumb.cpu.mem_write(DONNEES, cadre)
            tranche(thumb, debut, fin, ((debut, fin),), {UC_ARM_REG_R0: DONNEES, UC_ARM_REG_R2: initial})
            assert thumb.cpu.reg_read(UC_ARM_REG_R2) == sommer(octets, len(octets), initial)
            assert bytes(thumb.cpu.mem_read(DONNEES, len(cadre))) == cadre
    return len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    thumb = RoutineThumb(image_moteur(), 0)
    rng = Random(0x594C4814)
    position = verifier_emplacement(thumb, dll, rng)
    fraicheur = verifier_fraicheur(thumb, dll, rng)
    statut = verifier_statut(thumb, dll, rng)
    somme = verifier_sommes(thumb, dll, rng)
    comptes = {0x594C: position, 0x4814: fraicheur, 0x4836: fraicheur, 0x4854: statut,
               0x7BEA: somme, 0x7C88: somme, 0x7E20: somme}
    for adresse, nombre in comptes.items():
        print(f"0x{adresse:04X} : {nombre} cas concordants")
    print("Total :", sum(comptes.values()))


if __name__ == "__main__":
    main()
