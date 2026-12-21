"""Comparer les vues locales et leur mémoire au Thumb de la 5 Pro."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from random import Random
from struct import pack

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import AppPatchNumerique


RAM = 0x00200000
DEBUT = 0x00207E00
FIN = 0x00208960
VUE = 0x00207E06
TABLE = 0x00207E09
GLYPHE = 0x00207E03
CENTAINE = 0x00207E02
UNITES = 0x00208299
CONTEXTE = 0x0020828E
MESURE = 0x002082CE
NIVEAU = 0x00208309
ANIMATION_ORDINAIRE = 0x00208549
MEMO_CHARGE = 0x0020855E
MEMO_TEMPORAIRE = 0x00208560
ANIMATION_CHARGE = 0x00208624
VARIANTE = 0x002086E5
COMPTEURS = 0x002088A6
INDICATEURS = 0x002088B0


class Banc:
    def __init__(self, firmware, modele):
        image = extract_app_patch(firmware.read_bytes())
        self.thumb = AppPatchNumerique(image)
        self.thumb.cpu.mem_map(RAM, 0x10000)
        self.alea = Random(0x0081394E)
        self.modele = modele

    def preparer(self, adresse_vue, valeur_vue, variante, unite, changement):
        initial = bytearray(self.alea.randbytes(FIN - DEBUT))
        initial[adresse_vue - DEBUT] = valeur_vue
        initial[VARIANTE - DEBUT] = variante
        initial[UNITES - DEBUT:UNITES - DEBUT + 2] = bytes((0x39, 0xA4))
        initial[UNITES - DEBUT + (variante == 4)] = unite
        memorisee = (unite + 1) & 255 if changement else unite
        for memo in (MEMO_CHARGE, MEMO_TEMPORAIRE):
            initial[memo - DEBUT + (variante == 4)] = memorisee
        return initial

    def comparer(self, adresse, fonction, initial, arguments, registres=(0, 0, 0, 0)):
        attendu = c.create_string_buffer(bytes(initial), len(initial))
        ptr = lambda a: c.byref(attendu, a - DEBUT)
        self.thumb.cpu.mem_write(DEBUT, bytes(initial))
        fonction(*arguments(ptr))
        self.thumb.executer(adresse, False, *registres)
        resultat = bytes(self.thumb.cpu.mem_read(DEBUT, len(initial)))
        assert resultat == bytes(attendu), (hex(adresse), [
            (hex(DEBUT + i), a, b)
            for i, (a, b) in enumerate(zip(resultat, bytes(attendu), strict=True)) if a != b
        ])

    def verifier_transition(self):
        fn = self.modele.ble_afficheur_transition_unite
        fn.argtypes = (c.c_void_p, c.c_void_p, c.c_uint8)
        fn.restype = None
        n = 0
        for unite, variante, memo, changement in product(range(256), (0, 4),
                                                        (MEMO_CHARGE, MEMO_TEMPORAIRE), (False, True)):
            initial = self.preparer(VUE, 6, variante, unite, changement)
            adresse = memo + (variante == 4)
            self.comparer(0x0081394E, fn, initial, lambda ptr: (
                ptr(INDICATEURS), ptr(adresse), unite), (variante, adresse, unite, 0))
            n += 1
        return n

    def verifier_ordinaire(self):
        fn = self.modele.ble_afficheur_vue_ordinaire
        fn.argtypes = (c.c_void_p, c.c_void_p, c.c_void_p, c.c_uint8, c.c_uint8,
                       c.c_uint8, c.c_uint16, c.c_void_p)
        fn.restype = None
        seuils = (0, 1, 9, 10, 11, 99, 100, 101, 159, 160, 161, 255, 256, 257,
                  2559, 2560, 2561, 65534, 65535)
        valeurs = (*seuils, *(self.alea.randrange(65536) for _ in range(32)))
        n = 0
        for mesure, variante, vue, animation, contexte, unite in product(
                valeurs, (1, 4), (0, 2), (0, 5), (0, 255), (0, 2)):
            initial = self.preparer(VUE, vue, variante, unite, False)
            initial[MESURE - DEBUT:MESURE - DEBUT + 2] = pack("<H", mesure)
            initial[ANIMATION_ORDINAIRE - DEBUT] = animation
            initial[CONTEXTE - DEBUT] = contexte
            self.comparer(0x00813984, fn, initial, lambda ptr: (
                ptr(INDICATEURS), ptr(VUE), ptr(UNITES), variante, animation, contexte, mesure, ptr(TABLE)))
            n += 1
        return n

    def verifier_charge(self):
        fn = self.modele.ble_afficheur_vue_charge
        fn.argtypes = (c.c_void_p, c.c_void_p, c.c_void_p, c.c_void_p, c.c_uint8,
                       c.c_uint8, c.c_void_p, c.c_uint8, c.c_void_p, c.c_void_p)
        fn.restype = None
        n = 0
        for niveau, variante, vue, animation, changement, unite in product(
                range(256), (1, 4), (0, 7), (0, 1), (False, True), (0, 35)):
            initial = self.preparer(VUE, vue, variante, unite, changement)
            initial[NIVEAU - DEBUT] = niveau
            initial[ANIMATION_CHARGE - DEBUT] = animation
            phases = [self.alea.choice((0, 58, 59, 60, 149, 150, 151, 65535)) for _ in range(5)]
            initial[COMPTEURS - DEBUT:COMPTEURS - DEBUT + 10] = pack("<5H", *phases)
            self.comparer(0x00813E3E, fn, initial, lambda ptr: (
                ptr(INDICATEURS), ptr(VUE), ptr(MEMO_CHARGE), ptr(UNITES), variante,
                niveau, ptr(TABLE), initial[CENTAINE - DEBUT], ptr(COMPTEURS), ptr(ANIMATION_CHARGE)))
            n += 1
        return n

    def verifier_temporaire(self):
        fn = self.modele.ble_afficheur_vue_temporaire
        fn.argtypes = (c.c_void_p, c.c_void_p, c.c_void_p, c.c_void_p, c.c_uint8, c.c_uint8)
        fn.restype = None
        n = 0
        for unite, variante, vue, changement in product(range(256), (1, 4), (0, 6), (False, True)):
            initial = self.preparer(VUE, vue, variante, unite, changement)
            self.comparer(0x00813F72, fn, initial, lambda ptr: (
                ptr(INDICATEURS), ptr(VUE), ptr(MEMO_TEMPORAIRE), ptr(UNITES),
                variante, initial[GLYPHE - DEBUT]))
            n += 1
        return n


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    args = parser.parse_args()
    firmware = Path(__file__).resolve().parents[1] / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin"
    banc = Banc(firmware, c.CDLL(str(args.bibliotheque.resolve())))
    for adresse, fn in (
            (0x0081394E, banc.verifier_transition), (0x00813984, banc.verifier_ordinaire),
            (0x00813E3E, banc.verifier_charge), (0x00813F72, banc.verifier_temporaire)):
        print(f"0x{adresse:08X} : {fn()} comparaisons exactes")


if __name__ == "__main__":
    main()
