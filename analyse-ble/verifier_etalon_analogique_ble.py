"""Comparer les conversions ADC du BLE à leurs instructions Thumb en mémoire privée."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, unpack

from unicorn.arm_const import UC_ARM_REG_S0

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import AppPatchNumerique


RAM = 0x00200000
COPIE_SOURCE = 0x00202891
STATUT = 0x00208158
REGISTRE_FICTIF = 0x00208200
MESURES = 0x002085C0
DIAGNOSTIC = 0x00209000
ETAT = 0x0020AE24
BLOC = ETAT + 2
MASQUE32 = (1 << 32) - 1


def interface(dll, nom, resultat, *arguments):
    fonction = getattr(dll, "ble_" + nom)
    fonction.restype = resultat
    fonction.argtypes = arguments
    return fonction


def executer_flotteur(thumb, adresse, *args):
    thumb.executer(adresse, False, *args, *(0 for _ in range(4 - len(args))))
    return thumb.cpu.reg_read(UC_ARM_REG_S0)


def bits_flottant(valeur):
    return unpack("<I", pack("<f", valeur))[0]


def verifier_lecture_adc(thumb, dll):
    lire = interface(dll, "adc_lire_demi_mot", c.c_uint16, c.c_void_p, c.c_uint32)
    alea = Random(0x0080FA5C)
    for _ in range(64):
        mesures = [alea.getrandbits(32) for _ in range(16)]
        thumb.cpu.mem_write(REGISTRE_FICTIF + 0x30, pack("<16I", *mesures))
        tampon = (c.c_uint32 * len(mesures))(*mesures)
        for indice in range(32):
            reel = thumb.executer(0x0080FA5C, False, REGISTRE_FICTIF, indice, 0, 0)
            assert reel == lire(tampon, indice), indice
    return 64 * 32


def verifier_decodage(thumb, dll):
    decoder = interface(dll, "etalon_decoder", None, c.c_void_p, c.c_void_p)
    alea = Random(0x00827DA4)
    for signe, _ in product(range(256), range(12)):
        compacts = bytearray(alea.randbytes(7))
        compacts[4] = signe
        initial = alea.randbytes(24)
        attendu = c.create_string_buffer(initial, len(initial))
        decoder(c.byref(attendu, 2), bytes(compacts))
        thumb.cpu.mem_write(BLOC, initial)
        thumb.cpu.mem_write(RAM, bytes(compacts))
        thumb.executer(0x00827DA4, False, BLOC + 2, RAM, 0, 0)
        assert bytes(thumb.cpu.mem_read(BLOC, len(initial))) == bytes(attendu)
    return 256 * 12


def verifier_polynome(thumb, dll):
    calculer = interface(dll, "etalon_polynome", c.c_float, c.c_void_p, c.c_int32)
    alea = Random(0x00827DE2)
    cas = []
    entrees = (-0x80000000, -0x7FFFFFFF, -65537, -65536, -46341, -46340, -2049,
               -2048, -1, 0, 1, 2047, 2048, 4095, 4096, 46340, 46341, 65536, 0x7FFFFFFF)
    bornes16 = (-32768, -1, 0, 1, 32767)
    bornes32 = (-0x80000000, -0x800000, -1, 0, 1, 0x7FFFFF, 0x7FFFFFFF)
    for entree, carre, pente, constante in product(entrees, bornes16, bornes32, bornes16):
        cas.append((entree, pack("<h2xih2x", carre, pente, constante)))
    for _ in range(8192):
        cas.append((alea.randint(-0x80000000, 0x7FFFFFFF), alea.randbytes(12)))
    for entree, coefficients in cas:
        thumb.cpu.mem_write(BLOC + 0x22, coefficients)
        resultat = executer_flotteur(thumb, 0x00827DE2, BLOC + 0x22, entree)
        attendu = bits_flottant(calculer(coefficients, entree))
        assert resultat == attendu, (entree, coefficients.hex(), hex(resultat), hex(attendu))
    return len(cas)


def verifier_preparation(thumb, dll):
    preparer = interface(dll, "etalon_preparer", c.c_uint32, c.c_void_p, c.c_void_p, c.c_void_p)
    alea = Random(0x00827E38)
    cas = []
    for marque, bas, haut, prefixe_3, enregistrements in product(
        (0, 1, 2, 0x5A, 0x7F, 0x80, 0xFC, 0xFD, 0xFE, 0xFF),
        (0, 1, 0xFF), (0, 1, 0xFF), (False, True), (False, True)):
        source = bytearray(alea.randbytes(31))
        source[28:] = bytes([bas, haut, marque])
        if prefixe_3:
            source[0x16:0x1A] = b"\xFF" * 4
        if enregistrements:
            for i in (0, 7, 14, 21):
                source[i] = 0xFF
        cas.append(bytes(source))
    for _ in range(1024):
        source = bytearray(alea.randbytes(31))
        source[30] = alea.choice([0, 1, 0xFE])
        if alea.randrange(2):
            source[7:14] = b"\xFF" * 7
        if alea.randrange(2):
            source[:7] = b"\xFF" * 7
        cas.append(bytes(source))
    cas += [b"\x00" * 31, b"\xFF" * 31]

    for source in cas:
        initial = alea.randbytes(0x60)
        initial_statut = alea.getrandbits(8)
        attendu = c.create_string_buffer(initial, len(initial))
        statut = c.c_uint8(initial_statut)
        retour_c = preparer(attendu, c.byref(statut), source)
        thumb.cpu.mem_write(ETAT, initial)
        thumb.cpu.mem_write(STATUT, bytes([initial_statut]))
        thumb.cpu.mem_write(COPIE_SOURCE, source + b"\xDE\xAD\x42")
        retour = thumb.executer(0x00827E38, False, 0, 0, 0, 0)
        assert retour == retour_c, source.hex()
        assert thumb.cpu.mem_read(STATUT, 1)[0] == statut.value, source.hex()
        assert bytes(thumb.cpu.mem_read(ETAT, len(initial))) == bytes(attendu), source.hex()
    return len(cas)


def verifier_conversion(thumb, dll):
    convertir = interface(dll, "etalon_convertir", c.c_float, c.c_void_p,
                           c.c_uint8, c.c_uint32, c.c_int32, c.c_void_p)
    convertir_entier = interface(dll, "etalon_convertir_entier", c.c_int32, c.c_void_p,
                                  c.c_uint8, c.c_int32, c.c_uint32)
    alea = Random(0x00828004)
    entrees = (-0x80000000, -1, 0, 1, 2047, 2048, 2049, 4094, 4095, 4096, 0x7FFFFFFF)
    cas = list(product((0, 1, 2, 3, 4, 5, MASQUE32), entrees, (0, 1, 0xFC, 0xFF), range(4)))
    cas.extend((alea.randrange(1, 5), alea.randrange(4096), 1, alea.randrange(1, 4))
               for _ in range(8192))
    for voie, entree, statut, marques in cas:
        bloc = bytearray(alea.randbytes(0x58))
        bloc[0] = 0x55 if marques & 1 else 0
        bloc[0x20] = 0xAA if marques & 2 else 0
        thumb.cpu.mem_write(BLOC, bytes(bloc))
        thumb.cpu.mem_write(STATUT, bytes([statut]))
        thumb.cpu.mem_write(DIAGNOSTIC, b"\xA5\x96")
        diag_c = c.c_uint8(0xA5)
        attendu = bits_flottant(convertir(bytes(bloc), statut, voie, entree, c.byref(diag_c)))
        resultat = executer_flotteur(thumb, 0x00828004, voie, entree, DIAGNOSTIC)
        assert resultat == attendu, (voie, entree, statut, marques, hex(resultat), hex(attendu))
        assert bytes(thumb.cpu.mem_read(DIAGNOSTIC, 2)) == bytes([diag_c.value, 0x96])
        entier_natif = thumb.executer(0x0080FB10, False, entree, voie, 0, 0)
        assert c.c_int32(entier_natif).value == convertir_entier(bytes(bloc), statut, entree, voie), (
            voie, entree, statut, marques)
        assert bytes(thumb.cpu.mem_read(BLOC, len(bloc))) == bytes(bloc)
    return len(cas)


def verifier_demi_mots(thumb, dll):
    lire = interface(dll, "etalon_lire_demi_mot", c.c_uint16, c.c_void_p, c.c_uint8)
    echelle = interface(dll, "mesure_echelonnee", c.c_uint16, c.c_uint16, c.c_uint8)
    alea = Random(0x0081597E)
    mesures = (0, 1, 33, 99, 4095, 4096, 0x8000, 0xFFFF)
    cas = list(product(mesures, range(256)))
    cas.extend((nombre, 1) for nombre in range(65536))
    for mesure, statut in cas:
        moitie = pack("<H", mesure)
        thumb.cpu.mem_write(ETAT, moitie)
        thumb.cpu.mem_write(STATUT, bytes([statut]))
        assert thumb.executer(0x0082809A, False, 0, 0, 0, 0) == lire(moitie, statut)
        tampon = bytearray(alea.randbytes(16))
        tampon[4:6] = moitie
        tampon[12] = statut
        thumb.cpu.mem_write(MESURES, bytes(tampon))
        assert thumb.executer(0x0081597E, False, 0, 0, 0, 0) == echelle(mesure, statut)
    return len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    source = Path(__file__).resolve().parents[1] / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin"
    thumb = AppPatchNumerique(extract_app_patch(source.read_bytes()))
    thumb.cpu.mem_map(RAM, 0x10000)
    cas = {
        0x0080FA5C: verifier_lecture_adc(thumb, dll),
        0x00827DA4: verifier_decodage(thumb, dll),
        0x00827DE2: verifier_polynome(thumb, dll),
        0x00827E38: verifier_preparation(thumb, dll),
    }
    cas[0x00828004] = cas[0x0080FB10] = verifier_conversion(thumb, dll)
    cas[0x0082809A] = cas[0x0081597E] = verifier_demi_mots(thumb, dll)
    for adresse, total in cas.items():
        print(f"0x{adresse:08X} : {total} cas concordants")
    print("Total", sum(cas.values()))


if __name__ == "__main__":
    main()
