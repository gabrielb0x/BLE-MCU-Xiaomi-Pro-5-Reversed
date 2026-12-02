"""Vérifier quatre séquences d’acquisition moteur sur des valeurs synthétiques."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from random import Random
from struct import pack_into, unpack_from

from verifier_pilote_acquisition_moteur import DONNEES, RAM, RETOUR, RoutineThumb, fonction, image_moteur
from unicorn import UC_HOOK_CODE
from unicorn.arm_const import (UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R4,
                               UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7)


CONTEXTE = RAM + 0x30
SOMME = RAM + 0x250
SOURCE_MESURES = DONNEES
TAMPON = DONNEES + 0x100
LIMITES32 = (0, 1, 0x3FFFFFF, 0x4000000, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF)
LIMITES16 = (0, 1, 0x7FFF, 0x8000, 0xFFFF)
COMPTES = (0, 1, 1022, 1023, 1024, 65534, 65535)


class Filtre(c.Structure):
    _fields_ = [("accumulateur", c.c_uint32), ("sortie", c.c_int16)]


def tranche(thumb, debut, haut, arrets, registres):
    def controler(cpu, adresse, taille, _):
        if adresse in arrets:
            cpu.emu_stop()
        else:
            assert debut <= adresse and adresse + taille <= haut, hex(adresse)

    for r, v in registres.items():
        thumb.cpu.reg_write(r, v)
    hook = thumb.cpu.hook_add(UC_HOOK_CODE, controler)
    try:
        thumb.cpu.emu_start(debut | 1, RETOUR, count=128)
        destination = thumb.cpu.reg_read(UC_ARM_REG_PC)
        assert destination in arrets
        return destination
    finally:
        thumb.cpu.hook_del(hook)


def verifier_reference(thumb, dll, rng):
    accumuler = fonction(dll, "mcu_accumuler_reference_acquisition", None,
                         c.POINTER(c.c_uint32), *(c.POINTER(c.c_uint16),) * 3,
                         c.c_uint32, c.c_uint16)
    cas = list(product(LIMITES32, LIMITES32, COMPTES))
    cas.extend((rng.getrandbits(32), rng.getrandbits(32), rng.choice(COMPTES)) for _ in range(2048))
    for total, mesure, n in cas:
        ram = bytearray(rng.randbytes(0x280))
        pack_into("<I", ram, 0x250, total)
        pack_into("<H", ram, 0x36, n)
        origine, ancien_miroir = (unpack_from("<H", ram, p)[0] for p in (0x14C, 0x24A))
        mesure_miroir = rng.getrandbits(16)
        thumb.cpu.mem_write(RAM, bytes(ram))
        thumb.cpu.mem_write(SOURCE_MESURES + 0x34, mesure.to_bytes(4, "little"))
        thumb.cpu.mem_write(TAMPON + 2, mesure_miroir.to_bytes(2, "little"))
        pc = tranche(thumb, 0xAF0, 0xB18, (0xB18, 0xB6E), {
            UC_ARM_REG_R0: SOMME, UC_ARM_REG_R4: CONTEXTE,
            UC_ARM_REG_R5: TAMPON, UC_ARM_REG_R6: 0, UC_ARM_REG_R7: SOURCE_MESURES,
        })
        assert pc == (0xB18 if n == 1023 else 0xB6E)
        somme = c.c_uint32(total)
        compte, reference, miroir = (c.c_uint16(v) for v in (n, origine, ancien_miroir))
        accumuler(c.byref(somme), c.byref(compte), c.byref(reference), c.byref(miroir), mesure, mesure_miroir)
        pack_into("<I", ram, 0x250, somme.value)
        pack_into("<H", ram, 0x36, compte.value)
        pack_into("<H", ram, 0x14C, reference.value)
        pack_into("<H", ram, 0x24A, miroir.value)
        assert bytes(thumb.cpu.mem_read(RAM, len(ram))) == ram, (total, mesure, n)
    return len(cas)


def verifier_triplet(thumb, dll, rng):
    accumuler = fonction(dll, "mcu_accumuler_triplet_acquisition", None,
                         c.POINTER(c.c_uint32), c.POINTER(c.c_uint32), c.POINTER(c.c_uint16))
    reduire = fonction(dll, "mcu_reduire_somme_acquisition", c.c_uint16, c.c_uint32)
    cas = list(product(LIMITES32, LIMITES32, COMPTES))
    cas.extend((rng.getrandbits(32), rng.getrandbits(32), rng.choice(COMPTES)) for _ in range(2048))
    for total, mesure, n in cas:
        ram = bytearray(rng.randbytes(0x280))
        sommes = (c.c_uint32 * 3)(total, rng.getrandbits(32), rng.getrandbits(32))
        mesures = (c.c_uint32 * 3)(mesure, rng.getrandbits(32), rng.getrandbits(32))
        compte = c.c_uint16(n)
        pack_into("<H", ram, 0x36, n)
        pack_into("<III", ram, 0x254, *sommes)
        thumb.cpu.mem_write(RAM, bytes(ram))
        thumb.cpu.mem_write(SOURCE_MESURES + 0x28, bytes(mesures))
        pc = tranche(thumb, 0xB1C, 0xB4A, (0xB4A, 0xC22),
                     {UC_ARM_REG_R4: CONTEXTE, UC_ARM_REG_R7: SOURCE_MESURES})
        assert pc == (0xB4A if n == 1023 else 0xC22)
        accumuler(sommes, mesures, c.byref(compte))
        pack_into("<H", ram, 0x36, compte.value)
        pack_into("<III", ram, 0x254, *sommes)
        assert bytes(thumb.cpu.mem_read(RAM, len(ram))) == ram, (total, mesure, n)
        # Les trois résultats intermédiaires sont déjà dans r3, r2 et r5.
        # Reprise sur les décalages après la partie qui traite le périphérique.
        tranche(thumb, 0xB56, 0xB6A, (0xB6A,), {})
        pack_into("<HHH", ram, 0x128, *(reduire(s) for s in sommes))
        assert bytes(thumb.cpu.mem_read(RAM, len(ram))) == ram, (total, mesure, n)
    return len(cas)


def verifier_filtres(thumb, dll, rng):
    filtrer = fonction(dll, "mcu_filtrer_mesures_acquisition", None,
                       c.POINTER(Filtre), c.POINTER(c.c_int16), c.c_uint32, c.c_uint16, c.c_uint16)
    cas = list(product(LIMITES32, LIMITES16, (0, 1, 0xFFFF, 0x8000)))
    cas.extend((rng.getrandbits(32), rng.getrandbits(16), rng.getrandbits(16)) for _ in range(4096))
    for mesure, reference, autre in cas:
        ram = bytearray(rng.randbytes(0x280))
        compteurs = (rng.choice(LIMITES32), rng.getrandbits(32))
        precedents = (rng.randint(-32768, 32767), rng.randint(-32768, 32767))
        etat = (Filtre * 2)(*(Filtre(a, b) for a, b in zip(compteurs, precedents, strict=True)))
        pack_into("<H", ram, 0x14C, reference)
        pack_into("<I", ram, 0x3C, compteurs[0])
        pack_into("<h", ram, 0x26E, precedents[0])
        pack_into("<hI", ram, 0x272, precedents[1], compteurs[1])
        thumb.cpu.mem_write(RAM, bytes(ram))
        thumb.cpu.mem_write(SOURCE_MESURES + 0x34, mesure.to_bytes(4, "little"))
        thumb.cpu.mem_write(TAMPON + 4, autre.to_bytes(2, "little"))
        tranche(thumb, 0xBA0, 0xBE0, (0xBE0,),
                {UC_ARM_REG_R4: CONTEXTE, UC_ARM_REG_R5: TAMPON, UC_ARM_REG_R7: SOURCE_MESURES})
        bruts = (c.c_int16 * 2)()
        filtrer(etat, bruts, mesure, reference, autre)
        pack_into("<I", ram, 0x3C, etat[0].accumulateur)
        pack_into("<hhhhI", ram, 0x26C,
                  bruts[0], etat[0].sortie, bruts[1], etat[1].sortie, etat[1].accumulateur)
        assert bytes(thumb.cpu.mem_read(RAM, len(ram))) == ram, (mesure, reference, autre)
    return len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    thumb = RoutineThumb(image_moteur(), 0)
    rng = Random(0x0AF00BA0)
    reference = verifier_reference(thumb, dll, rng)
    triplet = verifier_triplet(thumb, dll, rng)
    filtres = verifier_filtres(thumb, dll, rng)
    comptes = {0x0AF0: reference, 0x0B1C: triplet, 0x0B56: triplet, 0x0BA0: filtres}
    for adresse, nombre in comptes.items():
        print(f"0x{adresse:04X} : {nombre} cas concordants")
    print("Total :", sum(comptes.values()))


if __name__ == "__main__":
    main()
