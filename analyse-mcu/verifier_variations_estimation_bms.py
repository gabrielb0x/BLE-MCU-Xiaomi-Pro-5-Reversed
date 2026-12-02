"""Comparer les variations de l'estimation BMS au Thumb en RAM isolée."""

import argparse
import ctypes as c
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, unpack_from

from unicorn import UC_HOOK_MEM_WRITE

from verifier_grilles_mesures_bms import (
    BASE, DONNEES, EMPREINTE, MASQUE_U32, QUOTIENT, RACINE, SOURCE,
    I16, I32, RoutineThumb, U8, U16, U32, interface,
)


RAM = 0x20000000
SUIVI = 0x200012BA
PUBLICATION = 0x20001384
DEMANDE = 0x20000A50
GARDES = (0x20000035, 0x20000A49)

LECTEURS = (
    (0x080184F8, PUBLICATION + 0x20, 2, I32, "bms_lire_estimation_signee"),
    (0x08018504, PUBLICATION + 0x27, 2, U32, "bms_lire_mesure_non_signee"),
    (0x0801854C, PUBLICATION + 6, 4, I32, "bms_lire_courant_estimation"),
    (0x08018570, PUBLICATION + 0x24, 2, I32, "bms_lire_estimation_signee"),
)
APPELS_LECTEURS = tuple((adresse, adresse + 8) for adresse, *_ in LECTEURS)
DETECTER = (0x08010740, 0x080107FE)
MARQUER = (0x08012FC8, 0x08012FD0)
PUBLIER = (0x08012F88, 0x08012F9C)
ACTUALISER = (0x08008978, 0x080089E0)
RAPPEL = (0x08014650, 0x08014676)
INVALIDER = (0x08010704, 0x0801073A)
DIVISION = (0x08018328, 0x0801838A)
PRODUIT_SATURE = (0x08019094, 0x080190E0)
PRODUIT = (0x08019170, 0x08019214)
DIVISION_PLANCHER = (0x080181C6, 0x080181EA)
PAS = (0x08010808, 0x08010A58)


class SuiviVariationBms(c.Structure):
    _fields_ = [
        ("mesure", U16), ("estimation", I16), ("initialise", U8), ("phase", U8),
        ("publication", U8), ("variation", U8), ("demande", U8),
    ]


class SuiviTensionBms(c.Structure):
    _fields_ = [
        ("compteur", U32), ("maximum", I32), ("ancienne", U16), ("age", U16), ("score", U8),
    ]


def verifier_lecteurs(thumb, dll, rng):
    comptes = {}
    valeurs = [0, 1, 0x7FFF, 0x8000, 0xFFFF, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF]
    mots = valeurs + [rng.getrandbits(32) for _ in range(4096)]
    for adresse, source, longueur, type_sortie, nom in LECTEURS:
        appel = interface(dll, nom, type_sortie, c.POINTER(U8))
        domaine = range(65536) if longueur == 2 else mots
        for mot in domaine:
            octets = mot.to_bytes(longueur, "little")
            thumb.cpu.mem_write(source, octets)
            tampon = (U8 * longueur).from_buffer_copy(octets)
            assert thumb.executer(adresse, adresse + 8) == appel(tampon) & MASQUE_U32
            assert bytes(thumb.cpu.mem_read(source, longueur)) == octets
        comptes[adresse] = len(domaine)
    return comptes


def initialiser_etat(thumb, suivi, mesure, estimation):
    zone = bytearray(b"\xCD" * 0x75)
    zone[0x50:0x52] = pack("<H", suivi.mesure)
    zone[0x48:0x4A] = pack("<h", suivi.estimation)
    zone[0x68:0x6A] = pack("<2B", suivi.initialise, suivi.phase)
    thumb.cpu.mem_write(SUIVI, bytes(zone))
    bloc = bytearray(b"\xCD" * 0x50)
    bloc[0x27:0x29] = pack("<H", mesure)
    bloc[0x20:0x22] = pack("<h", estimation)
    bloc[0x44:0x46] = pack("<2B", suivi.publication, suivi.variation)
    thumb.cpu.mem_write(PUBLICATION, bytes(bloc))
    thumb.cpu.mem_write(DEMANDE, pack("<B", suivi.demande))
    return zone, bloc


def verifier_etat(thumb, suivi, zone, bloc):
    zone[0x50:0x52] = pack("<H", suivi.mesure)
    zone[0x48:0x4A] = pack("<h", suivi.estimation)
    zone[0x68:0x6A] = pack("<2B", suivi.initialise, suivi.phase)
    bloc[0x44:0x46] = pack("<2B", suivi.publication, suivi.variation)
    assert bytes(thumb.cpu.mem_read(SUIVI, len(zone))) == zone
    assert bytes(thumb.cpu.mem_read(PUBLICATION, len(bloc))) == bloc
    assert bytes(thumb.cpu.mem_read(DEMANDE, 1)) == pack("<B", suivi.demande)


def verifier_variation(thumb, dll, rng):
    etat = c.POINTER(SuiviVariationBms)
    detecter = interface(dll, "bms_detecter_variation", U8, etat, U16, I16)
    actualiser = interface(dll, "bms_actualiser_variation", None, etat, U16, I16)
    rappel = interface(dll, "bms_rappel_variation", None, etat, U16, I16, U8, U8)
    marquer = interface(dll, "bms_marquer_publication", None, etat, U8)
    publier = interface(dll, "bms_publier_variation", None, etat, U8)
    comptes = {}

    cas = list(product((0, 1, 65535), (-32768, 0, 32767), (0, 499, 500, 501, 65535),
                       (-32768, -501, -500, 0, 500, 501, 32767)))
    frontieres = (-501, -500, -499, -1, 0, 1, 499, 500, 501)
    for _ in range(1024):
        x, y = rng.randrange(65536), rng.randint(-32768, 32767)
        cas.append((x, y, U16(x + rng.choice(frontieres)).value, I16(y + rng.choice(frontieres)).value))

    for x, y, mesure, estimation in cas:
        suivi = SuiviVariationBms(x, y, 44, 44, 0xDD, 0xDD, 0xDD)
        zones = initialiser_etat(thumb, suivi, mesure, estimation)
        attendu = detecter(c.byref(suivi), mesure, estimation)
        thumb.cpu.mem_write(DONNEES, b"\xAA\x55\xBB")
        thumb.executer(*DETECTER, DONNEES + 1, appels=APPELS_LECTEURS)
        assert bytes(thumb.cpu.mem_read(DONNEES, 3)) == bytes((0xAA, attendu, 0xBB))
        verifier_etat(thumb, suivi, *zones)
    comptes[DETECTER[0]] = len(cas)

    trace = []

    def tracer(_cpu, _type, adresse, taille, valeur, _data):
        if adresse in (PUBLICATION + 0x44, PUBLICATION + 0x45, DEMANDE):
            trace.append((adresse, taille, valeur))

    hook = thumb.cpu.hook_add(UC_HOOK_MEM_WRITE, tracer, begin=RAM, end=RAM + 0x7FFF)
    try:
        appels = (DETECTER, MARQUER, PUBLIER, *APPELS_LECTEURS)
        for i, (x, y, mesure, estimation) in enumerate(cas):
            for plage in (ACTUALISER, RAPPEL):
                suivi = SuiviVariationBms(x, y, (0, 1, 0xFF)[i % 3], (0, 1, 2, 0xFF)[i % 4],
                                           0xCC, 0x88, (0, 1, 0xFF)[i % 3])
                zones = initialiser_etat(thumb, suivi, mesure, estimation)
                mode, actif = (i // 3) % 6, i % 3
                trace.clear()
                if plage == ACTUALISER:
                    actualiser(c.byref(suivi), mesure, estimation)
                    thumb.executer(*ACTUALISER, appels=appels)
                    passage = True
                else:
                    rappel(c.byref(suivi), mesure, estimation, mode, actif)
                    for adresse, valeur in zip(GARDES, (mode, actif), strict=True):
                        thumb.cpu.mem_write(adresse, pack("<B", valeur))
                    thumb.executer(*RAPPEL, appels=(ACTUALISER, *appels))
                    passage = mode <= 2 and actif == 1
                verifier_etat(thumb, suivi, *zones)
                attendu = [(PUBLICATION + 0x44, 1, 1), (PUBLICATION + 0x44, 1, 0),
                           (PUBLICATION + 0x45, 1, suivi.variation)] if passage else []
                if passage and suivi.variation == 1:
                    attendu.append((DEMANDE, 1, 1))
                assert trace == attendu, (hex(plage[0]), suivi.variation, trace)
        comptes[ACTUALISER[0]] = comptes[RAPPEL[0]] = len(cas)

        for plage, appel in ((MARQUER, marquer), (PUBLIER, publier)):
            for valeur, ancienne in product(range(256), (0, 1, 0xFF)):
                suivi = SuiviVariationBms(0, 0, 0, 0, 0xDD, 0xDD, ancienne)
                zones = initialiser_etat(thumb, suivi, 0, 0)
                appel(c.byref(suivi), valeur)
                thumb.executer(*plage, valeur)
                verifier_etat(thumb, suivi, *zones)
            comptes[plage[0]] = 768
    finally:
        thumb.cpu.hook_del(hook)
    return comptes


def verifier_courant_et_division(thumb, dll, rng):
    invalider = interface(dll, "bms_invalider_suivi_courant", None, I32, c.POINTER(U8))
    diviser = interface(dll, "bms_quotient_signe_sature", I32, I32, I32)
    valeurs = (-0x80000000, -0x7FFFFFFF, -201, -200, -199, -2, -1, 0, 1, 2, 199, 200,
               201, 0x7FFFFFFF)
    cas = list(product(valeurs, repeat=2))
    cas.extend((rng.randint(-0x80000000, 0x7FFFFFFF), rng.randint(-0x80000000, 0x7FFFFFFF))
               for _ in range(2048))
    for courant, diviseur in cas:
        assert thumb.executer(*DIVISION, courant & MASQUE_U32, diviseur & MASQUE_U32) == (
            diviser(courant, diviseur) & MASQUE_U32)
        zone = (U8 * 3)(0xAA, diviseur & 0xFF, 0xB2)
        thumb.cpu.mem_write(PUBLICATION + 6, pack("<i", courant))
        thumb.cpu.mem_write(SUIVI + 0x55, bytes(zone))
        invalider(courant, c.cast(c.byref(zone, 1), c.POINTER(U8)))
        thumb.executer(*INVALIDER, appels=APPELS_LECTEURS)
        assert bytes(thumb.cpu.mem_read(SUIVI + 0x55, 3)) == bytes(zone)
    return {DIVISION[0]: len(cas), INVALIDER[0]: len(cas)}


def verifier_pas(image, thumb, dll, rng):
    appelle = interface(dll, "bms_calculer_pas_estimation", U8, c.POINTER(SuiviTensionBms), U16,
                         I32, I16, c.POINTER(I32), c.POINTER(U16), c.POINTER(I16), c.POINTER(U8))
    adresse, = unpack_from("<I", image, 0x08010A60 - BASE)
    axe = (I32 * 11)(*unpack_from("<11i", image, adresse - 0x5D6 - BASE))
    table = (U16 * 11)(*unpack_from("<11H", image, adresse - BASE))
    axe_ecart = (I16 * 3)(*unpack_from("<3h", image, adresse - 0x474 - BASE))
    table_ecart = (U8 * 3).from_buffer_copy(image, adresse + 0x52 - BASE)
    ratages = []

    def comparer(suivi, tension, courant, estimation):
        zone = bytearray(b"\xA5" * 0x70)
        zone[0x2C:0x30] = pack("<i", suivi.maximum)
        zone[0x40:0x44] = pack("<I", suivi.compteur)
        zone[0x4C:0x50] = pack("<2H", suivi.ancienne, suivi.age)
        zone[0x67] = suivi.score
        thumb.cpu.mem_write(SUIVI, bytes(zone))
        thumb.cpu.mem_write(PUBLICATION + 6, pack("<i", courant))
        thumb.cpu.mem_write(PUBLICATION + 0x24, pack("<h", estimation))
        thumb.cpu.mem_write(DONNEES, pack("<H4B", tension, 0xAA, 0x55, 0xBB, 0xCC))
        avant = suivi.compteur, suivi.maximum, suivi.ancienne, suivi.age, suivi.score
        attendu = appelle(c.byref(suivi), tension, courant, estimation, axe, table, axe_ecart, table_ecart)
        zone[0x2C:0x30] = pack("<i", suivi.maximum)
        zone[0x40:0x44] = pack("<I", suivi.compteur)
        zone[0x4C:0x50] = pack("<2H", suivi.ancienne, suivi.age)
        zone[0x67] = suivi.score
        appels = (*APPELS_LECTEURS, PRODUIT_SATURE, PRODUIT, DIVISION, DIVISION_PLANCHER,
                  (0x080187B6, 0x08018880), (0x080189F0, 0x08018AA2), QUOTIENT)
        thumb.executer(*PAS, DONNEES + 3, DONNEES, appels=appels)
        natif = bytes(thumb.cpu.mem_read(DONNEES, 6))
        ram = bytes(thumb.cpu.mem_read(SUIVI, len(zone)))
        if natif != pack("<H4B", tension, 0xAA, attendu, 0xBB, 0xCC) or ram != zone:
            ratages.append((avant, tension, courant, estimation, attendu, natif.hex()))
        return attendu

    tensions = (0, 3200, 3899, 3900, 3901, 3986, 3987, 4170, 4171, 4185, 4186, 4191, 65535)
    courants = (-0x80000000, -200, 0, 60, 61, 100, 101, 200, 201, 500, 1125, 3000, 0x7FFFFFFF)
    resultats = {comparer(SuiviTensionBms(500, 4191, (tension + delta) & 0xFFFF, 2999, 11),
                          tension, courant, estimation)
                 for tension, delta, courant, estimation in product(tensions, (-2, -1, 0, 1, 2),
                     courants, (-32768, 0, 9700, 9849, 9850, 10000, 32767))}
    for _ in range(2048):
        suivi = SuiviTensionBms(rng.choice((0, 499, 500, 501, MASQUE_U32)),
                               rng.randint(-0x80000000, 0x7FFFFFFF), rng.randrange(65536),
                               rng.choice((0, 2998, 2999, 3000, 3001, 65535)), rng.randrange(256))
        resultats.add(comparer(suivi, rng.randrange(65536), rng.randint(-4000, 4000),
                              rng.randint(-32768, 32767)))
    assert not ratages, (len(ratages), ratages[:5])
    assert 100 in resultats and 10 in resultats and resultats - {10, 100}
    return {PAS[0]: len(tensions) * 5 * len(courants) * 7 + 2048}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("modele", type=Path, help="Bibliothèque C des variations du BMS")
    args = parser.parse_args()
    image = (RACINE / SOURCE).read_bytes()[:0x19800]
    if sha256(image).hexdigest() != EMPREINTE:
        parser.error("Le SHA-256 de l'image principale diffère de la référence.")
    dll = c.CDLL(str(args.modele.resolve()))
    thumb, rng = RoutineThumb(image, BASE), Random(0x08010740)
    comptes = (verifier_lecteurs(thumb, dll, rng) | verifier_variation(thumb, dll, rng) |
               verifier_courant_et_division(thumb, dll, rng) | verifier_pas(image, thumb, dll, rng))
    for adresse, compte in sorted(comptes.items()):
        print(f"{adresse:#010x} · {compte} cas concordants")
    print(f"{sum(comptes.values())} comparaisons C/Thumb")


if __name__ == "__main__":
    main()
