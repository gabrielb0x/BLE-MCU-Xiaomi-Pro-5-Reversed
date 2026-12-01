"""Vérifier le déroulement des files d’octets du moteur dans une RAM privée."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, unpack

from verifier_pilote_acquisition_moteur import RoutineThumb, fonction, image_moteur
from unicorn import UC_HOOK_MEM_WRITE


RAM_COMMUNE = 0x20000170
INSTANT = 0x200001E0
BASE_DE_TEMPS = 0x20000358
AUTRE_TEMPORISATION = 0x20000360
PORTS = 0x40004000
VOIES = {
    29: (0x5D80, 0x5E1C, 0x5940, 0x5946, 0x40004800, 0x20000A43, 0x200002C1, 0xA, 0x28, 3),
    30: (0x7E64, 0x7F64, 0x796C, 0x7972, 0x40004C00, 0x200010B5, 0x200002C9, 0x18, 0x40, 8),
}
MASQUE64 = (1 << 64) - 1
TAILLE_EMPLACEMENT = 150


class File(c.Structure):
    _fields_ = [
        ("horodatage", c.c_uint64), ("espacement", c.c_uint64),
        ("temporisation_alternative", c.c_uint64), ("index_lecture", c.c_uint8),
        ("index_ecriture", c.c_uint8), ("position", c.c_uint8), ("longueur_lue", c.c_uint8),
    ]


def verifier_relais(thumb, dll, rng):
    comptes = {}
    valeurs = [0, 1, 255, 256, 1 << 31, 0xFFFFFFFF]
    valeurs.extend(rng.getrandbits(32) for _ in range(512))
    for voie, (_, _, entree, fin, port, *_) in VOIES.items():
        comparer = fonction(dll, f"moteur_relais_voie_{voie}", None,
                            c.POINTER(c.c_uint32), c.c_uint32)
        for valeur in valeurs:
            initial = rng.randbytes(12)
            mot = c.c_uint32()
            thumb.cpu.mem_write(port, initial)
            thumb.executer(entree, fin, valeur)
            comparer(c.byref(mot), valeur)
            assert bytes(thumb.cpu.mem_read(port, 12)) == initial[:4] + pack("<I", mot.value) + initial[8:]
        comptes[entree] = len(valeurs)
    return comptes


def verifier_voie(thumb, dll, rng, voie):
    adresse, fin, relais, fin_relais, port, blocs_ram, index_ram, paire, tempo, cardinal = VOIES[voie]
    types = (c.POINTER(File), c.c_void_p, c.c_uint64)
    if voie == 30:
        types += (c.c_uint8,)
    avancer = fonction(dll, f"moteur_avancer_file_{voie}", c.c_bool,
                       *types, c.c_bool, c.POINTER(c.c_uint32))
    cas = list(product((0, 431, 432, 433, 434, 0x100000000, MASQUE64),
                       (0, 7, 8, 9, 11, 0xFFFFFFFF, 0x100000000, MASQUE64),
                       (0, 1, 8, 9, 80, 81, MASQUE64),
                       (False, True), (False, True), (0, 1, 2, 255) if voie == 30 else (0,)))
    cas = [(age, espacement, alt, en_fin, occupe, mode, False)
           for age, espacement, alt, en_fin, occupe, mode in cas]
    cas.extend((age, espacement, alt, False, False, mode, True)
               for age, espacement, alt, _, _, mode, _ in cas[::31])
    trace = []

    def tracer(cpu, acces, a, taille, valeur, donnees):
        trace.append((a, taille, valeur))

    garde = thumb.cpu.hook_add(UC_HOOK_MEM_WRITE, tracer, begin=port + 4, end=port + 7)
    try:
        for age, espacement, alt, en_fin, occupe, mode, vide in cas:
            index = rng.randrange(cardinal)
            suivant = index if vide else (index + 1) % cardinal
            longueur = rng.randint(1, TAILLE_EMPLACEMENT - 2)
            position = longueur + 1 if en_fin else rng.choice((1, longueur))
            instant = rng.choice((0, 1, 255, 0x100000011, MASQUE64, rng.getrandbits(64)))
            ancien_instant = (instant - age) & MASQUE64
            contenu = bytearray(rng.randbytes(TAILLE_EMPLACEMENT * cardinal))
            contenu[index * TAILLE_EMPLACEMENT] = longueur
            source_c = (c.c_uint8 * len(contenu)).from_buffer_copy(contenu)
            longueur_initiale = rng.randrange(256)
            file = File(ancien_instant, espacement, alt, index, suivant, position, longueur_initiale)
            initial_port = rng.getrandbits(32)
            mot_c = c.c_uint32(initial_port)
            arguments = (mode,) if voie == 30 else ()
            emission = avancer(c.byref(file), source_c, instant, *arguments, occupe, c.byref(mot_c))

            commun = bytearray(rng.randbytes(0x50))
            commun[paire:paire + 2] = bytes((longueur_initiale, position))
            commun[tempo:tempo + 16] = pack("<QQ", ancien_instant, espacement)
            thumb.cpu.mem_write(RAM_COMMUNE, bytes(commun))
            thumb.cpu.mem_write(INSTANT, pack("<Q", instant))
            thumb.cpu.mem_write(BASE_DE_TEMPS, bytes([mode]))
            thumb.cpu.mem_write(AUTRE_TEMPORISATION, pack("<Q", alt))
            thumb.cpu.mem_write(index_ram, bytes((suivant, index)))
            thumb.cpu.mem_write(blocs_ram, bytes(contenu))
            thumb.cpu.mem_write(port + 4, pack("<I", initial_port))
            statut = rng.getrandbits(32) & ~(1 << 14)
            thumb.cpu.mem_write(port + 0x28, pack("<I", statut | (int(occupe) << 14)))
            trace.clear()
            thumb.executer(adresse, fin, appels=((relais, fin_relais),))

            commun[paire:paire + 2] = bytes((file.longueur_lue, file.position))
            commun[tempo:tempo + 16] = pack("<QQ", file.horodatage, file.espacement)
            assert bytes(thumb.cpu.mem_read(RAM_COMMUNE, len(commun))) == commun, (voie, age, espacement, alt, mode, position)
            assert tuple(thumb.cpu.mem_read(index_ram, 2)) == (file.index_ecriture, file.index_lecture)
            assert unpack("<Q", thumb.cpu.mem_read(AUTRE_TEMPORISATION, 8))[0] == file.temporisation_alternative
            assert unpack("<I", thumb.cpu.mem_read(port + 4, 4))[0] == mot_c.value
            assert trace == ([(port + 4, 4, mot_c.value)] if emission else [])
            assert bytes(thumb.cpu.mem_read(blocs_ram, len(contenu))) == contenu
    finally:
        thumb.cpu.hook_del(garde)
    return len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    thumb = RoutineThumb(image_moteur(), 0)
    thumb.cpu.mem_map(PORTS, 0x1000)
    rng = Random(0x5D807E64)
    comptes = {parametres[0]: verifier_voie(thumb, dll, rng, voie)
               for voie, parametres in VOIES.items()}
    comptes.update(verifier_relais(thumb, dll, rng))
    for adresse, nombre in comptes.items():
        print(f"0x{adresse:04X} : {nombre} cas concordants")
    print("Total :", sum(comptes.values()))


if __name__ == "__main__":
    main()
