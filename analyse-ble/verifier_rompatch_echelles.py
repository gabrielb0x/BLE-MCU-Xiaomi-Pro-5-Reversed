"""Vérifier le calcul d'indice des quatre tables numériques du RomPatch 2."""

import argparse
import ctypes as c
from hashlib import sha256
from pathlib import Path
from random import Random
from struct import pack, unpack

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0
from unicorn.arm_const import UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_FPSCR
from unicorn.arm_const import UC_ARM_REG_S0, UC_ARM_REG_S2, UC_ARM_REG_S3

from verifier_rompatch_utilitaires import RomPatchThumb, interface


CONTEXTE = 0x00206958
ECHELLES = 0x00201000
TABLE = 0x00206524
COPIE_ROM = 0x00059FA8
MOT = c.c_uint32
LONGUEURS = (4, 8, 8, 16)


class Echelles(c.Structure):
    _fields_ = [("actif", c.c_uint8), ("masque", c.c_uint16), ("echelles", c.c_uint8 * 4)]


class Tables(c.Structure):
    _fields_ = [(nom, c.POINTER(c.c_float)) for nom in ("courte", "intermediaire", "speciale", "longue")]


class EchellesThumb(RomPatchThumb):
    def __init__(self, source):
        super().__init__(source, avec_vfp=True)
        self.vm.mem_map(COPIE_ROM & ~4095, 0x1000)
        self.vm.hook_add(UC_HOOK_CODE, self.copier, begin=COPIE_ROM, end=COPIE_ROM)
        for adresse in (0x0021BC28, 0x0021BC3A, 0x0021BBB6):
            self.vm.hook_add(UC_HOOK_CODE, self.litteraux, begin=adresse, end=adresse)
        self.vm.mem_write(CONTEXTE + 4, pack("<I", ECHELLES))
        self.copies = []
        self.diviseurs = []

    def litteraux(self, cpu, adresse, taille, donnees):
        registre = UC_ARM_REG_S3 if adresse == 0x0021BC3A else UC_ARM_REG_S2
        self.diviseurs.append(cpu.reg_read(registre))
        if adresse == 0x0021BBB6:
            self.cible = cpu.reg_read(UC_ARM_REG_S0)

    def copier(self, cpu, adresse, taille, donnees):
        destination, source, longueur = (
            cpu.reg_read(r) for r in (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2)
        )
        assert longueur in (32, 64)
        cpu.mem_write(destination, bytes(cpu.mem_read(source, longueur)))
        self.copies.append((source, longueur))
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))


def f32(valeur):
    return c.c_float(valeur).value


def verifier(natif, dll):
    fn = interface(dll, "indice_candidat_avec_echelle", MOT, MOT, MOT, c.POINTER(Echelles),
                   c.POINTER(Tables))
    rng = Random(0x21BBF0)
    mesures = (0, 1, 999, 1000, 0x00FFFFFF, 0x01000001, 0xFFFFFFFF)
    choix_connus = (9, 10, 11, 12)
    for cas in range(8192):
        choix = choix_connus[cas % 4] if cas % 7 else rng.choice((0, 8, 13, 31, 32, 255, 256, 0xFFFFFFFF))
        mesure = rng.choice(mesures) if cas % 4 else rng.getrandbits(32)
        actif = 0 if cas & 8 else rng.choice((1, 0xFF))
        masque = (1 << choix) if choix < 16 and (cas & 16) else 0
        echelles = (c.c_uint8 * 4)(*(rng.choice((0, 1, 10, 100, 255, rng.randrange(256))) for _ in range(4)))
        etat = Echelles(actif, masque, echelles)
        contexte = bytearray(rng.randbytes(0x60))
        contexte[:3] = pack("<BH", actif, masque)
        contexte[0x56:0x58] = bytes(echelles[:2])
        contexte[0x58] = echelles[2]
        contexte[0x59] = echelles[3]
        natif.vm.mem_write(ECHELLES, bytes(contexte))

        proche = f32(f32(mesure) / 1000)
        facteur = 1.0
        if choix in choix_connus and not masque and actif:
            diviseur = 10 if choix == 11 else 100
            facteur = f32(echelles[choix - 9] / diviseur)
            if facteur:
                proche = f32(proche / facteur)
        borne = (0.0, float("nan"), float("inf"), -float("inf"), proche)
        listes = [
            [rng.choice(borne) if i % 4 == 0 else proche + rng.randrange(-128, 128)
             for i in range(longueur)]
            for longueur in LONGUEURS
        ]
        natif.vm.mem_write(TABLE - 0x50, b"".join(pack(f"<{len(v)}f", *v) for v in listes))
        tableaux = [(c.c_float * len(liste))(*liste) for liste in listes]
        tables = Tables(*tableaux)
        natif.copies.clear()
        natif.diviseurs.clear()
        natif.vm.reg_write(UC_ARM_REG_FPSCR, 0)
        observe = natif.executer(0x0021BBF0, choix, mesure, 0, 0)
        assert observe == fn(choix, mesure, c.byref(etat), c.byref(tables)), (choix, cas, observe)
        assert natif.diviseurs[-1:] == ([0x42C80000] if choix in choix_connus else [0x447A0000])
        assert 0x447A0000 in natif.diviseurs
        if choix in choix_connus and not masque and actif:
            assert natif.diviseurs[0] == (0x41200000 if choix == 11 else 0x42C80000)
        if choix in choix_connus and facteur:
            assert natif.cible == unpack("<I", pack("<f", proche))[0]
        elif choix in choix_connus:
            magnitude = natif.cible & 0x7FFFFFFF
            indicateurs = natif.vm.reg_read(UC_ARM_REG_FPSCR)
            if mesure == 0:
                assert magnitude > 0x7F800000 and indicateurs & 1
            else:
                assert magnitude == 0x7F800000 and indicateurs & 2
        copie_attendue = {10: [(TABLE - 0x40, 32)], 11: [(TABLE - 0x20, 32)], 12: [(TABLE, 64)]}
        assert natif.copies == copie_attendue.get(choix, [])
        assert natif.vm.mem_read(ECHELLES, len(contexte)) == contexte
    print("0x0021BBF0 : 8192 résultats et traces concordants")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    args = parser.parse_args()
    racine = Path(__file__).resolve().parents[1]
    source = (racine / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    assert sha256(source[0x5DC8:0x9FF4]).hexdigest() == (
        "589b43252b55de6bce855b9ba5dcf71e066e6461cf2e5fbb58aee3c91c631f7c"
    )
    verifier(EchellesThumb(source), c.CDLL(str(args.bibliotheque.resolve())))


if __name__ == "__main__":
    main()
