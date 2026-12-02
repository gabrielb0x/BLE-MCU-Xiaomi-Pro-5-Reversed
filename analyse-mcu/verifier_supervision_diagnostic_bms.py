"""Vérifier neuf transitions de diagnostic du BMS dans une RAM isolée."""

import argparse
import ctypes as c
from dataclasses import dataclass
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import pack_into, unpack_from

from verifier_grilles_mesures_bms import BASE, EMPREINTE, RACINE, SOURCE, RoutineThumb, interface


RAM = 0x20000000
TAILLE = 0x1800
MODE = 0x080
MAGNITUDE = 0x0FBF


class Etat(c.Structure):
    _fields_ = [("entree", c.c_uint16), ("retour", c.c_uint16), ("indicateurs", c.c_uint8)]


class Profil(c.Structure):
    _fields_ = [("seuil_entree", c.c_int64), ("seuil_retour", c.c_int64),
                ("duree_entree", c.c_uint16), ("duree_retour", c.c_uint16)]


@dataclass(frozen=True)
class Routine:
    debut: int
    fin: int
    mesure: int
    encodage: str
    indicateurs: int
    masque: int
    compteurs: tuple[int, int]
    profil: int
    champs: tuple[int, int, int, int]
    champ_format: str

    def lire_profil(self, image):
        debut, retour, duree, delai = self.champs
        def lire(offset, fmt):
            return unpack_from("<" + fmt, image, self.profil - BASE + offset)[0]

        format_retour = "H" if self.encodage == "I" else self.encodage
        return Profil(lire(debut, self.champ_format), lire(retour, format_retour),
                      lire(duree, "H"), lire(delai, "H"))


TENSIONS = 0x08019DAA
THERMIQUE = 0x08019E1C
ROUTINES = (
    Routine(0x08011BF8, 0x08011CB6, 0xF9D, "H", 0xFA1, 1, (0x9E0, 0x9E2), TENSIONS, (0, 2, 4, 6), "H"),
    Routine(0x08011CD0, 0x08011D92, 0xF9B, "H", 0xFA1, 8, (0x9FC, 0x9FE), TENSIONS, (14, 16, 18, 20), "H"),
    Routine(0x08012468, 0x0801250E, 0xFC8, "b", 0xFCD, 32, (0x9EE, 0x9EC), THERMIQUE, (30, 33, 31, 34), "b"),
    Routine(0x080125C4, 0x08012686, 0xF99, "H", 0xFA1, 64, (0x9F8, 0x9FA), TENSIONS, (50, 52, 54, 56), "H"),
    Routine(0x08016A54, 0x08016B12, 0xF9B, "H", 0xFA1, 4, (0x9C8, 0x9CA), TENSIONS, (42, 44, 46, 48), "H"),
    Routine(0x08016B2C, 0x08016BD2, 0xFC9, "b", 0xFCD, 4, (0x9D0, 0x9D2), THERMIQUE, (36, 39, 37, 40), "b"),
    Routine(0x08016BEC, 0x08016C92, 0xFC8, "b", 0xFCD, 16, (0x9D4, 0x9D6), THERMIQUE, (42, 45, 43, 46), "b"),
    Routine(0x08016DF8, 0x08016EB6, 0xF99, "H", 0xFA1, 32, (0x9C4, 0x9C6), TENSIONS, (28, 30, 32, 34), "H"),
    Routine(0x08016CAC, 0x08016D44, MAGNITUDE, "I", 0xFC3, 4, (0x9CC, 0x9CE), 0x08019DE4, (38, 44, 42, 46), "I"),
)


def autour(bornes, *valeurs):
    minimum, maximum = bornes
    return sorted({minimum, maximum, 0} |
                  {n + delta for n in valeurs for delta in (-1, 0, 1) if minimum <= n + delta <= maximum})


def verifier(natif, dll, image):
    comparer = interface(dll, "bms_evaluer_diagnostic", None, c.POINTER(Etat), c.POINTER(Profil),
                          c.c_int, c.c_uint8, c.c_int64, c.c_uint32)
    rng = Random(0x080125C4)
    domaines = {"b": (-128, 127), "H": (0, 65535), "I": (0, 0xFFFFFFFF)}
    for indice, routine in enumerate(ROUTINES):
        profil = routine.lire_profil(image)
        mesures = autour(domaines[routine.encodage], profil.seuil_entree, profil.seuil_retour)
        entrees = autour((0, 65535), profil.duree_entree)
        retours = autour((0, 65535), profil.duree_retour)
        magnitudes = (0,) if routine.mesure == MAGNITUDE else (0, 99, 100, 0xFFFFFFFF)
        cas = list(product((0, 1, 2, 3, 255), (False, True), mesures, entrees, retours, magnitudes))
        cas += [(rng.randrange(256), bool(rng.getrandbits(1)), rng.choice(mesures),
                 rng.getrandbits(16), rng.getrandbits(16), rng.choice(magnitudes)) for _ in range(256)]
        for mode, actif, mesure, entree, retour, magnitude in cas:
            magnitude = mesure if routine.mesure == MAGNITUDE else magnitude
            indicateurs = (rng.getrandbits(8) & ~routine.masque) | (routine.masque if actif else 0)
            initial = bytearray(rng.randbytes(TAILLE))
            initial[MODE] = mode
            initial[routine.indicateurs] = indicateurs
            pack_into("<I", initial, MAGNITUDE, magnitude)
            pack_into("<" + routine.encodage, initial, routine.mesure, mesure)
            pack_into("<H", initial, routine.compteurs[0], entree)
            pack_into("<H", initial, routine.compteurs[1], retour)
            natif.cpu.mem_write(RAM, bytes(initial))
            etat = Etat(entree, retour, indicateurs)
            comparer(c.byref(etat), c.byref(profil), indice, mode, mesure, magnitude)
            natif.executer(routine.debut, routine.fin)
            initial[routine.indicateurs] = etat.indicateurs
            pack_into("<H", initial, routine.compteurs[0], etat.entree)
            pack_into("<H", initial, routine.compteurs[1], etat.retour)
            observe = natif.cpu.mem_read(RAM, TAILLE)
            assert observe == initial, (hex(routine.debut), mode, actif, mesure, entree, retour,
                                       magnitude, [(hex(i), a, b) for i, (a, b) in enumerate(zip(observe, initial))
                                                   if a != b])
        print(f"0x{routine.debut:08X} : {len(cas)} cas concordants")
        yield len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    args = parser.parse_args()
    image = (RACINE / SOURCE).read_bytes()[:0x19800]
    if sha256(image).hexdigest() != EMPREINTE:
        raise ValueError("Empreinte inattendue pour le bloc BMS")
    natif = RoutineThumb(image, BASE)
    dll = c.CDLL(str(args.bibliotheque.resolve()))
    total = sum(verifier(natif, dll, image))
    print(f"Total : {total} comparaisons exactes")


if __name__ == "__main__":
    main()
