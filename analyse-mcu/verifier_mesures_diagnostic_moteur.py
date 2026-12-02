"""Vérifier des calculs de diagnostic dans le Thumb avec une RAM privée."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from random import Random
from struct import pack_into

from verifier_pilote_acquisition_moteur import DONNEES, RAM, RoutineThumb, fonction, image_moteur
from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_SP


STRUCTURE = 0x200000AC
MESURE_FILTREE = 0x20001770
ARRET_OBSERVATION = (0x0E62, 0x0F10)
ARRET_SECTEURS = (0x2324, 0x23BE)
ARRET_DIAGNOSTIC = (0x0A74,)


class Observation(c.Structure):
    _fields_ = [
        ("duree_precedente", c.c_uint32), ("duree_courante", c.c_uint32),
        ("precedent", c.c_uint16), ("intersection", c.c_uint16), ("union_observee", c.c_uint16),
        ("passages", c.c_uint8),
    ]


class Secteurs(c.Structure):
    _fields_ = [
        ("somme_durees", c.c_int32), ("durees", c.c_uint16 * 8),
        ("duree_secteur", c.c_uint16), ("age_fenetre", c.c_uint16), ("transitions", c.c_uint16),
        ("secteur_precedent", c.c_uint8), ("concordance", c.c_uint8),
        ("miroir_concordance", c.c_uint8), ("age_actif", c.c_uint8),
    ]


class Diagnostic(c.Structure):
    _fields_ = [("etat_associe", c.c_uint16), ("evenement", c.c_uint8),
                ("acquisition", c.c_uint8), ("causes_detaillees", c.c_uint8)]


class Champs(c.Structure):
    _fields_ = [
        ("temperature_principale", c.c_int16), ("temperature_secondaire", c.c_int16),
        ("vitesse_mesuree", c.c_uint16), ("affichage_haut", c.c_uint8), ("affichage_bas", c.c_uint8),
        ("indicateur_option", c.c_uint8), ("etat_7", c.c_uint8), ("etat_6", c.c_uint8),
        ("etat_5", c.c_uint8), ("etat_3", c.c_uint8), ("etat_1", c.c_uint8),
        ("indicateur_2", c.c_uint8), ("etat_base", c.c_uint8), ("indicateur_annexe", c.c_uint8),
    ]


def tranche(thumb, entree, fin, plafond, r0=0, r1=0, autres_plages=(), budget=128):
    plages = ((entree, plafond), *autres_plages)

    def controler(cpu, adresse, taille, donnees):
        if adresse in fin:
            cpu.emu_stop()
        else:
            assert any(debut <= adresse and adresse + taille <= limite for debut, limite in plages), hex(adresse)

    thumb.cpu.reg_write(UC_ARM_REG_R0, r0)
    thumb.cpu.reg_write(UC_ARM_REG_R1, r1)
    thumb.cpu.reg_write(UC_ARM_REG_SP, RAM + 0x7FF0)
    hook = thumb.cpu.hook_add(UC_HOOK_CODE, controler)
    try:
        thumb.cpu.emu_start(entree | 1, 0x2F0000, count=budget)
        return thumb.cpu.reg_read(UC_ARM_REG_PC)
    finally:
        thumb.cpu.hook_del(hook)


def verifier_observation(thumb, dll, rng):
    qualifier = fonction(dll, "moteur_qualifier_observation", None,
                         c.POINTER(Observation), c.c_uint32, c.c_int16)
    cas = list(product((0, 1, 9, 100, 9999, 10000, 10001, 0xFFFFFFFF),
                       (0, 2, 20, 200, 5000, 10000, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF),
                       (-32768, 0, 29, 30, 31, 32767), (False, True)))
    for actuelle, precedente, mesure, identique in cas:
        observation = rng.randint(0, 7)
        derniere = observation if identique else (observation + rng.randint(1, 7)) & 7
        if not identique and rng.randrange(3) == 0:
            observation = rng.getrandbits(32) | 0x10000
        etat = Observation(precedente, actuelle, derniere, rng.getrandbits(16), rng.getrandbits(16),
                           rng.choice((0, 3, 4, 254, 255)))
        ram = bytearray(rng.randbytes(0x50))
        mettre_observation(ram, etat)
        thumb.cpu.mem_write(STRUCTURE, bytes(ram))
        thumb.cpu.mem_write(MESURE_FILTREE, mesure.to_bytes(2, "little", signed=True))
        pc = tranche(thumb, 0x0E08, ARRET_OBSERVATION, 0x0E62, observation)
        qualifier(c.byref(etat), observation, mesure)
        mettre_observation(ram, etat)
        assert pc == (0x0F10 if identique else 0x0E62)
        assert bytes(thumb.cpu.mem_read(STRUCTURE, len(ram))) == ram, (actuelle, precedente, mesure)
    return len(cas)


def mettre_observation(ram, etat):
    pack_into("<II", ram, 0x3C, etat.duree_precedente, etat.duree_courante)
    pack_into("<H", ram, 6, etat.intersection)
    pack_into("<HH", ram, 0xE, etat.precedent, etat.union_observee)
    ram[1] = etat.passages


def verifier_secteurs(thumb, dll, rng, image):
    relever = fonction(dll, "moteur_relever_transition", None,
                        c.POINTER(Secteurs), c.c_uint8, c.POINTER(c.c_uint8))
    prochain = (c.c_uint8 * 8).from_buffer_copy(image[0xA63A:0xA642])
    assert tuple(prochain) == (0, 5, 3, 1, 6, 4, 2, 7)
    cas = tuple(product(range(8), range(8), (0, 1999, 2000, 2001, 32768, 65535),
                        (0, 7999, 8000, 8001, 65535)))
    for ancien, secteur, duree, age in cas:
        zones = bytearray(rng.randbytes(0x60))
        argument = bytearray(rng.randbytes(0x20))
        etat = Secteurs(rng.randint(-2**31, 2**31 - 1), (c.c_uint16 * 8)(
            *(rng.getrandbits(16) for _ in range(8))), duree, age,
            rng.choice((0, 1, 65534, 65535)), ancien, rng.getrandbits(8),
            rng.getrandbits(8), rng.getrandbits(8))
        mettre_secteurs(zones, argument, etat)
        thumb.cpu.mem_write(STRUCTURE, bytes(zones))
        thumb.cpu.mem_write(DONNEES, bytes(argument))
        thumb.cpu.mem_write(0x20000268, bytes([secteur]))
        thumb.cpu.mem_write(0x20000380, bytes([etat.miroir_concordance]))
        pc = tranche(thumb, 0x229C, ARRET_SECTEURS, 0x2324, DONNEES)
        relever(c.byref(etat), secteur, prochain)
        mettre_secteurs(zones, argument, etat)
        assert pc == (0x23BE if ancien == secteur else 0x2324)
        assert bytes(thumb.cpu.mem_read(STRUCTURE, len(zones))) == zones
        assert bytes(thumb.cpu.mem_read(DONNEES, len(argument))) == argument
        assert thumb.cpu.mem_read(0x20000380, 1)[0] == etat.miroir_concordance
    return len(cas)


def mettre_secteurs(zones, argument, etat):
    pack_into("<HH", zones, 0x32, etat.age_fenetre, etat.transitions)
    pack_into("<8H", zones, 0x44, *etat.durees)
    zones[0x54] = etat.age_actif
    pack_into("<i", argument, 4, etat.somme_durees)
    argument[0xA] = etat.concordance
    pack_into("<H", argument, 0xC, etat.duree_secteur)
    argument[0x14] = etat.secteur_precedent


def verifier_filtre(thumb, dll, rng):
    filtrer = fonction(dll, "moteur_filtrer_mesure_annexe", c.c_int16,
                       c.POINTER(c.c_uint32), c.c_int16, c.c_int16)
    limites = (0, 1, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF)
    signes = (-32768, -1, 0, 1, 32767)
    cas = list(product(limites, signes, signes))
    cas.extend((rng.getrandbits(32), rng.randint(-32768, 32767),
                rng.randint(-32768, 32767)) for _ in range(4096))
    ram = bytearray(rng.randbytes(0x440))
    for avant, mesure, sortie in cas:
        pack_into("<I", ram, 0x430, avant)
        pack_into("<hh", ram, 0x24A, mesure, sortie)
        thumb.cpu.mem_write(RAM, bytes(ram))
        assert tranche(thumb, 0x1DFC, (0x1E18,), 0x1E18) == 0x1E18
        accumulateur = c.c_uint32(avant)
        resultat = filtrer(c.byref(accumulateur), mesure, sortie)
        pack_into("<I", ram, 0x430, accumulateur.value)
        pack_into("<h", ram, 0x24C, resultat)
        assert bytes(thumb.cpu.mem_read(RAM, len(ram))) == ram
    return len(cas)


def verifier_evenement(thumb, dll, rng):
    relever = fonction(dll, "moteur_relever_evenement", None, c.POINTER(Diagnostic), c.c_uint8)
    ram = bytearray(rng.randbytes(0x280))
    for phase in range(256):
        for _ in range(16):
            etat = Diagnostic(rng.getrandbits(16), *(rng.getrandbits(8) for _ in range(3)))
            ram[0x102] = phase
            pack_into("<H", ram, 0x21E, etat.etat_associe)
            pack_into("<BBB", ram, 0x245, etat.evenement, etat.acquisition, etat.causes_detaillees)
            thumb.cpu.mem_write(RAM, bytes(ram))
            assert tranche(thumb, 0x0A4A, ARRET_DIAGNOSTIC, 0x0A7E) == 0x0A74
            relever(c.byref(etat), phase)
            pack_into("<H", ram, 0x21E, etat.etat_associe)
            pack_into("<BBB", ram, 0x245, etat.evenement, etat.acquisition, etat.causes_detaillees)
            assert bytes(thumb.cpu.mem_read(RAM, len(ram))) == ram, phase
    return 256 * 16


def verifier_champs(thumb, dll, rng):
    relever = fonction(dll, "moteur_relever_champs_mesure", None, c.POINTER(Champs), c.c_void_p)
    octets = (0x228, 0x229, 0x22A, 0x22D, 0x22E, 0x280, 0x230, 0x238, 0x381, 0x218, 0x244)
    cas = tuple(product((0, 2), (0, 1, 2, 3, 255), (0, 1, 2, 3, 255),
                        (0, 1, 2, 3, 255), range(8)))
    for phase, etat_6, etat_base, indicateur_2, index in cas:
        t1, t2 = (rng.choice((-32768, -129, -128, -1, 0, 1, 127, 128, 32767)) for _ in range(2))
        signaux = [rng.getrandbits(8) for _ in octets]
        signaux[4], signaux[8], signaux[9] = etat_6, indicateur_2, etat_base
        vitesse = rng.getrandbits(16)
        champs = Champs(t1, t2, vitesse, *signaux)
        ram = bytearray(rng.randbytes(0x400))
        for offset, octet in zip(octets, signaux, strict=True):
            ram[offset] = octet
        for offset, mot in ((0x31C, t1), (0x290, t2), (0x236, vitesse)):
            pack_into("<H", ram, offset, mot & 0xFFFF)
        ram[0x339] = ram[0x358] = 0
        ram[0x18A] = phase
        ram[0x2C9] = index
        instant = rng.getrandbits(64)
        pack_into("<Q", ram, 0x1E0, instant)
        pack_into("<Q", ram, 0x1C8, (instant - 1601) & ((1 << 64) - 1))
        thumb.cpu.mem_write(RAM, bytes(ram))

        adresse = 0x200010B5 + 150 * index
        avant = rng.randbytes(16)
        modele = (c.c_uint8 * 16).from_buffer_copy(avant)
        thumb.cpu.mem_write(adresse, avant)
        fins = (0x7BEA, 0x7E20)
        assert tranche(thumb, 0x7978, fins, 0x7D58,
                       autres_plages=((0x7DE4, 0x7E58),), budget=768) in fins
        relever(c.byref(champs), modele)
        natif = thumb.cpu.mem_read(adresse, 16)
        for i in (4, 5, 6, 7, 8, 10, 11, 12, 13):
            assert natif[i] == modele[i], (phase, i, hex(natif[i]), hex(modele[i]))
    return len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    image = image_moteur()
    thumb = RoutineThumb(image, 0)
    rng = Random(0x1DFC7978)
    comptes = {
        0x0E08: verifier_observation(thumb, dll, rng),
        0x229C: verifier_secteurs(thumb, dll, rng, image),
        0x1DFC: verifier_filtre(thumb, dll, rng),
        0x0A24: verifier_evenement(thumb, dll, rng),
        0x7978: verifier_champs(thumb, dll, rng),
    }
    for adresse, nombre in comptes.items():
        print(f"0x{adresse:04X} : {nombre} cas concordants")
    print("Total :", sum(comptes.values()))


if __name__ == "__main__":
    main()
