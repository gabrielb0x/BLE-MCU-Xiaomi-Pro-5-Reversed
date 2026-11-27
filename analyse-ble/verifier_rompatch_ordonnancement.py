"""Comparer le RomPatch 2 au C avec des lectures et des appels ROM simulés."""

import argparse
from collections import deque
import ctypes as c
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, pack_into, unpack_from

from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_READ
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3

from verifier_rompatch_utilitaires import RomPatchThumb, interface


REGISTRES_ARGUMENTS = (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3)
COMPTEUR = 0x40050000
CONTEXTE = 0x00202044
TABLE = 0x00200604
BASE_FILE = 0x00206854
BASE_LISTE = 0x0020A000
DEMANDE = 0x0020B800
BASE_INDICE = 0x002004A9
BASE_REFERENCE = 0x00201E14
BASE_PENTE = 0x00200964
BASE_AJUSTEMENT = 0x00201E20
PENTE_ROM = 0x00100000

LIRE_DEMI_MOT = c.CFUNCTYPE(c.c_uint16, c.c_void_p, c.c_uint)
LIRE_COMPTEUR = c.CFUNCTYPE(c.c_uint32, c.c_void_p, c.c_uint32)


class Entree(c.Structure):
    pass


Entree._fields_ = [
    ("suivante", c.POINTER(Entree)), ("instant", c.c_uint32),
    ("intervalle", c.c_uint16), ("a", c.c_uint16), ("b", c.c_uint16), ("indice", c.c_uint8),
]


class Ligne(c.Structure):
    _fields_ = [("phase", c.c_uint16), ("intervalle_double", c.c_uint16),
                ("qualifiant", c.c_uint8)]


class Demande(c.Structure):
    _fields_ = [("resultat", c.c_uint16), ("parametre", c.c_uint16), ("option", c.c_uint8)]


HORLOGE = c.CFUNCTYPE(c.c_uint32, c.c_void_p)
CARACTERISTIQUES = c.CFUNCTYPE(c.c_uint32, c.c_void_p, c.c_uint32, c.c_uint32)
QUALIFIER = c.CFUNCTYPE(c.c_uint32, c.c_void_p, *(c.c_uint32,) * 4)
EVALUER = c.CFUNCTYPE(c.c_uint16, c.c_void_p, c.c_uint16, c.c_uint8, c.POINTER(Ligne), c.c_size_t)


class Operations(c.Structure):
    _fields_ = [("contexte", c.c_void_p), ("horloge", HORLOGE), ("caracteristiques", CARACTERISTIQUES),
                ("qualifier", QUALIFIER), ("evaluer", EVALUER)]


class Entete(c.Structure):
    _fields_ = [("adresse_mots", c.c_uint32), ("capacite", c.c_uint8), ("lecture", c.c_uint8),
                ("ecriture", c.c_uint8), ("nombre", c.c_uint8)]


def donnees_indice(index, registre):
    return ((index * 1237 + 0x2875) ^ (registre * 479)) & 0xFFFFFFFF


def qualifier(a, b, c_, d):
    return a * 643 - b * 49 + c_ * 69 + d * 807


def evaluer(parametre, option, table):
    return (parametre * 13 + option * 977 + sum(u ^ v ^ w for u, v, w in table)) & 0xFFFF


class OrdonnancementThumb(RomPatchThumb):
    def __init__(self, image):
        super().__init__(image)
        self.vm.mem_map(COMPTEUR, 0x1000)
        for page in (0x27000, 0x31000, 0x46000, PENTE_ROM):
            self.vm.mem_map(page, 0x1000)
        for adresse, fonction in (
            (0x278B6, self.lire_horloge), (0x31BF8, self.lire_surface),
            (0x31DC4, self.lire_caracteristiques), (0x467E8, self.qualifier),
            (0x46708, self.evaluer), (PENTE_ROM, self.lire_pente),
        ):
            self.vm.hook_add(UC_HOOK_CODE, fonction, begin=adresse, end=adresse)
        self.vm.hook_add(UC_HOOK_MEM_READ, self.lire_demi_mot, begin=COMPTEUR + 0x64,
                         end=COMPTEUR + 0x67)
        self.vm.mem_write(BASE_PENTE, pack("<I", PENTE_ROM | 1))
        self.trace = []

    def retour_rom(self, cpu, resultat):
        cpu.reg_write(UC_ARM_REG_R0, resultat & 0xFFFFFFFF)
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    def lire_demi_mot(self, cpu, acces, adresse, taille, valeur, donnees):
        dernier = adresse == COMPTEUR + 0x64
        self.trace.append(("demi-mot", int(not dernier)))
        mot = self.lectures[0]
        if dernier:
            self.lectures.popleft()
        demi_mot = (mot & 0xFFFF) if dernier else (mot >> 16)
        cpu.mem_write(adresse, pack("<H", demi_mot))

    def lire_surface(self, cpu, adresse, taille, donnees):
        self.trace.append(("index", cpu.reg_read(UC_ARM_REG_R0)))
        self.retour_rom(cpu, self.lectures.popleft())

    def lire_horloge(self, cpu, adresse, taille, donnees):
        self.trace.append(("horloge",))
        self.retour_rom(cpu, self.instant)

    def lire_caracteristiques(self, cpu, adresse, taille, donnees):
        arguments = [cpu.reg_read(r) for r in REGISTRES_ARGUMENTS[:2]]
        self.trace.append(("caracteristiques", *arguments))
        self.retour_rom(cpu, donnees_indice(*arguments))

    def qualifier(self, cpu, adresse, taille, donnees):
        arguments = [cpu.reg_read(r) for r in REGISTRES_ARGUMENTS]
        self.trace.append(("qualifier", *arguments))
        self.retour_rom(cpu, qualifier(*arguments))

    def evaluer(self, cpu, adresse, taille, donnees):
        parametre, option, table, nombre = [cpu.reg_read(r) for r in REGISTRES_ARGUMENTS]
        octets = cpu.mem_read(table, 6 * nombre) if nombre else b""
        lignes = [unpack_from("<HHB", octets, i * 6) for i in range(nombre)]
        self.trace.append(("evaluer", parametre, option, lignes))
        self.retour_rom(cpu, evaluer(parametre, option, lignes))

    def lire_pente(self, cpu, adresse, taille, donnees):
        self.trace.append(("pente", cpu.reg_read(UC_ARM_REG_R0)))
        self.retour_rom(cpu, self.pente)


def verifier_compteurs(thumb, modele, rng):
    assembler = interface(modele, "assembler_compteur", c.c_uint32, LIRE_DEMI_MOT, c.c_void_p)
    stabiliser = interface(modele, "stabiliser_compteur", c.c_uint32, LIRE_COMPTEUR, c.c_void_p)
    indexe = interface(modele, "stabiliser_lecture_indexee", c.c_uint32, LIRE_COMPTEUR,
                       c.c_void_p, c.c_uint32)
    lectures_c = []

    @LIRE_DEMI_MOT
    def lire_demi_mot(_, moitie):
        lectures_c.append(("demi-mot", moitie))
        return (mot >> (16 * moitie)) & 0xFFFF

    for _ in range(512):
        mot = rng.getrandbits(32)
        lectures_c.clear()
        thumb.trace.clear()
        thumb.lectures = deque([mot])
        assert thumb.executer(0x00219C58) == assembler(lire_demi_mot, None)
        assert thumb.trace == lectures_c and not thumb.lectures

    compte = {0x00219C58: 512}
    for adresse, masque in ((0x00219C68, 0xFFFF0000), (0x00219C80, 0x00030000)):
        essais = 0
        for i in range(1000):
            lectures = [rng.getrandbits(32)]
            for _ in range(i % 8):
                precedent = lectures[-1]
                valeur = rng.getrandbits(32)
                while ((precedent ^ valeur) & masque) == 0:
                    valeur = rng.getrandbits(32)
                lectures.append(valeur)
            lectures.append((lectures[-1] & masque) | (rng.getrandbits(32) & ~masque))
            lecture_c = iter(lectures)
            lectures_c.clear()
            thumb.lectures = deque(lectures)
            thumb.trace.clear()

            @LIRE_COMPTEUR
            def lire(_, index):
                if adresse == 0x00219C68:
                    lectures_c.extend([("demi-mot", 1), ("demi-mot", 0)])
                else:
                    lectures_c.append(("index", index))
                return next(lecture_c)

            if adresse == 0x00219C68:
                attendu = stabiliser(lire, None)
                observe = thumb.executer(adresse)
            else:
                attendu = indexe(lire, None, i % 3)
                observe = thumb.executer(adresse, i % 3)
            assert observe == attendu == lectures[-2] and thumb.trace == lectures_c
            assert not thumb.lectures
            essais += 1
        if adresse == 0x00219C80:
            for index in (*range(3, 131), 0xFFFFFFFE, 0xFFFFFFFF):
                thumb.trace.clear()
                assert thumb.executer(adresse, index) == indexe(lire, None, index) == 0xFFFFFFFF
                assert not thumb.trace
                essais += 1
        compte[adresse] = essais
    return compte


def verifier_table_phases(thumb, modele, rng):
    preparer = interface(modele, "preparer_table_phases", None, c.POINTER(Entree), c.POINTER(Entree),
                         c.POINTER(Demande), c.POINTER(Operations), c.POINTER(Ligne))
    trace = []

    @HORLOGE
    def lire_horloge(_):
        trace.append(("horloge",))
        return instant

    @CARACTERISTIQUES
    def lire_caracteristiques(_, indice, registre):
        trace.append(("caracteristiques", indice, registre))
        return donnees_indice(indice, registre)

    @QUALIFIER
    def lire_qualifiant(_, a, b, c_, d):
        trace.append(("qualifier", a, b, c_, d))
        return qualifier(a, b, c_, d) & 0xFFFFFFFF

    @EVALUER
    def lire_evaluation(_, parametre, option, table, nombre):
        lignes = [(ligne.phase, ligne.intervalle_double, ligne.qualifiant)
                  for ligne in table[:nombre]]
        trace.append(("evaluer", parametre, option, lignes))
        return evaluer(parametre, option, lignes)

    operations = Operations(None, lire_horloge, lire_caracteristiques, lire_qualifiant, lire_evaluation)
    bornes_horloge = (0, 1, 0xFFF, 0x7FFFFFF, 0x8000000, 0xFFFFFFF, 0x10000000, 0xFFFFFFFF)
    nombre = 0
    for longueur, indice_exclu, horloge in product(range(12), range(9), bornes_horloge):
        instant = horloge
        liste = (Entree * longueur)()
        exclue = indice_exclu % longueur if longueur and indice_exclu else -1
        for i in range(longueur):
            suivante = c.pointer(liste[i + 1]) if i + 1 < longueur else None
            t = (horloge // 2 + (1 << 26) + (i % 3) - 1) & 0xFFFFFFFF
            dt = rng.choice([0, 1, 65535, 32768, rng.getrandbits(16)])
            a, b, indice = rng.getrandbits(16), rng.getrandbits(16), rng.getrandbits(8)
            liste[i] = Entree(suivante, t, dt, a, b, indice)
            octets = bytearray(0x11C)
            pack_into("<I", octets, 0, indice << 16)
            pack_into("<II", octets, 0x18, t, BASE_LISTE + (i + 1) * 0x120 if suivante else 0)
            pack_into("<H", octets, 0x2C, dt)
            pack_into("<HH", octets, 0x118, a, b)
            thumb.vm.mem_write(BASE_LISTE + i * 0x120, bytes(octets))
        thumb.vm.mem_write(CONTEXTE + 0x208, pack("<I", BASE_LISTE if longueur else 0))
        parametre, option = rng.getrandbits(16), rng.getrandbits(8)
        demande = Demande(0xABCD, parametre, option)
        thumb.vm.mem_write(DEMANDE, pack("<HHBB", demande.resultat, parametre, option, 0xE5))
        thumb.trace.clear()
        trace.clear()
        thumb.instant = instant
        thumb.executer(0x0021ABFE, BASE_LISTE + exclue * 0x120 if exclue >= 0 else 0, DEMANDE)
        preparer(liste if longueur else None, c.pointer(liste[exclue]) if exclue >= 0 else None,
                 c.byref(demande), c.byref(operations), (Ligne * 11)())
        assert thumb.trace == trace, (longueur, indice_exclu, horloge, thumb.trace, trace)
        assert thumb.vm.mem_read(DEMANDE, 6) == pack("<HHBB", demande.resultat, parametre, option, 0xE5)
        nombre += 1
    return nombre


def verifier_masques_et_initialisations(thumb, modele, rng):
    bit = interface(modele, "tester_masque_evenement", c.c_bool, c.c_uint16, c.c_uint32)
    propre = interface(modele, "effacer_plages_table", None, c.POINTER(c.c_uint32), c.c_uint8)
    initialiser = interface(modele, "initialiser_entete_file", None, c.POINTER(Entete), c.c_uint32)
    codes = interface(modele, "convertir_code_etat", c.c_uint32, c.c_uint32)
    masques = (0, 65535, 0xAAAA, 0x5555, *(1 << n for n in range(16)))
    cas = list(product(masques, range(256)))
    cas.extend((rng.getrandbits(16), rng.getrandbits(32)) for _ in range(512))
    for masque, index in cas:
        attendu = bit(masque, index)
        for adresse, variable in ((0x0021B338, 0x0020683E), (0x0021B34C, 0x0020672C)):
            thumb.vm.mem_write(variable, pack("<H", masque))
            assert thumb.executer(adresse, index) == attendu

    for indice in range(256):
        for _ in range(2):
            tableau = (c.c_uint32 * 89)(*(rng.getrandbits(32) for _ in range(89)))
            thumb.vm.mem_write(TABLE, bytes(tableau))
            thumb.vm.mem_write(CONTEXTE, pack("<B", indice))
            propre(tableau, indice)
            thumb.executer(0x00219522)
            assert thumb.vm.mem_read(TABLE, 89 * 4) == bytes(tableau)

    for _ in range(256):
        octets = rng.randbytes(20)
        thumb.vm.mem_write(BASE_FILE, octets)
        entete = Entete.from_buffer_copy(octets[8:16])
        initialiser(c.byref(entete), BASE_FILE)
        thumb.executer(0x00219578)
        assert thumb.vm.mem_read(BASE_FILE, 20) == octets[:8] + bytes(entete) + octets[16:]

    entrees = [*range(11), 0xFFFFFFFF]
    entrees.extend(rng.getrandbits(32) for _ in range(4096))
    for code in entrees:
        assert thumb.executer(0x0021A4DA, code) == codes(code)
    return {0x0021B338: len(cas), 0x0021B34C: len(cas), 0x00219522: 512, 0x00219578: 256,
            0x0021A4DA: len(entrees)}


def verifier_correction(thumb, modele, rng):
    correction = interface(modele, "correction_arrondie", c.c_int32, c.c_uint16, c.c_uint8,
                           c.c_uint8, c.c_int8, c.c_uint8)
    cas = list(product((0, 1, 10, 500, 65535), (0, 1, 128, 255), (0, 1, 128, 255),
                       (-128, -5, 0, 5, 127), (0, 1, 128, 255)))
    cas.extend((rng.getrandbits(16), rng.getrandbits(8), rng.getrandbits(8), rng.randint(-128, 127),
                rng.getrandbits(8)) for _ in range(4096))
    for pente, indice, reference, base, ajustement in cas:
        thumb.trace.clear()
        thumb.pente = pente | (rng.getrandbits(16) << 16)
        thumb.vm.mem_write(BASE_INDICE, pack("<B", indice))
        thumb.vm.mem_write(BASE_REFERENCE + 4, pack("<B", reference))
        thumb.vm.mem_write(BASE_REFERENCE + 10, pack("<b", base))
        thumb.vm.mem_write(BASE_AJUSTEMENT, pack("<B", ajustement))
        assert thumb.executer(0x0021BB64) == correction(pente, indice, reference, base, ajustement) & 0xFFFFFFFF
        assert thumb.trace == [("pente", indice)]
    return len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    options = parser.parse_args()
    racine = Path(__file__).resolve().parents[1]
    source = (racine / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    assert sha256(source).hexdigest() == "061d34cac06fb31d93ff8f47650cd09d61fa46e7a883b35c23f35cabff1e6df7"
    modele = c.CDLL(str(options.bibliotheque.resolve()))
    thumb = OrdonnancementThumb(source)
    rng = Random(2711)
    compte = verifier_compteurs(thumb, modele, rng)
    compte[0x0021ABFE] = verifier_table_phases(thumb, modele, rng)
    compte.update(verifier_masques_et_initialisations(thumb, modele, rng))
    compte[0x0021BB64] = verifier_correction(thumb, modele, rng)
    for adresse, total in compte.items():
        print(f"{adresse:#010x} · {total} comparaisons concordantes")
    print(f"{sum(compte.values())} comparaisons")


if __name__ == "__main__":
    main()
