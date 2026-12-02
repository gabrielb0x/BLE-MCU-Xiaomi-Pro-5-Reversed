"""Comparer la publication de la charge BMS au Thumb en RAM isolée."""

import argparse
import ctypes as c
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import pack_into

from unicorn import UC_HOOK_MEM_WRITE

from verifier_grilles_mesures_bms import (
    BASE, EMPREINTE, I16, I32, MASQUE_U32, RACINE, SOURCE,
    RoutineThumb, U8, U16, U32, interface,
)


RAM = 0x20000000
TAILLE = 0x1800
ACTUALISER = (0x08009A30, 0x08009D64)
INSTANTANE = (0x08012ED0, 0x08012F0E)
LIRE_COURANTE = (0x0800AD9C, 0x0800ADA4)
LIRE_HAUTE = (0x0800AE14, 0x0800AE1A)
LIRE_BASSE = (0x0800AE20, 0x0800AE28)
ECRIRE_COURANTE = (0x08012F18, 0x08012F20)
MARQUER = (0x0801301C, 0x08013024)
LIRE_ATTENTE = (0x08018510, 0x08018518)
LIRE_INITIALE = (0x0801857C, 0x08018584)
ACTUALISER_CYCLES = (0x08008838, 0x0800896E)
LIRE_CYCLES = (0x0800ADB4, 0x0800ADBA)
ECRIRE_CYCLES = (0x08012F30, 0x08012F36)
MARQUER_CYCLES = (0x08012FBC, 0x08012FC4)
PUBLIER_CYCLES = (0x08012E8C, 0x08012E98)
PUBLIER_CUMUL = (0x08012EA0, 0x08012EA8)
APPELS = (
    INSTANTANE, LIRE_COURANTE, LIRE_HAUTE, LIRE_BASSE, ECRIRE_COURANTE, MARQUER,
    LIRE_ATTENTE, LIRE_INITIALE, (0x08010408, 0x0801063E), (0x08010644, 0x08010656),
    (0x08010704, 0x0801073A), (0x08018528, 0x08018530),
    (0x0801854C, 0x08018554), (0x08018570, 0x08018578),
)
APPELS_CYCLES = (
    LIRE_CYCLES, ECRIRE_CYCLES, MARQUER_CYCLES, PUBLIER_CYCLES, PUBLIER_CUMUL,
    LIRE_INITIALE, (0x08018504, 0x0801850C),
)


class InstantaneChargeBms(c.Structure):
    _fields_ = [
        ("capacite_de_reference", U32), ("capacite_estimee", U32),
        ("estimation_centiemes", U16), ("estimation_entiere", U8),
    ]


class SuiviChargeBms(c.Structure):
    _fields_ = [
        ("cumul_precedent", U32), ("cumul_actuel", U32), ("courant", I32), ("cible_corrigee", I16),
        ("estimation_interne", U16), ("estimation_courante", U16), ("estimation_initiale", U16),
        ("estimation_de_repli", U16), ("coefficient", U8), ("reprendre_cumul", U8),
        ("initialise", U8), ("phase", U8), ("compteur_confirmation", U8), ("compteur_lissage", U8),
        ("condition_haute", U8), ("condition_basse", U8), ("attente", U8),
        ("publication_en_cours", U8), ("instantane", InstantaneChargeBms),
    ]


class SuiviCyclesBms(c.Structure):
    _fields_ = [
        ("estimation_precedente", U32), ("total_initial", U32), ("total_courant", U32),
        ("total_publie", U32), ("total_publie_court", U16), ("cumul_initial", U16),
        ("cumul_courant", U16), ("cumul_publie", U16), ("estimation_initiale", U16),
        ("estimation_centiemes", U16), ("reprendre_estimation", U8), ("initialise", U8),
        ("phase", U8), ("publication_en_cours", U8),
    ]


CHAMPS = {
    "cumul_precedent": (0x12BA, "I"), "cumul_actuel": (0x1396, "I"),
    "courant": (0x138A, "i"), "cible_corrigee": (0x13A8, "h"),
    "estimation_interne": (0x12A7, "H"), "estimation_courante": (0x1357, "H"),
    "estimation_initiale": (0x1387, "H"), "estimation_de_repli": (0x12B3, "H"),
    "coefficient": (0x12B8, "B"), "reprendre_cumul": (0x130D, "B"),
    "initialise": (0x130E, "B"), "phase": (0x130F, "B"),
    "compteur_confirmation": (0x1310, "B"), "compteur_lissage": (0x132B, "B"),
    "condition_haute": (0x1378, "B"), "condition_basse": (0x137D, "B"),
    "attente": (0x13A6, "B"), "publication_en_cours": (0x13AA, "B"),
}
CHAMPS_INSTANTANE = {
    "capacite_de_reference": (0x0FDB, "I"), "capacite_estimee": (0x0FDF, "I"),
    "estimation_centiemes": (0x13AB, "H"), "estimation_entiere": (0x0FD3, "B"),
}
CHAMPS_CYCLES = {
    "estimation_precedente": (0x12BE, "I"), "total_initial": (0x1297, "I"),
    "total_courant": (0x1348, "I"), "total_publie": (0x13B3, "I"),
    "total_publie_court": (0x0FD5, "H"), "cumul_initial": (0x12AD, "H"),
    "cumul_courant": (0x12B1, "H"), "cumul_publie": (0x13B1, "H"),
    "estimation_initiale": (0x1387, "H"), "estimation_centiemes": (0x13AB, "H"),
    "reprendre_estimation": (0x1324, "B"), "initialise": (0x1325, "B"), "phase": (0x1326, "B"),
    "publication_en_cours": (0x13B0, "B"),
}


def encoder(etat, zone, champs):
    for nom, (adresse, fmt) in champs.items():
        pack_into("<" + fmt, zone, adresse, getattr(etat, nom))


def encoder_suivi(suivi, zone):
    encoder(suivi, zone, CHAMPS)
    encoder(suivi.instantane, zone, CHAMPS_INSTANTANE)


def verifier_ram(thumb, zone, details):
    obtenu = bytes(thumb.cpu.mem_read(RAM, TAILLE))
    if obtenu != zone:
        diff = [(f"{RAM + i:#010x}", a, b) for i, (a, b) in enumerate(zip(obtenu, zone)) if a != b]
        raise AssertionError((details, diff))


def verifier_auxiliaires(thumb, dll, rng):
    comptes = {}
    suivi = SuiviChargeBms()
    pointeur = c.POINTER(SuiviChargeBms)
    lecteurs = (
        (LIRE_COURANTE, "estimation_courante", U16, "bms_lire_charge_courante"),
        (LIRE_INITIALE, "estimation_initiale", U16, "bms_lire_charge_initiale"),
        (LIRE_HAUTE, "condition_haute", U8, "bms_lire_condition_charge_haute"),
        (LIRE_BASSE, "condition_basse", U8, "bms_lire_condition_charge_basse"),
        (LIRE_ATTENTE, "attente", U8, "bms_lire_attente_charge"),
    )
    for plage, champ, type_retour, nom in lecteurs:
        appel = interface(dll, nom, type_retour, pointeur)
        taille = c.sizeof(type_retour)
        adresse = RAM + CHAMPS[champ][0]
        domaine = range(1 << (taille * 8))
        for valeur in domaine:
            setattr(suivi, champ, valeur)
            octets = valeur.to_bytes(taille, "little")
            thumb.cpu.mem_write(adresse - 1, b"\x59" + octets + b"\xA7")
            assert thumb.executer(*plage) == appel(c.byref(suivi)) == valeur, (plage, valeur)
            assert bytes(thumb.cpu.mem_read(adresse - 1, taille + 2)) == b"\x59" + octets + b"\xA7"
        comptes[plage[0]] = len(domaine)

    ecrivains = (
        (ECRIRE_COURANTE, "estimation_courante", U16, "bms_ecrire_charge_courante"),
        (MARQUER, "publication_en_cours", U8, "bms_marquer_publication_charge"),
    )
    for plage, champ, type_entree, nom in ecrivains:
        appel = interface(dll, nom, None, pointeur, type_entree)
        taille = c.sizeof(type_entree)
        adresse = RAM + CHAMPS[champ][0]
        valeurs = list(range(256)) + [rng.getrandbits(32) for _ in range(512)]
        for valeur in valeurs:
            thumb.cpu.mem_write(adresse - 1, b"\x45" + b"\xED" * taille + b"\xBA")
            appel(c.byref(suivi), valeur)
            thumb.executer(*plage, valeur)
            octets = getattr(suivi, champ).to_bytes(taille, "little")
            assert bytes(thumb.cpu.mem_read(adresse - 1, taille + 2)) == b"\x45" + octets + b"\xBA"
        comptes[plage[0]] = len(valeurs)
    return comptes


def verifier_instantane(thumb, dll, rng):
    appel = interface(dll, "bms_publier_instantane_charge", None, c.POINTER(InstantaneChargeBms), I32)
    zone = bytearray(rng.randbytes(TAILLE))
    valeurs = list(range(10001))
    valeurs += [-(1 << 31), (1 << 31) - 1, -151, -150, -149, -51, -50, -49, 65535, 65536, 65537]
    valeurs += [rng.getrandbits(32) for _ in range(1024)]
    references = (0, 1, 50, 99, 100, 101, 2001, 9800, 9899, 9900, 2147483647, MASQUE_U32)
    for i, estimation in enumerate(valeurs):
        capacite = references[i % len(references)] if i % 2 == 0 else rng.getrandbits(32)
        instantane = InstantaneChargeBms(capacite, 0xDBABDBAB, 0xAAAA, 0xBB)
        encoder(instantane, zone, CHAMPS_INSTANTANE)
        thumb.cpu.mem_write(RAM, bytes(zone))
        appel(c.byref(instantane), estimation)
        encoder(instantane, zone, CHAMPS_INSTANTANE)
        thumb.executer(*INSTANTANE, estimation & MASQUE_U32)
        verifier_ram(thumb, zone, estimation)
    return {INSTANTANE[0]: len(valeurs)}


def fabriquer_suivi(rng, *, phase, attente, haute, basse, ecart, distance, confirmation):
    suivi = SuiviChargeBms()
    suivi.cumul_precedent = rng.getrandbits(32)
    suivi.cumul_actuel = (suivi.cumul_precedent + ecart) & MASQUE_U32
    suivi.courant = rng.choice((-(1 << 31), -201, -200, -20, -1, 0, 1, 20, 200, 201, (1 << 31) - 1))
    suivi.cible_corrigee = rng.randint(-6000, 14000)
    suivi.estimation_interne = rng.randrange(65536)
    suivi.estimation_initiale = rng.randrange(65536)
    suivi.estimation_de_repli = rng.randint(1500, 9000)
    suivi.estimation_courante = suivi.estimation_de_repli + distance
    suivi.coefficient = rng.randrange(256)
    suivi.reprendre_cumul = rng.choice((0, 0, 0, 1, 255))
    suivi.initialise = rng.choice((0, 1, 1, 1, 255))
    suivi.phase = phase
    suivi.compteur_confirmation = confirmation
    suivi.compteur_lissage = rng.randrange(256)
    suivi.condition_haute = haute
    suivi.condition_basse = basse
    suivi.attente = attente
    suivi.publication_en_cours = rng.randrange(256)
    suivi.instantane = InstantaneChargeBms(rng.getrandbits(32), rng.getrandbits(32), 0xA4EC, 0xBD)
    return suivi


def verifier_actualisation(thumb, dll, rng):
    actualiser = interface(dll, "bms_actualiser_publication_charge", None, c.POINTER(SuiviChargeBms))
    trace = []
    marqueur = RAM + CHAMPS["publication_en_cours"][0]

    def tracer(_cpu, _type, adresse, taille, valeur, _data):
        if adresse == marqueur:
            trace.append((taille, valeur))

    cas = []
    for phase, attente, haute, basse in product(range(256), (0, 1, 2), (0, 1), (0, 1)):
        suivi = fabriquer_suivi(rng, phase=phase, attente=attente, haute=haute, basse=basse,
                               ecart=1, distance=1, confirmation=0)
        suivi.initialise = 1
        cas.append(suivi)
    for distance, compteur, ecart in product((-1001, -1000, -999, -1, 0, 1, 499, 500, 501),
                                              (0, 117, 118, 119, 120, 254, 255),
                                              (-51, -50, -49, -1, 0, 1, 49, 50, 51, -(1 << 31))):
        suivi = fabriquer_suivi(rng, phase=1, attente=1, haute=0, basse=0, ecart=ecart,
                               distance=distance, confirmation=compteur)
        suivi.initialise = 1
        cas.append(suivi)
        suivi = fabriquer_suivi(rng, phase=4, attente=0, haute=0, basse=0, ecart=ecart,
                               distance=distance, confirmation=compteur)
        suivi.initialise = 1
        suivi.reprendre_cumul = 0
        cas.append(suivi)
    for _ in range(4096):
        cas.append(fabriquer_suivi(rng, phase=rng.randrange(9), attente=rng.randrange(3),
                                  haute=rng.randrange(3), basse=rng.randrange(3),
                                  ecart=rng.randint(-60, 60), distance=rng.randint(-1200, 700),
                                  confirmation=rng.randrange(256)))

    zone = bytearray(rng.randbytes(TAILLE))

    def comparer(suivi, details):
        trace.clear()
        encoder_suivi(suivi, zone)
        thumb.cpu.mem_write(RAM, bytes(zone))
        actualiser(c.byref(suivi))
        encoder_suivi(suivi, zone)
        thumb.executer(*ACTUALISER, appels=APPELS)
        verifier_ram(thumb, zone, details)
        assert trace == [(1, 1), (1, 0)], (details, trace)

    hook = thumb.cpu.hook_add(UC_HOOK_MEM_WRITE, tracer, begin=marqueur, end=marqueur)
    try:
        for i, suivi in enumerate(cas):
            comparer(suivi, i)

        # Rejouer une estimation en conservant la RAM de suivi entre périodes.
        suivi = fabriquer_suivi(rng, phase=0, attente=0, haute=0, basse=0, ecart=0,
                               distance=25, confirmation=0)
        suivi.initialise = 0
        suivi.estimation_initiale = 5450
        for pas in range(1024):
            suivi.cumul_actuel = (suivi.cumul_actuel + pas % 103 - 51) & MASQUE_U32
            suivi.courant = (160, -200, -201, 0)[(pas // 31) % 4]
            suivi.condition_haute = int(pas % 47 < 4)
            suivi.condition_basse = int(pas % 103 < 6)
            suivi.attente = int(pas % 51 < 36)
            comparer(suivi, ("sequence", pas))
    finally:
        thumb.cpu.hook_del(hook)
    return {ACTUALISER[0]: len(cas) + 1024}


def verifier_auxiliaires_cycles(thumb, dll, rng):
    suivi = SuiviCyclesBms()
    pointeur = c.POINTER(SuiviCyclesBms)
    lire = interface(dll, "bms_lire_total_cycles", U32, pointeur)
    ecrivains = (
        (ECRIRE_CYCLES, U32, "bms_ecrire_total_cycles"),
        (MARQUER_CYCLES, U8, "bms_marquer_publication_cycles"),
        (PUBLIER_CYCLES, U32, "bms_publier_total_cycles"),
        (PUBLIER_CUMUL, U16, "bms_publier_cumul_cycles"),
    )
    valeurs = list(range(256)) + [65535, 65536, 65537, 0x7FFFFFFF, 0x80000000, MASQUE_U32]
    valeurs += [rng.getrandbits(32) for _ in range(512)]
    zone = bytearray(rng.randbytes(TAILLE))
    for valeur in valeurs:
        suivi.total_courant = valeur
        encoder(suivi, zone, CHAMPS_CYCLES)
        thumb.cpu.mem_write(RAM, bytes(zone))
        assert thumb.executer(*LIRE_CYCLES) == lire(c.byref(suivi)) == valeur
        verifier_ram(thumb, zone, (LIRE_CYCLES, valeur))
    for plage, type_entree, nom in ecrivains:
        appel = interface(dll, nom, None, pointeur, type_entree)
        for valeur in valeurs:
            encoder(suivi, zone, CHAMPS_CYCLES)
            thumb.cpu.mem_write(RAM, bytes(zone))
            appel(c.byref(suivi), valeur)
            encoder(suivi, zone, CHAMPS_CYCLES)
            thumb.executer(*plage, valeur)
            verifier_ram(thumb, zone, (nom, valeur))
    return {p[0]: len(valeurs) for p in (LIRE_CYCLES, ECRIRE_CYCLES, MARQUER_CYCLES,
                                        PUBLIER_CYCLES, PUBLIER_CUMUL)}


def verifier_actualisation_cycles(thumb, dll, rng):
    actualiser = interface(dll, "bms_actualiser_publication_cycles", None, c.POINTER(SuiviCyclesBms))
    charge = interface(dll, "bms_actualiser_publication_charge", None, c.POINTER(SuiviChargeBms))
    zone = bytearray(rng.randbytes(TAILLE))
    trace = []
    marqueur = RAM + CHAMPS_CYCLES["publication_en_cours"][0]

    def tracer(_cpu, _type, _adresse, taille, valeur, _data):
        trace.append((taille, valeur))

    def comparer(suivi, details, suivi_charge=None):
        trace.clear()
        encoder(suivi, zone, CHAMPS_CYCLES)
        if suivi_charge is not None:
            encoder_suivi(suivi_charge, zone)
        thumb.cpu.mem_write(RAM, bytes(zone))
        if suivi_charge is not None:
            charge(c.byref(suivi_charge))
            encoder_suivi(suivi_charge, zone)
            suivi.estimation_centiemes = suivi_charge.instantane.estimation_centiemes
            thumb.executer(*ACTUALISER, appels=APPELS)
        actualiser(c.byref(suivi))
        encoder(suivi, zone, CHAMPS_CYCLES)
        thumb.executer(*ACTUALISER_CYCLES, appels=APPELS_CYCLES)
        verifier_ram(thumb, zone, details)
        assert trace == [(1, 1), (1, 0)], (details, trace)

    cas = list(product((0, 1, 255), (0, 1, 2, 255), (0, 1, 255),
                       (-501, -500, -499, -1, 0, 1, 499, 500, 501, -(1 << 31)),
                       (0, 19499, 19500, 19999, 20000, 65535)))
    hook = thumb.cpu.hook_add(UC_HOOK_MEM_WRITE, tracer, begin=marqueur, end=marqueur)
    try:
        for i, (initialise, phase, reprendre, ecart, cumul) in enumerate(cas):
            estimation = rng.randint(2000, 8000)
            total = (0, 1, 65535, 65536, MASQUE_U32 - 1, MASQUE_U32)[i % 6]
            suivi = SuiviCyclesBms((estimation - ecart) & MASQUE_U32, rng.getrandbits(32), total,
                                   0xAAAAAAAA, 0xBBBB, cumul, cumul, 0xCCCC,
                                   estimation - (ecart if -501 <= ecart <= 501 else 0), estimation,
                                   reprendre, initialise, phase, 0xDD)
            comparer(suivi, i)

        suivi = SuiviCyclesBms(total_initial=123, cumul_initial=19800)
        suivi_charge = fabriquer_suivi(rng, phase=0, attente=0, haute=0, basse=0, ecart=0,
                                      distance=25, confirmation=0)
        suivi_charge.initialise = suivi_charge.reprendre_cumul = 0
        suivi_charge.estimation_initiale = 5400
        suivi_charge.cible_corrigee = 9000
        suivi_charge.courant = 200
        for i in range(1024):
            suivi_charge.cumul_actuel = (suivi_charge.cumul_actuel + 49) & MASQUE_U32
            suivi_charge.estimation_interne = i * 7
            suivi_charge.courant = 200 if i % 200 < 100 else -200
            suivi_charge.cible_corrigee = 9000 if suivi_charge.courant > 0 else 0
            suivi.estimation_initiale = suivi_charge.estimation_initiale
            comparer(suivi, ("sequence", i), suivi_charge)
    finally:
        thumb.cpu.hook_del(hook)
    return {ACTUALISER_CYCLES[0]: len(cas) + 1024}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path, help="Bibliothèque C de publication de charge")
    args = parser.parse_args()
    image = (RACINE / SOURCE).read_bytes()[:0x19800]
    if sha256(image).hexdigest() != EMPREINTE:
        parser.error("Le SHA-256 de l’image principale diffère de la référence.")
    dll = c.CDLL(str(args.bibliotheque.resolve()))
    thumb, rng = RoutineThumb(image, BASE), Random(ACTUALISER[0])
    comptes = (verifier_actualisation(thumb, dll, rng) | verifier_instantane(thumb, dll, rng)
               | verifier_auxiliaires(thumb, dll, rng) | verifier_actualisation_cycles(thumb, dll, rng)
               | verifier_auxiliaires_cycles(thumb, dll, rng))
    for adresse, compte in sorted(comptes.items()):
        print(f"{adresse:#010x} · {compte} cas concordants")
    print(f"{sum(comptes.values())} comparaisons C/Thumb")


if __name__ == "__main__":
    main()
