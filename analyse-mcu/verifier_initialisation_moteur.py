"""Comparer le calendrier logiciel et la préparation RAM secondaire au Thumb."""

import argparse
from calendar import monthrange
import ctypes as c
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, unpack_from

from verifier_pilote_acquisition_moteur import DONNEES, RAM, RETOUR, RoutineThumb, fonction, image_moteur
from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2


HORLOGE = 0x200002B0
DECOMPRIMER = (0x09CC, 0x0A22)
METTRE_A_ZERO = (0x83D4, 0x83E2)
TRANSFERT_RUNTIME = (0x00C8, 0x00CA)
ADRESSES_RAPPELS = (DECOMPRIMER[0], METTRE_A_ZERO[0])


class Horloge(c.Structure):
    _fields_ = [
        ("ticks", c.c_uint16), ("secondes", c.c_uint8), ("minutes", c.c_uint8),
        ("heures", c.c_uint8), ("mode_24_heures", c.c_uint8), ("demi_journee", c.c_uint8),
        ("jour", c.c_uint8), ("jour_semaine", c.c_uint8), ("mois", c.c_uint8), ("annee", c.c_uint16),
    ]

    def memoire_thumb(self):
        return pack("<H8BH", self.annee, self.mois, self.jour_semaine, self.jour,
                    self.mode_24_heures, self.demi_journee, self.heures, self.minutes,
                    self.secondes, self.ticks)


def verifier_calendrier(thumb, dll, rng):
    actualiser = fonction(dll, "actualiser_horloge_secondaire", None, c.POINTER(Horloge))
    cas = []
    for annee, mois, (mode, demi, heures) in product(
        range(1900, 2300), range(1, 13), ((1, 0, 23), (0, 0, 11), (0, 1, 11))
    ):
        jour, semaine = monthrange(annee, mois)[1], rng.randint(1, 7)
        cas.append(Horloge(1000, 59, 59, heures, mode, demi, jour, semaine, mois, annee))
    for _ in range(2048):
        octets = [rng.randrange(256) for _ in range(8)]
        ticks, annee = rng.randrange(65536), rng.randrange(65536)
        cas.append(Horloge(ticks, *octets, annee))
    for ticks, secondes, minutes in product(
        (0, 999, 1000, 1001, 65535), (0, 58, 59, 60, 255), (0, 58, 59, 60, 255)
    ):
        cas.append(Horloge(ticks, secondes, minutes, 23, 1, 0, 31, 7, 12, 65535))

    for horloge in cas:
        initial = horloge.memoire_thumb()
        thumb.cpu.mem_write(HORLOGE, initial)
        thumb.executer(0x7FEC, 0x815E, appels=((0x00E8, 0x0114),))
        actualiser(c.byref(horloge))
        assert bytes(thumb.cpu.mem_read(HORLOGE, len(initial))) == horloge.memoire_thumb(), initial.hex()
    return len(cas)


def cas_ram_synthetiques(rng):
    for _ in range(256):
        sortie = bytearray()
        image = bytearray()
        for _ in range(rng.randint(2, 8)):
            litteraux = rng.randint(1, 20)
            repetitions = rng.choice((0, 1, 2, 15, 16, 64))
            recopier = rng.choice((False, True))
            compte_direct = litteraux < 7
            repetitions_directes = 1 <= repetitions <= 15
            tag = (litteraux + 1 if compte_direct else 0) | (8 if recopier else 0)
            image.append(tag | (repetitions << 4 if repetitions_directes else 0))
            if not compte_direct:
                image.append(litteraux + 1)
            if not repetitions_directes:
                image.append(repetitions)
            nouveaux = rng.randbytes(litteraux)
            image.extend(nouveaux)
            sortie.extend(nouveaux)
            if recopier:
                distance = rng.randint(1, min(len(sortie), 255))
                image.append(distance)
                for _ in range(repetitions + 2):
                    sortie.append(sortie[-distance])
            else:
                sortie.extend(bytes(repetitions))
        yield bytes(image), bytes(sortie)


def verifier_decompactage(thumb, dll, rng, image):
    decomprimer = fonction(dll, "decomprimer_initialisation_ram", c.c_bool, c.c_void_p,
                         c.c_size_t, c.c_void_p, c.c_size_t, c.POINTER(c.c_size_t))
    cas = list(cas_ram_synthetiques(rng))
    adresse, destination, taille, routine = unpack_from("<4I", image, 0xAB14)
    assert routine == DECOMPRIMER[0]
    thumb.executer(*DECOMPRIMER, adresse, destination, taille)
    original = bytes(thumb.cpu.mem_read(destination, taille))
    assert sha256(original).hexdigest() == "337bd3c85156c5858dd95ba211cb98118ae80c89e6f66592d598651e4958dd7c"
    cas.append((image[adresse:adresse + 0x35A], original))
    for compacte, attendu in cas:
        taille = len(attendu)
        entree = (c.c_uint8 * len(compacte)).from_buffer_copy(compacte)
        garde = b"\xA5" * 12
        sortie = (c.c_uint8 * (taille + len(garde))).from_buffer_copy(bytes(taille) + garde)
        consomme = c.c_size_t()
        assert decomprimer(entree, len(compacte), sortie, taille, c.byref(consomme))
        assert consomme.value == len(compacte)
        thumb.cpu.mem_write(DONNEES, compacte)
        thumb.cpu.mem_write(RAM, bytes(taille) + garde)
        thumb.executer(*DECOMPRIMER, DONNEES, RAM, taille)
        assert bytes(sortie) == bytes(thumb.cpu.mem_read(RAM, taille + len(garde))) == attendu + garde
    return len(cas)


def verifier_repartition_ram(thumb, dll, rng, image):
    preparer = fonction(dll, "preparer_ram_secondaire", c.c_bool, c.c_void_p, c.c_size_t,
                        c.c_void_p, c.c_size_t, c.POINTER(c.c_size_t))
    entree = (c.c_uint8 * len(image)).from_buffer_copy(image)
    descripteurs = tuple(unpack_from("<4I", image, a) for a in (0xAB14, 0xAB24))
    taille = sum(ligne[2] for ligne in descripteurs)
    appels = []

    def observer(cpu, adresse, largeur, donnees):
        if adresse in ADRESSES_RAPPELS:
            registres = (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2)
            appels.append((*[cpu.reg_read(registre) for registre in registres], adresse))
        elif adresse == TRANSFERT_RUNTIME[0]:
            cpu.reg_write(UC_ARM_REG_PC, RETOUR | 1)

    garde = thumb.cpu.hook_add(UC_HOOK_CODE, observer)
    try:
        for _ in range(16):
            appels.clear()
            initial = rng.randbytes(taille + 16)
            sortie = (c.c_uint8 * len(initial)).from_buffer_copy(initial)
            consomme = c.c_size_t()
            assert preparer(entree, len(image), sortie, taille, c.byref(consomme))
            assert consomme.value == 0x35A
            thumb.cpu.mem_write(RAM, initial)
            thumb.executer(0x09A8, 0x09C4, appels=(DECOMPRIMER, METTRE_A_ZERO, TRANSFERT_RUNTIME))
            assert tuple(appels) == descripteurs
            assert bytes(sortie) == bytes(thumb.cpu.mem_read(RAM, len(initial)))
    finally:
        thumb.cpu.hook_del(garde)
    return 16


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    image = image_moteur()
    thumb = RoutineThumb(image, 0)
    rng = Random(0x7FEC09A8)
    comptes = {
        0x7FEC: verifier_calendrier(thumb, dll, rng),
        0x09CC: verifier_decompactage(thumb, dll, rng, image),
        0x09A8: verifier_repartition_ram(thumb, dll, rng, image),
    }
    for adresse, nombre in comptes.items():
        print(f"0x{adresse:04X} : {nombre} cas concordants")
    print("Total :", sum(comptes.values()))


if __name__ == "__main__":
    main()
