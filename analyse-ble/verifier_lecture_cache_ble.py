"""Vérifier le cache et ses objets typés contre le Thumb BLE dans une RAM simulée."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, pack_into, unpack

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1
from unicorn.arm_const import UC_ARM_REG_R2, UC_ARM_REG_S0

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import AppPatchNumerique


RAM = 0x00200000
DESCRIPTEUR = RAM + 0x400
CACHE = RAM + 0x600
DEMANDE = RAM + 0xA00
OBJET = RAM + 0xB00
CONTEXTE = 0x00208144
TEMOIN = 0x00208370
BLOC_VERSION = 0x0020AD0E
TEMOIN_BLOC = 0x00208200
ALLOCATION = 0x0082E224
REMPLISSAGE = 0x0005A020
COPIE = 0x00059E9A
INITIALISATION_TEXTE = 0x0005A060
CONSTRUIRE_TEXTE = 0x0082FE38
JOURNAL = 0x0081E0B4
INSPECTION_TEXTE = 0x0081E176


Allocation = c.CFUNCTYPE(c.c_void_p, c.c_uint32)
JournalNombre = c.CFUNCTYPE(None, c.c_uint32)
ConstructionTexte = c.CFUNCTYPE(c.c_void_p, c.c_char_p)
JournalTexte = c.CFUNCTYPE(None, c.c_char_p)
InspectionTexte = c.CFUNCTYPE(None, c.c_char_p, c.c_uint32)


def interface(dll, nom, resultat, *arguments):
    fonction = getattr(dll, "ble_cache_" + nom)
    fonction.restype = resultat
    fonction.argtypes = arguments
    return fonction


class AppPatchCache(AppPatchNumerique):
    def __init__(self, image):
        super().__init__(image)
        self.cpu.mem_map(RAM, 0x10000)
        self.cpu.mem_map(COPIE & ~0xFFF, 0x2000)
        for adresse, rappel in (
            (ALLOCATION, self.allouer), (REMPLISSAGE, self.remplir), (COPIE, self.copier),
            (INITIALISATION_TEXTE, self.zero), (CONSTRUIRE_TEXTE, self.texte), (JOURNAL, self.journal),
            (INSPECTION_TEXTE, self.inspecter),
        ):
            self.cpu.hook_add(UC_HOOK_CODE, rappel, begin=adresse, end=adresse)
        self.cpu.mem_write(CONTEXTE, pack("<I", DESCRIPTEUR))
        self.cpu.mem_write(DESCRIPTEUR, pack("<2I", 0xDEADBEEF, CACHE))
        self.reussir = True
        self.traces = []
        self.texte_actif = False

    def retour(self, resultat=None):
        if resultat is not None:
            self.cpu.reg_write(UC_ARM_REG_R0, resultat)
        self.cpu.reg_write(UC_ARM_REG_PC, self.cpu.reg_read(UC_ARM_REG_LR))

    def mots(self):
        return tuple(self.cpu.reg_read(r) for r in (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2))

    def allouer(self, cpu, adresse, taille, donnees):
        longueur, _, _ = self.mots()
        self.traces.append(("allocation", longueur))
        self.retour(OBJET if self.reussir else 0)

    def remplir(self, cpu, adresse, taille, donnees):
        destination, longueur, motif = self.mots()
        assert longueur <= 9
        cpu.mem_write(destination, bytes([motif & 255]) * longueur)
        self.retour()

    def copier(self, cpu, adresse, taille, donnees):
        destination, source, longueur = self.mots()
        assert longueur <= 8
        cpu.mem_write(destination, bytes(cpu.mem_read(source, longueur)))
        self.retour()

    def zero(self, cpu, adresse, taille, donnees):
        destination, longueur, _ = self.mots()
        assert longueur == 36
        cpu.mem_write(destination, bytes(longueur))
        self.retour()

    def lire_texte(self, source, maximum):
        texte = bytes(self.cpu.mem_read(source, maximum))
        return texte[:texte.index(0)]

    def texte(self, cpu, adresse, taille, donnees):
        source, _, _ = self.mots()
        self.traces.append(("texte", self.lire_texte(source, 37)))
        self.retour(OBJET if self.reussir else 0)

    def journal(self, cpu, adresse, taille, donnees):
        libelle, argument, _ = self.mots()
        message = self.lire_texte(libelle, 60)
        assert message.startswith(b"[I]")
        if self.texte_actif or b"%s" in message:
            self.traces.append(("journal", self.lire_texte(argument, 37)))
        else:
            self.traces.append(("journal", argument))
        self.retour()

    def inspecter(self, cpu, adresse, taille, donnees):
        source, longueur, _ = self.mots()
        self.traces.append(("inspection", self.lire_texte(source, 37), longueur))
        self.retour()

    def run(self, adresse, *args):
        self.traces.clear()
        return self.executer(adresse, False, *args, *(0 for _ in range(4 - len(args))))


class CasCache:
    def __init__(self, thumb, alea, reussir):
        self.thumb = thumb
        self.reussir = reussir
        self.traces = []
        initial = alea.randbytes(16)
        self.objet = c.create_string_buffer(initial, len(initial))
        thumb.cpu.mem_write(OBJET, initial)
        thumb.reussir = reussir
        self.allouer = Allocation(self.allocation)
        self.journal_nombre = JournalNombre(self.journaliser)
        self.construire_texte = ConstructionTexte(self.texte)
        self.journal_texte = JournalTexte(self.journaliser)
        self.inspecter_texte = InspectionTexte(self.inspecter)

    def allocation(self, taille):
        self.traces.append(("allocation", taille))
        return c.addressof(self.objet) if self.reussir else None

    def texte(self, texte):
        self.traces.append(("texte", texte))
        return c.addressof(self.objet) if self.reussir else None

    def journaliser(self, valeur):
        self.traces.append(("journal", valeur))

    def inspecter(self, texte, taille):
        self.traces.append(("inspection", texte, taille))

    def comparer(self):
        assert self.traces == self.thumb.traces, (self.traces, self.thumb.traces)
        assert bytes(self.objet) == bytes(self.thumb.cpu.mem_read(OBJET, len(self.objet)))

    def pointeur_emule(self, resultat):
        if resultat == c.addressof(self.objet):
            return OBJET
        return resultat or 0


def verifier_construction(thumb, dll):
    alea = Random(0x0082FC00)
    spec = (
        (0x0082FC00, "allouer", ()),
        (0x0082FC54, "construire_booleen", (c.c_uint8,)),
        (0x0082FDA8, "construire_s8", (c.c_uint8,)),
        (0x0082FEA8, "construire_u8", (c.c_uint8,)),
        (0x0082FEE0, "construire_u16", (c.c_uint16,)),
        (0x0082FDBC, "construire_f32", (c.c_uint32,)),
        (0x0082FEBC, "construire_86", (c.c_uint32, c.c_uint32)),
        (0x0082FE14, "construire_87", (c.c_uint32, c.c_uint32)),
    )
    comptes = {}
    for adresse, nom, types in spec:
        appel = interface(dll, nom, c.c_void_p, Allocation, *types)
        cas = [(i, alea.getrandbits(32)) for i in range(256)]
        cas.extend((bits, alea.getrandbits(32)) for bits in (
            0x80000000, 0x7FC00000, 0x7F800000, 0xFF800000, 0x7F800001, 0xFFFFFFFF, 0xFFFF, 0x10000))
        cas.extend((alea.getrandbits(32), alea.getrandbits(32)) for _ in range(248))
        for (bas, haut), reussir in product(cas, (False, True)):
            banc = CasCache(thumb, alea, reussir)
            if adresse == 0x0082FDBC:
                thumb.cpu.reg_write(UC_ARM_REG_S0, bas)
            resultat_c = appel(banc.allouer, *(bas, haut)[:len(types)])
            resultat_natif = thumb.run(adresse, bas, haut)
            assert resultat_natif == banc.pointeur_emule(resultat_c), (adresse, bas, haut)
            banc.comparer()
        comptes[adresse] = len(cas) * 2
    return comptes


def verifier_lectures(thumb, dll):
    alea = Random(0x0081B7C8)
    types = (c.c_void_p, c.c_uint16, c.POINTER(c.c_uint32), c.POINTER(c.c_void_p))
    general = interface(dll, "lire_general", None, *types, Allocation, JournalNombre)
    conduite = interface(dll, "lire_conduite", None, *types, Allocation, JournalNombre,
                          c.POINTER(c.c_uint8))
    trajets = interface(dll, "lire_trajets", None, *types, ConstructionTexte, JournalTexte)
    index_invalides = (0, 0x100, 0x8000, 0xFFFF)
    comptes = {}
    for adresse, appel, maximum in (
        (0x0081B7C8, general, 9), (0x0081B8C8, conduite, 18), (0x0081C084, trajets, 5),
    ):
        compte = 0
        thumb.texte_actif = appel is trajets
        for i, indice, reussir in product(range(64), (*range(1, maximum + 2), *index_invalides),
                                          (False, True)):
            cache = bytearray(alea.randbytes(0xC0))
            if appel is trajets:
                for position in range(0x64, 0xB4, 2):
                    valeur = alea.choice((0, 1, 999, 1000, 9999, alea.randrange(10000)))
                    pack_into("<H", cache, position, valeur)
            else:
                for position in (4, 0xC, 0x10, 0x24, 0x2C, 0x30, 0x3C, 0x40, 0x44):
                    if i < 10:
                        signe = (-0x80000000, 0x7FFFFFFF, -0x1000001, 0x1000001, -1,
                                 0, 1, 0x1000000, -0x1000000, 0x1000003)[i]
                        pack_into("<i", cache, position, signe)
            initial = alea.randbytes(16)
            initial_temoin = alea.randbytes(8)
            statut, sortie = unpack("<2I", initial[4:12])
            statut_c, sortie_c = c.c_uint32(statut), c.c_void_p(sortie)
            temoin = c.c_uint8(initial_temoin[2])
            banc = CasCache(thumb, alea, reussir)
            thumb.cpu.mem_write(CACHE, bytes(cache))
            thumb.cpu.mem_write(DEMANDE, initial[:2] + pack("<H", indice) + initial[4:])
            thumb.cpu.mem_write(TEMOIN, initial_temoin)
            arguments = (bytes(cache), indice, c.byref(statut_c), c.byref(sortie_c))
            if appel is general:
                appel(*arguments, banc.allouer, banc.journal_nombre)
            elif appel is conduite:
                appel(*arguments, banc.allouer, banc.journal_nombre, c.byref(temoin))
            else:
                appel(*arguments, banc.construire_texte, banc.journal_texte)
            thumb.run(adresse, DEMANDE)
            banc.comparer()
            attendu = (initial[:2] + pack("<H", indice)
                       + pack("<2I", statut_c.value, banc.pointeur_emule(sortie_c.value)) + initial[12:])
            assert bytes(thumb.cpu.mem_read(DEMANDE, len(initial))) == attendu, (adresse, indice, i)
            assert bytes(thumb.cpu.mem_read(CACHE, len(cache))) == bytes(cache), (adresse, indice, i)
            attendu_temoin = initial_temoin[:2] + bytes([temoin.value]) + initial_temoin[3:]
            assert bytes(thumb.cpu.mem_read(TEMOIN, len(initial_temoin))) == attendu_temoin
            compte += 1
        comptes[adresse] = compte
    return comptes


def verifier_lectures_batterie(thumb, dll):
    alea = Random(0x0081BAC4)
    ptr = c.c_void_p
    recevoir = (c.c_uint16, c.POINTER(c.c_uint32), c.POINTER(ptr))
    batterie = interface(dll, "lire_batterie", None, ptr, *recevoir, Allocation, JournalNombre,
                         ConstructionTexte, JournalTexte, InspectionTexte)
    metadonnees = interface(dll, "lire_metadonnees", None, ptr, ptr, *recevoir,
                            ConstructionTexte, JournalTexte, InspectionTexte,
                            c.POINTER(c.c_uint8), c.POINTER(c.c_uint8))
    indices_batterie = (1, 2, 3, 4, 5, 7, 8, 10, 11, 12, 0, 9, 13, 0xFFFF)
    indices_metadonnees = (1, 2, 3, 4, 5, 7, 8, 0, 6, 9, 0xFFFF)
    spec = ((0x0081BAC4, batterie, indices_batterie), (0x0081BF86, metadonnees, indices_metadonnees))
    nombres = {}
    thumb.texte_actif = False

    for adresse, lire, indices in spec:
        compte = 0
        for i, indice, reussir in product(range(256), indices, (False, True)):
            initial = alea.randbytes(16)
            statut, sortie = unpack("<2I", initial[4:12])
            statut_c, sortie_c = c.c_uint32(statut), c.c_void_p(sortie)
            bloc = bytearray(alea.randbytes(0x100))
            cache = bytearray(alea.randbytes(0x110))
            bloc[0:16] = b"V.0.\x00FICTIF\x00\x00\x00\x00\x00"
            for debut, fin in ((0xB4, 0xBA), (0xBB, 0xCD), (0xCE, 0xD2), (0xD6, 0xEA)):
                cache[debut:fin] = bytes(alea.choice(b"0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ")
                                         for _ in range(fin - debut))
                if i % 4 == 0:
                    cache[debut + i % (fin - debut)] = 0
            cache[0x38] = i
            cache[0x39] = 255 - i
            if i % 3 == 0:
                pack_into("<3H", cache, 0x5A, 2025, 0, 999)
                cache[0x60:0x64] = b"\x00\x89\xAF\xFF"

            initial_temoin = alea.randbytes(8)
            initial_bloc = alea.randbytes(8)
            temoin_lecture = c.c_uint8(initial_temoin[2])
            temoin_bloc = c.c_uint8(initial_bloc[0])
            memoire = c.create_string_buffer(bytes(cache), len(cache))
            banc = CasCache(thumb, alea, reussir)
            thumb.cpu.mem_write(CACHE, bytes(cache))
            thumb.cpu.mem_write(BLOC_VERSION, bytes(bloc))
            thumb.cpu.mem_write(DEMANDE, initial[:2] + pack("<H", indice) + initial[4:])
            thumb.cpu.mem_write(TEMOIN, initial_temoin)
            thumb.cpu.mem_write(TEMOIN_BLOC, initial_bloc)
            demande = (indice, c.byref(statut_c), c.byref(sortie_c))
            texte = (banc.construire_texte, banc.journal_texte, banc.inspecter_texte)
            if lire is batterie:
                lire(memoire, *demande, banc.allouer, banc.journal_nombre, *texte)
            else:
                lire(memoire, bytes(bloc), *demande, *texte, c.byref(temoin_lecture), c.byref(temoin_bloc))
            thumb.run(adresse, DEMANDE)
            banc.comparer()
            attendu = (initial[:2] + pack("<H", indice)
                       + pack("<2I", statut_c.value, banc.pointeur_emule(sortie_c.value)) + initial[12:])
            contexte = (hex(adresse), indice, i, reussir)
            assert bytes(thumb.cpu.mem_read(DEMANDE, len(initial))) == attendu, contexte
            assert bytes(thumb.cpu.mem_read(CACHE, len(cache))) == bytes(memoire), contexte
            assert bytes(thumb.cpu.mem_read(BLOC_VERSION, len(bloc))) == bytes(bloc), contexte
            assert bytes(thumb.cpu.mem_read(TEMOIN, 8)) == (
                initial_temoin[:2] + bytes([temoin_lecture.value]) + initial_temoin[3:]), contexte
            assert bytes(thumb.cpu.mem_read(TEMOIN_BLOC, 8)) == (
                bytes([temoin_bloc.value]) + initial_bloc[1:]), contexte
            compte += 1
        nombres[adresse] = compte
    return nombres


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    source = Path(__file__).resolve().parents[1] / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin"
    thumb = AppPatchCache(extract_app_patch(source.read_bytes()))
    cas = (verifier_construction(thumb, dll) | verifier_lectures(thumb, dll)
           | verifier_lectures_batterie(thumb, dll))
    for adresse, total in cas.items():
        print(f"0x{adresse:08X} : {total} cas concordants")
    print("Total", sum(cas.values()))


if __name__ == "__main__":
    main()
