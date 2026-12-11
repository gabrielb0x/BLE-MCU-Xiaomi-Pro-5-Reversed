"""Comparer les préférences locales du BLE aux instructions d’origine en RAM simulée."""

import argparse
import ctypes as c
from datetime import date
from itertools import product
from pathlib import Path
from struct import pack, unpack

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0
from unicorn.arm_const import UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_SP

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import AppPatchNumerique, PILE, RETOUR


CONTEXTE = 0x00200100
CACHE = 0x00200400
DIFFERE = 0x00200600
REQUETE = 0x00200800
OBJET = 0x00200840
TEXTE = 0x00200880
PREFERENCES = 0x0020826C
DRAPEAUX = 0x0020AE0C
DATE_COURANTE = 0x002082FC
SUIVI_PNEUS = 0x00208440
ECRITURE = c.CFUNCTYPE(None, c.c_uint16, c.POINTER(c.c_uint8))


class Unites(c.Structure):
    _fields_ = [(nom, c.c_uint8) for nom in ("ordinaire", "variante_4", "autre")]


class Rappel(c.Structure):
    _fields_ = [("periode", c.c_uint16), ("actif", c.c_uint8), ("alerte", c.c_uint8),
                ("redemarrer", c.c_uint8)]


def verifier_calendrier(thumb, modele):
    cpu = thumb.cpu
    cpu.mem_write(0x00207DCC, bytes(cpu.mem_read(0x0083A1C0, 26)))
    calculer = modele.ble_calculer_jour_rappel_pneus
    calculer.argtypes = (c.POINTER(c.c_uint16), c.c_uint16, c.c_uint8, c.c_uint8)
    calculer.restype = c.c_uint8
    origine = date(2017, 1, 1).toordinal()
    fin = date(2100, 12, 31).toordinal()
    for ordinal in range(origine, fin + 1):
        date_test = date.fromordinal(ordinal)
        arguments = (date_test.year, date_test.month, date_test.day)
        sortie = c.c_uint16(0xFFFF)
        assert calculer(c.byref(sortie), *arguments) == 0
        assert thumb.executer(0x0081280A, False, TEXTE, *arguments) == 0
        assert bytes(cpu.mem_read(TEXTE, 2)) == pack("<H", sortie.value)
        assert sortie.value == ordinal - origine

    invalides = ((2016, 12, 31), (2101, 1, 1), (2024, 0, 1), (2024, 13, 1),
                 (2024, 4, 31), (2024, 1, 0), (2023, 2, 29), (2100, 2, 29))
    for arguments in invalides:
        cpu.mem_write(TEXTE, b"\xff\xff")
        sortie = c.c_uint16(0xFFFF)
        assert calculer(c.byref(sortie), *arguments) == 1
        assert thumb.executer(0x0081280A, False, TEXTE, *arguments) == 1
        assert sortie.value == 0xFFFF and bytes(cpu.mem_read(TEXTE, 2)) == b"\xff\xff"
    return fin - origine + 1, len(invalides)


def verifier_suivi_pneus(thumb, sauvegardes):
    cpu = thumb.cpu
    debut = bytes.fromhex("07 e9 01 01")
    aujourdhui = bytes.fromhex("07 e9 01 1f")
    calendrier = pack("<B7xHB", aujourdhui[2], int.from_bytes(aujourdhui[:2], "big"), aujourdhui[3])
    enregistrer_repere = (0xA04, aujourdhui + b"\xaa\x00\x00\x00")

    def preparer(*, actif=1, alerte=0, reprendre=0, periode=30, ecoules=0, pret=1):
        cpu.mem_write(PREFERENCES + 0x1D, b"\x01")
        cpu.mem_write(PREFERENCES + 0x2C, b"\x00")
        cpu.mem_write(PREFERENCES + 0x36, debut + pack("<BxHBB", alerte, periode, actif, reprendre))
        cpu.mem_write(SUIVI_PNEUS, bytes((alerte, 1, 0, 0, 0, pret, 0, 0)) + pack("<H", ecoules))
        cpu.mem_write(DATE_COURANTE, calendrier)
        sauvegardes.clear()

    def cycle():
        thumb.executer(0x00812A16, False, 0, 0, 0, 0)
        alerte, periode, actif, reprendre = unpack("<BxHBB", bytes(cpu.mem_read(PREFERENCES + 0x3A, 6)))
        ecoules = unpack("<H", bytes(cpu.mem_read(SUIVI_PNEUS + 8, 2)))[0]
        return alerte, periode, actif, reprendre, ecoules

    preparer(pret=0)
    for _ in range(5):
        assert cycle() == (0, 30, 1, 0, 0)
    assert cycle() == (0, 30, 1, 0, 30)
    assert cycle() == (1, 30, 1, 0, 0)
    assert sauvegardes == [(0xA0C, b"\x01\x00\x00\x00")]

    # État après le traitement différé de « 3030 » sur un rappel arrivé à échéance.
    cpu.mem_write(PREFERENCES + 0x3A, b"\x00")
    cpu.mem_write(PREFERENCES + 0x3F, b"\x01")
    sauvegardes.clear()
    assert cycle() == (0, 30, 1, 0, 0)
    assert bytes(cpu.mem_read(PREFERENCES + 0x36, 4)) == aujourdhui
    assert sauvegardes == [(0xA0C, bytes(4)), enregistrer_repere, enregistrer_repere]

    preparer(reprendre=1, ecoules=13)
    assert cycle() == (0, 30, 1, 0, 0)
    assert bytes(cpu.mem_read(PREFERENCES + 0x36, 4)) == aujourdhui
    assert sauvegardes == [enregistrer_repere]

    preparer(actif=0, ecoules=13)
    assert cycle() == (0, 30, 0, 0, 0)
    assert sauvegardes == [(0xA0C, bytes(4)), (0xA74, bytes(4)), enregistrer_repere]

    preparer(actif=0, periode=0)
    cpu.mem_write(SUIVI_PNEUS + 1, b"\x00")
    assert cycle() == (0, 30, 0, 0, 0)
    assert not sauvegardes


def verifier(thumb, modele):
    cpu = thumb.cpu
    cpu.mem_map(0x00200000, 0x10000)
    cpu.mem_map(0xB000, 0x1000)
    cpu.mem_write(0x00208144, pack("<I", CONTEXTE))
    cpu.mem_write(CONTEXTE + 4, pack("<I", CACHE))
    cpu.mem_write(CONTEXTE + 0x10, pack("<I", DIFFERE))
    sauvegardes = []
    etat_stockage = 0

    def retour(resultat):
        cpu.reg_write(UC_ARM_REG_R0, resultat)
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    def enregistrer(cpu, adresse, taille, donnees):
        source = cpu.reg_read(UC_ARM_REG_R0)
        cle = cpu.reg_read(UC_ARM_REG_R1)
        taille_ecrite = cpu.reg_read(UC_ARM_REG_R2)
        sauvegardes.append((cle, bytes(cpu.mem_read(source, taille_ecrite))))
        retour(etat_stockage)

    cpu.hook_add(UC_HOOK_CODE, enregistrer, begin=0xB918, end=0xB918)
    for adresse in (0x0081E0B4, 0x00816BA2):
        cpu.hook_add(UC_HOOK_CODE, lambda *_: retour(0), begin=adresse, end=adresse)
    cpu.hook_add(UC_HOOK_CODE, lambda *_: cpu.emu_stop(), begin=0x00826E6E, end=0x00826E6E)

    regler_unite = modele.ble_regler_unite_afficheur
    regler_unite.argtypes = (c.POINTER(Unites), c.c_uint8, ECRITURE)
    regler_unite.restype = None
    decrire_rappel = modele.ble_decoder_rappel_pneus
    decrire_rappel.argtypes = (c.c_char_p, c.POINTER(c.c_uint16))
    decrire_rappel.restype = c.c_uint16
    appliquer_rappel = modele.ble_appliquer_rappel_pneus
    appliquer_rappel.argtypes = (c.POINTER(Rappel), c.c_uint16, c.c_uint16)
    appliquer_rappel.restype = None

    # Objets Mi typés déjà construits en RAM, avant toute opération simulée.
    cpu.mem_write(REQUETE, pack("<HHII", 3, 5, 0, OBJET))
    ecritures_c = []
    ecrire = ECRITURE(lambda cle, valeur: ecritures_c.append((cle, bytes(valeur[:4]))))
    for valeur, etat_stockage in product(range(256), (0, 1)):
        ecritures_c.clear()
        sauvegardes.clear()
        cpu.mem_write(OBJET, bytes([valeur]) + bytes(7) + b"\x80")
        thumb.executer(0x0081AB44, False, REQUETE, 0, 0, 0)
        unites = Unites(0, 0, 0x55)
        regler_unite(c.byref(unites), valeur, ecrire)
        assert bytes(cpu.mem_read(CACHE + 0x49, 1)) == bytes([valeur])
        assert bytes(cpu.mem_read(PREFERENCES + 0x2D, 2)) == bytes([unites.ordinaire, unites.variante_4])
        assert unites.autre == 0x55 and sauvegardes == ecritures_c

    etat_stockage = 0
    cpu.mem_write(REQUETE, pack("<HHII", 3, 7, 0, OBJET))
    cpu.mem_write(OBJET, pack("<I", TEXTE) + bytes(4) + b"\x03")
    for code, periode in product(range(4), range(1000)):
        masque = 0x40000000
        cpu.mem_write(DRAPEAUX, pack("<I", masque))
        texte = f"{code}{periode:03d}".encode("ascii")
        cpu.mem_write(TEXTE, texte + b"\x00")
        thumb.executer(0x0081AB44, False, REQUETE, 0, 0, 0)
        demande = c.c_uint16()
        jours = decrire_rappel(texte, c.byref(demande))
        valeurs = pack("<HH", demande.value, jours)
        assert bytes(cpu.mem_read(CACHE + 0x5A, 4)) == valeurs
        assert bytes(cpu.mem_read(DIFFERE + 0x10, 4)) == valeurs
        assert bytes(cpu.mem_read(DRAPEAUX, 4)) == pack("<I", masque | 0x20)

    for code, periode, actif, alerte, redemarrer in product(
        range(4), (0, 1, 30, 365, 999), range(2), range(2), range(2)
    ):
        sauvegardes.clear()
        cpu.mem_write(0x0020AAA0, pack("<HH", code, periode))
        cpu.mem_write(DRAPEAUX, pack("<I", 0x20))
        cpu.mem_write(0x0020ACAC + 0x15D, b"\x00")
        cpu.mem_write(PREFERENCES + 0x3A, pack("<BBHBB", alerte, 0, 255, actif, redemarrer))
        cpu.reg_write(UC_ARM_REG_LR, RETOUR | 1)
        cpu.reg_write(UC_ARM_REG_SP, PILE)
        cpu.emu_start(0x00826BA5, RETOUR, count=8192)
        rappel = Rappel(255, actif, alerte, redemarrer)
        appliquer_rappel(c.byref(rappel), code, periode)
        assert cpu.reg_read(UC_ARM_REG_PC) == 0x00826E6E
        assert bytes(cpu.mem_read(DRAPEAUX, 4)) == bytes(4)
        champs = unpack("<BxHBB", bytes(cpu.mem_read(PREFERENCES + 0x3A, 6)))
        assert champs == (rappel.alerte, rappel.periode, rappel.actif, rappel.redemarrer)
        assert sauvegardes == [(0xA10, pack("<I", rappel.periode))]

    dates, invalides = verifier_calendrier(thumb, modele)
    verifier_suivi_pneus(thumb, sauvegardes)
    print(f"{dates} dates valides, {invalides} dates rejetées et 5 scénarios de suivi vérifiés.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("modele", type=Path, help="Bibliothèque compilée de pseudo-source-ble-preferences.c")
    modele = c.CDLL(str(parser.parse_args().modele.resolve()))
    source = Path(__file__).resolve().parents[1] / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin"
    verifier(AppPatchNumerique(extract_app_patch(source.read_bytes())), modele)
    print("512 écritures d’unité, 4 000 décodages décimaux et 160 transitions de rappel concordants.")


if __name__ == "__main__":
    main()
