"""Vérifier les accesseurs de contexte et les deux sélecteurs de locale BLE."""

import argparse
import ctypes as c
from pathlib import Path
from random import Random

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import AppPatchNumerique


RAM = 0x00200000
ROM_COMPARER = 0x0005AE38
COMPORTEMENTS = (
    (0x00834DA0, "descriptor_classes", 0x00839DD8, 0x00839DE0),
    (0x00834DCC, "descriptor_locale", 0x00839EE8, 0x00839EF0),
)


class LocaleThumb(AppPatchNumerique):
    def __init__(self, image):
        super().__init__(image)
        self.cpu.mem_map(RAM, 0x10000)
        self.cpu.mem_map(ROM_COMPARER & ~4095, 0x1000)
        self.cpu.hook_add(UC_HOOK_CODE, self.comparer, begin=ROM_COMPARER, end=ROM_COMPARER)
        self.appels = []

    def chaine(self, adresse):
        return bytes(self.cpu.mem_read(adresse, 32)).split(b"\0", 1)[0]

    def comparer(self, cpu, adresse, taille, donnees):
        gauche, droite = (cpu.reg_read(reg) for reg in (UC_ARM_REG_R0, UC_ARM_REG_R1))
        nom_gauche, nom_droite = self.chaine(gauche), self.chaine(droite)
        self.appels.append((gauche, droite, nom_gauche, nom_droite))
        resultat = (nom_gauche > nom_droite) - (nom_gauche < nom_droite)
        cpu.reg_write(UC_ARM_REG_R0, resultat & 0xFFFFFFFF)
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))


def verifier(natif, dll):
    rng = Random(0x834DCC)
    for adresse, nom in (
        (0x008296AC, "adresse_bloc_caracteres"),
        (0x00828B78, "adresse_pointeur_classes"),
        (0x008296B4, "adresse_mot_erreur"),
    ):
        fonction = getattr(dll, "ble_" + nom)
        fonction.argtypes, fonction.restype = (), c.c_uint32
        for _ in range(512):
            mots = tuple(rng.getrandbits(32) for _ in range(4))
            assert natif.executer(adresse, False, *mots) == fonction()
        print(f"0x{adresse:08X} : 512 cas concordants")

    noms = (None, b"", b"C", b"CC", b"c", b"POSIX", b"C.utf8", b"C\xff", b"\0C", b"C\0x",
            *(bytes([i]) for i in range(256)),
            *(rng.randbytes(rng.randrange(1, 23)) for _ in range(512)))
    for adresse, nom, adresse_c, descriptor in COMPORTEMENTS:
        fonction = getattr(dll, "ble_" + nom)
        fonction.argtypes, fonction.restype = (c.c_char_p,), c.c_uint32
        for texte in noms:
            p = 0 if texte is None else RAM + rng.randrange(1024)
            if p:
                natif.cpu.mem_write(p, texte + bytes(32))
            natif.appels.clear()
            retour = natif.executer(adresse, False, rng.getrandbits(32), p, 0, 0)
            prefixe = texte.split(b"\0", 1)[0] if texte is not None else b""
            assert retour == fonction(texte) == (descriptor if prefixe in (b"", b"C") else 0)
            assert natif.appels == ([(adresse_c, p, b"C", prefixe)] if prefixe else [])
        print(f"0x{adresse:08X} : {len(noms)} cas concordants")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    args = parser.parse_args()
    racine = Path(__file__).resolve().parents[1]
    source = (racine / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    verifier(LocaleThumb(extract_app_patch(source)), c.CDLL(str(args.bibliotheque.resolve())))


if __name__ == "__main__":
    main()
