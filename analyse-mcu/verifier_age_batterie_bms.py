"""Vérifier le calcul et le transport des deux champs horaires de la batterie."""

from datetime import datetime, timedelta
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, pack_into
import sys

from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_READ
from unicorn.arm_const import UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1
from unicorn.arm_const import UC_ARM_REG_R7, UC_ARM_REG_R8, UC_ARM_REG_SP

RACINE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(RACINE))
sys.path.insert(0, str(RACINE / "analyse-ble"))
from verifier_routines import RETOUR, RoutineThumb
from verifier_calendrier_bms import APPELS_RTC, DATE_RTC, DUREE, JOUR, HEURE
from verifier_calendrier_bms import REFERENCE_RAM, REGISTRE_DATE, REGISTRE_HEURE
from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import AppPatchNumerique


BASE = 0x08002000
MARQUE_DATE = 0x20000031
HISTORIQUE = REFERENCE_RAM + 6
SORTIE_BMS = 0x20001077
SOURCE_MOTEUR = 0x20004000
SORTIE_MOTEUR = 0x20005000
SOURCE_BLE = 0x002086A2
CONTEXTE_BLE = 0x00208200
TAILLE_CONTEXTE = 0x400


def bcd(nombre):
    return (nombre // 10 << 4) | nombre % 10


def rtc(date):
    heure = (bcd(date.hour) << 16) | (bcd(date.minute) << 8) | bcd(date.second)
    jour = ((bcd(date.year - 2000) << 16) | (date.isoweekday() << 13)
            | (bcd(date.month) << 8) | bcd(date.day))
    return pack("<II", heure, jour)


def heures(date, reference):
    difference = date.replace(minute=0, second=0) - reference.replace(minute=0, second=0)
    return max(0, difference.days * 24 + difference.seconds // 3600)


def serie_horaire(heures_courantes, heures_historique):
    return pack(">HHH", heures_courantes & 0xFFFF, heures_historique & 0xFFFF, 54600)


def tranche(thumb, debut, fin, appels=(), registres=()):
    """Laisser tourner le seul fragment et les aides indiquées, dans la RAM privée."""
    plages = ((debut, fin), *appels)

    def controler(cpu, pc, taille, donnees):
        if pc == fin:
            cpu.emu_stop()
        else:
            assert any(a <= pc and pc + taille <= b for a, b in plages), hex(pc)

    thumb.cpu.reg_write(UC_ARM_REG_SP, 0x20007FF0)
    for registre, valeur in registres:
        thumb.cpu.reg_write(registre, valeur)
    crochet = thumb.cpu.hook_add(UC_HOOK_CODE, controler)
    try:
        thumb.cpu.emu_start(debut | 1, RETOUR, count=8192)
        assert thumb.cpu.reg_read(UC_ARM_REG_PC) == fin
    finally:
        thumb.cpu.hook_del(crochet)


def verifier_calcul(bms, date, reference, historique, marque, rng):
    avant = pack("<H4B", reference.year, reference.month, reference.day,
                 reference.hour, 0)
    ancien = pack("<I", historique)
    bms.cpu.mem_write(REFERENCE_RAM, avant + ancien)
    bms.cpu.mem_write(REGISTRE_HEURE, rtc(date))
    bms.cpu.mem_write(MARQUE_DATE, bytes((marque,)))
    courant = 0 if marque == 1 else heures(date, reference)
    assert bms.executer(0x0800AA44, 0x0800AA4C) == historique
    tranche(bms, 0x080153C2, 0x080153DA,
            appels=(DUREE, DATE_RTC, JOUR, HEURE, *APPELS_RTC, (0x0800AA44, 0x0800AA4C)))
    assert bms.cpu.reg_read(UC_ARM_REG_R8) == courant
    assert bms.cpu.reg_read(UC_ARM_REG_R7) == historique
    assert bms.cpu.mem_read(REFERENCE_RAM, len(avant + ancien)) == avant + ancien

    paquet = rng.randbytes(13)
    bms.cpu.mem_write(SORTIE_BMS, paquet)
    tranche(bms, 0x08015726, 0x08015744, registres=((UC_ARM_REG_R1, SORTIE_BMS),))
    attendu = paquet[:6] + serie_horaire(courant, historique) + paquet[12:]
    assert bytes(bms.cpu.mem_read(SORTIE_BMS, 13)) == attendu
    return attendu


def verifier_relais(moteur, paquet):
    moteur.cpu.mem_write(SOURCE_MOTEUR + 3, paquet)
    tranche(moteur, 0x5688, 0x56D6, registres=((UC_ARM_REG_R1, SOURCE_MOTEUR),))
    tranche(moteur, 0x75AE, 0x75F0, registres=((UC_ARM_REG_R0, SORTIE_MOTEUR),))
    resultat = bytes(moteur.cpu.mem_read(SORTIE_MOTEUR + 4, 13))
    assert resultat == paquet
    return resultat


def verifier_ble(ble, paquet, rng, lectures):
    avant = bytearray(rng.randbytes(TAILLE_CONTEXTE))
    avant[0x16] = rng.choice((0, 1, 4, 8))
    attendu = None
    # Comparer deux blocs qui partagent les mêmes mesures utilisées par le BLE,
    # la seconde valeur des six octets non utilisés restant synthétique.
    for source in (paquet, paquet[:6] + rng.randbytes(6) + paquet[12:]):
        ble.cpu.mem_write(CONTEXTE_BLE, bytes(avant))
        ble.cpu.mem_write(SOURCE_BLE, source)
        lectures.clear()
        ble.executer(0x0081213C, False, 0, 0, 0, 0)
        assert lectures == [(0, 2), (2, 2), (4, 2), (12, 1)]
        resultat = bytes(ble.cpu.mem_read(CONTEXTE_BLE, TAILLE_CONTEXTE))
        if attendu is None:
            attendu = resultat
        else:
            assert resultat == attendu


def main():
    paquet = (RACINE / "xiaomi.scooter.5pro-mcu-0007.bin").read_bytes()
    binaire_bms, binaire_moteur = paquet[:0x19800], paquet[0x19880:0x24710]
    assert sha256(binaire_bms).hexdigest() == "f60ef240f120317a2b9c02515ed3393a395e378ca039a7d86c0715a9533a46e3"
    assert sha256(binaire_moteur).hexdigest() == "e655f3d61d4995b34294b87ca54d0b2b03ec523018d41e9be80e6bdc8527f4b6"
    bms = RoutineThumb(binaire_bms, BASE)
    moteur = RoutineThumb(binaire_moteur, 0)
    ble = AppPatchNumerique(extract_app_patch((RACINE / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()))
    bms.cpu.mem_map(REGISTRE_HEURE & ~0xFFF, 0x1000)
    ble.cpu.mem_map(0x00200000, 0x10000)
    lectures_rtc, lectures_ble = [], []
    crochets = (
        (bms.cpu, bms.cpu.hook_add(UC_HOOK_MEM_READ,
            lambda cpu, type_, adresse, taille, valeur, data: lectures_rtc.append((adresse, taille)),
            begin=REGISTRE_HEURE, end=REGISTRE_DATE + 3)),
        (ble.cpu, ble.cpu.hook_add(UC_HOOK_MEM_READ,
            lambda cpu, type_, adresse, taille, valeur, data: lectures_ble.append((adresse - SOURCE_BLE, taille)),
            begin=SOURCE_BLE, end=SOURCE_BLE + 12)),
    )
    rng = Random(0x0800AA44)
    origine = datetime(2000, 1, 1)
    dates = (origine, datetime(2000, 2, 29, 23), datetime(2000, 3, 1),
             origine + timedelta(hours=65535), origine + timedelta(hours=65536),
             datetime(2026, 12, 31, 23), datetime(2099, 12, 31, 23))
    references = (origine, datetime(2026, 1, 1))
    cas = list(product(dates, references, (0, 1, 65535, 65536, 100000), (0, 1)))
    cas.extend((origine + timedelta(hours=rng.randrange(876000)),
                origine + timedelta(hours=rng.randrange(876000)),
                rng.randrange(876000), rng.randrange(2)) for _ in range(1024))
    try:
        for date, reference, historique, marque in cas:
            lectures_rtc.clear()
            source = verifier_calcul(bms, date, reference, historique, marque, rng)
            assert lectures_rtc == ([] if marque else [(REGISTRE_DATE, 4), (REGISTRE_HEURE, 4)])
            mesure = verifier_relais(moteur, source)
            verifier_ble(ble, mesure, rng, lectures_ble)
    finally:
        for cpu, crochet in crochets:
            cpu.hook_del(crochet)
    print(f"{len(cas)} calculs de durée et projections, lectures historiques et relais concordants")
    print(f"{2 * len(cas)} comparaisons du décodeur BLE, sans lecture des trois demi-mots horaires et de référence")


if __name__ == "__main__":
    main()
