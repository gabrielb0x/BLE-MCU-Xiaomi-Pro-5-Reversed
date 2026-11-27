"""Comparer les utilitaires RomPatch Thumb au pseudo-C compilé."""

import argparse
import ctypes as c
from hashlib import sha256
from pathlib import Path
import random
from struct import pack, unpack

from unicorn import Uc, UC_ARCH_ARM, UC_MODE_MCLASS, UC_MODE_THUMB
from unicorn.arm_const import UC_ARM_REG_D0, UC_ARM_REG_FPEXC
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_SP
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3
from unicorn.arm_const import UC_ARM_REG_C1_C0_2, UC_CPU_ARM_CORTEX_A9


SECONDE_BASE = 0x00217DCC
RETOUR = 0x002F0000
DONNEES = 0x00200000
PILE = DONNEES + 0xFFF0
REPLI = 0x00206320
MASQUE_LOCAL = 0x00206848
FILE_LOCALE = 0x0020685C
MASQUE_INDEXE = 0x00201C50
FILE_INDEXEE = 0x00201C54
MOT = c.c_uint32


class File(c.Structure):
    _fields_ = [
        ("mots", c.POINTER(MOT)),
        ("capacite", c.c_uint8),
        ("lecture", c.c_uint8),
        ("ecriture", c.c_uint8),
        ("nombre", c.c_uint8),
    ]


class RomPatchThumb:
    def __init__(self, source, avec_vfp=False):
        self.vm = Uc(UC_ARCH_ARM, UC_MODE_THUMB | (0 if avec_vfp else UC_MODE_MCLASS))
        if avec_vfp:
            self.vm.ctl_set_cpu_model(UC_CPU_ARM_CORTEX_A9)
            self.vm.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
            self.vm.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
        self.vm.mem_map(0x2000, 0x1000)
        self.vm.mem_write(0x2B04, source[0x2B04:0x2B0E])
        self.vm.mem_map(0x00217000, 0x5000)
        self.vm.mem_write(SECONDE_BASE, source[0x5DC8:0x9FF4])
        self.vm.mem_map(DONNEES, 0x10000)
        self.vm.mem_map(RETOUR, 0x1000)

    def executer(self, adresse, *arguments):
        for reg, valeur in zip(
            (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3), arguments
        ):
            self.vm.reg_write(reg, valeur & 0xFFFFFFFF)
        self.vm.reg_write(UC_ARM_REG_SP, PILE)
        self.vm.reg_write(UC_ARM_REG_LR, RETOUR | 1)
        self.vm.emu_start(adresse | 1, RETOUR, count=4096)
        assert self.vm.reg_read(UC_ARM_REG_PC) == RETOUR
        return self.vm.reg_read(UC_ARM_REG_R0)


def interface(dll, nom, resultat, *arguments):
    fn = getattr(dll, "rompatch_" + nom)
    fn.restype = resultat
    fn.argtypes = arguments
    return fn


def verifier_phase(thumb, dll, rng):
    phase = interface(dll, "phase", c.c_uint16, MOT, MOT, MOT)
    phase_quotient = interface(dll, "phase_avec_quotient", c.c_uint16, MOT, MOT, MOT, MOT)
    periode = 1 << 27
    demi = periode // 2
    horloges = (0, 1, 65535, 65536, demi - 1, demi, demi + 1, periode - 1, 0xFFFFFFFF)
    delais = (0, 1, 2, 17, 65535, 65536, demi + 1, periode, 0xFFFFFFFF)
    paires = [(a, b, p) for a in horloges for b in horloges for p in delais]
    paires.extend((rng.getrandbits(32), rng.getrandbits(32), rng.getrandbits(16))
                  for _ in range(4096))
    for instant, reference, intervalle in paires:
        attendu = phase(instant, intervalle, reference)
        for adresse in (0x0021ABB4, 0x00002B04):
            assert thumb.executer(adresse, instant, intervalle, reference) == attendu
        quotient = rng.getrandbits(32)
        assert thumb.executer(0x0021ABBA, quotient, intervalle, reference, instant) == (
            phase_quotient(quotient, intervalle, reference, instant)
        )
    return len(paires)


def verifier_copie(thumb, dll):
    pointeur = c.POINTER(c.c_uint8)
    copier = interface(dll, "copier_octets", None, pointeur, pointeur, c.c_int32)
    total = 0
    for source, destination in ((32, 64), (16, 17), (25, 24), (12, 12), (0, 239)):
        for longueur in (-1, 0, 1, 2, 7, 16, 17):
            initial = bytes(range(256))
            donnees = (c.c_uint8 * 256).from_buffer_copy(initial)
            dst = c.cast(c.byref(donnees, destination), pointeur)
            src = c.cast(c.byref(donnees, source), pointeur)
            copier(dst, src, longueur)
            thumb.vm.mem_write(DONNEES, initial)
            thumb.executer(0x0021874C, DONNEES + destination, DONNEES + source, longueur)
            assert bytes(donnees) == bytes(thumb.vm.mem_read(DONNEES, 256))
            total += 1
    return total


def verifier_files(thumb, dll, rng):
    file_ptr = c.POINTER(File)
    masque_ptr = c.POINTER(MOT)
    ajouter = interface(dll, "ajouter_evenement", None, file_ptr, masque_ptr, MOT)
    retirer = interface(dll, "retirer_evenement", MOT, file_ptr, masque_ptr, MOT)
    vide = interface(dll, "file_vide", c.c_bool, file_ptr)
    lire = interface(dll, "lire_tete", MOT, file_ptr)
    identifiants = (0, 1, 2, 6, 16, 31, 32, 63, 127, 128, 255)
    quantites = [0, 0, 0, 0, 0]
    for capacite in (0, 1, 2, 7, 31, 255):
        mots = (MOT * max(1, capacite))(*[rng.getrandbits(32) for _ in range(max(1, capacite))])
        file = File(mots, capacite, 0, 0, 0)
        masque = MOT(0)
        donnees_indexees = DONNEES + 1024
        origines = ((FILE_LOCALE, MASQUE_LOCAL, DONNEES),
                    (FILE_INDEXEE, MASQUE_INDEXE, donnees_indexees))
        for adresse_file, adresse_masque, donnees in origines:
            thumb.vm.mem_write(adresse_masque, pack("<I", 0))
            thumb.vm.mem_write(adresse_file, pack("<IBBBB", donnees, capacite, 0, 0, 0))
            thumb.vm.mem_write(donnees, bytes(mots))
        for _ in range(740):
            mot = (rng.getrandbits(24) << 8) | rng.choice(identifiants)
            retrait = rng.randrange(3) == 0
            if retrait:
                thumb.vm.mem_write(REPLI, pack("<I", mot))
                assert thumb.executer(0x002191EA) == retirer(c.byref(file), c.byref(masque), mot)
                quantites[2] += 1
            else:
                ajouter(c.byref(file), c.byref(masque), mot)
                thumb.executer(0x00218EEA, mot)
                quantites[1] += 1
            etat = bytes((file.capacite, file.lecture, file.ecriture, file.nombre))
            assert thumb.vm.mem_read(FILE_LOCALE, 8) == pack("<I", DONNEES) + etat
            assert unpack("<I", thumb.vm.mem_read(MASQUE_LOCAL, 4))[0] == masque.value
            assert thumb.vm.mem_read(DONNEES, c.sizeof(mots)) == bytes(mots)
            assert thumb.executer(0x0021B360) == vide(c.byref(file))
            quantites[3] += 1
            if file.nombre:
                assert thumb.executer(0x0021B370) == lire(c.byref(file))
                quantites[4] += 1
            if not retrait:
                thumb.executer(0x002187AC, 0, mot)
                assert thumb.vm.mem_read(FILE_INDEXEE, 8) == pack("<I", donnees_indexees) + etat
                assert unpack("<I", thumb.vm.mem_read(MASQUE_INDEXE, 4))[0] == masque.value
                assert thumb.vm.mem_read(donnees_indexees, c.sizeof(mots)) == bytes(mots)
                quantites[0] += 1
            else:
                # Le consommateur établi est celui de la file locale.
                thumb.vm.mem_write(FILE_INDEXEE + 4, etat)
                thumb.vm.mem_write(MASQUE_INDEXE, pack("<I", masque.value))
    return quantites


def verifier_selection(thumb, dll, rng):
    fn = interface(dll, "indice_candidat", c.c_uint8, c.c_float, c.POINTER(c.c_float), c.c_int32)
    bordures = (float("nan"), float("inf"), -float("inf"), 0.0, -0.0, 1e-30, 100.0, -100.0)
    cas = [(valeur, liste, len(liste)) for valeur in bordures
           for liste in ([], [100.0, -100.0], [float("nan"), 0.0], [1.0, -1.0], [500.0])]
    cas.append((70.0, [71.0], -1))
    for n in (4, 8, 16, 127):
        for _ in range(256):
            tab = [rng.uniform(-120, 120) for _ in range(n)]
            cas.append((rng.uniform(-150, 150), tab, n))
    for valeur, initial, n in cas:
        candidats = (c.c_float * len(initial))(*initial)
        if initial:
            thumb.vm.mem_write(DONNEES, bytes(candidats))
        thumb.vm.reg_write(UC_ARM_REG_D0, unpack("<I", pack("<f", valeur))[0])
        assert thumb.executer(0x0021BBAE, DONNEES, n) == fn(valeur, candidats, n)
    return len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("modele", type=Path, help="Bibliothèque compilée de pseudo-source-rompatch-utilitaires.c")
    dll = c.CDLL(str(parser.parse_args().modele.resolve()))
    nom = "xiaomi.scooter.5pro-ble-2.7.0_0015.bin"
    source = (Path(__file__).resolve().parents[1] / nom).read_bytes()
    assert sha256(source).hexdigest() == "061d34cac06fb31d93ff8f47650cd09d61fa46e7a883b35c23f35cabff1e6df7"
    thumb = RomPatchThumb(source)
    rng = random.Random(2909)
    print("Phase, cas concordants par entrée", verifier_phase(thumb, dll, rng))
    print("Copie, cas concordants", verifier_copie(thumb, dll))
    print("Files, cas concordants par fonction", verifier_files(thumb, dll, rng))
    print("Sélection flottante, cas concordants", verifier_selection(RomPatchThumb(source, True), dll, rng))


if __name__ == "__main__":
    main()
