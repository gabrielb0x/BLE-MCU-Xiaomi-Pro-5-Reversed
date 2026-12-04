"""Comparer les cumuls de courant et le suivi du coefficient au firmware Thumb."""

import argparse
import ctypes as c
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import unpack_from

from unicorn import UC_HOOK_MEM_WRITE

from verifier_entiers_estimation_bms import (
    ACTUALISER_MINIMUM, COEFFICIENT, DIVISION_U32_ARRONDIE, DIVISION_U32_AVEC_REPLI, I8,
)
from verifier_grilles_mesures_bms import (
    BASE, EMPREINTE, I16, MASQUE_U32, RACINE, SOURCE, RoutineThumb, U8, U32, interface,
)
from verifier_publication_charge_bms import RAM, TAILLE, encoder, verifier_ram


AGREGER = (0x08008E50, 0x08008FB6)
SUIVRE = (0x08008CCC, 0x08008E46)
RAPPEL = (0x08014598, 0x080145BE)
LIRE_INSTANTANES = ((0x08018534, 0x0801853C), (0x08018540, 0x08018548))
LIRE_TOTAUX = ((0x0800ADC0, 0x0800ADC6), (0x0800ADCC, 0x0800ADD2))
ECRIRE_TOTAUX = ((0x08012F3C, 0x08012F42), (0x08012F48, 0x08012F4E))
PUBLIER_TOTAUX = ((0x08012E74, 0x08012E7C), (0x08012E80, 0x08012E88))
MARQUER_TOTAUX = (0x08012FEC, 0x08012FF2)
LIRE_PUBLIES = ((0x080184D4, 0x080184DC), (0x080184E0, 0x080184E8))
MARQUER_SUIVI = (0x08012FE0, 0x08012FE8)
PUBLIER_COEFFICIENT = (0x08012F7C, 0x08012F82)
APPELS_AGREGER = (*LIRE_INSTANTANES, *LIRE_TOTAUX, *ECRIRE_TOTAUX, *PUBLIER_TOTAUX, MARQUER_TOTAUX)
APPELS_SUIVRE = (
    *LIRE_PUBLIES, MARQUER_SUIVI, PUBLIER_COEFFICIENT, (0x0800AE14, 0x0800AE1A),
    (0x0800AE20, 0x0800AE28), COEFFICIENT, ACTUALISER_MINIMUM,
    (0x08018938, 0x080189F0), (0x080181EA, 0x08018222), (0x0801912C, 0x08019150),
    (0x08019150, 0x08019170), (0x080192B8, 0x08019306),
    DIVISION_U32_AVEC_REPLI, DIVISION_U32_ARRONDIE,
)
MARQUEUR_TOTAUX = (0x139A, "B")
MARQUEUR_SUIVI = (0x13B7, "B")


class CumulCourantBms(c.Structure):
    _fields_ = [
        ("instantane", U32), ("precedent", U32), ("total_initial", U32), ("total", U32),
        ("total_publie", U32), ("initialise", U8), ("phase", U8),
    ]


class CumulsCourantBms(c.Structure):
    _fields_ = [("charge", CumulCourantBms), ("decharge", CumulCourantBms), ("publication_en_cours", U8)]


class SuiviCoefficientBms(c.Structure):
    _fields_ = [
        ("ancien_charge", U32), ("ancien_decharge", U32), ("total_publie_charge", U32),
        ("total_publie_decharge", U32), ("compteur_attente", U32), ("coefficient", U32),
        ("coefficient_publie", U32), ("miroir_thermique", I16), ("minimum_thermique", I8),
        ("initialise", U8), ("phase", U8), ("delai", U8), ("condition_haute", U8),
        ("condition_basse", U8), ("valide", U8), ("publication_en_cours", U8),
    ]


CHAMPS_CHARGE = {
    "instantane": (0x138E, "I"), "precedent": (0x12D6, "I"), "total_initial": (0x128F, "I"),
    "total": (0x134C, "I"), "total_publie": (0x139B, "I"), "initialise": (0x131A, "B"),
    "phase": (0x131B, "B"),
}
CHAMPS_DECHARGE = {
    "instantane": (0x1392, "I"), "precedent": (0x12DA, "I"), "total_initial": (0x1293, "I"),
    "total": (0x1350, "I"), "total_publie": (0x139F, "I"), "initialise": (0x1318, "B"),
    "phase": (0x1319, "B"),
}
CHAMPS_SUIVI = {
    "ancien_charge": (0x12EE, "I"), "ancien_decharge": (0x12F2, "I"),
    "total_publie_charge": (0x139B, "I"), "total_publie_decharge": (0x139F, "I"),
    "compteur_attente": (0x12F6, "I"), "coefficient": (0x129F, "I"),
    "coefficient_publie": (0x13B8, "I"), "miroir_thermique": (0x135E, "h"),
    "minimum_thermique": (0x0FC8, "b"), "initialise": (0x131C, "B"),
    "phase": (0x131D, "B"), "delai": (0x131E, "B"), "condition_haute": (0x1378, "B"),
    "condition_basse": (0x137D, "B"), "valide": (0x12B7, "B"),
    "publication_en_cours": MARQUEUR_SUIVI,
}


def encoder_cumuls(etat, zone):
    encoder(etat.charge, zone, CHAMPS_CHARGE)
    encoder(etat.decharge, zone, CHAMPS_DECHARGE)
    zone[MARQUEUR_TOTAUX[0]] = etat.publication_en_cours


def verifier_auxiliaires(thumb, dll, rng):
    zone = bytearray(rng.randbytes(TAILLE))
    cumuls, suivi = CumulsCourantBms(), SuiviCoefficientBms()
    champs = (CHAMPS_CHARGE, CHAMPS_DECHARGE)
    valeurs = [0, 1, 19, 20, 21, 255, 256, 65535, 65536, 0x7FFFFFFF, 0x80000000,
               MASQUE_U32 - 1, MASQUE_U32] + [rng.getrandbits(32) for _ in range(512)]
    comptes = {}

    def lecteur(plage, etat, champ, disposition, nom):
        lire = interface(dll, nom, U32, c.POINTER(type(etat)))
        for valeur in valeurs:
            setattr(etat, champ, valeur)
            encoder(etat, zone, disposition)
            thumb.cpu.mem_write(RAM, bytes(zone))
            assert thumb.executer(*plage) == lire(c.byref(etat)) == valeur
            verifier_ram(thumb, zone, (plage, valeur))
        comptes[plage[0]] = len(valeurs)

    def ecrivain(plage, etat, disposition, nom, type_entree):
        ecrire = interface(dll, nom, None, c.POINTER(type(etat)), type_entree)
        for valeur in valeurs:
            encoder(etat, zone, disposition)
            thumb.cpu.mem_write(RAM, bytes(zone))
            ecrire(c.byref(etat), valeur)
            encoder(etat, zone, disposition)
            thumb.executer(*plage, valeur)
            verifier_ram(thumb, zone, (plage, valeur))
        comptes[plage[0]] = len(valeurs)

    for i, cumul in enumerate((cumuls.charge, cumuls.decharge)):
        lecteur(LIRE_INSTANTANES[i], cumul, "instantane", champs[i], "bms_lire_instantane_courant")
        lecteur(LIRE_TOTAUX[i], cumul, "total", champs[i], "bms_lire_cumul_courant")
        ecrivain(ECRIRE_TOTAUX[i], cumul, champs[i], "bms_ecrire_cumul_courant", U32)
        ecrivain(PUBLIER_TOTAUX[i], cumul, champs[i], "bms_publier_cumul_courant", U32)
        sens = ("charge", "decharge")[i]
        lecteur(LIRE_PUBLIES[i], suivi, "total_publie_" + sens, CHAMPS_SUIVI, "bms_lire_cumul_publie_" + sens)

    ecrivain(MARQUER_TOTAUX, cumuls, {"publication_en_cours": MARQUEUR_TOTAUX}, "bms_marquer_cumuls_courant", U8)
    ecrivain(MARQUER_SUIVI, suivi, CHAMPS_SUIVI, "bms_marquer_suivi_coefficient", U8)
    ecrivain(PUBLIER_COEFFICIENT, suivi, CHAMPS_SUIVI, "bms_publier_coefficient", U32)
    return comptes


def verifier_aggregation(thumb, dll, rng):
    appel = interface(dll, "bms_actualiser_cumuls_courant", None, c.POINTER(CumulsCourantBms))
    zone = bytearray(rng.randbytes(TAILLE))
    cible = RAM + MARQUEUR_TOTAUX[0]
    trace = []

    def tracer(_cpu, _type, _adresse, taille, valeur, _data):
        trace.append((taille, valeur))

    def comparer(cumuls, details):
        trace.clear()
        encoder_cumuls(cumuls, zone)
        thumb.cpu.mem_write(RAM, bytes(zone))
        appel(c.byref(cumuls))
        encoder_cumuls(cumuls, zone)
        thumb.executer(*AGREGER, appels=APPELS_AGREGER)
        verifier_ram(thumb, zone, details)
        assert trace == [(1, 1), (1, 0)], (details, trace)

    paires = ((0, 0), (0, MASQUE_U32), (1, MASQUE_U32), (2, 1), (20, 0), (20, 1),
              (21, 0), (19, 19), (100, 99), (98, 99), (MASQUE_U32, 0),
              (MASQUE_U32, MASQUE_U32 - 19), (MASQUE_U32, MASQUE_U32 - 20))
    couples = list(product(paires, (0, 1, 0xFF), (0, 1, 2, 3, 0xFF),
                           (0, 1, 0x7FFFFFFF, MASQUE_U32 - 19, MASQUE_U32 - 18, MASQUE_U32)))
    hook = thumb.cpu.hook_add(UC_HOOK_MEM_WRITE, tracer, begin=cible, end=cible)
    try:
        for i, ((instantane, precedent), initialise, phase, total) in enumerate(couples):
            etat = CumulsCourantBms(CumulCourantBms(instantane, precedent, rng.getrandbits(32),
                                                    total, 0xCCCCCCCC, initialise, phase),
                                   CumulCourantBms(instantane, precedent, rng.getrandbits(32),
                                                    total, 0xDDDDDDDD, initialise, phase), 0xA7)
            comparer(etat, i)

        for i in range(2048):
            cumuls = []
            for _ in range(2):
                instantane = rng.getrandbits(32)
                precedent = (instantane - rng.randint(-30, 30)) & MASQUE_U32
                cumuls.append(CumulCourantBms(instantane, precedent, rng.getrandbits(32),
                                              rng.getrandbits(32), rng.getrandbits(32),
                                              rng.choice((0, 1, 255)), rng.randrange(256)))
            comparer(CumulsCourantBms(*cumuls, 0xA9), ("aleatoire", i))
    finally:
        thumb.cpu.hook_del(hook)
    return len(couples) + 2048


def verifier_coefficient(image, thumb, dll, rng):
    actualiser = interface(dll, "bms_actualiser_suivi_coefficient", None, c.POINTER(SuiviCoefficientBms),
                           c.POINTER(I16), c.POINTER(U32))
    rappel = interface(dll, "bms_rappel_suivi_coefficient", None, c.POINTER(SuiviCoefficientBms),
                        U8, U8, c.POINTER(I16), c.POINTER(U32))
    agreger = interface(dll, "bms_actualiser_cumuls_courant", None, c.POINTER(CumulsCourantBms))
    adresse, = unpack_from("<I", image, 0x080102C8 - BASE)
    axe = (I16 * 7)(*unpack_from("<7h", image, adresse + 0x70 - BASE))
    table = (U32 * 7)(*unpack_from("<7I", image, adresse - BASE))
    zone = bytearray(rng.randbytes(TAILLE))
    trace = []
    cible = RAM + MARQUEUR_SUIVI[0]
    resultats = set()

    def tracer(_cpu, _type, _adresse, taille, valeur, _data):
        trace.append((taille, valeur))

    def comparer(suivi, details, garde=None, cumuls=None):
        trace.clear()
        if garde is not None:
            mode, actif = garde
            zone[0x35], zone[0xA49] = mode, actif
        encoder(suivi, zone, CHAMPS_SUIVI)
        if cumuls is not None:
            cumuls.charge.total_publie = suivi.total_publie_charge
            cumuls.decharge.total_publie = suivi.total_publie_decharge
            encoder_cumuls(cumuls, zone)
        thumb.cpu.mem_write(RAM, bytes(zone))

        if cumuls is not None:
            agreger(c.byref(cumuls))
            encoder_cumuls(cumuls, zone)
            suivi.total_publie_charge = cumuls.charge.total_publie
            suivi.total_publie_decharge = cumuls.decharge.total_publie
            thumb.executer(*AGREGER, appels=APPELS_AGREGER)
        if garde is None:
            actualiser(c.byref(suivi), axe, table)
            thumb.executer(*SUIVRE, appels=APPELS_SUIVRE)
            attendu = [(1, 1), (1, 0)]
        else:
            rappel(c.byref(suivi), mode, actif, axe, table)
            thumb.executer(*RAPPEL, appels=(SUIVRE, *APPELS_SUIVRE))
            attendu = [(1, 1), (1, 0)] if mode <= 2 and actif == 1 else []
        encoder(suivi, zone, CHAMPS_SUIVI)
        verifier_ram(thumb, zone, details)
        assert trace == attendu, (details, trace)
        resultats.add((suivi.coefficient, suivi.valide))

    cas = list(product((0, 1, 255), (0, 1, 2, 3, 4, 255), (0, 18, 19, 20, 30, 31, 32, 255),
                       (0, 1, 2), (0, 1, 2), (0, 43199, 43200, 43201, MASQUE_U32)))
    mesures = ((100, 100, 99, 200), (100, 100, 100, 100), (100, 100, 120, 110),
               (100, 100, 121, 260), (0, 0, 40, 5000), (0, 0, 40, 10000000))
    hook = thumb.cpu.hook_add(UC_HOOK_MEM_WRITE, tracer, begin=cible, end=cible)
    try:
        for i, (initialise, phase, delai, haute, basse, compteur) in enumerate(cas):
            mesure = rng.choice(mesures)
            temperature = rng.choice((-128, 0, 29, 30, 31, 60, 127))
            suivi = SuiviCoefficientBms(*mesure, compteur, 0xABABABAB, 0xDEABCD00, -1234, temperature,
                                        initialise, phase, delai, haute, basse, 0xDD, 0xCC)
            comparer(suivi, i)
        for i, (mesure, temperature) in enumerate(product(mesures, range(-128, 128))):
            suivi = SuiviCoefficientBms(*mesure, 0, 0xDEADBEEF, 0xDDDDDDDD, 32767, temperature,
                                        1, 3, 0, 0, 1, 0xAB, 0xCD)
            comparer(suivi, ("temperature", i))

        for mode, actif in product(range(256), (0, 1, 2, 255)):
            suivi = SuiviCoefficientBms(100, 100, 102, 207, 10, 0xABABABAB, 0xDEABCD00, -1234, 45,
                                        1, 3, 31, 0, 1, 0xDD, 0xCC)
            comparer(suivi, ("rappel", mode, actif), garde=(mode, actif))

        suivi = SuiviCoefficientBms(minimum_thermique=35)
        cumuls = CumulsCourantBms(CumulCourantBms(total_initial=40), CumulCourantBms(total_initial=100))
        for i in range(1024):
            cumuls.charge.instantane += 3
            cumuls.decharge.instantane += 13
            suivi.condition_haute = int(i % 40 == 0)
            suivi.condition_basse = int(i % 40 == 38)
            comparer(suivi, ("sequence", i), cumuls=cumuls)
    finally:
        thumb.cpu.hook_del(hook)
    assert {(0xFFFFFFFE, 0), (0xFFFFFFE0, 0), (0xFFFFFFEA, 0), (0xFFFFFFF4, 0),
            (1954, 1), (19544, 1)} <= resultats
    return {SUIVRE[0]: len(cas) + len(mesures) * 256 + 1024, RAPPEL[0]: 1024}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path, help="Bibliothèque C des cumuls de courant")
    args = parser.parse_args()
    image = (RACINE / SOURCE).read_bytes()[:0x19800]
    if sha256(image).hexdigest() != EMPREINTE:
        parser.error("Le SHA-256 de l’image principale diffère de la référence.")
    dll = c.CDLL(str(args.bibliotheque.resolve()))
    thumb, rng = RoutineThumb(image, BASE), Random(AGREGER[0])
    comptes = verifier_auxiliaires(thumb, dll, rng)
    comptes[AGREGER[0]] = verifier_aggregation(thumb, dll, rng)
    comptes.update(verifier_coefficient(image, thumb, dll, rng))
    for adresse, compte in sorted(comptes.items()):
        print(f"{adresse:#010x} · {compte} cas concordants")
    print(f"{sum(comptes.values())} comparaisons C/Thumb")


if __name__ == "__main__":
    main()
