"""Comparer les écritures des tables de rappels du RomPatch 1 au modèle C."""

import argparse
import ctypes as c
from hashlib import sha256
from pathlib import Path
from random import Random
from struct import pack

from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE
from unicorn.arm_const import UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3

from verifier_rompatch_utilitaires import DONNEES, RomPatchThumb, interface


TAILLE_RAM = 0x10000
OPTIONS = 0x0020674C
ECRIRE = c.CFUNCTYPE(None, c.c_void_p, c.c_uint32, c.c_uint32)


class TablesThumb(RomPatchThumb):
    def __init__(self, source):
        super().__init__(source)
        self.vm.mem_map(0, 0x2000)
        self.vm.mem_write(0x400, source[0x400:0x2FC8])
        self.vm.mem_write(0x2000, source[0x2000:0x2FC8])
        self.ecritures = []
        self.lectures = []
        self.vm.hook_add(UC_HOOK_MEM_WRITE, self.ecrire,
                         begin=DONNEES, end=DONNEES + TAILLE_RAM - 1)
        self.vm.hook_add(UC_HOOK_MEM_READ, self.lire,
                         begin=DONNEES, end=DONNEES + TAILLE_RAM - 1)

    def ecrire(self, vm, operation, adresse, taille, mot, contexte):
        self.ecritures.append((adresse, taille, mot))

    def lire(self, vm, operation, adresse, taille, mot, contexte):
        self.lectures.append((adresse, taille))


def verifier_rappels_vides(thumb, dll):
    fonction = interface(dll, "rappel_vide", None)
    registres = (UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3)
    rng = Random(0x1814)
    instructions = []

    def noter_instruction(cpu, adresse, taille, donnees):
        instructions.append((adresse, taille))

    initial = rng.randbytes(TAILLE_RAM)
    thumb.vm.mem_write(DONNEES, initial)
    for adresse in (0x1814, 0x1860, 0x1D20):
        hook = thumb.vm.hook_add(UC_HOOK_CODE, noter_instruction)
        try:
            for _ in range(256):
                mots = tuple(rng.getrandbits(32) for _ in range(4))
                instructions.clear()
                thumb.lectures.clear()
                thumb.ecritures.clear()
                fonction()
                assert thumb.executer(adresse, *mots) == mots[0]
                assert tuple(thumb.vm.reg_read(r) for r in registres) == mots[1:]
                assert instructions == [(adresse, 2)] and not thumb.lectures and not thumb.ecritures
        finally:
            thumb.vm.hook_del(hook)
        assert thumb.vm.mem_read(DONNEES, TAILLE_RAM) == initial
        print(f"0x{adresse:08X} : 256 retours sans effet")


def verifier(thumb, dll):
    rng = Random(0x1FB8)
    for adresse, suffixe, nombre, options_lues in (
        (0x1862, "renseigner_rappel_1862", 1, False),
        (0x1D22, "renseigner_rappel_1d22", 1, False),
        (0x1A60, "renseigner_table_1a60", 29, True),
        (0x1FB8, "renseigner_rappels_octets", 11, False),
        (0x24CE, "renseigner_table_24ce", 4, False),
        (0x1816, "renseigner_table_1816", 6, False),
    ):
        types = (c.c_uint8, ECRIRE, c.c_void_p) if options_lues else (ECRIRE, c.c_void_p)
        fonction = interface(dll, suffixe, None, *types)
        for options in range(256):
            initial = bytearray(rng.randbytes(TAILLE_RAM))
            initial[OPTIONS - DONNEES] = options
            thumb.vm.mem_write(DONNEES, bytes(initial))
            thumb.ecritures.clear()
            thumb.lectures.clear()
            thumb.executer(adresse, *(rng.getrandbits(32) for _ in range(4)))
            ecritures_c = []

            @ECRIRE
            def ecrire(_, destination, valeur):
                ecritures_c.append((destination, 4, valeur))

            if options_lues:
                fonction(options, ecrire, None)
            else:
                fonction(ecrire, None)

            nombre_attendu = nombre + (2 if options_lues and options & 4 else 0)
            assert len(ecritures_c) == nombre_attendu
            assert thumb.ecritures == ecritures_c
            assert thumb.lectures == ([(OPTIONS, 1)] if options_lues else [])
            for destination, taille, valeur in ecritures_c:
                offset = destination - DONNEES
                assert 0 <= offset <= TAILLE_RAM - taille
                initial[offset:offset + taille] = pack("<I", valeur)
            assert thumb.vm.mem_read(DONNEES, TAILLE_RAM) == initial
        print(f"0x{adresse:08X} : 256 traces concordantes")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    args = parser.parse_args()
    racine = Path(__file__).resolve().parents[1]
    source = (racine / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    assert sha256(source[:0x2FC8]).hexdigest() == (
        "3d110a35f71c92c2cc6c1127ce68bd8bb28e34c7528df67a9710b8043c75d20c"
    )
    thumb = TablesThumb(source)
    dll = c.CDLL(str(args.bibliotheque.resolve()))
    verifier(thumb, dll)
    verifier_rappels_vides(thumb, dll)


if __name__ == "__main__":
    main()
