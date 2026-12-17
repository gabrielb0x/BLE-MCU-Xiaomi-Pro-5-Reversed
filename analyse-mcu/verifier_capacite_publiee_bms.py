"""Comparer le producteur BMS de la capacité restante dans une RAM synthétique."""

import argparse
import ctypes as c
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, pack_into, unpack, unpack_from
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


def verifier_indice(thumb, modele, image):
    fn = modele.bms_indice_capacite
    fn.argtypes = [c.c_uint16, c.c_uint16, c.c_uint8, c.POINTER(c.c_uint16), c.POINTER(c.c_uint16)]
    fn.restype = c.c_uint8
    axe = unpack_from("<10I", image, 0x08019F84 - BASE)
    ordonnees = unpack_from("<10H", image, 0x0801A4D8 - BASE)
    assert axe == (0, 50, 200, 700, 1400, 2000, 2500, 4000, 5000, 6000)
    assert ordonnees == (0, 10, 50, 100, 200, 300, 400, 500, 600, 700)
    appels = (
        (0x0800ADA8, 0x0800ADE4), (0x0800AE9C, 0x0800AEB0),
        (0x08012E68, 0x08012E74), (0x08012EB8, 0x08012ED0),
        (0x08012F54, 0x08012F60), (0x08013004, 0x08013010),
        (0x08013034, 0x08013058), (0x080130A4, 0x080130CC),
        (0x080181EA, 0x08018222), (0x08018266, 0x08018288),
        (0x0801838A, 0x080183B4), (0x080184EC, 0x080184F4),
        (0x08018B22, 0x08018BD4), (0x08019150, 0x08019170),
        (0x080192B8, 0x08019306),
    )

    def perte_en_q16(delta):
        for i, borne in enumerate(axe[1:]):
            if delta < borne:
                fraction = ((delta - axe[i]) << 16) // (borne - axe[i])
                return ordonnees[i] + ((fraction * (ordonnees[i + 1] - ordonnees[i])) >> 16)
        return ordonnees[-1]

    coefficients = (0, 1, 299, 300, 301, 399, 400, 619, 620, 699, 700, 701, 919,
                    920, 921, 999, 1000, 1001, 1299, 1300, 1301, 65534, 65535)
    poids_limites = (0, 1, 5, 9, 10, 11, 255)
    cycles_limites = sorted({n + d for n in axe for d in (-1, 0, 1) if n + d >= 0}
                           | {65535, MASQUE32})
    cas = [(k, w, cycles, 0, False) for k, w, cycles in product(coefficients, poids_limites, cycles_limites)]
    hasard = Random(0x080090D8)
    cas += [(hasard.getrandbits(16), hasard.getrandbits(8), hasard.getrandbits(32),
             hasard.choice((0, hasard.getrandbits(32))), bool(hasard.getrandbits(1))) for _ in range(4096)]

    for k, poids, cycles, baseline, baisse in cas:
        perte = perte_en_q16(max(0, cycles - baseline))
        penalise = (k - perte) & 0xFFFF
        baisse = baisse and penalise < 0xFFFF
        poids_final = max(0, poids - baisse)
        thumb.cpu.mem_write(RAM + 0x1311, bytes((1, 4, 20, 1, 1, 1, 1)))
        thumb.cpu.mem_write(RAM + 0x1354, pack("<HB", k, poids))
        thumb.cpu.mem_write(RAM + 0x12B5, bytes((poids, 0, 0)))
        thumb.cpu.mem_write(RAM + 0x128B, pack("<I", baseline))
        thumb.cpu.mem_write(RAM + 0x1304, pack("<H", penalise + baisse))
        thumb.cpu.mem_write(RAM + 0x13B3, pack("<I", cycles))
        for adresse, n in ((CHARGE + 1, 1), (RAM + 0x13C1, 4)):
            thumb.cpu.mem_write(adresse, b"\xFF" * n)
        thumb.executer(0x080090D8, 0x08009488, appels=appels)

        brute = c.c_uint16()
        corrigee = c.c_uint16()
        publie = fn(k, perte, poids_final, c.byref(brute), c.byref(corrigee))
        assert thumb.cpu.mem_read(CHARGE + 1, 1) == bytes((publie,))
        assert thumb.cpu.mem_read(RAM + 0x13C1, 4) == pack("<HH", brute.value, corrigee.value)
        assert thumb.cpu.mem_read(RAM + 0x1304, 2) == pack("<H", penalise)
        assert lire_mot(thumb, RAM + 0x128B) == min(baseline, cycles)
        assert thumb.cpu.mem_read(RAM + 0x12B5, 1) == bytes((poids_final,))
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
    indice = verifier_indice(thumb, modele, image)
    print(f"{descripteurs} descripteurs confirmés")
    print(f"{reference} références et estimations comparées")
    print(f"{projection} projections comparées")
    print(f"{indice} indices et états de cycles comparés")
    print(f"{reference + projection + indice} comparaisons exactes")


if __name__ == "__main__":
    main()
