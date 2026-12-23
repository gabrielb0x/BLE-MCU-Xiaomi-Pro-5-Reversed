"""Comparer la classification de mouvement et son objet de lecture BLE."""

import argparse
import ctypes as c
from pathlib import Path
from struct import pack

from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R4, UC_ARM_REG_R7
from unicorn.arm_const import UC_ARM_REG_R8, UC_ARM_REG_R10

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import PILE
from verifier_lecture_cache_ble import AppPatchCache, CACHE, DEMANDE, OBJET
from verifier_mesures_electriques_ble import tranche


MESURES = 0x002082BC
INSTANTANE = 0x0020ACAC


def verifier(thumb, modele):
    mouvement = modele.ble_etat_mouvement
    mouvement.argtypes = (c.c_uint16,)
    mouvement.restype = c.c_uint8
    cas = range(401)
    for brut in cas:
        # La tranche de classification ne lit que la mesure instantanée.
        thumb.cpu.mem_write(MESURES + 0x12, pack("<H", brut))
        thumb.cpu.mem_write(MESURES + 0x1A, b"\xA5")
        thumb.cpu.mem_write(INSTANTANE + 0x34, b"\xA5")
        tranche(thumb, 0x00827342, 0x00827346, PILE, ())
        tranche(thumb, 0x0082749A, 0x0082749E, PILE, ())
        assert thumb.cpu.reg_read(UC_ARM_REG_R10) == 2
        assert thumb.cpu.reg_read(UC_ARM_REG_R8) == 0
        tranche(thumb, 0x00827590, 0x008275A8, PILE,
                ((UC_ARM_REG_R7, MESURES), (UC_ARM_REG_R4, INSTANTANE)))
        attendu = bytes((mouvement(brut),))
        assert thumb.cpu.mem_read(MESURES + 0x1A, 1) == attendu
        assert thumb.cpu.mem_read(INSTANTANE + 0x34, 1) == attendu
        tranche(thumb, 0x00826A2E, 0x00826A36, PILE,
                ((UC_ARM_REG_R0, CACHE), (UC_ARM_REG_R4, INSTANTANE)))
        assert thumb.cpu.mem_read(CACHE + 0x28, 1) == attendu

        # Indépendance d'une mesure de vitesse de trajet déjà présente.
        vitesse_trajet = 0 if brut % 2 else 1260
        thumb.cpu.mem_write(CACHE + 0x10, pack("<i", vitesse_trajet))
        thumb.cpu.mem_write(DEMANDE, pack("<HHII", 2, 7, 0, 0))
        thumb.run(0x0081C256, DEMANDE)
        assert thumb.cpu.mem_read(OBJET, 9) == attendu + bytes(7) + b"\x80"
        thumb.cpu.mem_write(DEMANDE, pack("<HHII", 2, 1, 0, 0))
        thumb.run(0x0081C256, DEMANDE)
        assert thumb.cpu.mem_read(OBJET, 9) == pack("<f", vitesse_trajet) + bytes(4) + b"\x02"
    return len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    args = parser.parse_args()
    racine = Path(__file__).resolve().parents[1]
    source = (racine / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    thumb = AppPatchCache(extract_app_patch(source))
    modele = c.CDLL(str(args.bibliotheque.resolve()))
    print(f"{verifier(thumb, modele)} classifications et paires d'objets de lecture exactes")


if __name__ == "__main__":
    main()
