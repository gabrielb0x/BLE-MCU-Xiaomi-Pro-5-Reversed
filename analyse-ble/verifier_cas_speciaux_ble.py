"""Comparer les répartiteurs d'exception et les sous-dépassements binary32."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from random import Random
from struct import pack

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_FPSCR, UC_ARM_REG_LR, UC_ARM_REG_PC
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3
from unicorn.arm_const import UC_ARM_REG_R4, UC_ARM_REG_R5
from unicorn.arm_const import UC_ARM_REG_R6, UC_ARM_REG_SP

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import AppPatchNumerique, PILE, RETOUR, mots_arm


TABLE = RETOUR + 0x100


def verifier_repartiteur(thumb, dll, large):
    adresse, fin = (0x00835614, 0x00835696) if large else (0x00835E12, 0x00835E90)
    registre = UC_ARM_REG_R6 if large else UC_ARM_REG_R4
    type_motif = c.c_uint64 if large else c.c_uint32
    fonction = dll.ble_action_speciale64 if large else dll.ble_action_speciale32
    fonction.restype = c.c_uint
    fonction.argtypes = (type_motif, type_motif, c.c_uint32, c.c_uint32)
    signe, infini, calme = ((1 << 63, 0x7FF0000000000000, 1 << 51) if large
                            else (1 << 31, 0x7F800000, 1 << 22))
    bordures = (0, 1, infini - 1, infini, infini + 1, infini + calme - 1,
                infini + calme, infini + calme + 1, signe - 1)
    valeurs = tuple(v | s for v, s in product(bordures, (0, signe)))
    # Chaque case a un identifiant unique sur les deux tables, de sorte à
    # confirmer le classement même quand plusieurs cases ont la même action.
    tables = [sum((classe >> decalage & 7) << (3 * classe) for classe in range(10))
              for decalage in (0, 3)]
    rng = Random(adresse)
    cas = list(product(valeurs, valeurs, (0, 1), tables, (0, 1)))
    cas += [(rng.getrandbits(64 if large else 32), rng.choice(valeurs), rng.randrange(2),
             rng.getrandbits(30), rng.getrandbits(1)) for _ in range(4096)]

    def arreter(cpu, pc, taille, donnees):
        cpu.emu_stop()

    hook = thumb.cpu.hook_add(UC_HOOK_CODE, arreter, begin=fin, end=fin)
    try:
        for a, b, une, table, auxiliaire in cas:
            table |= une << 31
            thumb.cpu.mem_write(TABLE, pack("<II", table, rng.getrandbits(32)))
            # Ces entrées internes héritent du prologue de l'appelant.
            thumb.cpu.reg_write(UC_ARM_REG_LR, TABLE | 1)
            thumb.cpu.reg_write(UC_ARM_REG_SP, PILE - (16 if large else 8))
            thumb.cpu.reg_write(UC_ARM_REG_R5 if large else UC_ARM_REG_R3, auxiliaire)
            mots = mots_arm(a, type_motif) + mots_arm(b, type_motif)
            for reg, mot in zip((UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3), mots):
                thumb.cpu.reg_write(reg, mot)
            etat = rng.randrange(16) << 22
            thumb.cpu.reg_write(UC_ARM_REG_FPSCR, etat)
            thumb.cpu.emu_start(adresse | 1, RETOUR, count=128)
            assert thumb.cpu.reg_read(UC_ARM_REG_PC) == fin
            observe = thumb.cpu.reg_read(registre)
            attendu = fonction(a, b, table, auxiliaire)
            assert observe == attendu and thumb.cpu.reg_read(UC_ARM_REG_FPSCR) == etat, (
                hex(adresse), hex(a), hex(b), hex(table), auxiliaire, observe, attendu
            )
    finally:
        thumb.cpu.hook_del(hook)
    return adresse, len(cas)


def verifier_sous_depassement(thumb, dll):
    reduire = dll.ble_reduire_sous_depassement32
    reduire.restype = c.c_uint32
    reduire.argtypes = (c.c_uint32, c.c_uint32, c.POINTER(c.c_uint32))
    conserver = dll.ble_conserver_subnormal32
    conserver.restype = c.c_uint32
    conserver.argtypes = (c.c_uint32, c.c_uint32)
    hasard = Random(0x835F18)
    modes = tuple(i << 22 for i in range(16))
    cas = []
    for distance in (0, *range(1, 25), 25, 30, 43, 149, 193):
        fraction_milieu = 1 << (distance - 1) if 1 <= distance <= 23 else 0
        fractions = {0, 1, 0x7FFFFF}
        for multiplicateur in (1, 3):
            for delta in (-1, 0, 1):
                proche = multiplicateur * fraction_milieu + delta
                if 0 <= proche < 0x800000:
                    fractions.add(proche)
        cas.extend((signe | ((193 - distance) << 23) | fraction, suite, mode)
                   for signe, fraction, suite, mode in product((0, 1 << 31), fractions,
                       (0x88, 0x40000088, 0xC0000088), modes))
    cas.extend((hasard.randrange(194) << 23 | hasard.getrandbits(23) | hasard.getrandbits(1) << 31,
                hasard.choice((0x88, 0x40000088, 0xC0000088)), hasard.choice(modes))
               for _ in range(8192))
    for motif, continuation, fpscr in cas:
        fpscr |= hasard.choice((0, 1, 2, 4, 8, 16, 0x80))
        natif, avant, apres = thumb.executer_etat(0x00835F18, False, fpscr, motif, 0, continuation, 0)
        etat = c.c_uint32(avant)
        attendu = reduire(motif, continuation, c.byref(etat))
        assert (natif, apres) == (attendu, etat.value), (
            hex(motif), hex(continuation), hex(avant), hex(natif), hex(apres), hex(attendu), hex(etat.value)
        )

    fractions = (0, 1, 0x7FFFFF, *(hasard.getrandbits(23) for _ in range(256)))
    for signe, fraction, mode in product((0, 1 << 31), fractions, modes):
        motif = signe | fraction
        natif, avant, apres = thumb.executer_etat(0x00836016, False, mode, motif, 0, 0x88, 0)
        assert (natif, apres) == (conserver(motif, avant), avant), hex(motif)
    return ((0x00835F18, len(cas)), (0x00836016, 2 * len(fractions) * len(modes)))


def verifier_extension(thumb, dll):
    adresse = 0x00835E04
    fonction = dll.ble_etendre_fraction_speciale32
    fonction.restype = c.c_uint64
    fonction.argtypes = (c.c_uint32,)
    hasard = Random(adresse)
    cas = (0, 1, 0x7FC00000, 0xFFC00000, 0xFFFFFFFF, 0x80000000,
           *(hasard.getrandbits(32) for _ in range(8192)))
    passages = []

    def relever(cpu, pc, taille, donnees):
        passages.append(cpu.reg_read(UC_ARM_REG_R0))

    hook = thumb.cpu.hook_add(UC_HOOK_CODE, relever, begin=adresse, end=adresse)
    try:
        for signe, charge in product((0, 1 << 31), range(32)):
            motif = signe | 0x7FC00000 | charge
            passages.clear()
            natif, avant, apres = thumb.executer_etat(0x00835D98, True, 0, motif, 0, 0, 0)
            assert passages == [motif] and (natif, apres) == (fonction(motif), avant), (
                hex(motif), [hex(v) for v in passages], hex(natif), hex(apres)
            )
        for motif in cas:
            passages.clear()
            fpscr = (hasard.randrange(16) << 22) | hasard.randrange(32)
            natif, avant, apres = thumb.executer_etat(adresse, True, fpscr, motif, 0, 0, 0)
            assert passages == [motif] and (natif, apres) == (fonction(motif), avant), hex(motif)
    finally:
        thumb.cpu.hook_del(hook)
    return adresse, len(cas) + 64


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    image = Path(__file__).resolve().parents[1] / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin"
    thumb = AppPatchNumerique(extract_app_patch(image.read_bytes()))
    rapports = [verifier_repartiteur(thumb, dll, large) for large in (False, True)]
    rapports.extend(verifier_sous_depassement(thumb, dll))
    rapports.append(verifier_extension(thumb, dll))
    for adresse, total in rapports:
        print(f"0x{adresse:08X} : {total} cas concordants")
    print(f"Total : {sum(total for _, total in rapports)} comparaisons exactes")


if __name__ == "__main__":
    main()
