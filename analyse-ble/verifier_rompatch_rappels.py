"""Comparer les rappels du premier RomPatch et leur modèle C hors matériel."""

import argparse
import ctypes as c
from hashlib import sha256
from pathlib import Path
from random import Random
from struct import pack, unpack

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1
from unicorn.arm_const import UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_SP

from verifier_rompatch_utilitaires import RomPatchThumb, interface


CONTEXTE = 0x00206958
RESULTATS = 0x00201E10
COMPTEUR = 0x00200D30
RAPPEL = 0x00100000
SOURCE_A = 0x0020AA00
SOURCE_B = 0x0020AB00


class Donnees(c.Structure):
    _fields_ = [("drapeaux", c.c_uint8), ("drapeaux_paires", c.c_uint8), ("octet", c.c_uint8),
                ("paires", c.c_uint8 * 3)]


class Etat(c.Structure):
    _fields_ = [("source", c.POINTER(Donnees)), ("resultats", c.POINTER(c.c_uint8)),
                ("compteur", c.POINTER(c.c_uint16))]


OBSERVER = c.CFUNCTYPE(None, c.c_void_p, c.c_int, c.c_uint16)

MOT_AUXILIAIRE = 0x00201E14
RESULTAT_PREMIER = 0x00200164 + 0x345
RESULTAT_SECOND = 0x00200164 + 0x362


class SourceDeuxOctets(c.Structure):
    _fields_ = [(nom, c.c_uint8) for nom in ("drapeaux", "premier", "second")]


class EtatDeuxOctets(c.Structure):
    _fields_ = [("source", c.POINTER(SourceDeuxOctets)), ("auxiliaire", c.c_uint32),
                ("premier", c.c_uint8), ("second", c.c_uint8)]


OBSERVER_DEUX = c.CFUNCTYPE(None, c.c_void_p, c.c_uint, c.c_uint8, c.c_uint8)


class RappelsThumb(RomPatchThumb):
    def __init__(self, image):
        super().__init__(image)
        self.vm.mem_map(0, 0x2000)
        self.vm.mem_map(RAPPEL, 0x1000)
        self.vm.mem_write(0x400, image[0x400:0x2FC8])
        self.vm.mem_write(0x002005C4, pack("<I", RAPPEL | 1))
        self.actions = {0x2D66: 0, 0x2D70: 1, 0x2D7A: 2, 0x2DA2: 3, 0x2DAC: 4, 0x2DB6: 8}
        for adresse in (*self.actions, 0x2A50, RAPPEL):
            self.vm.hook_add(UC_HOOK_CODE, self.intercepter, begin=adresse, end=adresse)

    def intercepter(self, cpu, adresse, taille, donnees):
        valeur = 0
        if adresse == 0x2A50:
            action = 9 if cpu.reg_read(UC_ARM_REG_R1) == 0x1394 else 5
        elif adresse == RAPPEL:
            selecteur = cpu.reg_read(UC_ARM_REG_R1)
            assert cpu.reg_read(UC_ARM_REG_R0) == 3 and selecteur in (0x62, 0x63)
            action = 6 + selecteur - 0x62
            valeur = cpu.reg_read(UC_ARM_REG_R3)
        else:
            action = self.actions[adresse]
        self.trace.append((action, valeur))
        if action == self.mutation:
            self.vm.mem_write(CONTEXTE + 4, pack("<I", SOURCE_B))
            self.vm.mem_write(COMPTEUR, pack("<H", self.compteur_apres_rappel))
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))


class DeuxOctetsThumb(RomPatchThumb):
    def __init__(self, source):
        super().__init__(source)
        self.vm.mem_map(0, 0x2000)
        self.vm.mem_write(0x400, source[0x400:0x2FC8])
        for adresse in (0x2D52, 0x2D5C, 0x2A50):
            self.vm.hook_add(UC_HOOK_CODE, self.intercepter, begin=adresse, end=adresse)

    def intercepter(self, cpu, adresse, taille, donnees):
        if adresse == 0x2A50:
            assert tuple(cpu.reg_read(r) for r in (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2)) == (
                0x21600003, 0x432, 2
            )
            a = cpu.reg_read(UC_ARM_REG_R3)
            (b,) = unpack("<I", cpu.mem_read(cpu.reg_read(UC_ARM_REG_SP), 4))
            self.trace.append((2, a, b))
        else:
            etape = int(adresse == 0x2D5C)
            self.trace.append((etape, 0, 0))
            if etape == 0:
                assert cpu.reg_read(UC_ARM_REG_R0) == MOT_AUXILIAIRE
            if etape == self.mutation:
                cpu.mem_write(CONTEXTE + 4, pack("<I", SOURCE_B))
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))


def verifier_deux_octets(thumb, dll):
    comparer = interface(dll, "actualiser_deux_octets", None, c.POINTER(EtatDeuxOctets),
                          OBSERVER_DEUX, c.c_void_p)
    rng = Random(0x1E36)
    for cas in range(2048):
        auxiliaire = rng.getrandbits(32) if cas & 1 else 0
        flag = cas // 8
        a = SourceDeuxOctets(flag, rng.getrandbits(8), rng.getrandbits(8))
        b = SourceDeuxOctets(flag ^ 4, rng.getrandbits(8), rng.getrandbits(8))
        etat = EtatDeuxOctets(c.pointer(a), auxiliaire, rng.getrandbits(8), rng.getrandbits(8))
        for adresse, source in ((SOURCE_A, a), (SOURCE_B, b)):
            thumb.vm.mem_write(adresse + 1, bytes([source.drapeaux]))
            thumb.vm.mem_write(adresse + 5, bytes([source.premier, source.second]))
        thumb.vm.mem_write(CONTEXTE + 4, pack("<I", SOURCE_A))
        thumb.vm.mem_write(MOT_AUXILIAIRE, pack("<I", auxiliaire))
        thumb.vm.mem_write(RESULTAT_PREMIER - 1, bytes([0xA5, etat.premier, 0xB6]))
        thumb.vm.mem_write(RESULTAT_SECOND - 1, bytes([0xC7, etat.second, 0xD8]))
        thumb.trace = []
        thumb.mutation = (-1, 0, 1, 1)[(cas // 2) % 4]
        thumb.executer(0x1E36)
        trace = []

        @OBSERVER_DEUX
        def observer(_, etape, premier, second):
            trace.append((etape, premier, second))
            if etape == thumb.mutation:
                etat.source = c.pointer(b)

        comparer(c.byref(etat), observer, None)
        assert trace == thumb.trace
        assert thumb.vm.mem_read(RESULTAT_PREMIER - 1, 3) == bytes([0xA5, etat.premier, 0xB6])
        assert thumb.vm.mem_read(RESULTAT_SECOND - 1, 3) == bytes([0xC7, etat.second, 0xD8])
    return 2048


def ecrire_source(vm, adresse, source):
    vm.mem_write(adresse + 1, pack("<BB", source.drapeaux, source.drapeaux_paires))
    vm.mem_write(adresse + 5, pack("<B", source.octet))
    vm.mem_write(adresse + 0x50, bytes(source.paires))


def verifier(thumb, modele):
    rng = Random(0x1F4A)
    comptes = {}
    for adresse, nom, resultat in (
        (0x1E74, "actualiser_premier_octet", None),
        (0x1F10, "actualiser_second_octet", None),
        (0x1F4A, "assembler_paires", None),
        (0x196E, "traiter_compteur_impair", c.c_uint),
    ):
        fonction = interface(modele, nom, resultat, c.POINTER(Etat), OBSERVER, c.c_void_p)
        for i in range(2048):
            flags = i % 256
            source_a = Donnees(flags, flags, rng.getrandbits(8), (c.c_uint8 * 3)(*rng.randbytes(3)))
            source_b = Donnees.from_buffer_copy(rng.randbytes(6))
            octets = rng.randbytes(2)
            nombre = (0, 1, 65534, 65535, rng.getrandbits(16))[i % 5]
            sortie = (c.c_uint8 * 2).from_buffer_copy(octets)
            compteur = c.c_uint16(nombre)
            etat = Etat(c.pointer(source_a), sortie, c.pointer(compteur))
            ecrire_source(thumb.vm, SOURCE_A, source_a)
            ecrire_source(thumb.vm, SOURCE_B, source_b)
            thumb.vm.mem_write(CONTEXTE + 4, pack("<I", SOURCE_A))
            thumb.vm.mem_write(RESULTATS, octets)
            thumb.vm.mem_write(COMPTEUR, pack("<H", nombre))
            thumb.mutation = (-1, 0, 1, 3, 9)[i % 5] if adresse != 0x196E else (-1, 9)[i % 2]
            thumb.compteur_apres_rappel = (0, 1, 65534, 65535, rng.getrandbits(16))[(i // 5) % 5]
            thumb.trace = []
            observe = thumb.executer(adresse)
            appels = []

            @OBSERVER
            def observer(_, action, valeur):
                appels.append((action, valeur))
                if action == thumb.mutation:
                    etat.source = c.pointer(source_b)
                    compteur.value = thumb.compteur_apres_rappel

            attendu = fonction(c.byref(etat), observer, None)
            assert resultat is None or observe == attendu
            assert thumb.trace == appels
            assert thumb.vm.mem_read(RESULTATS, 2) == bytes(sortie)
            assert unpack("<H", thumb.vm.mem_read(COMPTEUR, 2)) == (compteur.value,)
        comptes[adresse] = 2048
    return comptes


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    options = parser.parse_args()
    racine = Path(__file__).resolve().parents[1]
    source = (racine / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    assert sha256(source).hexdigest() == "061d34cac06fb31d93ff8f47650cd09d61fa46e7a883b35c23f35cabff1e6df7"
    modele = c.CDLL(str(options.bibliotheque.resolve()))
    compte = verifier(RappelsThumb(source), modele)
    compte[0x1E36] = verifier_deux_octets(DeuxOctetsThumb(source), modele)
    for adresse, total in compte.items():
        print(f"{adresse:#010x} · {total} comparaisons concordantes")
    print(f"{sum(compte.values())} comparaisons")


if __name__ == "__main__":
    main()
