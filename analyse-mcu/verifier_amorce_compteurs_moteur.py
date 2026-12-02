"""Vérifier les sauts d’amorce et les calculs moteur confinés à la RAM privée."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from random import Random
from struct import pack_into, unpack_from

from verifier_pilote_acquisition_moteur import RAM, RETOUR, RoutineThumb, fonction, image_moteur
from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_SP


AMORCE = 0x00C0
EXTERNE = 0x00C8
REINITIALISATION = 0x00D4
APPLICATION = 0x9C00
DESCRIPTEURS = (0x09A8, 0x09C4)
DECOMPRESSION = (0x09CC, 0x0A22)
MISE_A_ZERO = (0x83D4, 0x83E2)
ETAT_CLASSIFICATION = 0x200000AC
ADRESSES_TICKS = (0x200001E0, 0x20000378, 0x20000360)
ADRESSES_AGES = (0x200002BC, 0x200002C4, 0x2000027E, 0x2000023E, 0x20000370)
ADRESSE_ACQUISITION = 0x20000222
MASQUE64 = (1 << 64) - 1


class Compteurs(c.Structure):
    _fields_ = [
        ("ticks_acquisition", c.c_uint64), ("ticks_expiration", c.c_uint64),
        ("ticks_auxiliaires", c.c_uint64), ("compteur_acquisition", c.c_uint16),
        ("ages", c.c_uint16 * 5),
    ]


class Classement(c.Structure):
    _fields_ = [
        ("duree_precedente", c.c_uint32), ("duree_courante", c.c_uint32), ("seuil", c.c_uint32),
        ("classe_groupe_zero", c.c_uint16), ("classe_autre_groupe", c.c_uint16), ("groupe", c.c_uint16),
        ("observation", c.c_uint16), ("resultat", c.c_uint16),
    ]


def verifier_amorce(thumb, dll, rng, image):
    initialiser = fonction(dll, "preparer_ram_secondaire", c.c_bool, c.c_void_p, c.c_size_t,
                           c.c_void_p, c.c_size_t, c.POINTER(c.c_size_t))
    pile_amorce = fonction(dll, "moteur_pile_amorce", c.c_uint32)()
    reinitialiser = fonction(dll, "moteur_destination_reinitialisation", c.c_uint32)()
    continuer = fonction(dll, "moteur_destination_application", c.c_uint32)()
    assert unpack_from("<II", image) == (pile_amorce, REINITIALISATION | 1)
    controles = ((REINITIALISATION, (REINITIALISATION, reinitialiser & ~1, DESCRIPTEURS[0], EXTERNE)),
                 (AMORCE, (AMORCE, DESCRIPTEURS[0], EXTERNE)), (EXTERNE, (EXTERNE,)))
    trace = []
    plages = ((AMORCE, 0x00CC), (REINITIALISATION, 0x00D8), DESCRIPTEURS, DECOMPRESSION, MISE_A_ZERO)
    reperes = {REINITIALISATION, AMORCE, EXTERNE, DESCRIPTEURS[0]}
    taille = 0x1BA8
    source = (c.c_uint8 * len(image)).from_buffer_copy(image)

    def controler(cpu, adresse, largeur, donnees):
        assert any(debut <= adresse and adresse + largeur <= fin for debut, fin in plages), hex(adresse)
        if adresse in reperes:
            trace.append((adresse, cpu.reg_read(UC_ARM_REG_SP)))

    hook = thumb.cpu.hook_add(UC_HOOK_CODE, controler)
    try:
        for entree, parcours in controles:
            for _ in range(64):
                initial = rng.randbytes(taille + 16)
                etat = (c.c_uint8 * len(initial)).from_buffer_copy(initial)
                consomme = c.c_size_t()
                if entree != EXTERNE:
                    assert initialiser(source, len(image), etat, taille, c.byref(consomme))
                    assert consomme.value == 0x35A
                pile_initiale = RAM + 0x7000 + 8 * rng.randrange(512)
                thumb.cpu.mem_write(RAM, initial)
                thumb.cpu.reg_write(UC_ARM_REG_SP, pile_initiale)
                thumb.cpu.reg_write(UC_ARM_REG_LR, RETOUR | 1)
                trace.clear()
                thumb.cpu.emu_start(entree | 1, APPLICATION, count=50000)
                assert thumb.cpu.reg_read(UC_ARM_REG_PC) == (continuer & ~1) == APPLICATION
                assert thumb.cpu.reg_read(UC_ARM_REG_R0) == continuer
                assert tuple(a for a, _ in trace) == parcours
                assert trace[0][1] == pile_initiale
                if entree != EXTERNE:
                    debut_rappels = next(i for i, (a, _) in enumerate(trace) if a == DESCRIPTEURS[0])
                    assert all(pile == pile_amorce for _, pile in trace[debut_rappels:])
                    assert thumb.cpu.reg_read(UC_ARM_REG_SP) == pile_amorce
                    assert bytes(thumb.cpu.mem_read(RAM, len(initial))) == bytes(etat)
                else:
                    assert bytes(thumb.cpu.mem_read(RAM, len(initial))) == initial
                    assert thumb.cpu.reg_read(UC_ARM_REG_SP) == pile_initiale
    finally:
        thumb.cpu.hook_del(hook)
    return {entree: 64 for entree, _ in controles}


def verifier_compteurs(thumb, dll, rng):
    avancer = fonction(dll, "moteur_avancer_compteurs_acquisition", None, c.POINTER(Compteurs))
    compteurs = (0, 1, 0xFFFFFFFE, 0xFFFFFFFF, 0x100000000, MASQUE64)
    ages = (0, 1, 15999, 16000, 16001, 63999, 64000, 64001, 65535)
    cas = list(product(compteurs, repeat=3))
    cas.extend(tuple(rng.getrandbits(64) for _ in range(3)) for _ in range(2048))
    for valeur in cas:
        epoque = rng.choice((0, 1, 65534, 65535))
        etat = Compteurs(*valeur, epoque, (c.c_uint16 * 5)(*rng.choices(ages, k=5)))
        ram = bytearray(rng.randbytes(0x400))
        for adresse, v in zip(ADRESSES_TICKS, valeur, strict=True):
            pack_into("<Q", ram, adresse - RAM, v)
        for adresse, v in zip(ADRESSES_AGES, etat.ages, strict=True):
            pack_into("<H", ram, adresse - RAM, v)
        pack_into("<H", ram, ADRESSE_ACQUISITION - RAM, epoque)
        thumb.cpu.mem_write(RAM, bytes(ram))
        thumb.cpu.emu_start(0x0C22 | 1, 0x0C94, count=64)
        assert thumb.cpu.reg_read(UC_ARM_REG_PC) == 0x0C94
        avancer(c.byref(etat))
        for adresse, champ in zip(ADRESSES_TICKS, (etat.ticks_acquisition, etat.ticks_expiration,
                                                  etat.ticks_auxiliaires), strict=True):
            pack_into("<Q", ram, adresse - RAM, champ)
        for adresse, v in zip(ADRESSES_AGES, etat.ages, strict=True):
            pack_into("<H", ram, adresse - RAM, v)
        pack_into("<H", ram, ADRESSE_ACQUISITION - RAM, etat.compteur_acquisition)
        assert bytes(thumb.cpu.mem_read(RAM, len(ram))) == ram, valeur
    return len(cas)


def verifier_classement(thumb, dll, rng):
    classer = fonction(dll, "moteur_classer_mesure", c.c_uint16, c.POINTER(Classement), c.c_uint16)
    cas = []
    codes = (*range(9), 0xFFFF)
    limites = (0, 1, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF)
    for groupe, classe, observation, t0, t1 in product((0, 1), codes, codes, limites, limites):
        milieu = ((t0 + t1) & 0xFFFFFFFF) >> 1
        cas.extend((groupe, classe, observation, t0, t1, seuil)
                   for seuil in (max(0, milieu - 1), milieu, milieu + 1))
    for _ in range(1024):
        cas.append((rng.getrandbits(16), rng.getrandbits(16), rng.getrandbits(16),
                    rng.getrandbits(32), rng.getrandbits(32), rng.getrandbits(32)))
    for groupe, classe, observation, debut, duree, seuil in cas:
        inactif = rng.getrandbits(16)
        precedents = (inactif, classe) if groupe else (classe, inactif)
        resultat = rng.getrandbits(16)
        etat = Classement(debut, duree, seuil, *precedents, groupe, observation, resultat)
        ram = bytearray(rng.randbytes(0x50))
        pack_into("<4H", ram, 8, *precedents, groupe, observation)
        pack_into("<H", ram, 0x30, resultat)
        pack_into("<3I", ram, 0x38, debut, duree, seuil)
        thumb.cpu.mem_write(ETAT_CLASSIFICATION, bytes(ram))
        proposition = rng.getrandbits(32)
        natif = thumb.executer(0x9AF4, 0x9BFA, proposition)
        assert natif == classer(c.byref(etat), proposition & 0xFFFF)
        pack_into("<H", ram, 0x30, etat.resultat)
        pack_into("<I", ram, 0x38, etat.duree_precedente)
        assert bytes(thumb.cpu.mem_read(ETAT_CLASSIFICATION, len(ram))) == ram
    return len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    image = image_moteur()
    thumb = RoutineThumb(image, 0)
    rng = Random(0x00D40C229AF4)
    comptes = verifier_amorce(thumb, dll, rng, image)
    comptes[0x0C22] = verifier_compteurs(thumb, dll, rng)
    comptes[0x9AF4] = verifier_classement(thumb, dll, rng)
    for adresse, nombre in comptes.items():
        print(f"0x{adresse:04X} : {nombre} cas concordants")
    print("Total :", sum(comptes.values()))


if __name__ == "__main__":
    main()
