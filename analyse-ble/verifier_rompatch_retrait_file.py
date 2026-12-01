"""Vérifier le retrait d'un élément dans une file interne du RomPatch 2."""

import argparse
import ctypes as c
from hashlib import sha256
from pathlib import Path
from random import Random
from struct import pack

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1

from verifier_rompatch_utilitaires import File, RomPatchThumb, interface


ETAT_FILE = 0x00206838
REPLI = 0x00206320
MOTS = 0x00206B00
DESCRIPTEURS = 0x00208000
POINTEURS = 0x00202044 + 0x210
ENTRER, SORTIR, NOTIFIER = 0x00026850, 0x0002686A, 0x0003295A
MOT = c.c_uint32
OCTET = c.c_uint8
CONTEXTE = c.c_void_p


class Etat(c.Structure):
    _fields_ = [("file", c.POINTER(File)), ("attente", c.POINTER(MOT)),
                ("masque_octet", c.POINTER(OCTET)), ("repli_retrait", MOT),
                ("repli_notification", MOT)]


ENTREE = c.CFUNCTYPE(MOT, CONTEXTE)
SORTIE = c.CFUNCTYPE(None, CONTEXTE, MOT)
MARQUER = c.CFUNCTYPE(c.c_bool, CONTEXTE, OCTET)
NOTIFICATION = c.CFUNCTYPE(None, CONTEXTE, OCTET, OCTET)


class Rappels(c.Structure):
    _fields_ = [("entrer", ENTREE), ("sortir", SORTIE), ("doit_marquer", MARQUER),
                ("notifier", NOTIFICATION), ("contexte", CONTEXTE)]


class RetraitThumb(RomPatchThumb):
    def __init__(self, source):
        super().__init__(source)
        for page in (ENTRER & ~4095, NOTIFIER & ~4095):
            self.vm.mem_map(page, 0x1000)
        for adresse in (ENTRER, SORTIR, NOTIFIER):
            self.vm.hook_add(UC_HOOK_CODE, self.intercepter, begin=adresse, end=adresse)
        self.vm.mem_write(POINTEURS, pack("<128I", *(DESCRIPTEURS + 4 * i for i in range(128))))

    def intercepter(self, cpu, adresse, taille, donnees):
        r0, r1 = cpu.reg_read(UC_ARM_REG_R0), cpu.reg_read(UC_ARM_REG_R1)
        if adresse == ENTRER:
            cpu.reg_write(UC_ARM_REG_R0, 0xA0000000 + len(self.trace))
            self.trace.append(("entrer",))
        elif adresse == SORTIR:
            self.trace.append(("sortir", r0))
        else:
            self.trace.append(("notifier", r0, r1))
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))


def verifier(natif, dll):
    traiter = interface(dll, "servir_file", MOT, c.POINTER(Etat), c.POINTER(Rappels))
    retirer = interface(dll, "retirer_identifiant", None, c.POINTER(Etat), c.c_int32, c.POINTER(Rappels))
    rng = Random(0x219226)
    for adresse, fn in ((0x219226, traiter), (0x219284, retirer)):
        for essai in range(4096):
            capacite = (1, 2, 3, 5, 11, 16, 31, 255)[essai % 8]
            lecture = rng.randrange(capacite)
            nombre = rng.choice((0, 1, capacite, rng.randrange(capacite + 1)))
            ecriture = (lecture + nombre) % capacite
            mots = (MOT * capacite)(*(rng.getrandbits(32) for _ in range(capacite)))
            pos = (lecture + rng.randrange(max(1, nombre))) % capacite
            identifiant = c.c_int8(mots[pos]).value if essai % 3 else rng.randrange(-128, 128)
            repli = (rng.getrandbits(32), rng.getrandbits(32))
            attente = MOT(rng.getrandbits(32))
            masque_octet = OCTET(rng.getrandbits(8))
            descripteurs = [rng.getrandbits(32) for _ in range(128)]
            en_tete = bytearray(rng.randbytes(44))
            en_tete[0] = masque_octet.value
            en_tete[16:20] = pack("<I", attente.value)
            en_tete[36:] = pack("<IBBBB", MOTS, capacite, lecture, ecriture, nombre)
            natif.vm.mem_write(ETAT_FILE, bytes(en_tete))
            natif.vm.mem_write(MOTS, bytes(mots))
            natif.vm.mem_write(REPLI, pack("<II", *repli))
            natif.vm.mem_write(DESCRIPTEURS, pack("<128I", *descripteurs))
            natif.trace = []
            observe = natif.executer(adresse, identifiant)

            trace = []

            @ENTREE
            def entrer(_):
                garde = 0xA0000000 + len(trace)
                trace.append(("entrer",))
                return garde

            @SORTIE
            def sortir(_, etat):
                trace.append(("sortir", etat))

            @MARQUER
            def marquer(_, indice):
                return bool(descripteurs[indice] & (1 << 26))

            @NOTIFICATION
            def notifier(_, indice, argument):
                trace.append(("notifier", indice, argument))

            rappels = Rappels(entrer, sortir, marquer, notifier, None)
            file = File(mots, capacite, lecture, ecriture, nombre)
            etat = Etat(c.pointer(file), c.pointer(attente), c.pointer(masque_octet), *repli)
            if fn == traiter:
                assert observe == fn(c.byref(etat), c.byref(rappels))
            else:
                fn(c.byref(etat), identifiant, c.byref(rappels))
            assert trace == natif.trace
            en_tete[0] = masque_octet.value
            en_tete[16:20] = pack("<I", attente.value)
            en_tete[40:] = bytes((file.capacite, file.lecture, file.ecriture, file.nombre))
            assert natif.vm.mem_read(ETAT_FILE, len(en_tete)) == en_tete
            assert natif.vm.mem_read(MOTS, c.sizeof(mots)) == bytes(mots)
        print(f"0x{adresse:08X} : 4096 comparaisons exactes")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    args = parser.parse_args()
    racine = Path(__file__).resolve().parents[1]
    source = (racine / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    assert sha256(source[0x5DC8:0x9FF4]).hexdigest() == (
        "589b43252b55de6bce855b9ba5dcf71e066e6461cf2e5fbb58aee3c91c631f7c"
    )
    verifier(RetraitThumb(source), c.CDLL(str(args.bibliotheque.resolve())))


if __name__ == "__main__":
    main()
