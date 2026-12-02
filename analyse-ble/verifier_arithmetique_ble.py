"""Comparer les résultats binary64 de l'AppPatch au modèle C compilé."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
import random
from struct import pack, unpack

from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB
from unicorn.arm_const import UC_ARM_REG_C1_C0_2, UC_ARM_REG_FPEXC, UC_ARM_REG_FPSCR
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_SP
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3
from unicorn.arm_const import UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6
from unicorn.arm_const import UC_CPU_ARM_CORTEX_A15

from extraire_apppatch import extract_app_patch


BASE = 0x0080E000
PILE = 0x0021FFF0
RETOUR = 0x002F0000
MASQUE32 = 0xFFFFFFFF


class AppPatchNumerique:
    """Exécution des seules routines arithmétiques avec une pile synthétique."""

    def __init__(self, image):
        self.cpu = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
        self.cpu.ctl_set_cpu_model(UC_CPU_ARM_CORTEX_A15)
        self.cpu.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
        self.cpu.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
        self.cpu.mem_map(BASE, (len(image) + 4095) & ~4095)
        self.cpu.mem_map(PILE & ~4095, 0x1000)
        self.cpu.mem_map(RETOUR, 0x1000)
        self.cpu.mem_write(BASE, image)

    def executer(self, adresse, resultat64, *mots):
        return self.executer_etat(adresse, resultat64, 0, *mots)[0]

    def executer_etat(self, adresse, resultat64, fpscr, *mots):
        for registre, mot in zip((UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3),
                                 mots, strict=True):
            self.cpu.reg_write(registre, mot & MASQUE32)
        self.cpu.reg_write(UC_ARM_REG_LR, RETOUR | 1)
        self.cpu.reg_write(UC_ARM_REG_SP, PILE)
        self.cpu.reg_write(UC_ARM_REG_FPSCR, fpscr)
        initial = self.cpu.reg_read(UC_ARM_REG_FPSCR)
        self.cpu.emu_start(adresse | 1, RETOUR, count=8192)
        assert self.cpu.reg_read(UC_ARM_REG_PC) == RETOUR, hex(adresse)
        bas = self.cpu.reg_read(UC_ARM_REG_R0)
        resultat = bas | (self.cpu.reg_read(UC_ARM_REG_R1) << 32) if resultat64 else bas
        return resultat, initial, self.cpu.reg_read(UC_ARM_REG_FPSCR)


def bits64(valeur):
    return unpack("<Q", pack("<d", valeur))[0]


def valeur32(bits):
    return unpack("<f", pack("<I", bits))[0]


def mots_arm(argument, type_argument):
    if type_argument == c.c_uint64:
        return argument & MASQUE32, argument >> 32
    return (argument,)


def comparer(thumb, bibliotheque, adresse, nom, retour, types, cas):
    fn = getattr(bibliotheque, "ble_" + nom)
    fn.restype = retour
    fn.argtypes = types
    for arguments in cas:
        mots = tuple(mot for arg, type_arg in zip(arguments, types, strict=True)
                     for mot in mots_arm(arg, type_arg))
        mots += (0,) * (4 - len(mots))
        natif = thumb.executer(adresse, retour == c.c_uint64, *mots)
        modele = fn(*arguments)
        assert natif == modele, (hex(adresse), tuple(map(hex, arguments)), hex(natif), hex(modele))
    return len(cas)


def verifier(thumb, dll):
    rng = random.Random(0x83542C)
    un32 = (c.c_uint32,)
    un64 = (c.c_uint64,)
    deux64 = (c.c_uint64, c.c_uint64)
    entier = {0, MASQUE32}
    for bit in range(32):
        entier.update(v & MASQUE32 for v in ((1 << bit) - 1, 1 << bit, (1 << bit) + 1,
                                              -(1 << bit) - 1, -(1 << bit), -(1 << bit) + 1))
    entier.update(rng.getrandbits(32) for _ in range(8192))
    motifs32 = [(v,) for v in sorted(entier)]

    bases32 = (0x00000000, 0x80000000, 1, 0x80000001, 0x007fffff, 0x00800000,
               0x3f800000, 0xbf800000, 0x7f7fffff, 0x7f800000, 0xff800000,
               0x7f800001, 0x7fc01123, 0xffc00000, 0xff800001, 0x7ffffffe)
    flottants32 = [(v,) for v in bases32]
    flottants32 += [(rng.getrandbits(32),) for _ in range(24576)]

    limites64 = [
        0, 0x8000000000000000, 1, 0x8000000000000001,
        0x000fffffffffffff, 0x0010000000000000, 0x7fefffffffffffff,
        0x7ff0000000000000, 0xfff0000000000000, 0x7ff0000000000001,
        0x7ff80000000000ff, 0xfff0000040000000, 0xfff8000000000100,
        *(bits64(v) for v in (1.0, -1.0, 1.5, -1.5, 2**32, 2**32-0.5, 2**32-1,
                               2**31, 2**31-1, 2**31+1, float(2**33), 1e-40)),
    ]
    flottants64 = [(v,) for v in limites64]
    flottants64 += [(rng.getrandbits(64),) for _ in range(24576)]
    for v in (0, 1, 0x007ffffe, 0x007fffff, 0x00800000, 0x3f7fffff, 0x3f800000,
              0x7f7ffffd, *(rng.randrange(0x7f7ffffe) for _ in range(2048))):
        milieu = bits64((valeur32(v) + valeur32(v + 1)) / 2)
        for voisin in (milieu - 1, milieu, milieu + 1):
            flottants64.append((voisin,))
            flottants64.append((voisin | 0x8000000000000000,))

    paires64 = list(product(limites64, repeat=2))
    paires64 += [(rng.getrandbits(64), rng.getrandbits(64)) for _ in range(24576)]
    for _ in range(8192):
        exposant = rng.randrange(2047) << 52
        a = exposant | rng.getrandbits(52)
        b = exposant | rng.getrandbits(52) | 0x8000000000000000
        paires64.append((a, b))

    entrees = (
        (0x008353E4, "i32_vers_binary64", c.c_uint64, (c.c_int32,), motifs32),
        (0x0083542C, "u32_vers_binary64", c.c_uint64, un32, motifs32),
        (0x00835308, "binary64_vers_u32", c.c_uint32, un64, flottants64),
        (0x00834DF8, "binary64_vers_binary32", c.c_uint32, un64, flottants64),
        (0x00835D98, "binary32_vers_binary64", c.c_uint64, un32, flottants32),
        (0x008350BC, "addition_binary64", c.c_uint64, deux64, paires64),
        (0x00835794, "soustraction_binary64", c.c_uint64, deux64, paires64),
        (0x00835454, "produit_binary64", c.c_uint64, deux64, paires64),
    )
    return {f"0x{adresse:08X}": comparer(thumb, dll, adresse, nom, retour, types, cas)
            for adresse, nom, retour, types, cas in entrees}


def verifier_significande(thumb, dll):
    adresse = 0x00835412
    fonction = dll.ble_compacter_significande64
    fonction.restype = c.c_uint64
    fonction.argtypes = (c.c_uint32, c.c_uint32)
    rng = random.Random(adresse)
    bordures = {0, MASQUE32}
    for bit in range(32):
        bordures.update(((1 << bit) - 1, 1 << bit, (1 << bit) + 1))
    cas = list(product(sorted(bordures), (0, 0x36B00000, 0x40000000,
                                         0xB6B00000, 0xC0000000, MASQUE32)))
    cas.extend((rng.getrandbits(32), rng.getrandbits(32)) for _ in range(16384))
    for significande, biais in cas:
        fpscr = (rng.randrange(16) << 22) | (rng.getrandbits(5))
        natif, avant, apres = thumb.executer_etat(adresse, True, fpscr,
                                                  rng.getrandbits(32), significande,
                                                  rng.getrandbits(32), biais)
        modele = fonction(significande, biais)
        assert (natif, apres) == (modele, avant), (
            hex(significande), hex(biais), hex(natif), hex(modele), hex(avant), hex(apres)
        )
    return len(cas)


def verifier_fpscr(thumb, dll):
    rng = random.Random(0x836054)
    zones = (
        0.0, 0.5, 1.0, 1.0 + 2**-24, 2**31, 2**32, 2**-1000,
        2**-150, 2**-149, 2**-126, 2.0**128,
        (2.0 - 2**-23) * 2**127, (2.0 - 2**-24) * 2**127,
    )
    bordures64 = {
        0, 1, 0x000FFFFFFFFFFFFF, 0x0010000000000000, 0x7FEFFFFFFFFFFFFF,
        0x7FF0000000000000, 0x7FF0000000000001, 0x7FF8123456789ABC,
    }
    for valeur in zones:
        motif = bits64(valeur)
        bordures64.update(motif + voisin for voisin in (-2, -1, 0, 1, 2) if motif + voisin >= 0)
    motifs64 = sorted(bordures64 | {v | 1 << 63 for v in bordures64})
    motifs64.extend(rng.getrandbits(64) for _ in range(4096))
    motifs64.extend((e << 52) | rng.getrandbits(52)
                    for e in (0, 1, 872, 873, 874, 895, 896, 897, 898, 1022, 1023, 1054, 1055, 1150, 1151)
                    for _ in range(64))
    motifs32 = [
        0, 1, 0x80000000, 0x80000001, 0x007FFFFF, 0x00800000, 0x7F7FFFFF, 0x7F800000,
        0x7F800001, 0x7FFFFFFF, 0xFF800000, 0xFFC12345,
        *(rng.getrandbits(32) for _ in range(2048)),
    ]
    # Tous les choix de l'arrondi, FZ, DN, avec un indicateur antérieur variable.
    modes = tuple(n << 22 for n in range(16))
    resultats = {}
    for entree, nom, type_entree, type_retour, motifs in (
        (0x834DF8, "binary64_vers_binary32_etat", c.c_uint64, c.c_uint32, motifs64),
        (0x835308, "binary64_vers_u32_etat", c.c_uint64, c.c_uint32, motifs64),
        (0x835D98, "binary32_vers_binary64_etat", c.c_uint32, c.c_uint64, motifs32),
    ):
        fn = getattr(dll, "ble_" + nom)
        fn.argtypes = (type_entree, c.POINTER(c.c_uint32))
        fn.restype = type_retour
        for mode, motif in product(modes, motifs):
            entree_registres = mots_arm(motif, type_entree)
            entree_registres += (0,) * (4 - len(entree_registres))
            fpscr = mode | rng.choice((0, 2, 8, 0x80, 0xF0000010))
            natif, initial, final = thumb.executer_etat(entree, type_retour == c.c_uint64,
                                                        fpscr, *entree_registres)
            etat = c.c_uint32(initial)
            resultat = fn(motif, c.byref(etat))
            assert (natif, final) == (resultat, etat.value), (
                hex(entree), hex(motif), hex(initial), hex(natif), hex(final), hex(resultat), hex(etat.value)
            )
        resultats[entree] = len(modes) * len(motifs)

    initialiser = dll.ble_initialiser_fpscr
    initialiser.argtypes = (c.POINTER(c.c_uint32),)
    initialiser.restype = c.c_uint32
    modifier = dll.ble_modifier_fpscr
    modifier.argtypes = (c.c_uint32, c.c_uint32, c.POINTER(c.c_uint32))
    modifier.restype = c.c_uint32
    for _ in range(2048):
        avant, masque, inversion = (rng.getrandbits(32) for _ in range(3))
        natif, initial, final = thumb.executer_etat(0x836054, False, avant, masque, inversion, 0, 0)
        etat = c.c_uint32(initial)
        precedent = modifier(masque, inversion, c.byref(etat))
        # VMRS renvoie les seuls bits implémentés par le coeur émulé.
        thumb.cpu.reg_write(UC_ARM_REG_FPSCR, etat.value)
        assert natif == precedent and final == thumb.cpu.reg_read(UC_ARM_REG_FPSCR)
        natif, initial, final = thumb.executer_etat(0x835F04, False, avant, 123, masque, 0, 0)
        etat = c.c_uint32(initial)
        assert natif == initialiser(c.byref(etat)) and final == etat.value
    resultats[0x836054] = resultats[0x835F04] = 2048

    for entree, nom, retour in ((0x835F0E, "ble_infini_binary32", c.c_uint32),
                                (0x835786, "ble_infini_binary64", c.c_uint64)):
        fn = getattr(dll, nom)
        fn.argtypes, fn.restype = (c.c_uint32,), retour
        for motif in motifs32:
            args = (0xA5A5A5A5, motif, 0, 0) if retour == c.c_uint64 else (motif, 0, 0, 0)
            natif, initial, final = thumb.executer_etat(entree, retour == c.c_uint64, 0xC00010, *args)
            assert natif == fn(motif) and initial == final
        resultats[entree] = len(motifs32)

    decomposer = dll.ble_decomposer_binary64
    decomposer.argtypes = (c.c_uint64, c.POINTER(c.c_int32))
    decomposer.restype = c.c_uint64
    paire = dll.ble_decomposer_paire_binary64
    paire.argtypes = (c.c_uint64, c.c_uint64, c.POINTER(c.c_uint64), c.POINTER(c.c_int32))
    paire.restype = c.c_uint32
    exposant = c.c_int32()
    exposants = (c.c_int32 * 2)()
    significandes = (c.c_uint64 * 2)()
    motifs = [
        *motifs64,
        *(v | signe for bit in range(52) for v in ((1 << bit) - 1, 1 << bit, (1 << bit) + 1)
          for signe in (0, 1 << 63)),
    ]
    for a, b in zip(motifs, reversed(motifs), strict=True):
        mots = mots_arm(a, c.c_uint64) + mots_arm(b, c.c_uint64)
        natif, initial, final = thumb.executer_etat(0x835780, True, 0x01000010, *mots)
        assert natif == decomposer(a, c.byref(exposant))
        assert thumb.cpu.reg_read(UC_ARM_REG_R4) == exposant.value & MASQUE32
        assert thumb.cpu.reg_read(UC_ARM_REG_R6) == (a >> 63) << 31 and initial == final
        natif, initial, final = thumb.executer_etat(0x835716, True, 0x01000010, *mots)
        signe = paire(a, b, significandes, exposants)
        autre = thumb.cpu.reg_read(UC_ARM_REG_R2) | (thumb.cpu.reg_read(UC_ARM_REG_R3) << 32)
        assert (natif, autre) == tuple(significandes)
        assert tuple(thumb.cpu.reg_read(r) for r in (UC_ARM_REG_R4, UC_ARM_REG_R5)) == tuple(
            valeur & MASQUE32 for valeur in exposants
        )
        assert thumb.cpu.reg_read(UC_ARM_REG_R6) == signe and initial == final
    resultats[0x835780] = resultats[0x835716] = len(motifs)
    return resultats


def verifier_operations_fpscr(thumb, dll):
    rng = random.Random(0x835454)
    signe = 1 << 63
    limites = (0, 1, 2, (1 << 51) - 1, 1 << 51, (1 << 52) - 1, 1 << 52, (1 << 52) + 1,
               0x3C90000000000000, 0x3FDFFFFFFFFFFFFF, 0x3FE0000000000000, 0x3FEFFFFFFFFFFFFF,
               0x3FF0000000000000, 0x3FF0000000000001, 0x4000000000000000,
               0x7FEFFFFFFFFFFFFE, 0x7FEFFFFFFFFFFFFF, 0x7FF0000000000000, 0x7FF0000000000001,
               0x7FF8000000000000, 0x7FFF123456789ABC)
    signes = (*limites, *(v | signe for v in limites))
    paires = list(product(signes, repeat=2))
    paires.extend((rng.getrandbits(64), rng.getrandbits(64)) for _ in range(4096))
    # Exposants proches pour les annulations et les retenues, lointains pour l'arrondi.
    for _ in range(2048):
        exposant = rng.randrange(2047)
        autre = max(0, min(2046, exposant + rng.choice((-54, -53, -52, -1, 0, 1, 52, 53, 54))))
        paires.append(((exposant << 52) | (rng.getrandbits(1) << 63) | rng.getrandbits(52),
                       (autre << 52) | (rng.getrandbits(1) << 63) | rng.getrandbits(52)))
    # Produits autour de la sous-normalité et du dépassement.
    for somme in (970, 971, 972, 1022, 1023, 1024, 1025, 3068, 3069, 3070, 3071):
        for _ in range(64):
            premier = rng.randint(max(0, somme - 2046), min(2046, somme))
            second = somme - premier
            paires.append(((premier << 52) | (rng.getrandbits(1) << 63) | rng.getrandbits(52),
                           (second << 52) | (rng.getrandbits(1) << 63) | rng.getrandbits(52)))

    entier = c.c_uint64
    modes = tuple(v << 22 for v in range(16))
    resultats = {}
    for adresse, operation in ((0x8350BC, "addition"), (0x835794, "soustraction"), (0x835454, "produit")):
        fn = getattr(dll, f"ble_{operation}_binary64_etat")
        fn.argtypes = (entier, entier, c.POINTER(c.c_uint32))
        fn.restype = entier
        for mode, (a, b) in product(modes, paires):
            fpscr = mode | rng.choice((0, 1, 2, 8, 16, 0x80, 0xF0000000))
            mots = mots_arm(a, entier) + mots_arm(b, entier)
            natif, avant, apres = thumb.executer_etat(adresse, True, fpscr, *mots)
            etat = c.c_uint32(avant)
            attendu = fn(a, b, c.byref(etat))
            assert (natif, apres) == (attendu, etat.value), (
                hex(adresse), hex(a), hex(b), hex(avant), hex(natif), hex(apres), hex(attendu), hex(etat.value)
            )
        resultats[adresse] = len(paires) * len(modes)
    return resultats


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("modele", type=Path, help="Bibliothèque de pseudo-source-ble-arithmetique.c")
    dll = c.CDLL(str(parser.parse_args().modele.resolve()))
    fichier = Path(__file__).resolve().parents[1] / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin"
    thumb = AppPatchNumerique(extract_app_patch(fichier.read_bytes()))
    resultats = verifier(thumb, dll)
    for adresse, cas in resultats.items():
        print(f"{adresse} {cas} comparaisons exactes")
    print(f"Total {sum(resultats.values())} comparaisons exactes")
    print(f"0x00835412 · significande et FPSCR · {verifier_significande(thumb, dll)} comparaisons exactes")
    etat = verifier_fpscr(thumb, dll)
    for adresse, cas in etat.items():
        print(f"{adresse:#010x} · résultat et FPSCR · {cas} comparaisons exactes")
    print(f"Total FPSCR {sum(etat.values())} comparaisons exactes")
    operations = verifier_operations_fpscr(thumb, dll)
    for adresse, cas in operations.items():
        print(f"{adresse:#010x} · opération et FPSCR · {cas} comparaisons exactes")
    print(f"Total opérations avec FPSCR {sum(operations.values())} comparaisons exactes")


if __name__ == "__main__":
    main()
