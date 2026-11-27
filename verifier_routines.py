"""Comparer des routines Thumb isolées aux modèles décrits dans les rapports."""

import binascii
from hashlib import sha256
from pathlib import Path
import random
from struct import pack, unpack
import sys
import zlib

from unicorn import Uc, UC_ARCH_ARM, UC_MODE_MCLASS, UC_MODE_THUMB
from unicorn import UC_PROT_READ, UC_PROT_WRITE, UC_PROT_EXEC, UC_HOOK_CODE
from unicorn.arm_const import (
    UC_ARM_REG_LR,
    UC_ARM_REG_PC,
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_R3,
    UC_ARM_REG_SP,
)


RACINE = Path(__file__).resolve().parent
RAM = 0x20000000
DONNEES = RAM + 0x5000
RETOUR = 0x002F0000
MASQUE_U32 = 0xFFFFFFFF
SEUIL_TICK = 0xFFC91170
ADRESSE_TICK = 0x20000B4C
TABLE_TACHES = 0x2000164C


class RoutineThumb:
    """Pages de code en lecture/exécution et RAM de test sans périphériques."""

    def __init__(self, code: bytes, base: int):
        self.cpu = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        taille = (len(code) + 0xFFF) & ~0xFFF
        self.cpu.mem_map(base, taille, UC_PROT_READ | UC_PROT_EXEC)
        self.cpu.mem_write(base, code)
        self.cpu.mem_map(RAM, 0x8000, UC_PROT_READ | UC_PROT_WRITE)
        self.cpu.mem_map(RETOUR, 0x1000, UC_PROT_READ | UC_PROT_EXEC)

    def executer(
        self, debut: int, fin: int, *arguments: int, appels: tuple[tuple[int, int], ...] = (),
        pile: tuple[int, ...] = (),
    ) -> int:
        plages = ((debut, fin), *appels)

        def verifier_plage(cpu, adresse, taille, _):
            if not any(bas <= adresse and adresse + taille <= haut for bas, haut in plages):
                raise RuntimeError(f"Exécution hors de la routine à {adresse:#010x}")

        registres = (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3)
        if len(arguments) > len(registres):
            raise ValueError("Cette vérification n'initialise que les quatre registres d'arguments.")
        for registre, valeur in zip(registres, arguments):
            self.cpu.reg_write(registre, valeur)
        pointeur_pile = RAM + 0x7FF0
        if len(pile) > 4:
            raise ValueError("Quatre mots d'arguments sur la pile au maximum.")
        if pile:
            self.cpu.mem_write(pointeur_pile, pack(f"<{len(pile)}I", *pile))
        self.cpu.reg_write(UC_ARM_REG_LR, RETOUR | 1)
        self.cpu.reg_write(UC_ARM_REG_SP, pointeur_pile)
        garde = self.cpu.hook_add(UC_HOOK_CODE, verifier_plage)
        try:
            self.cpu.emu_start(debut | 1, RETOUR, count=500_000)
            if self.cpu.reg_read(UC_ARM_REG_PC) != RETOUR:
                raise RuntimeError(f"Retour non atteint pour {debut:#010x}")
            return self.cpu.reg_read(UC_ARM_REG_R0)
        finally:
            self.cpu.hook_del(garde)


def verifier_crc(principal: RoutineThumb, ble: RoutineThumb) -> None:
    generateur = random.Random(43)
    echantillons = [b"", b"123456789", bytes(range(256))]
    echantillons += [generateur.randbytes(n) for n in (1, 2, 15, 16, 127, 128, 150, 512, 2048)]

    for donnees in echantillons:
        for routine in (principal, ble):
            if donnees:
                routine.cpu.mem_write(DONNEES, donnees)

        for initial in (0, 0xFFFF, 0x6B4D):
            resultat = principal.executer(0x08005BC4, 0x08005C02, initial, DONNEES, len(donnees))
            assert resultat == binascii.crc_hqx(donnees, initial)
        resultat = principal.executer(0x08005B82, 0x08005BC4, DONNEES, len(donnees))
        assert resultat == binascii.crc_hqx(donnees, 0)

        for initial in (0, 0xFFFFFFFF, 0x83DB12CB):
            resultat = ble.executer(0x00831FD0, 0x0083200C, DONNEES, len(donnees), initial)
            assert resultat == zlib.crc32(donnees, initial)

    print(f"CRC-16 MCU et CRC-32 BLE : {len(echantillons) * 7} comparaisons exactes")


def verifier_somme_telemetrie(ble: RoutineThumb) -> None:
    generateur = random.Random(135)
    echantillons = [b""] + [bytes([valeur]) for valeur in range(256)]
    tailles = (2, 7, 15, 16, 17, 31, 32, 33, 255, 256, 257, 512)
    echantillons.extend(generateur.randbytes(n) for n in tailles)
    for donnees in echantillons:
        if donnees:
            ble.cpu.mem_write(DONNEES, donnees)
        resultat = ble.executer(0x008135AC, 0x008135C2, DONNEES, len(donnees))
        assert resultat == sum(donnees) % 256
    print(f"Somme de télémétrie BLE : {len(echantillons)} comparaisons exactes")


def modele_tick(
    tick: int, taches: list[tuple[int, int, int]]
) -> tuple[int, list[tuple[int, int, int]]]:
    tick = (tick + 1) & MASQUE_U32
    rebase = tick >= SEUIL_TICK
    if rebase:
        tick -= SEUIL_TICK

    resultat = []
    for etat, prete, echeance in taches:
        if rebase and echeance != MASQUE_U32:
            echeance = (echeance - SEUIL_TICK) & MASQUE_U32
        if etat == 1 and echeance <= tick:
            prete = 1
        resultat.append((etat, prete, echeance))
    return tick, resultat


def verifier_horloge(principal: RoutineThumb) -> None:
    entrees = [
        (1, 0, 12),
        (1, 1, 8),
        (1, 0, SEUIL_TICK),
        (1, 0, SEUIL_TICK + 1),
        (0, 0, MASQUE_U32),
        (2, 0, 0),
    ]
    format_tache = "<BB2xI8x"
    positions = [0, 10, 11, SEUIL_TICK - 2, SEUIL_TICK - 1, SEUIL_TICK, MASQUE_U32]
    for tick in positions:
        principal.cpu.mem_write(ADRESSE_TICK, pack("<I", tick))
        principal.cpu.mem_write(TABLE_TACHES, b"".join(pack(format_tache, *tache) for tache in entrees))
        principal.executer(0x08006C14, 0x08006C78)
        tick_lu = unpack("<I", principal.cpu.mem_read(ADRESSE_TICK, 4))[0]
        taches = [
            unpack(format_tache, principal.cpu.mem_read(TABLE_TACHES + 16 * indice, 16))
            for indice in range(len(entrees))
        ]
        assert (tick_lu, taches) == modele_tick(tick, entrees)
    print(f"Ordonnanceur MCU : {len(positions)} états complets de la table de six tâches")


def developper_donnees_initiales(source: bytes, longueur: int) -> tuple[bytes, int]:
    """Modèle de l'initialisation RAM commune aux deux images MCU."""
    sortie = bytearray()
    position = 0
    while len(sortie) < longueur:
        marqueur = source[position]
        position += 1
        litteraux = marqueur & 7
        repetition = marqueur >> 4
        if litteraux == 0:
            litteraux = source[position]
            position += 1
        if repetition == 0:
            repetition = source[position]
            position += 1

        nb_litteraux = litteraux - 1
        if nb_litteraux < 0 or position + nb_litteraux > len(source):
            raise ValueError("Suite de littéraux invalide dans l'image")
        sortie.extend(source[position:position + nb_litteraux])
        position += nb_litteraux

        if marqueur & 8:
            distance = source[position]
            position += 1
            if not 0 < distance <= len(sortie):
                raise ValueError("Distance de recopie invalide dans l'image")
            for _ in range(repetition + 2):
                sortie.append(sortie[-distance])
        else:
            sortie.extend(bytes(repetition))
    if len(sortie) != longueur:
        raise ValueError("Longueur initialisée incohérente")
    return bytes(sortie), position


def verifier_initialisation(
    nom: str, routine: RoutineThumb, table: int, fin_decodeur: int, fin_zero: int
) -> None:
    descripteurs = routine.cpu.mem_read(table, 32)
    source, destination, taille, decodeur = unpack("<4I", descripteurs[:16])
    fin_source, debut_zero, taille_zero, remplissage = unpack("<4I", descripteurs[16:])
    assert debut_zero == destination + taille

    donnees = routine.cpu.mem_read(source, fin_source - source)
    attendu, consommes = developper_donnees_initiales(donnees, taille)
    routine.cpu.mem_write(destination, b"\xA5" * (taille + taille_zero))
    routine.executer(decodeur, fin_decodeur, source, destination, taille)
    assert routine.cpu.mem_read(destination, taille) == attendu
    assert routine.cpu.mem_read(debut_zero, taille_zero) == b"\xA5" * taille_zero

    routine.executer(remplissage, fin_zero, fin_source, debut_zero, taille_zero)
    assert routine.cpu.mem_read(debut_zero, taille_zero) == bytes(taille_zero)
    assert routine.cpu.mem_read(destination, taille) == attendu
    print(f"RAM MCU {nom} : {consommes:#x} octets lus, {taille_zero:#x} octets mis à zéro, "
          f"SHA-256 des {taille:#x} octets initialisés {sha256(attendu).hexdigest()}")


def main() -> None:
    sys.path.insert(0, str(RACINE / "analyse-ble"))
    from extraire_apppatch import extract_app_patch

    mcu = (RACINE / "xiaomi.scooter.5pro-mcu-0007.bin").read_bytes()
    empreinte_mcu = "ddcd65400c4fbdb45cb4cdbec2e812026d7bc6cb755fd9dd0180800caed5f9b8"
    if sha256(mcu).hexdigest() != empreinte_mcu:
        raise ValueError("L'empreinte du fichier MCU diffère de celle du fichier étudié.")
    source_ble = (RACINE / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    apppatch = extract_app_patch(source_ble)
    principal = RoutineThumb(mcu[:0x19800], 0x08002000)
    ble = RoutineThumb(apppatch, 0x0080E000)
    verifier_crc(principal, ble)
    verifier_somme_telemetrie(ble)
    verifier_horloge(principal)
    verifier_initialisation("principal", principal, 0x0801AD28, 0x08003580, 0x08018176)
    secondaire = RoutineThumb(mcu[0x19880:0x24710], 0)
    verifier_initialisation("secondaire", secondaire, 0xAB14, 0xA22, 0x83E2)


if __name__ == "__main__":
    main()
