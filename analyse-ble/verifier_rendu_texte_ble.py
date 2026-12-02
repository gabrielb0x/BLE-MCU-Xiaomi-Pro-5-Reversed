"""Comparer les auxiliaires de rendu AppPatch dans une destination mémoire simulée."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, unpack

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import AppPatchNumerique


RAM = 0x00200000
CONTEXTE = RAM + 0x100
RAPPEL_OCTET = RAM + 0x200
RAPPEL_ENCODAGE = RAM + 0x300
TEXTE = RAM + 0x400
PREFIXE = RAM + 0x500
TABLE = RAM + 0x600
ETAT_CARACTERE = RAM + 0x800
SORTIE_CARACTERE = RAM + 0x900
TABLE_PTR = 0x0020AF60
MASQUE32 = (1 << 32) - 1


Destination = c.CFUNCTYPE(None, c.c_uint32, c.c_uint32)
Conversion = c.CFUNCTYPE(c.c_uint32, c.POINTER(c.c_uint8), c.c_uint32, c.POINTER(c.c_uint32))


class FormatTexte(c.Structure):
    _fields_ = [
        ("options", c.c_uint32), ("envoyer", Destination), ("argument", c.c_uint32),
        ("largeur", c.c_uint32), ("precision", c.c_uint32), ("compte", c.c_uint32),
        ("chiffres", c.c_uint8 * 24),
    ]


class EncodageTexte(c.Structure):
    _fields_ = [("classes", c.c_void_p), ("mode", c.c_uint8), ("convertir", Conversion)]


def encoder_synthetique(code, etat):
    """Un encodeur déterministe avec sorties de zéro à trois octets et état roulant."""
    niveau, cle = etat
    nombre = code & 3
    prochains = ((niveau + 1) & MASQUE32, (cle * 33 + code) & MASQUE32)
    if code & 0x8:
        return None, prochains
    octets = bytes((code + niveau * 13 + cle + i * 31) & 255 for i in range(nombre))
    return octets, prochains


class AppPatchRendu(AppPatchNumerique):
    def __init__(self, image):
        super().__init__(image)
        self.cpu.mem_map(RAM, 0x10000)
        self.cpu.mem_write(TABLE_PTR, pack("<I", TABLE))
        for adresse, rappel in ((RAPPEL_OCTET, self.octet), (RAPPEL_ENCODAGE, self.encodage)):
            self.cpu.hook_add(UC_HOOK_CODE, rappel, begin=adresse, end=adresse)
        self.effets = []

    def utiliser_table(self, classes, mode):
        config = classes + bytes([0, mode]) + bytes(5)
        decalage = (RAPPEL_ENCODAGE | 1) - (TABLE + 0x107)
        self.cpu.mem_write(TABLE, config + pack("<i", decalage))

    def octet(self, cpu, adresse, taille, donnees):
        code = cpu.reg_read(UC_ARM_REG_R0)
        argument = cpu.reg_read(UC_ARM_REG_R1)
        largeur, _, compte = unpack("<3I", cpu.mem_read(CONTEXTE + 0x18, 12))
        self.effets.append(("sortie", code, argument, largeur, compte))
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    def encodage(self, cpu, adresse, taille, donnees):
        destination = cpu.reg_read(UC_ARM_REG_R0)
        code = cpu.reg_read(UC_ARM_REG_R1)
        pointeur_etat = cpu.reg_read(UC_ARM_REG_R2)
        ancien = unpack("<2I", cpu.mem_read(pointeur_etat, 8))
        octets, prochain = encoder_synthetique(code, ancien)
        self.effets.append(("encode", code, *ancien))
        cpu.mem_write(pointeur_etat, pack("<2I", *prochain))
        if octets:
            cpu.mem_write(destination, octets)
        cpu.reg_write(UC_ARM_REG_R0, MASQUE32 if octets is None else len(octets))
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    def run(self, adresse, *args):
        self.effets.clear()
        return self.executer(adresse, False, *args, *(0 for _ in range(4 - len(args))))


def interface(dll, nom, resultat, *arguments):
    appel = getattr(dll, "ble_format_" + nom)
    appel.restype = resultat
    appel.argtypes = arguments
    return appel


class CasRendu:
    def __init__(self, thumb, alea, options, largeur, precision):
        self.effets = []
        self.thumb = thumb
        argument = alea.getrandbits(32)
        compte = alea.choice([0, 1, 0x7FFFFFFF, MASQUE32, alea.getrandbits(32)])
        chiffres = alea.randbytes(24)
        self.entre_champs = alea.randbytes(12)
        self.callback = Destination(self.octet)
        self.conversion = Conversion(self.encoder)
        self.format = FormatTexte(options, self.callback, argument, largeur & MASQUE32,
                                 precision & MASQUE32, compte, (c.c_uint8 * 24)(*chiffres))
        self.thumb.cpu.mem_write(CONTEXTE, self.contexte())

    def contexte(self):
        f = self.format
        return (pack("<3I", f.options, RAPPEL_OCTET | 1, f.argument) + self.entre_champs
                + pack("<3I", f.largeur, f.precision, f.compte) + bytes(f.chiffres))

    def comparer(self, repere):
        attendu = self.contexte()
        assert self.thumb.effets == self.effets, (repere, self.thumb.effets, self.effets)
        assert bytes(self.thumb.cpu.mem_read(CONTEXTE, len(attendu))) == attendu, repere

    def octet(self, octet, argument):
        self.effets.append(("sortie", octet, argument, self.format.largeur, self.format.compte))

    def encoder(self, destination, code, etat):
        ancien = (etat[0], etat[1])
        self.effets.append(("encode", code, *ancien))
        octets, prochain = encoder_synthetique(code, ancien)
        etat[0], etat[1] = prochain
        if octets:
            c.memmove(destination, octets, len(octets))
        return MASQUE32 if octets is None else len(octets)


def verifier_extensions(thumb, dll):
    signe = interface(dll, "entier_signe", c.c_int32, c.c_uint32, c.c_uint32)
    non_signe = interface(dll, "entier_non_signe", c.c_uint32, c.c_uint32, c.c_uint32)
    alea = Random(0x00828C4E)
    cas = list(product((0, 1, 0x7F, 0x80, 0xFF, 0x100, 0x7FFF, 0x8000, 0xFFFF,
                        0x10000, 0x7FFFFFFF, 0x80000000, MASQUE32), range(2048)))
    cas.extend((alea.getrandbits(32), alea.getrandbits(32)) for _ in range(2048))
    for valeur, options in cas:
        thumb.cpu.mem_write(CONTEXTE, pack("<I", options))
        assert thumb.run(0x00828C4E, valeur, CONTEXTE) == signe(valeur, options) & MASQUE32
        assert thumb.run(0x00828C60, valeur, CONTEXTE) == non_signe(valeur, options)
    return len(cas)


def verifier_complements(thumb, dll):
    ptr = c.POINTER(FormatTexte)
    avant = interface(dll, "completer_avant", None, ptr)
    apres = interface(dll, "completer_apres", None, ptr)
    alea = Random(0x00828C00)
    largeurs = (-100, -1, 0, 1, 2, 4, 17)
    for options, largeur, _ in product(range(64), largeurs, range(3)):
        for adresse, appel in ((0x00828C00, avant), (0x00828C2C, apres)):
            banc = CasRendu(thumb, alea, options, largeur, alea.getrandbits(32))
            appel(c.byref(banc.format))
            thumb.run(adresse, CONTEXTE)
            banc.comparer((hex(adresse), options, largeur))
    return 64 * len(largeurs) * 3


def verifier_chaines_octets(thumb, dll):
    chaine = interface(dll, "chaine", None, c.POINTER(FormatTexte), c.c_void_p, c.c_uint32)
    alea = Random(0x00828C72)
    compte = 0
    for options, largeur, precision, limite in product(
        (0, 1, 16, 17, 32, 33, 48, 49), (-3, 0, 2, 24), (0, 1, 2, 9, 15),
        (0, 1, 2, 3, 9, 15, MASQUE32)):
        texte = bytearray(alea.randbytes(16))
        texte[alea.randrange(16)] = 0
        texte = bytes(texte) + b"\0"
        banc = CasRendu(thumb, alea, options, largeur, precision)
        thumb.cpu.mem_write(TEXTE, texte)
        chaine(c.byref(banc.format), texte, limite)
        thumb.run(0x00828C72, CONTEXTE, TEXTE, limite)
        banc.comparer((options, largeur, precision, limite, texte.hex()))
        compte += 1
    return compte


def verifier_encodeur(thumb, dll):
    encoder = interface(dll, "encoder", c.c_uint32, c.c_void_p, c.c_uint32,
                        c.POINTER(c.c_uint32), c.POINTER(EncodageTexte))
    alea = Random(0x0082A090)
    compte = 0
    caracteres = (*range(256), 256, 511, 65535, MASQUE32)
    for mode, _ in product((0, 1, 2, 255), range(3)):
        classes = bytes(alea.choice([0, 1, 0x80, 0xFF]) for _ in range(256))
        thumb.utiliser_table(classes, mode)
        tampon = c.create_string_buffer(classes)
        for code in caracteres:
            banc = CasRendu(thumb, alea, 0, 0, 0)
            encodage = EncodageTexte(c.addressof(tampon), mode, banc.conversion)
            initial = alea.getrandbits(32), alea.getrandbits(32)
            etat = (c.c_uint32 * 2)(*initial)
            sortie = c.create_string_buffer(b"\x00\x47\xEF\x39", 4)
            thumb.cpu.mem_write(ETAT_CARACTERE, pack("<2I", *initial))
            thumb.cpu.mem_write(SORTIE_CARACTERE, bytes(sortie))
            attendu = encoder(sortie, code, etat, c.byref(encodage))
            retour = thumb.run(0x0082A090, SORTIE_CARACTERE, code, ETAT_CARACTERE)
            assert retour == attendu
            assert thumb.cpu.mem_read(ETAT_CARACTERE, 8) == bytes(etat)
            assert thumb.cpu.mem_read(SORTIE_CARACTERE, 4) == bytes(sortie)
            banc.comparer((mode, code))
            compte += 1
    return compte


def verifier_chaines_larges(thumb, dll):
    chaine = interface(dll, "chaine_large", None, c.POINTER(FormatTexte), c.POINTER(c.c_uint16),
                       c.c_int32, c.POINTER(EncodageTexte))
    alea = Random(0x00828D64)
    compte = 0
    for mode in (0, 1):
        classes = bytes(alea.choice([0, 1, 0x80, 0xFF]) for _ in range(256))
        thumb.utiliser_table(classes, mode)
        tampon = c.create_string_buffer(classes)
        for options, largeur, precision, minimum, _ in product(
            (0, 1, 16, 17, 32, 33, 48, 49), (-2, 0, 4, 22), (-1, 0, 1, 2, 7, 17),
            (-1, 0, 1, 3, 7), range(2)):
            texte = [alea.choice([0, 0x0102, 0x20, 0x41, 0x43, 0x4A, alea.randrange(65536)])
                     for _ in range(7)] + [0]
            large = (c.c_uint16 * len(texte))(*texte)
            banc = CasRendu(thumb, alea, options, largeur, precision)
            encodage = EncodageTexte(c.addressof(tampon), mode, banc.conversion)
            thumb.cpu.mem_write(TEXTE, bytes(large))
            chaine(c.byref(banc.format), large, minimum, c.byref(encodage))
            thumb.run(0x00828D64, CONTEXTE, TEXTE, minimum)
            banc.comparer((mode, options, largeur, precision, minimum, texte))
            compte += 1
    return compte


def verifier_nombres(thumb, dll):
    ptr = c.POINTER(FormatTexte)
    ecrire = interface(dll, "ecrire_nombre", c.c_uint32, ptr, c.c_uint32, c.c_void_p, c.c_uint32)
    decimal = interface(dll, "decimal", c.c_uint32, ptr, c.c_uint32, c.c_uint32)
    alea = Random(0x008296BC)
    cas_ecrire = 0
    for options, largeur, precision, longueur_prefixe, taille in product(
        (0, 1, 16, 17, 32, 33, 48, 49, 0x90), (-1, 0, 1, 12), (-3, 0, 1, 7, 15),
        (0, 1, 2), (0, 1, 5, 10)):
        banc = CasRendu(thumb, alea, options, largeur, precision)
        prefixe = b"+!"
        thumb.cpu.mem_write(PREFIXE, prefixe)
        attendu = ecrire(c.byref(banc.format), taille, prefixe, longueur_prefixe)
        assert thumb.run(0x008296BC, CONTEXTE, taille, PREFIXE, longueur_prefixe) == attendu
        banc.comparer((options, largeur, precision, longueur_prefixe, taille))
        cas_ecrire += 1

    cas_decimal = 0
    arguments = (0, 1, 0x7F, 0x80, 0xFF, 0x7FFF, 0x8000, 0xFFFF, 0x7FFFFFFF, 0x80000000, MASQUE32)
    for options, longueur, conversion, argument in product(
        (0, 1, 2, 4, 6, 16, 18, 36, 48, 0x80, 0x104, 0x400, 0x504),
        (0, 1, 5, 16), b"idu", (*arguments, *(alea.getrandbits(32) for _ in range(15)))):
        precision = alea.choice([0, 1, 4, 12])
        banc = CasRendu(thumb, alea, options, longueur, precision)
        thumb.cpu.mem_write(TEXTE, pack("<I", argument))
        attendu = decimal(c.byref(banc.format), conversion, argument)
        assert thumb.run(0x00828CC4, CONTEXTE, conversion, TEXTE) == attendu
        banc.comparer((options, longueur, conversion, argument, precision))
        cas_decimal += 1
    return cas_ecrire, cas_decimal


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    source = Path(__file__).resolve().parents[1] / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin"
    thumb = AppPatchRendu(extract_app_patch(source.read_bytes()))
    extensions = verifier_extensions(thumb, dll)
    complements = verifier_complements(thumb, dll)
    nombre, decimal = verifier_nombres(thumb, dll)
    cas = {
        0x00828C4E: extensions, 0x00828C60: extensions,
        0x00828C00: complements, 0x00828C2C: complements,
        0x00828C72: verifier_chaines_octets(thumb, dll),
        0x0082A090: verifier_encodeur(thumb, dll),
        0x00828D64: verifier_chaines_larges(thumb, dll),
        0x008296BC: nombre, 0x00828CC4: decimal,
    }
    for adresse, total in cas.items():
        print(f"0x{adresse:08X} : {total} cas concordants")
    print("Total", sum(cas.values()))


if __name__ == "__main__":
    main()
