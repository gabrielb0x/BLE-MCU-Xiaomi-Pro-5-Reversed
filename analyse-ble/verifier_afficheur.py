"""Comparer le pilote d’afficheur Thumb et le pseudo-C compilé sur des périphériques simulés."""

import argparse
import ctypes as c
from pathlib import Path
from random import Random
from struct import pack, unpack

from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_HOOK_MEM_WRITE, UC_MODE_MCLASS, UC_MODE_THUMB
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1
from unicorn.arm_const import UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_SP

from extraire_apppatch import extract_app_patch


BASE = 0x0080E000
GPIO = 0x40001000
PAD_ROM = 0x000113DC
COMPTEURS = 0x002088A6
FIN = 0x002F0000
SERIE_ECRAN = 0x0081A44A
COMMANDE_ECRAN = 0x0081A4A6
SORTIE_ECRAN = c.CFUNCTYPE(None, c.c_int, c.c_uint8)


class AfficheurThumb:
    def __init__(self, image):
        self.cpu = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        for base, taille in ((BASE, (len(image) + 4095) & ~4095), (0x00200000, 0x20000),
                             (GPIO, 0x1000), (PAD_ROM & ~4095, 0x1000), (FIN, 0x1000)):
            self.cpu.mem_map(base, taille)
        self.cpu.mem_write(BASE, image)
        self.gpio = []
        self.niveaux_pad = []
        self.operations = []
        self.cpu.hook_add(UC_HOOK_MEM_WRITE, self.ecriture_gpio, begin=GPIO, end=GPIO + 3)
        self.cpu.hook_add(UC_HOOK_CODE, self.appel_pad, begin=PAD_ROM, end=PAD_ROM)

    def ecriture_gpio(self, cpu, acces, adresse, taille, valeur, donnees):
        assert adresse == GPIO and taille == 4
        self.gpio.append(valeur & 0xFFFFFFFF)

    def appel_pad(self, cpu, adresse, taille, donnees):
        registres = (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3)
        assert tuple(cpu.reg_read(r) for r in registres) == (0x26, 0, 1, 0)
        actif, niveau = unpack("<2I", cpu.mem_read(cpu.reg_read(UC_ARM_REG_SP), 8))
        assert actif == 1
        self.niveaux_pad.append(niveau)
        self.operations.append((2, 0))
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    def relever_octet(self, cpu, adresse, taille, donnees):
        operation = 0 if adresse == COMMANDE_ECRAN else 1
        self.operations.append((operation, cpu.reg_read(UC_ARM_REG_R0) & 255))
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    def executer(self, adresse, argument=0):
        self.gpio.clear()
        self.operations.clear()
        self.niveaux_pad.clear()
        self.cpu.reg_write(UC_ARM_REG_R0, argument)
        self.cpu.reg_write(UC_ARM_REG_SP, 0x0021FFF0)
        self.cpu.reg_write(UC_ARM_REG_LR, FIN | 1)
        self.cpu.emu_start(adresse | 1, FIN, count=10000)
        assert self.cpu.reg_read(UC_ARM_REG_PC) == FIN
        return self.cpu.reg_read(UC_ARM_REG_R0)


def verifier_gpio(thumb, modele):
    transcrire = modele.ble_transcrire_gpio_afficheur
    transcrire.argtypes = (c.c_uint8, c.c_uint32, c.POINTER(c.c_uint32))
    transcrire.restype = None
    trace = (c.c_uint32 * 26)()
    cas = 0
    for octet in range(256):
        for initial in (0, 0xFFFFFFFF, 0xA5A5A5A5, 0x5A5A5A5A):
            transcrire(octet, initial, trace)
            for adresse in (SERIE_ECRAN, COMMANDE_ECRAN):
                thumb.cpu.mem_write(GPIO, pack("<I", initial))
                thumb.executer(adresse, octet)
                assert thumb.gpio == list(trace), (adresse, octet, initial)
                assert thumb.niveaux_pad == ([1, 0] if adresse == COMMANDE_ECRAN else [])
                cas += 1
    return cas


def verifier_motifs(thumb, modele):
    adresses = (0x0081A514, 0x0081A552, 0x0081A5C8, 0x0081A62A, 0x0081A668)
    hooks = [thumb.cpu.hook_add(UC_HOOK_CODE, thumb.relever_octet, begin=a, end=a)
             for a in (SERIE_ECRAN, COMMANDE_ECRAN)]
    modele.ble_effacer_afficheur.argtypes = (SORTIE_ECRAN,)
    modele.ble_effacer_afficheur.restype = None
    modele.ble_afficher_motif_fixe.argtypes = (c.c_int, SORTIE_ECRAN)
    modele.ble_afficher_motif_fixe.restype = None
    longueurs = []
    try:
        for i, adresse in enumerate(adresses):
            attendu = []
            sortie = SORTIE_ECRAN(lambda op, valeur: attendu.append((op, valeur)))
            if i == 0:
                modele.ble_effacer_afficheur(sortie)
            else:
                modele.ble_afficher_motif_fixe(i - 1, sortie)
            thumb.executer(adresse)
            assert attendu == thumb.operations, hex(adresse)
            assert thumb.niveaux_pad == [1]
            longueurs.append(len(attendu))
    finally:
        for hook in hooks:
            thumb.cpu.hook_del(hook)
    return longueurs


def verifier_jauge(thumb, modele):
    animer = modele.ble_animer_jauge_charge
    animer.argtypes = (c.c_uint, c.POINTER(c.c_uint16))
    animer.restype = c.c_uint8
    cas = 0

    def comparer(classe, compteurs):
        natifs = thumb.executer(0x0081A858, classe)
        assert natifs == animer(classe, compteurs)
        assert tuple(compteurs) == unpack("<5H", thumb.cpu.mem_read(COMPTEURS, 10))

    for classe in (*range(6), 6, 255, 65535, 0xFFFFFFFF):
        for phase in (*range(152), 255, 32768, 65535):
            initiaux = [11, 22, 33, 44, 55]
            initiaux[min(classe, 4)] = phase
            compteurs = (c.c_uint16 * 5)(*initiaux)
            thumb.cpu.mem_write(COMPTEURS, pack("<5H", *compteurs))
            comparer(classe, compteurs)
            cas += 1
    compteurs = (c.c_uint16 * 5)()
    thumb.cpu.mem_write(COMPTEURS, bytes(10))
    for classe in (0, 1, 2, 3, 4, 5, 4, 6, 2):
        for _ in range(303):
            comparer(classe, compteurs)
            cas += 1
    return cas


def verifier_vues(thumb, modele):
    vue = 0x00207E05
    champs_communs = 0x008140F4
    transfert = 0x0081A6B2
    preparations = (0x00813984, 0x00813B14, 0x00813B48, 0x00813F72, 0x00813E3E, 0x00813C18)
    appels = []
    selectionner = modele.ble_preparation_vue_tableau_bord
    selectionner.argtypes = (c.c_uint8,)
    selectionner.restype = c.c_uint32

    def relever_appel(cpu, adresse, taille, donnees):
        appels.append(adresse)
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    hooks = [thumb.cpu.hook_add(UC_HOOK_CODE, relever_appel, begin=a, end=a)
             for a in (champs_communs, transfert, *preparations)]
    try:
        for index in range(256):
            appels.clear()
            thumb.cpu.mem_write(vue, bytes([index]))
            thumb.executer(0x0081413C)
            preparation = selectionner(index)
            attendu = [champs_communs, preparation, transfert] if preparation else [champs_communs, transfert]
            assert appels == attendu, (index, appels, attendu)
    finally:
        for hook in hooks:
            thumb.cpu.hook_del(hook)
    return 256


def verifier_rendu_courant(thumb, modele):
    indicateurs = 0x002088B0
    groupes = (c.c_uint8 * 7)()
    regrouper = modele.ble_regrouper_segments_tableau_bord
    regrouper.argtypes = (c.c_void_p, c.POINTER(c.c_uint8))
    regrouper.restype = None
    emettre = modele.ble_envoyer_segments_tableau_bord
    emettre.argtypes = (c.POINTER(c.c_uint8), c.c_uint8, SORTIE_ECRAN)
    emettre.restype = None
    nombres = Random(0x1413C)
    hooks = [thumb.cpu.hook_add(UC_HOOK_CODE, thumb.relever_octet, begin=a, end=a)
             for a in (SERIE_ECRAN, COMMANDE_ECRAN)]

    try:
        for masque_phare in range(256):
            segments = [nombres.randrange(256) for _ in range(21)]
            segments[8] = masque_phare
            tampon = b"".join(pack("<6BH", valeur, 1, 0, 0, 0, 0, 0) for valeur in segments)
            thumb.cpu.mem_write(indicateurs, tampon)
            thumb.executer(0x0081A6B2)

            regrouper(c.create_string_buffer(tampon), groupes)
            attendu = []
            sortie = SORTIE_ECRAN(lambda op, valeur: attendu.append((op, valeur)))
            emettre(groupes, masque_phare, sortie)
            assert thumb.operations == attendu and thumb.niveaux_pad == [1], masque_phare
    finally:
        for hook in hooks:
            thumb.cpu.hook_del(hook)
    return 256


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("modele", type=Path, help="Bibliothèque partagée de pseudo-source-ble-telemetrie.c")
    modele = c.CDLL(str(parser.parse_args().modele.resolve()))
    fichier = Path(__file__).resolve().parents[1] / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin"
    thumb = AfficheurThumb(extract_app_patch(fichier.read_bytes()))
    print("Traces GPIO de 26 écritures concordantes", verifier_gpio(thumb, modele))
    print("Longueurs des cinq séquences concordantes", verifier_motifs(thumb, modele))
    print("États et transitions de jauge concordants", verifier_jauge(thumb, modele))
    print("Sélections de vue concordantes", verifier_vues(thumb, modele))
    print("Séquences de rendu courant concordantes", verifier_rendu_courant(thumb, modele))


if __name__ == "__main__":
    main()
