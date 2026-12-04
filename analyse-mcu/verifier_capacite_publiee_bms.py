"""Comparer le producteur BMS de la capacité restante dans une RAM synthétique."""

import argparse
import ctypes as c
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, pack_into, unpack
import sys

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R6, UC_ARM_REG_SP

RACINE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(RACINE))
from verifier_routines import DONNEES, RAM, RETOUR, RoutineThumb


BASE = 0x08002000
CHARGE = RAM + 0xFD3
REFERENCE = CHARGE + 8
RESTANTE = CHARGE + 12
MIROIR = RAM + 0x13BD
COEFFICIENT = RAM + 0x12A9
EXTRAIT = RAM + 0x1077
MASQUE32 = 0xFFFFFFFF


def lire_mot(thumb, adresse):
    return unpack("<I", thumb.cpu.mem_read(adresse, 4))[0]


def tranche(thumb, debut, fin, appels=()):
    plages = ((debut, fin), *appels)

    def controler(cpu, pc, taille, donnees):
        if pc == fin:
            cpu.emu_stop()
        else:
            assert any(a <= pc and pc + taille <= b for a, b in plages), hex(pc)

    thumb.cpu.reg_write(UC_ARM_REG_SP, RAM + 0x7FF0)
    thumb.cpu.reg_write(UC_ARM_REG_LR, RETOUR | 1)
    hook = thumb.cpu.hook_add(UC_HOOK_CODE, controler)
    try:
        thumb.cpu.emu_start(debut | 1, RETOUR, count=128)
        assert thumb.cpu.reg_read(UC_ARM_REG_PC) == fin
    finally:
        thumb.cpu.hook_del(hook)


def verifier_descripteurs(thumb):
    thumb.executer(0x0800352A, 0x08003580, 0x0801AD48, RAM, 0xF10)
    cas = (
        (0x08005994, 0x080059C8, 0x94, RAM + 0x6CC, RAM + 0x3C4, CHARGE, 20),
        (0x0800783C, 0x08007870, 0x45, RAM + 0x954, RAM + 0x83C, EXTRAIT, 13),
        (0x0800783C, 0x08007870, 0x60, RAM + 0x98C, RAM + 0x8C8, RAM + 0x1084, 10),
        (0x0800783C, 0x08007870, 0x61, RAM + 0x994, RAM + 0x8DC, RAM + 0xF0, 8),
    )
    for debut, fin, groupe, entree, description, source, longueur in cas:
        thumb.cpu.mem_write(DONNEES, b"\x5A")
        assert thumb.executer(debut, fin, groupe, DONNEES) == entree
        assert thumb.cpu.mem_read(DONNEES, 1) == b"\x01"
        assert lire_mot(thumb, entree) == description
        assert unpack("<5I", thumb.cpu.mem_read(description, 20)) == (0x100, source, longueur, 0, 0)
    return len(cas)


def verifier_reference(thumb, modele):
    fn = modele.bms_reference_de_capacite
    fn.argtypes = [c.c_uint16]
    fn.restype = c.c_uint32
    restante = modele.bms_capacite_restante
    restante.argtypes = [c.c_uint32, c.c_uint8]
    restante.restype = c.c_uint32
    thumb.cpu.reg_write(UC_ARM_REG_R6, 9772)
    for coefficient in range(65536):
        pourcentage = coefficient & 0xFF
        avant = bytearray(b"\xA5" * 20)
        avant[0] = pourcentage
        thumb.cpu.mem_write(CHARGE, bytes(avant))
        thumb.cpu.mem_write(COEFFICIENT, pack("<H", coefficient))
        tranche(thumb, 0x080093C2, 0x080093D8, ((0x08018266, 0x08018288), (0x08013034, 0x08013052)))
        reference = fn(coefficient)
        pack_into("<II", avant, 8, reference, restante(reference, pourcentage))
        assert thumb.cpu.mem_read(CHARGE, len(avant)) == avant, coefficient
        assert lire_mot(thumb, MIROIR) == reference, coefficient
    return 65536


def verifier_projection(thumb, modele):
    fn = modele.bms_projeter_extrait_capacite
    fn.argtypes = [c.POINTER(c.c_uint8), c.c_uint16, c.c_uint32, c.c_uint32]
    fn.restype = None
    hasard = Random(0x0801537C)
    bornes = (0, 9, 10, 11, 9750, 9772, 10000, 655350, 655360, MASQUE32)
    cas = [(hasard.getrandbits(16), restante, reference) for restante, reference in product(bornes, repeat=2)]
    cas += [(hasard.getrandbits(16), hasard.getrandbits(32), hasard.getrandbits(32)) for _ in range(4096)]

    for cycles, restante, reference in cas:
        avant = hasard.randbytes(13)
        source = pack("<BBHIII", 0, 0, cycles, 0, reference, restante)
        thumb.cpu.mem_write(CHARGE, source)
        thumb.cpu.mem_write(EXTRAIT, avant)
        tranche(thumb, 0x080156DA, 0x08015726)
        extrait = (c.c_uint8 * 6)()
        fn(extrait, cycles, restante, reference)
        assert thumb.cpu.mem_read(EXTRAIT, len(avant)) == bytes(extrait) + avant[6:]
    return len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path, help="Bibliothèque du pseudo-C BMS")
    modele = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    image = (RACINE / "xiaomi.scooter.5pro-mcu-0007.bin").read_bytes()[:0x19800]
    assert sha256(image).hexdigest() == "f60ef240f120317a2b9c02515ed3393a395e378ca039a7d86c0715a9533a46e3"
    thumb = RoutineThumb(image, BASE)
    descripteurs = verifier_descripteurs(thumb)
    reference = verifier_reference(thumb, modele)
    projection = verifier_projection(thumb, modele)
    print(f"{descripteurs} descripteurs confirmés")
    print(f"{reference} références et estimations comparées")
    print(f"{projection} projections comparées")
    print(f"{reference + projection} comparaisons exactes")


if __name__ == "__main__":
    main()
