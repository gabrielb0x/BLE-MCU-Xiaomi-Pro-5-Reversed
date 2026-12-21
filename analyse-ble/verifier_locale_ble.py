"""Vérifier les accesseurs, les sélecteurs et la locale initiale BLE."""

import argparse
import ctypes as c
from pathlib import Path
from random import Random
from struct import pack, pack_into

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1
from unicorn.arm_const import UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_SP

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import AppPatchNumerique, PILE, RETOUR


RAM = 0x00200000
ROM_COMPARER = 0x0005AE38
COMPORTEMENTS = (
    (0x00834DA0, "descriptor_classes", 0x00839DD8, 0x00839DE0),
    (0x00834DCC, "descriptor_locale", 0x00839EE8, 0x00839EF0),
)
CONTEXTE = 0x0020AF5C
CLASSES = 0x00839DE1
NUMERIQUE = 0x00839EF0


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


def verifier_initialisation(natif, dll):
    fonction = dll.ble_initialiser_locale
    fonction.argtypes = (c.POINTER(c.c_uint32), c.POINTER(c.c_uint32))
    fonction.restype = None
    classes, numerique = c.c_uint32(), c.c_uint32()
    fonction(c.byref(classes), c.byref(numerique))
    assert (classes.value, numerique.value) == (CLASSES, NUMERIQUE)

    def auxiliaire(cpu, adresse, taille, donnees):
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    # L'autre initialiseur est indépendant de la locale. La routine FPSCR,
    # les deux sélecteurs et leurs écritures s'exécutent dans le Thumb.
    crochet = natif.cpu.hook_add(UC_HOOK_CODE, auxiliaire, begin=0x0082935A, end=0x0082935A)
    rng = Random(0x0080E4A0)
    try:
        for _ in range(128):
            mots = tuple(rng.getrandbits(32) for _ in range(4))
            avant = bytearray(rng.randbytes(24))
            natif.cpu.mem_write(CONTEXTE, bytes(avant))
            retour, _, fpscr = natif.executer_etat(0x0080E4A0, False, 0x01000010, *mots)
            assert retour == mots[0] and fpscr == 0
            assert tuple(natif.cpu.reg_read(reg) for reg in
                         (UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3)) == mots[1:]
            pack_into("<I", avant, 4, classes.value)
            pack_into("<I", avant, 12, numerique.value)
            assert natif.cpu.mem_read(CONTEXTE, len(avant)) == avant
    finally:
        natif.cpu.hook_del(crochet)
    print("0x0080E4A0 : 128 initialisations concordantes")


def verifier_classes_originales(natif):
    table = bytes(natif.cpu.mem_read(CLASSES, 256))
    assert bytes(natif.cpu.mem_read(CLASSES + 0x101, 1)) == b"\0"
    assert {i for i, classe in enumerate(table) if classe & 1} == {9, 10, 11, 12, 13, 32}
    assert all(table[:128]) and not any(table[128:])

    for code, classe in enumerate(table):
        assert natif.executer(0x0082A210, False, code, 0, 0, 0) == (classe & 1)

    sortie, etat = RAM + 0x400, RAM + 0x500
    for code in range(65536):
        natif.cpu.mem_write(sortie, b"\xA5\xA5\xA5")
        natif.cpu.mem_write(etat, b"\x5A" * 8)
        taille = natif.executer(0x0082A090, False, sortie + 1, code, etat, 0)
        admis = code < 128
        assert taille == (1 if admis else 0xFFFFFFFF)
        assert natif.cpu.mem_read(sortie, 3) == bytes((0xA5, code if admis else 0xA5, 0xA5))
        assert natif.cpu.mem_read(etat, 8) == b"\x5A" * 8
    print("256 classes et 65536 conversions de caractères concordantes")


def verifier_separateur(natif):
    contexte, rappel = RAM + 0x600, RAM + 0x700
    appels = []

    def recevoir(cpu, adresse, taille, donnees):
        appels.append((cpu.reg_read(UC_ARM_REG_R0), cpu.reg_read(UC_ARM_REG_R1)))
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    def arreter(cpu, adresse, taille, donnees):
        cpu.emu_stop()

    crochets = [
        natif.cpu.hook_add(UC_HOOK_CODE, recevoir, begin=rappel, end=rappel),
        natif.cpu.hook_add(UC_HOOK_CODE, arreter, begin=0x00829B5E, end=0x00829B5E),
    ]
    rng = Random(0x00829B48)
    try:
        for _ in range(128):
            argument, compteur = rng.getrandbits(32), rng.getrandbits(32)
            avant = bytearray(rng.randbytes(0x24))
            pack_into("<II", avant, 4, rappel | 1, argument)
            pack_into("<I", avant, 0x20, compteur)
            natif.cpu.mem_write(contexte, bytes(avant))
            natif.cpu.reg_write(UC_ARM_REG_R4, contexte)
            natif.cpu.reg_write(UC_ARM_REG_SP, PILE)
            appels.clear()
            natif.cpu.emu_start(0x00829B49, RETOUR, count=64)
            assert natif.cpu.reg_read(UC_ARM_REG_PC) == 0x00829B5E
            assert appels == [(ord("."), argument)]
            pack_into("<I", avant, 0x20, (compteur + 1) & 0xFFFFFFFF)
            assert natif.cpu.mem_read(contexte, len(avant)) == avant
        natif.cpu.hook_del(crochets.pop())
        print("0x00829B48 : 128 émissions du séparateur décimal concordantes")

        # Le prologue distinct à 0x00829920 mène au même consommateur.
        # Les nombres dyadiques retenus ont une représentation binary64 exacte.
        argument = RAM + 0x800
        nombres = [-0.0, 0.0]
        nombres.extend(signe * i / diviseur for signe in (-1, 1)
                       for i in range(1, 33) for diviseur in (1, 8, 1024))
        total = 0
        for mode in "feg":
            for precision in (0, 1, 2, 3, 6):
                for nombre in nombres:
                    avant = bytearray(0x24)
                    pack_into("<I", avant, 0, 1 << 5)
                    pack_into("<II", avant, 4, rappel | 1, 0)
                    pack_into("<I", avant, 0x1C, precision)
                    natif.cpu.mem_write(contexte, bytes(avant))
                    natif.cpu.mem_write(argument, pack("<d", nombre))
                    appels.clear()
                    retour = natif.executer(0x00829920, False, contexte, ord(mode), argument, 0)
                    attendu = format(nombre, f".{precision}{mode}").encode("ascii")
                    assert retour == 3 and appels == [(octet, 0) for octet in attendu]
                    assert natif.cpu.mem_read(contexte + 0x20, 4) == pack("<I", len(attendu))
                    total += 1
        print(f"0x00829920 : {total} rendus flottants concordants")
    finally:
        for crochet in crochets:
            natif.cpu.hook_del(crochet)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    args = parser.parse_args()
    racine = Path(__file__).resolve().parents[1]
    source = (racine / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    natif = LocaleThumb(extract_app_patch(source))
    dll = c.CDLL(str(args.bibliotheque.resolve()))
    verifier(natif, dll)
    verifier_initialisation(natif, dll)
    verifier_classes_originales(natif)
    verifier_separateur(natif)


if __name__ == "__main__":
    main()
