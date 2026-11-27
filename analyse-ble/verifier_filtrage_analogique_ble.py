"""Comparer les états de mesure analogique au Thumb du BLE dans une RAM simulée."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, pack_into

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import AppPatchNumerique


RAM = 0x00208588
ACQUISITION = 0x008154AC
FILTRER = 0x00815550
ZERO_ROM = 0x0005A01C
TAILLE_ETAT = 0xA8
MASQUE32 = (1 << 32) - 1


class AppPatchAnalogique(AppPatchNumerique):
    def __init__(self, image):
        super().__init__(image)
        self.cpu.mem_map(RAM & ~0xFFF, 0x1000)
        self.cpu.mem_map(ZERO_ROM & ~0xFFF, 0x1000)
        for adresse, rappel in (
            (ZERO_ROM, self.rom_zero),
            (ACQUISITION, self.mediateur_mesures),
            (FILTRER, self.tracer_filtre),
        ):
            self.cpu.hook_add(UC_HOOK_CODE, rappel, begin=adresse, end=adresse)
        self.mesures = (0, 0, 0)
        self.appels = []

    def rom_zero(self, cpu, adresse, taille, donnees):
        tampon = cpu.reg_read(UC_ARM_REG_R0)
        longueur = cpu.reg_read(UC_ARM_REG_R1)
        assert RAM <= tampon and tampon + longueur <= RAM + TAILLE_ETAT
        self.appels.append(("zero", tampon - RAM, longueur))
        cpu.mem_write(tampon, bytes(longueur))
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    def mediateur_mesures(self, cpu, adresse, taille, donnees):
        self.appels.append(("lecture",))
        cpu.mem_write(RAM + 0x1C, pack("<3H", *self.mesures))
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    def tracer_filtre(self, cpu, adresse, taille, donnees):
        self.appels.append(("filtre", cpu.reg_read(UC_ARM_REG_R0), cpu.reg_read(UC_ARM_REG_R1) - RAM))

    def run(self, adresse, *args):
        self.appels.clear()
        return self.executer(adresse, False, *args, *(0 for _ in range(4 - len(args))))


def interface(dll, nom, resultat, *arguments):
    appel = getattr(dll, "ble_" + nom)
    appel.restype = resultat
    appel.argtypes = arguments
    return appel


def verifier_decalage(thumb, dll):
    deplacer = interface(dll, "decaler_signe_64", c.c_uint64, c.c_uint64, c.c_uint32)
    alea = Random(0x00828B88)
    aiguilles = [0, 1, 1 << 31, 1 << 32, 1 << 63, (1 << 64) - 1, 0xFEDCBA9801234567]
    aiguilles.extend(alea.getrandbits(64) for _ in range(17))
    distances = [*range(256), *(256 + i for i in range(256)),
                 *range(0x7FFFFFFC, 0x80000024), *range(0xFFFFFFF0, 0x100000000)]
    for valeur, distance in product(aiguilles, distances):
        retour = thumb.executer(0x00828B88, True, valeur & MASQUE32, valeur >> 32, distance, 0)
        attendu = deplacer(valeur, distance)
        assert retour == attendu, (valeur, distance)
        if distance <= 64:
            signe = c.c_int64(valeur).value
            assert attendu == c.c_uint64(signe >> distance).value
    return len(aiguilles) * len(distances)


def verifier_initialisation(thumb, dll):
    ptr = c.c_void_p
    fonctions = [
        (0x00815370, interface(dll, "effacer_mesures_auxiliaires", None, ptr), []),
        (0x0081537C, interface(dll, "effacer_etat_intermediaire", None, ptr), []),
        (0x0081538C, interface(dll, "initialiser_filtres_analogiques", None, ptr), [("zero", 0x38, 20)]),
    ]
    alea = Random(0x00815370)
    for _, (adresse, appel, trace) in product(range(384), fonctions):
        initial = alea.randbytes(TAILLE_ETAT)
        modele = c.create_string_buffer(initial, TAILLE_ETAT)
        thumb.cpu.mem_write(RAM, initial)
        appel(modele)
        thumb.run(adresse)
        assert bytes(modele) == bytes(thumb.cpu.mem_read(RAM, TAILLE_ETAT)), hex(adresse)
        assert thumb.appels == trace
    return 384


def verifier_filtre(thumb, dll):
    filtrer = interface(dll, "filtrer_echantillon", None, c.c_uint32, c.c_void_p)
    alea = Random(FILTRER)
    compte = 0
    for decalage, i in product(range(256), range(16)):
        initial = bytearray(alea.randbytes(32))
        initial[0x1E] = decalage
        mesure = (0, 1, 65535, MASQUE32)[i] if i < 4 else alea.getrandbits(32)
        filtre = c.create_string_buffer(bytes(initial), 32)
        thumb.cpu.mem_write(RAM, bytes(initial))
        filtrer(mesure, filtre)
        thumb.run(FILTRER, mesure, RAM)
        assert bytes(filtre) == bytes(thumb.cpu.mem_read(RAM, 32)), (decalage, mesure)
        assert thumb.appels == [("filtre", mesure, 0)]
        compte += 1
    return compte


def verifier_traitement(thumb, dll):
    traiter = interface(dll, "traiter_mesures_analogiques", None, c.c_void_p, c.POINTER(c.c_uint16))
    init = interface(dll, "initialiser_filtres_analogiques", None, c.c_void_p)
    alea = Random(0x00815582)
    compte = 0
    for lot in range(240):
        initial = bytearray(alea.randbytes(TAILLE_ETAT))
        pack_into("<H", initial, 8, (0, 1, 6, 7, 8, 9, 0xFFFF)[lot % 7])
        modele = c.create_string_buffer(bytes(initial), TAILLE_ETAT)
        thumb.cpu.mem_write(RAM, bytes(initial))
        if lot % 3 != 0:
            init(modele)
            thumb.run(0x0081538C)
        for index in range(24):
            mesure = tuple(alea.randrange(4096) if index % 2 == 0 else alea.randrange(65536)
                           for _ in range(3))
            thumb.mesures = mesure
            traiter(modele, (c.c_uint16 * 3)(*mesure))
            thumb.run(0x00815582)
            assert bytes(modele) == bytes(thumb.cpu.mem_read(RAM, TAILLE_ETAT)), (lot, index)
            assert thumb.appels == [("lecture",), ("filtre", mesure[1], 0x50),
                                    ("filtre", mesure[0], 0x70)]
            compte += 1
    return compte


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    image = Path(__file__).resolve().parents[1] / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin"
    thumb = AppPatchAnalogique(extract_app_patch(image.read_bytes()))
    effacements = verifier_initialisation(thumb, dll)
    cas = {
        0x00828B88: verifier_decalage(thumb, dll),
        0x00815370: effacements,
        0x0081537C: effacements,
        0x0081538C: effacements,
        0x00815550: verifier_filtre(thumb, dll),
        0x00815582: verifier_traitement(thumb, dll),
    }
    for adresse, nombre in cas.items():
        print(f"0x{adresse:08X} : {nombre} cas concordants")
    print("Total", sum(cas.values()))


if __name__ == "__main__":
    main()
