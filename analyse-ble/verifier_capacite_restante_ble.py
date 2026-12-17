"""Suivre la capacité et la santé batterie jusqu'aux objets BLE."""

import argparse
import ctypes as c
from hashlib import sha256
from pathlib import Path
from random import Random
from struct import pack
import sys

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R4
from unicorn.arm_const import UC_ARM_REG_R6, UC_ARM_REG_SP

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import PILE, RETOUR
from verifier_lecture_cache_ble import AppPatchCache, CACHE, DEMANDE, OBJET

RACINE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(RACINE))
from verifier_routines import RoutineThumb  # noqa: E402


SOURCE_RAM = 0x002086A2
BATTERIE = 0x00208308
INSTANTANE = 0x0020ACAC


def verifier(thumb, dll, bms, moteur):
    decoder = dll.ble_decoder_capacite_restante
    decoder.argtypes = (c.c_uint8, c.c_uint8)
    decoder.restype = c.c_uint16
    rng = Random(0x00812152)
    bornes = (0x00812176, 0x00827636, 0x00826AD4, 0x008274D0, 0x00826A1E)

    def arreter(cpu, pc, taille, donnees):
        cpu.emu_stop()

    def bloc(debut, fin, registres):
        for reg, mot in registres:
            thumb.cpu.reg_write(reg, mot)
        thumb.cpu.reg_write(UC_ARM_REG_SP, PILE)
        thumb.cpu.emu_start(debut | 1, RETOUR, count=64)
        assert thumb.cpu.reg_read(UC_ARM_REG_PC) == fin, hex(debut)

    crochets = [thumb.cpu.hook_add(UC_HOOK_CODE, arreter, begin=fin, end=fin) for fin in bornes]
    try:
        for dizaines in range(65536):
            autres = rng.randbytes(11)
            demi_mot = pack(">H", dizaines)
            source = autres[:2] + demi_mot + autres[2:]
            thumb.cpu.mem_write(SOURCE_RAM, source)
            bloc(0x0081213C, bornes[0], ())
            attendu = decoder(*demi_mot)
            assert thumb.cpu.mem_read(BATTERIE + 0x4C, 2) == pack("<H", attendu), dizaines

        suite = [0, 1, 299, 300, 455, 479, 500, 1000, 6553, 6554, 65535]
        suite.extend(rng.randrange(65536) for _ in range(2048))
        for dizaines in suite:
            debut = rng.randbytes(0x50)
            fin = rng.randbytes(0x50)
            demi_mot = pack(">H", dizaines)
            attendu = decoder(*demi_mot)
            resultat = pack("<H", attendu)
            thumb.cpu.mem_write(INSTANTANE, debut)
            thumb.cpu.mem_write(CACHE, fin)
            thumb.cpu.mem_write(SOURCE_RAM + 2, demi_mot)
            bloc(0x0081213C, bornes[0], ())
            bloc(0x00827630, bornes[1], ((UC_ARM_REG_R6, BATTERIE), (UC_ARM_REG_R4, INSTANTANE)))
            bloc(0x00826AD0, bornes[2], ((UC_ARM_REG_R4, INSTANTANE), (UC_ARM_REG_R0, CACHE)))
            assert thumb.cpu.mem_read(INSTANTANE, len(debut)) == debut[:2] + resultat + debut[4:]
            assert thumb.cpu.mem_read(CACHE, len(fin)) == fin[:0x3A] + resultat + fin[0x3C:]

            thumb.reussir = True
            thumb.cpu.mem_write(DEMANDE, pack("<HHII", 1, 3, 0x12345678, 0))
            thumb.run(0x0081C256, DEMANDE)
            assert thumb.cpu.mem_read(DEMANDE + 4, 8) == pack("<II", 0x12345678, OBJET)
            assert thumb.cpu.mem_read(OBJET, 9) == resultat + bytes(6) + b"\x82"
            assert thumb.traces == [("journal", 1), ("allocation", 9), ("journal", attendu)]

        chaines = verifier_relais(bms, moteur, thumb, bloc, bornes, rng)
    finally:
        for crochet in crochets:
            thumb.cpu.hook_del(crochet)
    return 65536, len(suite), chaines


def verifier_relais(bms, moteur, thumb, bloc_ble, bornes_ble, rng):
    plages = ((bms, 0x080156DA, 0x08015726), (moteur, 0x5688, 0x56D6),
              (moteur, 0x75AE, 0x75F0), (bms, 0x08015744, 0x0801574A))
    crochets = []

    def arreter(cpu, pc, taille, donnees):
        cpu.emu_stop()

    def bloc(unite, debut, fin, registre, pointeur):
        unite.cpu.reg_write(registre, pointeur)
        unite.cpu.emu_start(debut | 1, RETOUR, count=128)
        assert unite.cpu.reg_read(UC_ARM_REG_PC) == fin, hex(debut)

    for unite, debut, fin in plages:
        crochet = unite.cpu.hook_add(UC_HOOK_CODE, arreter, begin=fin, end=fin)
        crochets.append((unite, crochet))

    cas = [0, 1, 49, 50, 51, 53, 5450, 5451, 9950, 9951, 9999, 10000]
    cas.extend(rng.randrange(10001) for _ in range(1024))
    try:
        for passage, estimation in enumerate(cas):
            diagnostics = rng.randrange(65536)
            reference = rng.choice((0, 99, 100, 9772, 10000, rng.randrange(10001)))
            bms.cpu.mem_write(0x20000FD5, pack("<HII", diagnostics, 0, reference))
            bms.executer(0x08012ED0, 0x08012F0E, estimation)
            restant = (estimation // 100 + (estimation % 100 > 50)) * (reference // 100)
            assert bms.cpu.mem_read(0x20000FDF, 4) == pack("<I", restant)
            bms.cpu.mem_write(0x20001077, rng.randbytes(13))
            bloc(*plages[0], UC_ARM_REG_R1, 0)
            indice = bytes((passage % 256,))
            bms.cpu.mem_write(0x20000FD4, indice)
            bloc(*plages[3], UC_ARM_REG_R1, 0x20001077)
            donnees = bytes(bms.cpu.mem_read(0x20001077, 13))
            assert donnees[:6] == pack(">HHH", diagnostics, (restant // 10) & 0xFFFF, reference // 10)
            assert donnees[12:] == indice

            source_moteur = 0x20004000
            sortie_moteur = 0x20005000
            moteur.cpu.mem_write(source_moteur + 3, donnees)
            bloc(*plages[1], UC_ARM_REG_R1, source_moteur)
            bloc(*plages[2], UC_ARM_REG_R0, sortie_moteur)
            assert moteur.cpu.mem_read(sortie_moteur + 4, 13) == donnees

            thumb.cpu.mem_write(SOURCE_RAM, donnees)
            bloc_ble(0x0081213C, bornes_ble[0], ())
            bloc_ble(0x00827630, bornes_ble[1], ((UC_ARM_REG_R6, BATTERIE), (UC_ARM_REG_R4, INSTANTANE)))
            bloc_ble(0x00826AD0, bornes_ble[2], ((UC_ARM_REG_R4, INSTANTANE), (UC_ARM_REG_R0, CACHE)))
            thumb.cpu.mem_write(DEMANDE, pack("<HHII", 1, 3, 0, 0))
            thumb.run(0x0081C256, DEMANDE)
            valeur = (10 * (restant // 10)) & 0xFFFF
            assert thumb.cpu.mem_read(OBJET, 9) == pack("<H", valeur) + bytes(6) + b"\x82"

            instantane = bytes(thumb.cpu.mem_read(INSTANTANE, 0x50))
            cache = bytes(thumb.cpu.mem_read(CACHE, 0x50))
            bloc_ble(0x008274C8, bornes_ble[3], ((UC_ARM_REG_R6, BATTERIE), (UC_ARM_REG_R4, INSTANTANE)))
            bloc_ble(0x00826A16, bornes_ble[4], ((UC_ARM_REG_R4, INSTANTANE), (UC_ARM_REG_R0, CACHE)))
            assert thumb.cpu.mem_read(INSTANTANE, 0x50) == instantane[:0x43] + indice + instantane[0x44:]
            assert thumb.cpu.mem_read(CACHE, 0x50) == cache[:0x37] + indice + cache[0x38:]
            thumb.cpu.mem_write(DEMANDE, pack("<HHII", 3, 12, 0, 0))
            thumb.run(0x0081C256, DEMANDE)
            assert thumb.cpu.mem_read(OBJET, 9) == indice + bytes(7) + b"\x80"
    finally:
        for unite, crochet in crochets:
            unite.cpu.hook_del(crochet)
    return len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    image = (RACINE / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    paquet = (RACINE / "xiaomi.scooter.5pro-mcu-0007.bin").read_bytes()
    bms = paquet[:0x19800]
    moteur = paquet[0x19880:0x24710]
    assert sha256(bms).hexdigest() == "f60ef240f120317a2b9c02515ed3393a395e378ca039a7d86c0715a9533a46e3"
    assert sha256(moteur).hexdigest() == "e655f3d61d4995b34294b87ca54d0b2b03ec523018d41e9be80e6bdc8527f4b6"
    demis, projections, chaines = verifier(AppPatchCache(extract_app_patch(image)), dll,
                                          RoutineThumb(bms, 0x08002000), RoutineThumb(moteur, 0))
    print(f"{demis} demi-mots, {projections} suites BLE et {chaines} chaînes BMS → moteur → AppPatch concordants")


if __name__ == "__main__":
    main()
