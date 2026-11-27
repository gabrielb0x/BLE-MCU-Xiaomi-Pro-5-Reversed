"""Comparer le C du runtime secondaire au Thumb d'origine, hors matériel."""

import argparse
import ctypes as c
from hashlib import sha256
from pathlib import Path
import random
import shutil
import subprocess
from tempfile import TemporaryDirectory

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import (
    UC_ARM_REG_LR,
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_R3,
    UC_ARM_REG_SP,
)

from verifier_routines import DONNEES, RACINE, RAM, RoutineThumb


class Division32(c.Structure):
    _fields_ = [("quotient", c.c_uint32), ("reste", c.c_uint32)]


class Division64(c.Structure):
    _fields_ = [("quotient", c.c_uint64), ("reste", c.c_uint64)]


def exporter_c(dll, nom, retour, *arguments):
    fonction = getattr(dll, nom)
    fonction.restype = retour
    fonction.argtypes = arguments
    return fonction


def couper_mots(valeur):
    return valeur & 0xFFFFFFFF, valeur >> 32


def lire_couple(cpu, registre_bas, registre_haut):
    return cpu.reg_read(registre_bas) | (cpu.reg_read(registre_haut) << 32)


def verifier_division(routine, dll, rng):
    groupes = (
        (32, "non_signe", 0xE8, 0x114, ()),
        (32, "signe", 0x114, 0x13C, ((0xE8, 0x114),)),
        (64, "non_signe", 0x13C, 0x19C, ((0x800, 0x842),)),
        (64, "signe", 0x19C, 0x1E8, ((0x13C, 0x19C), (0x800, 0x842))),
    )
    total = 0
    for bits, signe, debut, fin, appels in groupes:
        type_valeur = c.c_uint32 if bits == 32 else c.c_uint64
        type_retour = Division32 if bits == 32 else Division64
        modele = exporter_c(dll, f"diviser_{signe}_{bits}", type_retour, type_valeur, type_valeur)
        maxi = (1 << bits) - 1
        bornes = (0, 1, 2, maxi >> 1, (maxi >> 1) + 1, maxi - 1, maxi)
        couples = [(num, den) for num in bornes for den in bornes]
        couples.extend((rng.getrandbits(bits), rng.getrandbits(bits)) for _ in range(128))
        for num, den in couples:
            attendu = modele(num, den)
            if bits == 32:
                quotient = routine.executer(debut, fin, num, den, appels=appels)
                reste = routine.cpu.reg_read(UC_ARM_REG_R1)
            else:
                routine.executer(debut, fin, *couper_mots(num), *couper_mots(den), appels=appels)
                quotient = lire_couple(routine.cpu, UC_ARM_REG_R0, UC_ARM_REG_R1)
                reste = lire_couple(routine.cpu, UC_ARM_REG_R2, UC_ARM_REG_R3)
            assert (quotient, reste) == (attendu.quotient, attendu.reste), (
                debut, num, den, quotient, reste, attendu.quotient, attendu.reste
            )
        total += len(couples)
    return total


def verifier_calculs(routine, dll, rng):
    total = 0
    valeurs = [0, 1, 0x80000000, 0xFFFFFFFF, 0x1000001, 0x1000003, 0x7FFFFFFF]
    valeurs += [rng.getrandbits(32) for _ in range(256)]
    familles = (
        ("compter_zeros_de_tete", 0x82A4, 0x82D2, False, ()),
        ("coder_binary32_depuis_signe_32", 0x728, 0x73E, False, ((0x878, 0x8EA),)),
        ("coder_binary32_depuis_non_signe_32", 0x73E, 0x74C, False, ((0x878, 0x8EA),)),
        ("coder_binary64_depuis_signe_32", 0x74C, 0x774, True,
         ((0x904, 0x9A8), (0x800, 0x842), (0x8EA, 0x904), (0x82A4, 0x82D2))),
        ("coder_binary64_depuis_non_signe_32", 0x774, 0x790, True,
         ((0x904, 0x9A8), (0x800, 0x842), (0x8EA, 0x904), (0x82A4, 0x82D2))),
        ("tronquer_binary32_vers_mot_signe", 0x790, 0x7C4, False, ()),
    )
    for nom, debut, fin, lire_64, appels in familles:
        modele = exporter_c(dll, nom, c.c_uint64 if lire_64 else c.c_uint32, c.c_uint32)
        for valeur in valeurs:
            observe = routine.executer(debut, fin, valeur, appels=appels)
            if lire_64:
                observe |= routine.cpu.reg_read(UC_ARM_REG_R1) << 32
            assert observe == modele(valeur), (hex(debut), hex(valeur), hex(observe), hex(modele(valeur)))
        total += len(valeurs)

    modele = exporter_c(dll, "tronquer_magnitude_binary64_vers_mot", c.c_uint32, c.c_uint64)
    valeurs64 = [rng.getrandbits(64) for _ in range(256)]
    valeurs64.extend(exposant << 52 | 0xF505AD6600000 for exposant in (0, 1022, 1023, 1075, 1076, 1108, 1331))
    for valeur in valeurs64:
        observe = routine.executer(0x7C4, 0x800, *couper_mots(valeur), appels=((0x820, 0x842),))
        assert observe == modele(valeur), (hex(valeur), hex(observe), hex(modele(valeur)))
    total += len(valeurs64)
    return total


def verifier_decalages(routine, dll, rng):
    total = 0
    distances = list(range(0, 70)) + [127, 255, 256, 287, 288, 0xFFFFFFFF, 0x80000000]
    valeurs = [0, 1, (1 << 64) - 1, 1 << 63] + [rng.getrandbits(64) for _ in range(12)]
    for nom, debut, fin in (
        ("decaler_gauche_64", 0x800, 0x820),
        ("decaler_droite_64", 0x820, 0x842),
        ("decaler_droite_signee_64", 0x842, 0x868),
    ):
        modele = exporter_c(dll, nom, c.c_uint64, c.c_uint64, c.c_uint32)
        for valeur in valeurs:
            for distance in distances:
                bas = routine.executer(debut, fin, *couper_mots(valeur), distance)
                observe = bas | (routine.cpu.reg_read(UC_ARM_REG_R1) << 32)
                assert observe == modele(valeur, distance), (hex(debut), hex(valeur), distance)
                total += 1
    return total


def verifier_arrondi(routine, dll, rng):
    total = 0
    for bits, debut, fin, type_valeur in ((32, 0x868, 0x878, c.c_uint32), (64, 0x8EA, 0x904, c.c_uint64)):
        modele = exporter_c(dll, f"arrondir_avec_residu_{bits}", type_valeur, type_valeur, type_valeur)
        milieu = 1 << (bits - 1)
        retenus = [0, 1, 2, (milieu << 1) - 1] + [rng.getrandbits(bits) for _ in range(24)]
        for retenu in retenus:
            for residu in (0, 1, milieu - 1, milieu, milieu + 1, (milieu << 1) - 1):
                if bits == 32:
                    observe = routine.executer(debut, fin, retenu, residu)
                else:
                    bas = routine.executer(debut, fin, *couper_mots(retenu), *couper_mots(residu))
                    observe = bas | (routine.cpu.reg_read(UC_ARM_REG_R1) << 32)
                assert observe == modele(retenu, residu), (debut, retenu, residu)
                total += 1
    return total


def verifier_binary32(routine, dll, rng):
    bornes = (
        0, 0x80000000, 1, 0x80000001, 0x007FFFFF, 0x00800000,
        0x3F800000, 0xBF800000, 0x3F800001, 0x00000002, 0x49800000,
        0x7F7FFFFF, 0x7F800000, 0xFF800000, 0x7FC00001,
    )
    arguments = [(a, b) for a in bornes for b in bornes]
    arguments.extend((rng.getrandbits(32), rng.getrandbits(32)) for _ in range(1024))
    total = 0
    for nom, debut, fin, appels in (
        ("additionner_binary32", 0x230, 0x2D2, ((0x868, 0x8EA),)),
        ("soustraire_binary32", 0x2D2, 0x2DA, ((0x230, 0x2D2), (0x868, 0x8EA))),
        ("soustraire_binary32_inverse", 0x2DA, 0x2E2, ((0x230, 0x2D2), (0x868, 0x8EA))),
        ("multiplier_binary32", 0x2E2, 0x35C, ()),
        ("diviser_binary32", 0x35C, 0x3D8, ((0x868, 0x878),)),
    ):
        modele = exporter_c(dll, nom, c.c_uint32, c.c_uint32, c.c_uint32)
        for premier, second in arguments:
            observe = routine.executer(debut, fin, premier, second, appels=appels)
            assert observe == modele(premier, second), (
                hex(debut), hex(premier), hex(second), hex(observe), hex(modele(premier, second))
            )
            total += 1

    normaliser = exporter_c(dll, "normaliser_binary32", c.c_uint32, *([c.c_uint32] * 4))
    for haut, bas in arguments:
        signe = (haut ^ bas) & 0x80000000
        exposant = rng.randrange(256)
        observe = routine.executer(0x878, 0x8EA, haut, bas, signe, exposant)
        assert observe == normaliser(haut, bas, signe, exposant), (hex(haut), hex(bas), exposant)
        total += 1
    return total


def verifier_binary64(routine, dll, rng):
    bornes = (
        0, 0x8000000000000000, 1, 0x8000000000000001, 0x000FFFFFFFFFFFFF,
        0x0010000000000000, 0x3FF0000000000000, 0xBFF0000000000000, 0x3FF0000000000001,
        0x7FEFFFFFFFFFFFFF, 0x7FF0000000000000, 0xFFF0000000000000, 0x7FF8000000000001,
    )
    arguments = [(a, b) for a in bornes for b in bornes]
    arguments.extend((rng.getrandbits(64), rng.getrandbits(64)) for _ in range(512))
    fonctions_normalisation = ((0x800, 0x842), (0x8EA, 0x9A8), (0x82A4, 0x82D2))
    fonctions_addition = ((0x842, 0x868), *fonctions_normalisation)
    total = 0
    for nom, debut, fin, appels in (
        ("additionner_binary64", 0x3D8, 0x520, fonctions_addition),
        ("soustraire_binary64", 0x520, 0x52C, ((0x3D8, 0x520), *fonctions_addition)),
        ("soustraire_binary64_inverse", 0x52C, 0x538, ((0x3D8, 0x520), *fonctions_addition)),
        ("multiplier_binary64", 0x53C, 0x60C, fonctions_normalisation),
        ("diviser_binary64", 0x60C, 0x6FC, ((0x8EA, 0x904),)),
    ):
        modele = exporter_c(dll, nom, c.c_uint64, c.c_uint64, c.c_uint64)
        for premier, second in arguments:
            routine.executer(debut, fin, *couper_mots(premier), *couper_mots(second), appels=appels)
            observe = lire_couple(routine.cpu, UC_ARM_REG_R0, UC_ARM_REG_R1)
            assert observe == modele(premier, second), (
                hex(debut), hex(premier), hex(second), hex(observe), hex(modele(premier, second))
            )
            total += 1

    normaliser = exporter_c(dll, "normaliser_binary64", c.c_uint64,
                            c.c_uint64, c.c_uint64, c.c_uint64, c.c_uint32)
    for haut, bas in arguments:
        prefixe = rng.getrandbits(64)
        exposant = rng.randrange(0x1000)
        routine.executer(0x904, 0x9A8, *couper_mots(haut), *couper_mots(bas),
                         appels=fonctions_normalisation, pile=(*couper_mots(prefixe), exposant))
        observe = lire_couple(routine.cpu, UC_ARM_REG_R0, UC_ARM_REG_R1)
        assert observe == normaliser(haut, bas, prefixe, exposant), (hex(haut), hex(bas), exposant)
        total += 1

    ajuster = exporter_c(dll, "ajuster_exposant_binary64", c.c_uint64, c.c_uint64, c.c_int32)
    for valeur in (*bornes, *(rng.getrandbits(64) for _ in range(64))):
        for difference in (-2147483648, -2048, -1023, -1, 0, 1, 31, 1023, 2048, 2147483647):
            routine.executer(0x6FC, 0x728, *couper_mots(valeur), difference & 0xFFFFFFFF)
            assert lire_couple(routine.cpu, UC_ARM_REG_R0, UC_ARM_REG_R1) == ajuster(valeur, difference)
            total += 1
    return total


def verifier_memoire(routine, dll, rng):
    copier = exporter_c(dll, "copier_vers_adresses_croissantes", None,
                        c.c_void_p, c.c_void_p, c.c_size_t)
    remplir = exporter_c(dll, "remplir_octets", None, c.c_void_p, c.c_size_t, c.c_uint)
    zero = exporter_c(dll, "mettre_octets_a_zero", None, c.c_void_p, c.c_size_t)
    retourner = exporter_c(dll, "remplir_et_retourner_destination", c.c_void_p,
                            c.c_void_p, c.c_int, c.c_size_t)
    mots_zero = exporter_c(dll, "mettre_mots_a_zero", None, c.c_void_p, c.c_size_t)
    total = 0
    for taille in (0, 1, 2, 3, 4, 11, 31, 64):
        for depart, arrivee in ((0, 80), (1, 80), (0, 81), (0, 4), (0, 1), (4, 0)):
            donnees = rng.randbytes(160)
            resultat = c.create_string_buffer(donnees, len(donnees))
            base = c.addressof(resultat)
            routine.cpu.mem_write(DONNEES, donnees)
            copier(base + arrivee, base + depart, taille)
            routine.executer(0x1E8, 0x20C, DONNEES + arrivee, DONNEES + depart, taille)
            assert resultat.raw == routine.cpu.mem_read(DONNEES, len(donnees))
            total += 1

        for addr, fin, appels, modele, arguments, regs in (
            (0x20C, 0x21A, (), remplir, (taille, 0xABC), (taille, 0xABC)),
            (0x21A, 0x21E, ((0x20C, 0x21A),), zero, (taille,), (taille,)),
            (0x21E, 0x230, ((0x20C, 0x21A),), retourner, (-31, taille), (0xFFFFFFE1, taille)),
        ):
            donnees = rng.randbytes(160)
            resultat = c.create_string_buffer(donnees, len(donnees))
            base = c.addressof(resultat)
            routine.cpu.mem_write(DONNEES, donnees)
            resultat_c = modele(base, *arguments)
            observe = routine.executer(addr, fin, DONNEES, *regs, appels=appels)
            if addr == 0x21E:
                assert observe == DONNEES and resultat_c == base
            assert resultat.raw == routine.cpu.mem_read(DONNEES, len(donnees))
            total += 1

    for nombre in (0, 1, 2, 9, 16, 24):
        donnees = rng.randbytes(160)
        resultat = c.create_string_buffer(donnees, len(donnees))
        routine.cpu.mem_write(DONNEES, donnees)
        mots_zero(c.addressof(resultat), nombre)
        routine.executer(0x83D4, 0x83E2, 0, DONNEES, 4 * nombre)
        assert resultat.raw == routine.cpu.mem_read(DONNEES, len(donnees))
        total += 1
    return total


def verifier_switch(routine, dll):
    modele = exporter_c(dll, "calculer_cible_switch8", c.c_uint32,
                        c.c_uint32, c.c_uint32, c.c_char_p)
    total = 0
    # Tables dans les voies d'acquisition et de supervision périodique.
    for appel in (0x234E, 0x235E, 0x2494, 0x25AC, 0x360E):
        base = appel + 4
        dernier = routine.cpu.mem_read(base, 1)[0]
        table = bytes(routine.cpu.mem_read(base, dernier + 2))
        for indice in (*range(dernier + 2), 0xFFFFFFFF):
            destinations = []

            def arreter_avant_le_cas(cpu, adresse, taille, _):
                if not 0x82D2 <= adresse < 0x82EC:
                    destinations.append(adresse)
                    cpu.emu_stop()

            routine.cpu.reg_write(UC_ARM_REG_LR, base | 1)
            routine.cpu.reg_write(UC_ARM_REG_R3, indice)
            routine.cpu.reg_write(UC_ARM_REG_SP, RAM + 0x7FF0)
            garde = routine.cpu.hook_add(UC_HOOK_CODE, arreter_avant_le_cas)
            try:
                routine.cpu.emu_start(0x82D3, 0xFFFF, count=20)
            finally:
                routine.cpu.hook_del(garde)
            assert destinations == [modele(base | 1, indice, table) & ~1], (appel, indice)
            total += 1
    return total


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--zig", default="zig", help="exécutable Zig pour compiler le C en DLL Windows")
    args = parser.parse_args()
    mcu = (RACINE / "xiaomi.scooter.5pro-mcu-0007.bin").read_bytes()
    image = mcu[0x19880:0x24710]
    empreinte = "e655f3d61d4995b34294b87ca54d0b2b03ec523018d41e9be80e6bdc8527f4b6"
    if sha256(image).hexdigest() != empreinte:
        raise ValueError("L'image secondaire diffère de la référence.")

    with TemporaryDirectory(prefix="pro5-runtime-") as tmp:
        dossier = Path(tmp)
        source = RACINE / "analyse-mcu" / "image_secondaire_runtime.c"
        copie = dossier / source.name
        shutil.copyfile(source, copie)
        chemin_dll = dossier / "runtime-secondaire.dll"
        subprocess.run(
            [args.zig, "cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-shared",
             "-Wl,--export-all-symbols", str(copie), "-o", str(chemin_dll)],
            check=True,
        )
        dll = c.CDLL(str(chemin_dll))
        try:
            routine = RoutineThumb(image, 0)
            rng = random.Random(732)
            for nom, verifier in (
                ("Divisions", verifier_division),
                ("Décalages", verifier_decalages),
                ("Arrondis", verifier_arrondi),
                ("Arithmétique binary32", verifier_binary32),
                ("Arithmétique binary64", verifier_binary64),
                ("Conversions et zéros de tête", verifier_calculs),
                ("Mémoire", verifier_memoire),
            ):
                print(f"{nom} : {verifier(routine, dll, rng)} comparaisons C ↔ Thumb")
            print(f"Tables switch8 : {verifier_switch(routine, dll)} cibles comparées sans les exécuter")
        finally:
            # Windows garde un fichier DLL ouvert tant que son module est chargé.
            c.WinDLL("kernel32").FreeLibrary(c.c_void_p(dll._handle))


if __name__ == "__main__":
    main()
