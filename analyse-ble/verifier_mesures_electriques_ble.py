"""Comparer les conversions électriques de trois images locales de la Xiaomi 5 Pro."""

import argparse
import ctypes as c
from hashlib import sha256
from pathlib import Path
from random import Random
from struct import pack, unpack
import sys

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1
from unicorn.arm_const import UC_ARM_REG_R4, UC_ARM_REG_R6, UC_ARM_REG_R9
from unicorn.arm_const import UC_ARM_REG_SP, UC_ARM_REG_S1, UC_ARM_REG_FPSCR

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import PILE, RETOUR
from verifier_lecture_cache_ble import AppPatchCache, CACHE, DEMANDE, OBJET

RACINE = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(RACINE), str(RACINE / "analyse-mcu")]
from verifier_routines import RoutineThumb
from verifier_courant_publie_bms import tranche as tranche_bms, quotient_signe


RAM_MCU = 0x20000000
CELLULES = RAM_MCU + 0xF10
RESUME = RAM_MCU + 0xF2C
SOMME = RAM_MCU + 0xF95
PUBLICATION = RAM_MCU + 0x106E
SOURCE_MOTEUR = RAM_MCU + 0x4000
SORTIE_MOTEUR = RAM_MCU + 0x5000
SOURCE_BLE = 0x002086A2
BATTERIE = 0x00208308
INSTANTANE = 0x0020ACAC


class Mesures(c.Structure):
    _fields_ = [("tension", c.c_float), ("courant", c.c_float), ("puissance", c.c_float)]


class Cache(c.Structure):
    _fields_ = [("tension", c.c_int32), ("courant", c.c_int32), ("puissance", c.c_int32)]


def tranche(unite, debut, fin, pile, registres):
    def arreter(cpu, pc, taille, donnees):
        cpu.emu_stop()

    for reg, mot in registres:
        unite.cpu.reg_write(reg, mot)
    unite.cpu.reg_write(UC_ARM_REG_SP, pile)
    crochet = unite.cpu.hook_add(UC_HOOK_CODE, arreter, begin=fin, end=fin)
    try:
        unite.cpu.emu_start(debut | 1, RETOUR, count=8192)
        assert unite.cpu.reg_read(UC_ARM_REG_PC) == fin, hex(debut)
    finally:
        unite.cpu.hook_del(crochet)


def verifier(bms, moteur, ble, modele):
    convertir = modele.ble_convertir_mesures_electriques
    convertir.argtypes = (c.c_uint16, c.c_uint16, c.c_bool)
    convertir.restype = Mesures
    alimenter = modele.ble_alimenter_cache_electrique
    alimenter.argtypes = (Mesures,)
    alimenter.restype = Cache
    rng = Random(0x0801553C)
    # Niveaux constants et transitions de courant, puis lectures de cellule
    # individuelles dans la plage synthétique de 3,0 à 4,2 V.
    cas = []
    for cellules, courant in (
        ([3000] * 13, -337), ([3010] + [3000] * 12, -53),
        ([4000] * 13, -1000), ([4000] * 13, 1000), ([4000] * 13, 0),
    ):
        cas.extend((cellules, courant) for _ in range(12))
    cas.extend(([rng.randrange(3000, 4201) for _ in range(13)], rng.randrange(-3500, 1501))
               for _ in range(2048))

    bms.cpu.mem_write(RAM_MCU + 0x7A, b"\x00\x00")
    fenetre = []
    ecarts = [0, 0, 0]
    temoins = {}
    for lectures, courant in cas:
        bms.cpu.mem_write(CELLULES, pack("<13H", *lectures))
        bms.executer(0x08007134, 0x080071D6, CELLULES, 13, RESUME,
                     appels=((0x080031A4, 0x080031C8), (0x0800AAF0, 0x0800AAF6)))
        tension = sum(lectures)
        assert bms.cpu.mem_read(RESUME, 4) == pack("<I", tension)
        bms.executer(0x080129C4, 0x080129EC)
        assert bms.cpu.mem_read(SOMME, 4) == pack("<I", tension)

        fenetre.append(courant * 10)
        fenetre = fenetre[-10:]
        moyenne = quotient_signe(sum(fenetre), len(fenetre))
        magnitude = abs(moyenne) // 10
        sens = moyenne < 0
        courant_code = magnitude | (0x8000 if sens else 0)
        bms.cpu.mem_write(RAM_MCU + 0x162F, pack("<h", courant))
        tranche_bms(bms, 0x080153DA, 0x0801540C, ((0x08006D48, 0x08006DD2),))
        assert bms.cpu.reg_read(UC_ARM_REG_R9) == courant_code

        avant = bytes((0, 50, 0, 0, 0, 0, 22, 0, 0))
        bms.cpu.mem_write(PUBLICATION, avant)
        bms.cpu.reg_write(UC_ARM_REG_R1, PUBLICATION)
        tranche_bms(bms, 0x0801553C, 0x08015554)
        champs = avant[:2] + pack(">HH", tension, courant_code) + avant[6:]
        assert bms.cpu.mem_read(PUBLICATION, 9) == champs

        moteur.cpu.mem_write(SOURCE_MOTEUR + 3, champs)
        tranche(moteur, 0x5634, 0x5686, RAM_MCU + 0x7FF0, ((UC_ARM_REG_R1, SOURCE_MOTEUR),))
        assert moteur.cpu.mem_read(RAM_MCU + 0x308, 4) == pack("<HH", tension, courant_code)
        tranche(moteur, 0x7C56, 0x7C88, RAM_MCU + 0x7FF0, ((UC_ARM_REG_R0, SORTIE_MOTEUR),))
        relayes = bytes(moteur.cpu.mem_read(SORTIE_MOTEUR + 4, 9))
        assert relayes == champs

        ble.cpu.mem_write(SOURCE_BLE, relayes)
        tranche(ble, 0x00812320, 0x00812352, PILE, ())
        assert ble.cpu.mem_read(BATTERIE + 4, 8) == pack("<II", tension, magnitude * 10)
        assert ble.cpu.mem_read(BATTERIE + 0x18, 2) == pack("<H", sens)

        mesures = convertir(tension, magnitude, sens)
        ble.cpu.reg_write(UC_ARM_REG_FPSCR, 0)
        tranche(ble, 0x008275B8, 0x00827630, PILE,
                ((UC_ARM_REG_R4, INSTANTANE), (UC_ARM_REG_R6, BATTERIE)))
        assert ble.cpu.mem_read(INSTANTANE + 4, 12) == bytes(mesures)

        cache = alimenter(mesures)
        # Le constructeur charge le facteur 100 dans s1 à 0x00826A3A.
        tranche(ble, 0x00826A3A, 0x00826A3E, PILE, ())
        facteur = ble.cpu.reg_read(UC_ARM_REG_S1)
        assert facteur == unpack("<I", pack("<f", 100.0))[0]
        registres = ((UC_ARM_REG_R0, CACHE), (UC_ARM_REG_R4, INSTANTANE), (UC_ARM_REG_S1, facteur))
        tranche(ble, 0x00826AB0, 0x00826AD0, PILE, registres)
        tranche(ble, 0x00826AD4, 0x00826AE4, PILE, registres)
        assert ble.cpu.mem_read(CACHE + 0x3C, 12) == bytes(cache)

        observes = (cache.tension, cache.courant, cache.puissance)
        for propriete, mot in zip((4, 5, 6), observes):
            ble.cpu.mem_write(DEMANDE, pack("<HHII", 1, propriete, 0, 0))
            ble.run(0x0081C256, DEMANDE)
            assert ble.cpu.mem_read(OBJET, 9) == pack("<f", mot) + bytes(4) + b"\x02"

        ideaux = (tension // 10, magnitude if sens else -magnitude, tension * magnitude // 1000)
        for i, (observe, ideal) in enumerate(zip(observes, ideaux)):
            ecarts[i] += observe != ideal
        cle = (tension, magnitude, sens)
        if cle in ((39000, 337, True), (39010, 53, True),
                   (52000, 1000, True), (52000, 1000, False)):
            temoins[cle] = observes

    assert temoins == {
        (39000, 337, True): (3900, 337, 13142),
        (39010, 53, True): (3900, 52, 2067),
        (52000, 1000, True): (5200, 1000, 52000),
        (52000, 1000, False): (5200, -1000, 52000),
    }, temoins
    print(f"{len(cas)} chaînes mesure → BMS → moteur → AppPatch concordantes")
    print(f"Écarts au calcul entier idéal (tension, courant, puissance) : {ecarts}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    modele = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    paquet = (RACINE / "xiaomi.scooter.5pro-mcu-0007.bin").read_bytes()
    bms, moteur = paquet[:0x19800], paquet[0x19880:0x24710]
    assert sha256(bms).hexdigest() == "f60ef240f120317a2b9c02515ed3393a395e378ca039a7d86c0715a9533a46e3"
    assert sha256(moteur).hexdigest() == "e655f3d61d4995b34294b87ca54d0b2b03ec523018d41e9be80e6bdc8527f4b6"
    source = (RACINE / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    verifier(RoutineThumb(bms, 0x08002000), RoutineThumb(moteur, 0),
             AppPatchCache(extract_app_patch(source)), modele)


if __name__ == "__main__":
    main()
