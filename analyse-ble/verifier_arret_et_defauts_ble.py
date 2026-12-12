"""Comparer les décisions de diagnostic du BLE à l’AppPatch d’origine en RAM simulée."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from struct import pack, unpack

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import AppPatchNumerique


RACINE = Path(__file__).resolve().parents[1]
CONTEXTE = 0x0020826C
MESURES = 0x002085C0
COMPTEUR_FREIN = 0x00208594
ETAT_BOUTON = 0x00208624
CACHE_MOTEUR = 0x002082BC
ETAT_LIAISON = 0x00208370
ETAT_TRANSPORT = 0x0020AE08


class SurveillanceCommandes(c.Structure):
    _fields_ = [
        ("diagnostic_local", c.c_uint8),
        ("marche_verifiee", c.c_uint8),
        ("compteur_frein", c.c_uint16),
    ]


class SurveillanceLiaison(c.Structure):
    _fields_ = [
        ("age_reception", c.c_uint16),
        ("compteur_exception", c.c_uint16),
        ("diagnostic_local", c.c_uint8),
        ("traitement_differe", c.c_uint8),
        ("etat_transport_repris", c.c_uint8),
    ]


def verifier_bouton(thumb, arret, terminer):
    arret.restype = c.c_int
    arret.argtypes = (c.c_uint8, c.c_uint8, c.c_uint8, c.c_uint16, c.c_uint16, c.c_uint16)
    terminer.restype = c.c_bool
    terminer.argtypes = (c.c_uint8, c.c_uint8, c.c_uint16, c.c_uint16)
    appels = []
    evenements = 3
    substituts = {
        0x00816260, 0x0081E0B4, 0x0080E874, 0x00816180, 0x00816BA2, 0x00815E8E,
    }

    def simuler(cpu, adresse, taille, donnees):
        if adresse not in substituts:
            return
        appels.append(adresse)
        if adresse == 0x00816260:
            cpu.reg_write(UC_ARM_REG_R0, evenements)
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    garde = thumb.cpu.hook_add(UC_HOOK_CODE, simuler)
    mesures = (0, 1399, 1400, 1401)
    try:
        cas = tuple(product((0, 1, 2), (0, 1, 255), (0, 1, 2, 3), (0, 3, 4, 10),
                            mesures, mesures))
        for marche, verrou, statut, vitesse, commande, frein in cas:
            appels.clear()
            thumb.cpu.mem_write(ETAT_BOUTON, bytes(32))
            thumb.cpu.mem_write(CONTEXTE + 0x0E, bytes((1, 0, verrou)))
            thumb.cpu.mem_write(CONTEXTE + 0x1D, bytes((marche,)))
            thumb.cpu.mem_write(CACHE_MOTEUR + 0x11, pack("<BH", statut, vitesse))
            thumb.cpu.mem_write(MESURES, pack("<2H", commande, frein))
            thumb.executer(0x008162D4, False, 1, 0, 0, 0)
            attendu = arret(marche, verrou, statut, vitesse, commande, frein)
            assert (0x00816180 in appels) == (attendu == 2), (statut, vitesse, appels)
            assert (0x0080E874 in appels) == (attendu == 1)
            assert thumb.cpu.mem_read(ETAT_BOUTON + 0x10, 1)[0] == (attendu == 2)

        evenements = 4
        relachements = tuple(product((0, 1, 2), (0, 1, 255), mesures, mesures))
        for en_attente, verrou, commande, frein in relachements:
            appels.clear()
            thumb.cpu.mem_write(ETAT_BOUTON, bytes(32))
            thumb.cpu.mem_write(ETAT_BOUTON + 0x10, bytes((en_attente,)))
            thumb.cpu.mem_write(CONTEXTE + 0x0E, bytes((1, 0, verrou)))
            thumb.cpu.mem_write(MESURES, pack("<2H", commande, frein))
            thumb.executer(0x008162D4, False, 1, 0, 0, 0)
            attendu = terminer(en_attente, verrou, commande, frein)
            assert (0x00815E8E in appels) == attendu
            assert thumb.cpu.mem_read(ETAT_BOUTON + 0x10, 1)[0] == (0 if attendu else en_attente)
    finally:
        thumb.cpu.hook_del(garde)
    return len(cas), len(relachements)


def verifier_liaison(thumb, modele):
    modele.restype = None
    modele.argtypes = (c.POINTER(SurveillanceLiaison), c.c_uint8, c.c_uint8, c.c_uint8)
    ages = (0, 9, 10, 99, 100, 101, 65535)
    cas = product((0, 1, 2), (0, 1), (0, 1, 2), (0, 1), (0, 1999, 2000, 65535),
                  (0, 3, 4, 5, 6, 16, 17), ages)
    total = 0
    for marche, transport, garde, differe, compteur, diagnostic, age in cas:
        etat = SurveillanceLiaison(age, compteur, diagnostic, differe, 255)
        cache = pack("<BH", 2, 30)
        thumb.cpu.mem_write(CACHE_MOTEUR + 0x11, cache)
        thumb.cpu.mem_write(CONTEXTE + 0x18, bytes((diagnostic,)))
        thumb.cpu.mem_write(CONTEXTE + 0x1C, bytes((255, marche)))
        thumb.cpu.mem_write(ETAT_TRANSPORT, bytes((transport,)))
        thumb.cpu.mem_write(ETAT_LIAISON + 1, bytes((garde, 0, 0, 0, differe)))
        thumb.cpu.mem_write(ETAT_BOUTON + 0x18, pack("<2H", age, compteur))
        thumb.executer(0x00816A46, False, 0, 0, 0, 0)
        modele(c.byref(etat), marche, transport, garde)
        assert thumb.cpu.mem_read(CONTEXTE + 0x18, 1)[0] == etat.diagnostic_local
        assert thumb.cpu.mem_read(CONTEXTE + 0x1C, 1)[0] == etat.etat_transport_repris
        assert thumb.cpu.mem_read(ETAT_LIAISON + 5, 1)[0] == etat.traitement_differe
        compteurs = unpack("<2H", thumb.cpu.mem_read(ETAT_BOUTON + 0x18, 4))
        assert compteurs == (etat.age_reception, etat.compteur_exception), (
            marche, transport, garde, differe, compteur, diagnostic, age, compteurs,
        )
        assert thumb.cpu.mem_read(CACHE_MOTEUR + 0x11, 3) == cache
        total += 1
    return total


def verifier_demarrage(thumb, modele):
    modele.restype = None
    modele.argtypes = (c.POINTER(SurveillanceCommandes), c.c_uint8, c.c_uint8,
                       c.c_uint16, c.c_uint16)
    cas = product((0, 1, 2), (0, 1, 2), (0, 1, 2), (0, 899, 900, 901, 4095),
                  (0, 899, 900, 901, 4095), (0, 6, 16))
    total = 0
    for prete, marche, verifiee, commande, frein, diagnostic in cas:
        etat = SurveillanceCommandes(diagnostic, verifiee, 313)
        thumb.cpu.mem_write(CONTEXTE + 0x18, bytes((diagnostic,)))
        thumb.cpu.mem_write(CONTEXTE + 0x1D, bytes((marche, 0, verifiee)))
        thumb.cpu.mem_write(MESURES, pack("<2H", commande, frein))
        thumb.cpu.mem_write(MESURES + 0x0C, bytes((prete,)))
        thumb.executer(0x00815682, False, 0, 0, 0, 0)
        modele(c.byref(etat), prete, marche, commande, frein)
        assert thumb.cpu.mem_read(CONTEXTE + 0x18, 1)[0] == etat.diagnostic_local
        assert thumb.cpu.mem_read(CONTEXTE + 0x1F, 1)[0] == etat.marche_verifiee
        total += 1
    return total


def verifier_frein(thumb, modele):
    modele.restype = None
    modele.argtypes = (c.POINTER(SurveillanceCommandes), c.c_uint8, c.c_uint16)
    cas = product((0, 1, 2), (0, 3, 5, 6, 16), (0, 1, 2, 399, 400, 401, 65535),
                  (0, 99, 100, 101, 3199, 3200, 3201, 4095))
    total = 0
    for prete, diagnostic, compteur, frein in cas:
        etat = SurveillanceCommandes(diagnostic, 1, compteur)
        thumb.cpu.mem_write(CONTEXTE + 0x18, bytes((diagnostic,)))
        thumb.cpu.mem_write(MESURES + 2, pack("<H", frein))
        thumb.cpu.mem_write(MESURES + 0x0C, bytes((prete,)))
        thumb.cpu.mem_write(COMPTEUR_FREIN, pack("<H", compteur))
        thumb.executer(0x00815922, False, 0, 0, 0, 0)
        modele(c.byref(etat), prete, frein)
        assert thumb.cpu.mem_read(CONTEXTE + 0x18, 1)[0] == etat.diagnostic_local
        observe, = unpack("<H", thumb.cpu.mem_read(COMPTEUR_FREIN, 2))
        assert observe == etat.compteur_frein, (prete, diagnostic, compteur, frein, observe)
        total += 1
    return total


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    args = parser.parse_args()
    image = extract_app_patch((RACINE / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes())
    thumb = AppPatchNumerique(image)
    thumb.cpu.mem_map(0x00208000, 0x1000)
    thumb.cpu.mem_map(0x0020A000, 0x1000)
    modele = c.CDLL(str(args.bibliotheque.resolve()))
    arrets, relachements = verifier_bouton(thumb, modele.ble_decider_arret, modele.ble_peut_terminer_arret)
    liaison = verifier_liaison(thumb, modele.ble_surveiller_liaison)
    demarrage = verifier_demarrage(thumb, modele.ble_verifier_commandes_au_demarrage)
    frein = verifier_frein(thumb, modele.ble_surveiller_frein)
    print(f"Appuis longs et relâchements : {arrets} + {relachements} comparaisons exactes")
    print(f"Surveillance de liaison : {liaison} comparaisons exactes")
    print(f"Commandes au démarrage : {demarrage} comparaisons exactes")
    print(f"Surveillance du frein : {frein} comparaisons exactes")


if __name__ == "__main__":
    main()
