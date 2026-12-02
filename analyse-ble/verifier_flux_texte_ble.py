"""Vérifier les curseurs et les enveloppes du formateur BLE, en mémoire privée."""

import argparse
import ctypes as c
from pathlib import Path
from random import Random
from struct import pack, unpack

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import AppPatchNumerique, PILE


RAM = 0x00200000
SORTIE = RAM + 0x100
CURSEUR = RAM + 0x200
FORMAT = RAM + 0x300
ARGUMENTS = RAM + 0x400
COEUR = 0x00828F24
ECRIRE = 0x00829EB9
LIRE_FORMAT = 0x00829E89
U8 = c.c_uint8
MOT = c.c_uint32
OCTETS = c.POINTER(U8)
POSITION = c.POINTER(OCTETS)
EMETTRE = c.CFUNCTYPE(None, MOT, POSITION)
FORMATER = c.CFUNCTYPE(MOT, OCTETS, c.POINTER(MOT), POSITION, EMETTRE)


def lier(dll, nom, resultat, *types):
    fonction = getattr(dll, "ble_flux_" + nom)
    fonction.argtypes, fonction.restype = types, resultat
    return fonction


class FluxThumb(AppPatchNumerique):
    def __init__(self, image):
        super().__init__(image)
        self.cpu.mem_map(RAM, 0x10000)
        self.cpu.hook_add(UC_HOOK_CODE, self.formater, begin=COEUR, end=COEUR)

    def formater(self, cpu, adresse, taille, donnees):
        contexte = cpu.reg_read(UC_ARM_REG_R0)
        arguments = cpu.reg_read(UC_ARM_REG_R1)
        sortie, curseur, lire, format_, compteur = unpack("<5I", cpu.mem_read(contexte + 4, 20))
        assert sortie == ECRIRE and lire == LIRE_FORMAT and compteur == 0
        assert format_ == FORMAT and arguments == self.adresse_arguments
        assert tuple(unpack("<4I", cpu.mem_read(arguments, 16))) == self.mots
        (destination,) = unpack("<I", cpu.mem_read(curseur, 4))
        assert destination == SORTIE + self.debut
        if self.production:
            cpu.mem_write(destination, self.production)
        cpu.mem_write(curseur, pack("<I", destination + len(self.production)))
        self.appels += 1
        cpu.reg_write(UC_ARM_REG_R0, self.resultat)
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))


def verifier_curseurs(thumb, dll):
    lire = lier(dll, "lire_octet", U8, POSITION)
    ecrire = lier(dll, "ecrire_octet", None, MOT, POSITION)
    rng = Random(0x829E88)
    for valeur in range(256):
        for _ in range(4):
            debut = rng.randrange(48)
            initial = bytearray(rng.randbytes(64))
            initial[debut] = valeur
            tampon = (U8 * 64).from_buffer_copy(initial)
            adresse = c.addressof(tampon)
            curseur = c.cast(adresse + debut, OCTETS)
            thumb.cpu.mem_write(SORTIE, bytes(initial))
            descripteur = rng.randbytes(16) + pack("<I", SORTIE + debut) + rng.randbytes(4)
            thumb.cpu.mem_write(CURSEUR, descripteur)
            assert thumb.executer(0x829E88, False, CURSEUR, 0, 0, 0) == lire(c.byref(curseur)) == valeur
            assert c.cast(curseur, c.c_void_p).value == adresse + debut + 1
            assert thumb.cpu.mem_read(CURSEUR, 24) == descripteur[:16] + pack("<I", SORTIE + debut + 1) + descripteur[20:]
            assert thumb.cpu.mem_read(SORTIE, 64) == bytes(tampon) == initial

            mot = (rng.getrandbits(24) << 8) | valeur
            tampon[debut] = valeur ^ 0xFF
            thumb.cpu.mem_write(SORTIE + debut, bytes([valeur ^ 0xFF]))
            curseur = c.cast(adresse + debut, OCTETS)
            thumb.cpu.mem_write(CURSEUR, pack("<I", SORTIE + debut) + descripteur[20:])
            ecrire(mot, c.byref(curseur))
            thumb.executer(0x829EB8, False, mot, CURSEUR, 0, 0)
            assert c.cast(curseur, c.c_void_p).value == adresse + debut + 1
            assert thumb.cpu.mem_read(CURSEUR, 8) == pack("<I", SORTIE + debut + 1) + descripteur[20:]
            assert thumb.cpu.mem_read(SORTIE, 64) == bytes(tampon) == initial
    print("0x00829E88 et 0x00829EB8 : 1024 comparaisons par entrée")


def verifier_enveloppes(thumb, dll):
    rng = Random(0x829E92)
    emettre = EMETTRE(("ble_flux_ecrire_octet", dll))
    for adresse, nom in ((0x829E92, "formater"), (0x828BB0, "formater_chaine"),
                         (0x828BD4, "formater_variadique")):
        directe = adresse == 0x829E92
        types = (OCTETS, POSITION, c.POINTER(MOT), EMETTRE, FORMATER) if directe else (
            OCTETS, OCTETS, c.POINTER(MOT), FORMATER)
        fonction = lier(dll, nom, MOT, *types)
        for cas in range(2048):
            initial = rng.randbytes(64)
            texte = (U8 * 8).from_buffer_copy(rng.randbytes(7) + b"\x00")
            tampon = (U8 * 64).from_buffer_copy(initial)
            thumb.debut = rng.randrange(32)
            thumb.production = rng.randbytes(cas % 16)
            thumb.mots = tuple(rng.getrandbits(32) for _ in range(4))
            thumb.resultat = rng.getrandbits(32)
            thumb.appels = 0
            thumb.adresse_arguments = PILE - 8 if adresse == 0x828BD4 else ARGUMENTS
            thumb.cpu.mem_write(SORTIE, initial)
            thumb.cpu.mem_write(FORMAT, bytes(texte))
            thumb.cpu.mem_write(ARGUMENTS, pack("<4I", *thumb.mots))
            thumb.cpu.mem_write(CURSEUR, pack("<I", SORTIE + thumb.debut))
            thumb.cpu.mem_write(PILE, pack("<2I", *thumb.mots[2:]))
            arguments = (MOT * 4)(*thumb.mots)
            destination = c.cast(c.addressof(tampon) + thumb.debut, OCTETS)
            observations = []

            @FORMATER
            def formater(format_, mots, curseur, ecrire):
                observations.append((bytes(format_[:8]), tuple(mots[:4])))
                for octet in thumb.production:
                    ecrire(octet, curseur)
                return thumb.resultat

            if directe:
                modele = fonction(texte, c.byref(destination), arguments, emettre, formater)
                natif = thumb.executer(adresse, False, FORMAT, CURSEUR, ARGUMENTS, ECRIRE)
                (position,) = unpack("<I", thumb.cpu.mem_read(CURSEUR, 4))
                assert position == SORTIE + thumb.debut + len(thumb.production)
                assert c.cast(destination, c.c_void_p).value == c.addressof(tampon) + position - SORTIE
            else:
                modele = fonction(destination, texte, arguments, formater)
                registres = thumb.mots[:2] if adresse == 0x828BD4 else (ARGUMENTS, 0)
                natif = thumb.executer(adresse, False, SORTIE + thumb.debut, FORMAT, *registres)
            assert modele == natif == thumb.resultat
            assert thumb.appels == 1 and observations == [(bytes(texte), thumb.mots)]
            suite = thumb.production + (b"" if directe else b"\0")
            fin = thumb.debut + len(suite)
            assert thumb.cpu.mem_read(SORTIE, 64) == bytes(tampon) == initial[:thumb.debut] + suite + initial[fin:]
        print(f"0x{adresse:08X} : 2048 comparaisons")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    args = parser.parse_args()
    racine = Path(__file__).resolve().parents[1]
    source = (racine / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    thumb = FluxThumb(extract_app_patch(source))
    dll = c.CDLL(str(args.bibliotheque.resolve()))
    verifier_curseurs(thumb, dll)
    verifier_enveloppes(thumb, dll)


if __name__ == "__main__":
    main()
