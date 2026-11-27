"""Comparer les routines de surveillance moteur au modèle C, hors matériel."""

import argparse
import ctypes as c
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, unpack
import sys

RACINE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(RACINE))
from verifier_routines import RoutineThumb  # noqa: E402
from unicorn import UC_HOOK_MEM_WRITE


class Surveillance(c.Structure):
    _fields_ = [
        ("ticks", c.c_uint64), ("age", c.c_uint16), ("concordances", c.c_uint16),
        ("precedent_a", c.c_int16), ("precedent_b", c.c_int16),
        ("delta_a", c.c_int16), ("delta_b", c.c_int16),
        ("mesure_b_initiale", c.c_int16), ("evenement", c.c_uint8),
    ]


SURVEILLANCE = (
    ("ticks", 0x200004B0, "Q"), ("age", 0x20000400, "H"),
    ("concordances", 0x200003FE, "H"), ("precedent_a", 0x200001D2, "h"),
    ("precedent_b", 0x200001D8, "h"), ("delta_a", 0x200001D4, "h"),
    ("delta_b", 0x200001D6, "h"), ("mesure_b_initiale", 0x200001DA, "h"),
    ("evenement", 0x200001D0, "B"),
)
ENTREES = (
    (0x2000026E, "h"), (0x20001770, "h"), (0x2000175C, "I"),
    (0x20000263, "B"), (0x200001F8, "h"),
)


class Interruption(c.Structure):
    _fields_ = [
        ("compteur_bas", c.c_uint16), ("compteur_haut", c.c_uint16),
        ("attente", c.c_uint8), ("acquittement", c.c_uint32),
    ]


INTERRUPTION = (
    ("compteur_bas", 0x20000032, "H"), ("compteur_haut", 0x20000034, "H"),
    ("attente", 0x200003C0, "B"), ("acquittement", 0x40020064, "I"),
)


class Tick(c.Structure):
    _fields_ = [(nom, c.c_uint32) for nom in ("commande", "recharge", "courant", "priorites")]


TICK = tuple((nom, adresse, "I") for (nom, _), adresse in zip(Tick._fields_,
                  (0xE000E010, 0xE000E014, 0xE000E018, 0xE000ED20)))
SYSTICK = ((0x4A48, 0x4A6E), (0x8304, 0x8340))


def poser(cpu, adresse, fmt, valeur):
    cpu.mem_write(adresse, pack("<" + fmt, valeur))


def lire(cpu, adresse, fmt):
    return unpack("<" + fmt, cpu.mem_read(adresse, len(pack("<" + fmt, 0))))[0]


def poser_etat(cpu, etat, champs):
    for nom, adresse, fmt in champs:
        poser(cpu, adresse, fmt, getattr(etat, nom))


def comparer_etat(cpu, etat, champs):
    reel = {nom: lire(cpu, adresse, fmt) for nom, adresse, fmt in champs}
    attendu = {nom: getattr(etat, nom) for nom, _, _ in champs}
    assert reel == attendu, (reel, attendu)


def verifier_surveillance(thumb, lib, rng):
    modele = lib.moteur_surveillance_periodique
    modele.argtypes = (
        c.POINTER(Surveillance), c.c_int16, c.c_int16,
        c.c_uint32, c.c_uint8, c.c_int16,
    )
    modele.restype = None

    def pas(etat, valeurs):
        for (adresse, fmt), valeur in zip(ENTREES, valeurs):
            poser(thumb.cpu, adresse, fmt, valeur)
        thumb.executer(0x4920, 0x49E8, appels=((0x013C, 0x019C), (0x0800, 0x0842)))
        modele(c.byref(etat), *valeurs)
        comparer_etat(thumb.cpu, etat, SURVEILLANCE)

    compteur = 0
    for ticks, age, concordances, amplitude, delta_b in product(
        (8, 9, (1 << 32) - 1, (1 << 64) - 1), (0, 1499, 1500, 65535),
        (0, 1, 2, 3, 4, 65535), (0, 1, 30, -40), (8, 9, 10),
    ):
        base_a = rng.randint(-32768, 32767)
        seuil = rng.choice((-3 * amplitude, 2 * amplitude, 2 * amplitude + 1))
        mesure_a = (base_a + seuil + 32768) % 65536 - 32768
        etat = Surveillance(ticks, age, concordances, base_a, 150, -64, 16, -1, 0)
        poser_etat(thumb.cpu, etat, SURVEILLANCE)
        pas(etat, (mesure_a, 150 + delta_b, 1, 0, amplitude))
        compteur += 1

    for _ in range(4096):
        i16 = lambda: rng.randint(-32768, 32767)
        etat = Surveillance(rng.getrandbits(64), rng.randrange(65536), rng.randrange(8),
                            i16(), i16(), i16(), i16(), i16(), rng.randrange(256))
        poser_etat(thumb.cpu, etat, SURVEILLANCE)
        pas(etat, (i16(), i16(), rng.choice((0, 1, 0x80000000, 0xFFFFFFFF)),
                   rng.choice((0, 0, 1, 255)), rng.choice((0, 12, i16()))))
        compteur += 1

    for profil in range(3):
        etat = Surveillance()
        poser_etat(thumb.cpu, etat, SURVEILLANCE)
        for i in range(1800):
            mesure_b = 100 + i if profil == 0 else min(30, i) + 100
            actif = int(profil != 2 or i > 1200)
            inhibition = int(profil == 0 and 50 <= i < 70)
            pas(etat, (150, mesure_b, actif, inhibition, 100))
            compteur += 1
    return compteur


def verifier_interruption(thumb, lib, rng):
    modele = lib.moteur_compter_interruption_acquisition
    modele.argtypes = (c.POINTER(Interruption), c.c_uint32)
    modele.restype = None
    compteur = 0
    for bas, haut, attente in product((0, 1, 0xFFFE, 0xFFFF), (0, 0xFFFE, 0xFFFF), (0, 0xFF)):
        etat = Interruption(bas, haut, attente, rng.getrandbits(32))
        poser_etat(thumb.cpu, etat, INTERRUPTION)
        for _ in range(5):
            statut = rng.getrandbits(32)
            poser(thumb.cpu, 0x4002005C, "I", statut)
            modele(c.byref(etat), statut)
            thumb.executer(0x0FDC, 0x1002)
            comparer_etat(thumb.cpu, etat, INTERRUPTION)
            assert lire(thumb.cpu, 0x4002005C, "I") == statut
            compteur += 1
    return compteur


def verifier_priorites(thumb, lib, rng):
    adresse = lib.moteur_adresse_priorite
    adresse.argtypes, adresse.restype = (c.c_uint32,), c.c_uint32
    modele = lib.moteur_calculer_priorite
    modele.argtypes, modele.restype = (c.c_uint32,) * 3, c.c_uint32
    trace = []

    def relever(cpu, acces, registre, taille, valeur, donnees):
        trace.append((registre, taille, valeur & 0xFFFFFFFF))

    hook = thumb.cpu.hook_add(UC_HOOK_MEM_WRITE, relever, begin=0xE000E000, end=0xE000EFFF)
    compteur = 0
    try:
        for vecteur, priorite in product(
            (*range(32), *range(0xFFFFFFF0, 0x100000000)),
            (0, 1, 2, 3, 4, 5, 15, 128, 0xFFFFFFFF),
        ):
            registre = adresse(vecteur)
            ancien = rng.getrandbits(32)
            attendu = modele(vecteur, priorite, ancien)
            for debut, fin in ((0x8304, 0x8340), (0x8348, 0x8384)):
                poser(thumb.cpu, registre, "I", ancien)
                trace.clear()
                thumb.executer(debut, fin, vecteur, priorite)
                assert trace == [(registre, 4, attendu)], (trace, registre)
                assert lire(thumb.cpu, registre, "I") == attendu
                compteur += 1
    finally:
        thumb.cpu.hook_del(hook)
    return compteur


def verifier_tick(thumb, lib, rng):
    configurer = lib.moteur_initialiser_tick
    configurer.argtypes, configurer.restype = (c.POINTER(Tick), c.c_uint32), c.c_uint32
    regler = lib.moteur_tick_depuis_frequence
    regler.argtypes, regler.restype = (c.POINTER(Tick), c.c_uint32, c.c_uint32), None
    periodes = (0, 1, 3, 71999, 72000, 0xFFFFFF, 0x1000000, 0x1000001, 0xFFFFFFFF)
    periodes += tuple(rng.getrandbits(24) for _ in range(256))
    periodes += tuple(rng.getrandbits(32) for _ in range(256))
    for intervalle in periodes:
        etat = Tick(*(rng.getrandbits(32) for _ in range(4)))
        poser_etat(thumb.cpu, etat, TICK)
        resultat = thumb.executer(0x4A48, 0x4A6E, intervalle, appels=(SYSTICK[1],))
        assert resultat == configurer(c.byref(etat), intervalle), (intervalle, resultat)
        comparer_etat(thumb.cpu, etat, TICK)

    cas = 0
    frequences = (0, 1, 9999, 10000, 19999, 20000, 72000000, 0xFFFFFFFF)
    frequences += tuple(rng.getrandbits(32) for _ in range(120))
    for frequence, priorite in product(frequences, (0, 1, 2, 3, 4, 0xFFFFFFFF)):
        etat = Tick(*(rng.getrandbits(32) for _ in range(4)))
        poser_etat(thumb.cpu, etat, TICK)
        poser(thumb.cpu, 0x20000004, "I", frequence)
        thumb.executer(0x8398, 0x83BA, priorite, appels=(*SYSTICK, (0x00E8, 0x0114)))
        regler(c.byref(etat), frequence, priorite)
        comparer_etat(thumb.cpu, etat, TICK)
        cas += 1
    return len(periodes), cas


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("modele", type=Path, help="Bibliothèque compilée du modèle C")
    lib = c.CDLL(str(parser.parse_args().modele.resolve()))
    paquet = (RACINE / "xiaomi.scooter.5pro-mcu-0007.bin").read_bytes()
    image = paquet[0x19880:0x24710]
    assert sha256(image).hexdigest() == "e655f3d61d4995b34294b87ca54d0b2b03ec523018d41e9be80e6bdc8527f4b6"
    thumb = RoutineThumb(image, 0)
    thumb.cpu.mem_map(0x40020000, 0x1000)
    thumb.cpu.mem_map(0xE000E000, 0x1000)
    rng = Random(0x4920)
    surveillance = verifier_surveillance(thumb, lib, rng)
    interruption = verifier_interruption(thumb, lib, rng)
    priorites = verifier_priorites(thumb, lib, rng)
    tick, frequence = verifier_tick(thumb, lib, rng)
    print(f"0x4920, surveillance                 {surveillance:6} cas")
    print(f"0x0FDC, compteur IRQ                  {interruption:6} cas")
    print(f"0x8304 et 0x8348, priorités            {priorites // 2:6} cas par entrée")
    print(f"0x4A48, configuration SysTick         {tick:6} cas")
    print(f"0x8398, division et priorité suivante  {frequence:6} cas")
    print(f"Total                                 {surveillance + interruption + priorites + tick + frequence:6} cas")


if __name__ == "__main__":
    main()
