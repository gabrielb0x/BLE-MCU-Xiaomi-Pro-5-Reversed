"""Comparer les conversions de texte et les auxiliaires entiers au Thumb du BLE."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, unpack

from unicorn.arm_const import UC_ARM_REG_R2, UC_ARM_REG_R3

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import AppPatchNumerique


DONNEES = 0x00200000
TABLE = DONNEES + 0x100
TEXTE = DONNEES + 0x400
CELFIN = DONNEES + 0x800
TABLE_PTR = 0x0020AF60
ERREUR = 0x0020AF70
MASQUE32 = (1 << 32) - 1
MASQUE64 = (1 << 64) - 1


def interface(dll, nom, resultat, *arguments):
    appel = getattr(dll, "ble_" + nom)
    appel.restype = resultat
    appel.argtypes = arguments
    return appel


def ecrire_mot(thumb, adresse, valeur):
    thumb.cpu.mem_write(adresse, pack("<I", valeur))


def lire_mot(thumb, adresse):
    return unpack("<I", thumb.cpu.mem_read(adresse, 4))[0]


def verifier_scalaire(thumb, dll):
    alea = Random(0x00834BD8)
    classer = interface(dll, "classer_binary64", c.c_uint32, c.c_uint64)
    decimal = interface(dll, "est_chiffre_decimal", c.c_uint32, c.c_uint32)
    convertir = interface(dll, "valeur_chiffre", c.c_uint32, c.c_uint32, c.c_uint32)
    diviser = interface(dll, "diviser_par_dix", c.c_uint64, c.c_uint64, c.POINTER(c.c_uint64))
    compte = {}

    fractions = (0, 1, (1 << 51) - 1, 1 << 51, (1 << 52) - 1)
    flottants = [signe << 63 | exposant << 52 | fraction
                 for signe, exposant, fraction in product(range(2), range(0x800), fractions)]
    flottants.extend(alea.getrandbits(64) for _ in range(2048))
    for bits in flottants:
        attendu = classer(bits)
        reel = thumb.executer(0x00834BD8, False, bits & MASQUE32, bits >> 32, 0, 0)
        assert reel == attendu, (hex(bits), reel, attendu)
    compte[0x00834BD8] = len(flottants)

    caracteres = list(range(256)) + [256, 0x80000000, MASQUE32]
    caracteres.extend(alea.getrandbits(32) for _ in range(768))
    for caractere in caracteres:
        assert thumb.executer(0x00834C08, False, caractere, 0, 0, 0) == decimal(caractere)
    compte[0x00834C08] = len(caracteres)

    bases = (0, 1, 2, 8, 10, 16, 36, 37, 255, 0x80000000, MASQUE32)
    for caractere, base in product(caracteres, bases):
        assert thumb.executer(0x00829F98, False, caractere, base, 0, 0) == convertir(caractere, base)
    compte[0x00829F98] = len(caracteres) * len(bases)

    dividendes = list(range(64))
    dividendes.extend(alea.getrandbits(64) for _ in range(8192))
    for exposant in range(1, 65):
        for delta in range(-14, 15):
            dividendes.append(((1 << exposant) + delta) & MASQUE64)
    for dividende in dividendes:
        reste_c = c.c_uint64()
        quotient_c = diviser(dividende, c.byref(reste_c))
        quotient = thumb.executer(0x0082A154, True, dividende & MASQUE32, dividende >> 32, 0, 0)
        reste = thumb.cpu.reg_read(UC_ARM_REG_R2) | thumb.cpu.reg_read(UC_ARM_REG_R3) << 32
        assert (quotient, reste) == (quotient_c, reste_c.value) == divmod(dividende, 10), (
            dividende, quotient, reste)
    compte[0x0082A154] = len(dividendes)
    return compte


def verifier_table_et_curseur(thumb, dll):
    ptr = c.c_void_p
    classe = interface(dll, "classe_basse", c.c_uint32, ptr, c.c_uint32)
    lire = interface(dll, "lire_puis_avancer", c.c_uint32, c.POINTER(ptr), c.c_int32)
    alea = Random(0x0082A210)
    ecrire_mot(thumb, TABLE_PTR, TABLE)
    for _ in range(8):
        donnees = alea.randbytes(256)
        table = c.create_string_buffer(donnees)
        thumb.cpu.mem_write(TABLE, donnees)
        for octet in range(256):
            resultat = thumb.executer(0x0082A210, False, octet, 0, 0, 0)
            assert resultat == classe(table, octet) == donnees[octet] & 1

    donnees = alea.randbytes(256)
    texte = c.create_string_buffer(donnees)
    thumb.cpu.mem_write(TEXTE, donnees)
    pas_choisis = (-63, -9, -1, 0, 1, 3, 13, 63)
    for indice, pas in product(range(64, 192), pas_choisis):
        curseur = ptr(c.addressof(texte) + indice)
        ecrire_mot(thumb, CELFIN, TEXTE + indice)
        lu = thumb.executer(0x00829FB4, False, CELFIN, pas, 0, 0)
        assert lire(c.byref(curseur), pas) == lu == donnees[indice]
        assert curseur.value - c.addressof(texte) == lire_mot(thumb, CELFIN) - TEXTE == indice + pas
    return {0x0082A210: 8 * 256, 0x00829FB4: 128 * len(pas_choisis)}


def chaine_entiere(valeur, base):
    alphabet = b"0123456789abcdefghijklmnopqrstuvwxyz"
    chaine = bytearray()
    while valeur:
        valeur, chiffre = divmod(valeur, base)
        chaine.append(alphabet[chiffre])
    return bytes(reversed(chaine)) if chaine else b"0"


def verifier_lectures(thumb, dll):
    ptr = c.c_void_p
    lire_non_signe = interface(dll, "lire_entier_non_signe", c.c_uint32,
                                ptr, c.POINTER(ptr), c.c_uint32, c.POINTER(c.c_uint32))
    lire_signe = interface(dll, "lire_entier_signe", c.c_int32,
                            ptr, c.POINTER(ptr), c.c_uint32, ptr, c.POINTER(c.c_uint32))
    lire_decimal = interface(dll, "lire_decimal", c.c_int32, ptr, ptr, c.POINTER(c.c_uint32))
    alea = Random(0x0082A618)
    bases = (0, 2, 3, 8, 10, 16, 24, 36)
    chaines = (b"", b"0", b"00", b"08", b"0x", b"0X", b"0xZ", b"0x4a", b"0XfF",
               b"0x0", b"aF", b"123", b"12\x0034", b"12\xff",
               b"  +134abc", b"  !", b"\x09--12", b"%12", b"+", b"-", b"  ",
               b"  -0x", b"  -0x80000000", b"\t+011", b"\xff  17", b"\t", b"\x00")
    cas = list(product(chaines, bases))
    bornes = (0, 1, 0x7FFF, 0xFFFF, 0x7FFFFFFF, 0x80000000, 0x80000001,
              0xFFFFFFFF, 0x100000000, 0x100000001, 0xFFFFFFFFFFFFFFFF)
    for base, valeur, debut, suffixe in product(range(2, 37), bornes,
                                               (b"", b"+", b"-", b"\t "), (b"", b"!")):
        cas.append((debut + chaine_entiere(valeur, base) + suffixe, base))

    alphabet = b"0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJXYZ \t\r\n+-!?\xff\xe0"
    for _ in range(1024):
        chaine = bytes(alea.choice(alphabet) for _ in range(alea.randrange(48)))
        cas.append((chaine, alea.choice(bases)))

    ecrire_mot(thumb, TABLE_PTR, TABLE)
    compte = {0x0082A618: 0, 0x0082A020: 0, 0x00829314: 0}
    for variante, blancs in enumerate((b" \t\r\n\v\f", b" \xff%")):
        table = bytearray(alea.getrandbits(8) & 0xFE for _ in range(256))
        for code in blancs:
            table[code] |= 1
        table_c = c.create_string_buffer(bytes(table))
        thumb.cpu.mem_write(TABLE, bytes(table))
        for i, (chaine, base) in enumerate(cas):
            entree = c.create_string_buffer(chaine)
            thumb.cpu.mem_write(TEXTE, chaine + b"\0")
            verifications = [(0x0082A020, lire_signe), (0x00829314, lire_decimal)]
            if variante == 0:
                verifications.append((0x0082A618, lire_non_signe))
            mot_initial = (0, 2, 0xABCDEF01)[i % 3]
            for adresse, appel in verifications:
                sortie = ptr()
                erreur = c.c_uint32(mot_initial)
                ecrire_mot(thumb, ERREUR, erreur.value)
                ecrire_mot(thumb, CELFIN, 0xDADADADA)
                voie = i % 4 != 0 and appel is not lire_decimal
                fin = c.byref(sortie) if voie else None
                if appel is lire_non_signe:
                    attendu = appel(entree, fin, base, c.byref(erreur))
                elif appel is lire_signe:
                    attendu = appel(entree, fin, base, table_c, c.byref(erreur))
                else:
                    attendu = appel(entree, table_c, c.byref(erreur))
                reel = thumb.executer(adresse, False, TEXTE, CELFIN if voie else 0, base, 0)
                contexte = (hex(adresse), chaine, base, variante)
                assert reel == attendu & MASQUE32, (contexte, reel, attendu)
                assert lire_mot(thumb, ERREUR) == erreur.value, contexte
                if voie:
                    assert lire_mot(thumb, CELFIN) - TEXTE == sortie.value - c.addressof(entree), contexte
                else:
                    assert lire_mot(thumb, CELFIN) == 0xDADADADA, contexte
                compte[adresse] += 1
    return compte


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    image = Path(__file__).resolve().parents[1] / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin"
    thumb = AppPatchNumerique(extract_app_patch(image.read_bytes()))
    thumb.cpu.mem_map(DONNEES, 0x10000)
    cas = {}
    for groupe in (verifier_scalaire, verifier_table_et_curseur, verifier_lectures):
        cas.update(groupe(thumb, dll))
    for adresse, nombre in cas.items():
        print(f"0x{adresse:08X} : {nombre} cas concordants")
    print("Total", sum(cas.values()))


if __name__ == "__main__":
    main()
