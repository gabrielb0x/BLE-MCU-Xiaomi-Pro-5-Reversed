"""Comparer les six relais de contexte du RomPatch 2 au Thumb livré."""

import argparse
import ctypes as c
from hashlib import sha256
from pathlib import Path
from random import Random
from struct import pack, unpack

from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_WRITE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1
from unicorn.arm_const import UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5

from verifier_rompatch_utilitaires import RETOUR, RomPatchThumb, interface


REGISTRES = (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
             UC_ARM_REG_R4, UC_ARM_REG_R5)
ENTREES = tuple(0x0021800C + 0x2C * voie for voie in range(6))
RAPPELS = 0x00206970
SAUVEGARDES = 0x20201F20
ADRESSE_RAPPEL = 0x00100000
U32 = c.c_uint32


class Sauvegarde(c.Structure):
    _fields_ = [(nom, U32) for nom in ("r4", "r5", "retour_thumb")]


class Arguments(c.Structure):
    _fields_ = [(f"r{i}", U32) for i in range(4)]


class Registres(c.Structure):
    _fields_ = [("arguments", Arguments), ("r4", U32), ("r5", U32)]


RAPPEL = c.CFUNCTYPE(None, c.POINTER(Sauvegarde), c.POINTER(Arguments))


class RelaisThumb(RomPatchThumb):
    def __init__(self, source):
        super().__init__(source)
        self.vm.mem_map(SAUVEGARDES & ~0xFFF, 0x1000)
        self.vm.mem_map(ADRESSE_RAPPEL, 0x1000)
        self.vm.hook_add(UC_HOOK_CODE, self.appeler,
                         begin=ADRESSE_RAPPEL, end=ADRESSE_RAPPEL + 11)
        self.vm.hook_add(UC_HOOK_MEM_WRITE, self.ecrire,
                         begin=SAUVEGARDES, end=SAUVEGARDES + 95)

    def ecrire(self, vm, operation, adresse, taille, mot, contexte):
        self.ecritures.append((adresse, taille, mot))

    def appeler(self, vm, adresse, taille, donnees):
        self.rappels.append(adresse)
        assert adresse == ADRESSE_RAPPEL + 2 * self.voie
        assert tuple(vm.reg_read(r) for r in REGISTRES[:4]) == self.entrees[:4]
        assert vm.reg_read(UC_ARM_REG_R4) == adresse | 1
        assert vm.reg_read(UC_ARM_REG_R5) == RETOUR | 1
        base = SAUVEGARDES + 16 * self.voie
        assert unpack("<III", vm.mem_read(base, 12)) == (*self.entrees[4:], RETOUR | 1)
        vm.mem_write(base, pack("<II", *self.sorties[2:]))
        vm.reg_write(UC_ARM_REG_R0, self.sorties[0])
        vm.reg_write(UC_ARM_REG_R1, self.sorties[1])
        vm.reg_write(UC_ARM_REG_PC, vm.reg_read(UC_ARM_REG_LR))


def verifier(thumb, dll):
    relayer = interface(dll, "relayer_contexte", None, c.c_uint, c.POINTER(Sauvegarde),
                        c.POINTER(Registres), U32, c.POINTER(RAPPEL))
    rng = Random(0x21800C)
    for voie, adresse in enumerate(ENTREES):
        for essai in range(512):
            presence_rappel = essai % 2 == 1
            entrees = tuple(rng.getrandbits(32) for _ in REGISTRES)
            sorties = tuple(rng.getrandbits(32) for _ in range(4))
            initial = rng.randbytes(16 * len(ENTREES))
            thumb.voie, thumb.entrees, thumb.sorties = voie, entrees, sorties
            thumb.rappels, thumb.ecritures = [], []
            table_thumb = [ADRESSE_RAPPEL + 2 * i + 1 for i in range(len(ENTREES))]
            table_thumb[voie] *= presence_rappel
            thumb.vm.mem_write(RAPPELS, pack("<6I", *table_thumb))
            thumb.vm.mem_write(SAUVEGARDES, initial)
            for registre, mot in zip(REGISTRES[4:], entrees[4:], strict=True):
                thumb.vm.reg_write(registre, mot)
            thumb.executer(adresse, *entrees[:4])

            zones = (Sauvegarde * len(ENTREES))(
                *(Sauvegarde(*unpack("<III", initial[i:i + 12]))
                  for i in range(0, len(initial), 16))
            )
            table_c = (RAPPEL * len(ENTREES))()
            registres = Registres(Arguments(*entrees[:4]), *entrees[4:])
            appels = []

            @RAPPEL
            def rappel(sauvegarde, arguments):
                appels.append(ADRESSE_RAPPEL + 2 * voie)
                assert bytes(sauvegarde.contents) == pack("<III", *entrees[4:], RETOUR | 1)
                assert bytes(arguments.contents) == pack("<IIII", *entrees[:4])
                sauvegarde.contents.r4, sauvegarde.contents.r5 = sorties[2:]
                arguments.contents.r0, arguments.contents.r1 = sorties[:2]

            if presence_rappel:
                table_c[voie] = rappel
            relayer(voie, zones, c.byref(registres), RETOUR | 1, table_c)
            assert appels == thumb.rappels
            attendu = (*unpack("<IIII", bytes(registres.arguments)), registres.r4, registres.r5)
            assert tuple(thumb.vm.reg_read(r) for r in REGISTRES) == attendu
            base = SAUVEGARDES + 16 * voie
            assert thumb.ecritures == [(base, 4, entrees[4]), (base + 4, 4, entrees[5]),
                                       (base + 8, 4, RETOUR | 1)]
            assert thumb.vm.mem_read(SAUVEGARDES, len(initial)) == b"".join(
                bytes(zone) + initial[i + 12:i + 16]
                for i, zone in zip(range(0, len(initial), 16), zones, strict=True))
        print(f"0x{adresse:08X} : 512 cas concordants")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    args = parser.parse_args()
    racine = Path(__file__).resolve().parents[1]
    source = (racine / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    assert sha256(source[0x5DC8:0x9FF4]).hexdigest() == (
        "589b43252b55de6bce855b9ba5dcf71e066e6461cf2e5fbb58aee3c91c631f7c"
    )
    verifier(RelaisThumb(source), c.CDLL(str(args.bibliotheque.resolve())))


if __name__ == "__main__":
    main()
