"""Comparer le calendrier BMS au Thumb avec deux mots RTC simulés."""

import argparse
import ctypes as c
from datetime import date
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import pack
import sys

from unicorn import UC_HOOK_MEM_READ

RACINE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(RACINE))
from verifier_routines import DONNEES, MASQUE_U32, RoutineThumb  # noqa: E402


U8, U16, U32, I32 = c.c_uint8, c.c_uint16, c.c_uint32, c.c_int32
BASE = 0x08002000
EMPREINTE = "f60ef240f120317a2b9c02515ed3393a395e378ca039a7d86c0715a9533a46e3"
JOUR = (0x08018410, 0x0801846E)
HEURE = (0x0801847C, 0x080184D2)
BCD = (0x0800E9A8, 0x0800E9BE)
DATE_RTC = (0x0800AA90, 0x0800AAEE)
DUREE = (0x0800A938, 0x0800AA3C)
APPELS_RTC = ((0x0800EC1C, 0x0800EC60), (0x0800ECBC, 0x0800ED04), BCD)
REGISTRE_HEURE, REGISTRE_DATE = 0x40002800, 0x40002804
DATE_RAM, REFERENCE_RAM = 0x20000098, 0x20000F64


def interface(dll, nom, retour, *arguments):
    appel = getattr(dll, nom)
    appel.restype = retour
    appel.argtypes = arguments
    return appel


def verifier_calendrier(thumb, dll, rng):
    convertir_jour = interface(dll, "bms_jour_dans_annee", U32, I32, I32, I32)
    convertir_heure = interface(dll, "bms_heure_dans_annee", U32, I32, I32, I32, I32)
    annees = (-0x80000000, -2400, -2100, -1, 0, 1, 1600, 1899, 1900, 1999, 2000,
              2004, 2099, 2100, 2255, 2400, 2999, 3000, 0x7FFFFFFF)
    jours = list(product(annees, range(1, 13), (1, 15, 28, 29, 30, 31)))
    jours.extend((rng.randint(-0x80000000, 0x7FFFFFFF), rng.randint(1, 12),
                  rng.randint(-0x80000000, 0x7FFFFFFF)) for _ in range(256))
    for y, m, j in jours:
        natif = thumb.executer(*JOUR, y & MASQUE_U32, m, j & MASQUE_U32)
        assert natif == convertir_jour(y, m, j), (y, m, j, natif)
        if 1 <= y <= 9999 and 1 <= j <= 28:
            assert natif == (date(y, m, j) - date(y, 1, 1)).days + 1

    heures = list(product(annees, (0, 1, 2, 3, 11, 12, 13), (0, 1, 28, 29, 30, 31, 32),
                          (-0x80000000, -1, 0, 12, 23, 24)))
    for y, m, j, h in heures:
        natif = thumb.executer(*HEURE, y & MASQUE_U32, m, j, h & MASQUE_U32, appels=(JOUR,))
        assert natif == convertir_heure(y, m, j, h), (y, m, j, h, natif)
        if 1 <= y <= 9999 and 1 <= m <= 12 and 1 <= j <= 28 and 0 <= h < 24:
            assert natif == (date(y, m, j) - date(y, 1, 1)).days * 24 + h
    return len(jours), len(heures)


def verifier_rtc(thumb, dll, rng):
    bcd = interface(dll, "bms_bcd_vers_octet", U8, U32)
    lire_date = interface(dll, "bms_lire_date_rtc", None, U32, U32, c.POINTER(U8))
    duree = interface(dll, "bms_heures_depuis_reference", U32, U32, U32, U16, U8, U8, U8,
                      c.POINTER(U8))
    valeurs_bcd = list(range(256)) + [rng.getrandbits(32) for _ in range(256)]
    for valeur in valeurs_bcd:
        assert thumb.executer(*BCD, valeur) == bcd(valeur)

    def encoder(n):
        return (n // 10 << 4) | n % 10

    def date_encodee(annee, mois, jour, semaine):
        return (encoder(annee) << 16) | (semaine << 13) | (encoder(mois) << 8) | encoder(jour)

    def heure_encodee(heure, minute, seconde):
        return (encoder(heure) << 16) | (encoder(minute) << 8) | encoder(seconde)

    calendrier = [(date_encodee(y, m, j, 7), heure_encodee(h, 59, 59))
                  for y, m, j, h in product((0, 4, 99), (1, 2, 3, 12), (1, 28, 29, 31), (0, 23))]
    calendrier += [(rng.getrandbits(32), rng.getrandbits(32)) for _ in range(256)]
    reference = ((1999, 12, 31, 23), (2000, 1, 1, 0), (2000, 2, 29, 0), (2000, 3, 1, 0),
                 (2004, 2, 29, 23), (2099, 1, 1, 0), (2100, 2, 29, 0), (2400, 1, 1, 0),
                 (2000, 0, 0, 255), (2000, 1, 1, 24))
    durees = [(dt, hr, ref) for (dt, hr), ref in product(calendrier, reference[:8])]
    durees.extend((dt, hr, ref) for (dt, hr), ref in product(calendrier[:24], reference[8:]))

    thumb.cpu.mem_map(REGISTRE_HEURE & ~0xFFF, 0x1000)
    lectures = []

    def tracer(_cpu, _type, adresse, taille, _valeur, _data):
        lectures.append((adresse, taille))

    hook = thumb.cpu.hook_add(UC_HOOK_MEM_READ, tracer, begin=REGISTRE_HEURE,
                              end=REGISTRE_DATE + 3)
    sentinelle = b"\xAA" * 8
    sorties = (U8 * 8).from_buffer_copy(sentinelle)
    ordre = [(REGISTRE_DATE, 4), (REGISTRE_HEURE, 4)]
    try:
        for dt, hr in calendrier:
            thumb.cpu.mem_write(REGISTRE_HEURE, pack("<2I", hr, dt))
            thumb.cpu.mem_write(DONNEES, sentinelle)
            lectures.clear()
            lire_date(dt, hr, sorties)
            thumb.executer(*DATE_RTC, DONNEES, appels=APPELS_RTC)
            assert bytes(sorties) == bytes(thumb.cpu.mem_read(DONNEES, 8)), (dt, hr)
            assert lectures == ordre

        for dt, hr, ref in durees:
            thumb.cpu.mem_write(REGISTRE_HEURE, pack("<2I", hr, dt))
            thumb.cpu.mem_write(DATE_RAM, sentinelle)
            octets_reference = pack("<H3B", *ref)
            thumb.cpu.mem_write(REFERENCE_RAM, octets_reference)
            lectures.clear()
            attendu = duree(dt, hr, *ref, sorties)
            natif = thumb.executer(*DUREE, appels=(JOUR, HEURE, DATE_RTC, *APPELS_RTC))
            assert natif == attendu, (dt, hr, ref, natif, attendu)
            assert bytes(sorties) == bytes(thumb.cpu.mem_read(DATE_RAM, 8)), (dt, hr, ref)
            assert bytes(thumb.cpu.mem_read(REFERENCE_RAM, 5)) == octets_reference
            assert lectures == ordre
    finally:
        thumb.cpu.hook_del(hook)
    return len(valeurs_bcd), len(calendrier), len(durees)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("modele", type=Path, help="Bibliothèque C du calendrier BMS")
    args = parser.parse_args()
    image = (RACINE / "xiaomi.scooter.5pro-mcu-0007.bin").read_bytes()[:0x19800]
    if sha256(image).hexdigest() != EMPREINTE:
        parser.error("Le SHA-256 de l'image principale diffère de la référence.")
    dll = c.CDLL(str(args.modele.resolve()))
    thumb, rng = RoutineThumb(image, BASE), Random(0x18410)
    mesures = verifier_calendrier(thumb, dll, rng) + verifier_rtc(thumb, dll, rng)
    for plage, compte in zip((JOUR, HEURE, BCD, DATE_RTC, DUREE), mesures, strict=True):
        print(f"{plage[0]:#010x} · {compte} cas concordants")
    print(f"{sum(mesures)} comparaisons C/Thumb")


if __name__ == "__main__":
    main()
