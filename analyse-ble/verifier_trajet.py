"""Comparer les calculs de trajet de l’AppPatch au pseudo-C compilé, hors matériel."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, pack_into, unpack, unpack_from

from unicorn import Uc, UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_THUMB
from unicorn.arm_const import UC_ARM_REG_C1_C0_2, UC_ARM_REG_FPEXC, UC_ARM_REG_FPSCR
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_SP
from unicorn.arm_const import UC_ARM_REG_R2, UC_ARM_REG_R3
from unicorn.arm_const import UC_CPU_ARM_CORTEX_A15

from extraire_apppatch import extract_app_patch


BASE = 0x0080E000
SUIVI = 0x002086E8
TRAJET = 0x00208720
CUMUL = 0x00208796
HISTORIQUE_ACTIF = 0x0020878E
HISTORIQUE_NOMBRE = 0x0020879C
HISTORIQUE_PRECEDENTS = 0x002087A0
HISTORIQUE_VUE = 0x0020838C
CONTEXTE = 0x0020826C
BATTERIE = 0x00208308
VITESSE = 0x002082CE
PILE = 0x0021FFF0
FIN = 0x002F0000
APPELS = (0x00818F54, 0x0081906C, 0x008188F4, 0x00818994, 0x00818A94)
TAILLE_SUIVI = 0x24
TAILLE_TRAJET = 0x68
Observer = c.CFUNCTYPE(None, c.c_int, c.c_void_p)


class TrajetThumb:
    def __init__(self, image, simuler_historique=True, intercepter_appels=True):
        self.cpu = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
        self.cpu.ctl_set_cpu_model(UC_CPU_ARM_CORTEX_A15)
        self.cpu.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
        self.cpu.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
        self.cpu.mem_map(BASE, (len(image) + 4095) & ~4095)
        self.cpu.mem_map(0x00200000, 0x20000)
        self.cpu.mem_map(FIN, 0x1000)
        self.cpu.mem_write(BASE, image)
        self.appels = []
        for adresse in APPELS if intercepter_appels else ():
            if not simuler_historique and adresse == 0x00818F54:
                continue
            self.cpu.hook_add(UC_HOOK_CODE, self.intercepter, begin=adresse, end=adresse)

    def intercepter(self, cpu, adresse, taille, donnees):
        indice = APPELS.index(adresse)
        registres = (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3)
        nombre = (0, 0, 4, 2, 2)[indice]
        arguments = tuple(cpu.reg_read(r) for r in registres[:nombre])
        if indice == 2:
            arguments += unpack("<2I", cpu.mem_read(cpu.reg_read(UC_ARM_REG_SP), 8))
        self.appels.append((indice, arguments))
        if indice == 1:
            # Effet local du report dans le dernier emplacement quand l'historique est plein.
            cpu.mem_write(TRAJET + 0x58, pack("<f", 9.0))
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    def entrees(self, marche, pause, batterie, vitesse, capacite):
        self.cpu.mem_write(CONTEXTE + 0x1D, bytes([marche]))
        self.cpu.mem_write(CONTEXTE + 0x22, bytes([pause]))
        self.cpu.mem_write(BATTERIE + 1, bytes([batterie]))
        self.cpu.mem_write(BATTERIE + 0x4C, pack("<H", capacite))
        self.cpu.mem_write(VITESSE, pack("<H", vitesse))

    def executer(self, adresse, r0=0, r1=0):
        self.appels.clear()
        self.cpu.reg_write(UC_ARM_REG_R0, r0)
        self.cpu.reg_write(UC_ARM_REG_R1, r1)
        self.cpu.reg_write(UC_ARM_REG_SP, PILE)
        self.cpu.reg_write(UC_ARM_REG_LR, FIN | 1)
        self.cpu.reg_write(UC_ARM_REG_FPSCR, 0)
        self.cpu.emu_start(adresse | 1, FIN, count=30000)
        assert self.cpu.reg_read(UC_ARM_REG_PC) == FIN, hex(adresse)
        return self.cpu.reg_read(UC_ARM_REG_R0)


def verifier(image, dll):
    natif = TrajetThumb(image)
    fonctions = {
        0x00817898: ("ble_actualiser_trajet",
                     (c.c_void_p, c.c_void_p, c.c_void_p, c.c_uint8, c.c_uint8, c.c_uint8,
                      c.c_uint16, c.c_uint16, Observer), None),
        0x00817824: ("ble_suivre_ratio_trajet", (c.c_void_p, c.c_void_p, c.c_uint16), None),
        0x00817C84: ("ble_reinitialiser_reference_trajet", (c.c_void_p,), None),
        0x00817C9C: ("ble_clore_trajet", (c.c_void_p, c.c_void_p, Observer), None),
        0x00817D10: ("ble_trajet_metres_entiers", (c.c_void_p,), c.c_uint16),
        0x00817D2E: ("ble_reprendre_cumul_trajet", (c.c_void_p, c.c_void_p), c.c_uint32),
    }
    modeles = {}
    for adresse, (nom, types, retour) in fonctions.items():
        modele = getattr(dll, nom)
        modele.argtypes, modele.restype = types, retour
        modeles[adresse] = modele

    appels = []

    @Observer
    def observer(indice, trajet):
        ram = c.string_at(trajet, TAILLE_TRAJET)
        fraction, km, minutes = unpack_from("<3H", ram, 0x38)
        (maxspeed,) = unpack_from("<H", ram, 0x30)
        (vitesse,) = unpack_from("<H", ram, 0x40)
        (ratio,) = unpack_from("<H", ram, 0x66)
        (numero,) = unpack_from("<f", ram, 0x58)
        numero = int(min(numero, 0xFFFFFFFF)) & 255 if numero > 0 else 0
        arguments = ((), (), (numero, minutes, km, fraction, vitesse, maxspeed),
                     (km, fraction), (numero, ratio))[indice]
        appels.append((indice, arguments))
        if indice == 1:
            c.memmove(trajet + 0x58, pack("<f", 9.0), 4)

    def comparer(adresse, suivi, trajet, depart, entrees):
        natif.cpu.mem_write(SUIVI, bytes(suivi))
        natif.cpu.mem_write(TRAJET, bytes(trajet))
        natif.cpu.mem_write(CUMUL, depart)
        natif.entrees(*entrees)
        resultat = natif.executer(adresse)
        s = c.create_string_buffer(bytes(suivi), TAILLE_SUIVI)
        t = c.create_string_buffer(bytes(trajet), TAILLE_TRAJET)
        d = c.create_string_buffer(depart, 6)
        appels.clear()
        params = {
            0x00817898: (s, t, d, *entrees, observer),
            0x00817824: (s, t, entrees[-1]),
            0x00817C84: (s,),
            0x00817C9C: (s, t, observer),
            0x00817D10: (t,),
            0x00817D2E: (t, d),
        }
        attendu = modeles[adresse](*params[adresse])
        if attendu is not None:
            assert resultat == attendu, (hex(adresse), resultat, attendu)
        assert appels == natif.appels, (hex(adresse), appels, natif.appels)
        for m, a in ((s, SUIVI), (t, TRAJET)):
            reel = bytes(natif.cpu.mem_read(a, len(m)))
            assert bytes(m) == reel, (hex(adresse), hex(a), [
                (hex(i), x, y) for i, (x, y) in enumerate(zip(bytes(m), reel)) if x != y
            ], entrees)
        return bytearray(s.raw), bytearray(t.raw)

    rng = Random(17898)
    essais = {adresse: 0 for adresse in fonctions}
    for cadence, vitesse, lot in product((0, 99, 100, 101, 255), (0, 2, 3, 50, 250, 65535), range(5)):
        for marche, pause in ((0, 0), (1, 1), (1, 0)):
            suivi = bytearray(rng.randbytes(TAILLE_SUIVI))
            trajet = bytearray(rng.randbytes(TAILLE_TRAJET))
            trajet[:3] = bytes((cadence, lot, lot))
            for i in range(5):
                pack_into("<f", trajet, 4 + 4*i, rng.randrange(65536))
            trajet[0x64] = rng.randrange(3)
            pack_into("<f", trajet, 0x2C, rng.randrange(1000) / 10.0)
            pack_into("<f", trajet, 0x5C, rng.randrange(65536))
            depart = pack("<3H", *(rng.randrange(500) for _ in range(3)))
            entrees = marche, pause, rng.randrange(256), vitesse, rng.randrange(65536)
            comparer(0x00817898, suivi, trajet, depart, entrees)
            essais[0x00817898] += 1

    # Deux trajets longs avec pauses, arrêts et changements de vitesse.
    for profil in (0, 1):
        suivi, trajet = bytearray(TAILLE_SUIVI), bytearray(TAILLE_TRAJET)
        for i in range(12000):
            vitesse = (200 + i // 25) if profil == 0 else (i // 613 % 3) * 150
            marche = int(i // 3000 != 2)
            suivi, trajet = comparer(0x00817898, suivi, trajet, pack("<3H", 1, 5, 8),
                                      (marche, int(i // 2000 == 1), 62, vitesse, 2000 - i // 600))
            essais[0x00817898] += 1

    for i in range(512):
        suivi = bytearray(rng.randbytes(TAILLE_SUIVI))
        trajet = bytearray(rng.randbytes(TAILLE_TRAJET))
        suivi[0:4] = bytes([1, i % 3, 1, i % 2])
        dist = rng.randrange(65536)
        pack_into("<f", trajet, 0x5C, float(dist))
        if i % 4 == 0:
            pack_into("<H", suivi, 0x0A, dist)
        pack_into("<HH", trajet, 0x38, i % 5, (i // 5) % 66)
        depart = pack("<3H", rng.randrange(100), rng.randrange(100), rng.randrange(10))
        for adresse in list(fonctions)[1:]:
            comparer(adresse, suivi, trajet, depart, (1, 0, 50, 100, rng.randrange(65536)))
            essais[adresse] += 1
    return essais


def verifier_historique(image, dll):
    natif = TrajetThumb(image, simuler_historique=False)
    convertir = dll.ble_convertir_enregistrement_trajet
    convertir.argtypes = (c.c_void_p, c.c_void_p)
    convertir.restype = None
    actualiser = dll.ble_actualiser_historique_trajet
    actualiser.argtypes = (c.POINTER(c.c_uint8), c.c_uint16, c.c_void_p, c.c_void_p, c.c_void_p)
    actualiser.restype = None
    rng = Random(1887)

    conversions = 0
    for _ in range(20):
        lectures = rng.randbytes(120)
        natif.cpu.mem_write(HISTORIQUE_PRECEDENTS, lectures)
        for source, destination in product(range(10), range(10)):
            sortie = c.create_string_buffer(16)
            convertir(sortie, lectures[source * 12:source * 12 + 12])
            natif.executer(0x0081887A, destination, source)
            assert sortie.raw == bytes(natif.cpu.mem_read(HISTORIQUE_VUE + destination * 16, 16))
            conversions += 1

    projections = 0
    for nombre, actif, dixiemes in product((*range(12), 65535), (0, 1, 2, 255), (0, 1, 2, 9, 100, 65535)):
        for _ in range(4):
            enregistrements, ancienne_vue = rng.randbytes(120), rng.randbytes(160)
            stats = bytearray(rng.randbytes(TAILLE_TRAJET))
            pack_into("<H", stats, 0x38, dixiemes)
            natif.cpu.mem_write(TRAJET, bytes(stats))
            natif.cpu.mem_write(HISTORIQUE_ACTIF, bytes([actif]))
            natif.cpu.mem_write(HISTORIQUE_NOMBRE, pack("<H", nombre))
            natif.cpu.mem_write(HISTORIQUE_PRECEDENTS, enregistrements)
            natif.cpu.mem_write(HISTORIQUE_VUE, ancienne_vue)
            natif.executer(0x00818F54)
            cache = c.create_string_buffer(ancienne_vue, len(ancienne_vue))
            actif_modelise = c.c_uint8(actif)
            actualiser(c.byref(actif_modelise), nombre, enregistrements, bytes(stats), cache)
            assert cache.raw == bytes(natif.cpu.mem_read(HISTORIQUE_VUE, 160))
            assert bytes([actif_modelise.value]) == bytes(natif.cpu.mem_read(HISTORIQUE_ACTIF, 1))
            projections += 1
    return {0x0081887A: conversions, 0x00818F54: projections}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("modele", type=Path, help="Bibliothèque compilée à partir des deux fichiers C de trajet et télémétrie")
    modele = c.CDLL(str(parser.parse_args().modele.resolve()))
    fichier = Path(__file__).resolve().parents[1] / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin"
    image = extract_app_patch(fichier.read_bytes())
    essais = verifier(image, modele) | verifier_historique(image, modele)
    for adresse, compte in essais.items():
        print(f"{adresse:#010x} : {compte} comparaisons concordantes")


if __name__ == "__main__":
    main()
