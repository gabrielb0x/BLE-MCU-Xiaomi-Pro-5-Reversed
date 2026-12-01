"""Vérifier les trajectoires finies des exceptions et la lecture d’un mot de RAM."""

import argparse
import ctypes as c
from pathlib import Path
from random import Random
from struct import pack, unpack_from

from verifier_pilote_acquisition_moteur import RETOUR, RoutineThumb, fonction, image_moteur
from unicorn import UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC


HORLOGE = 0x20000028
GESTIONNAIRES = (0x45DC, 0x4754, 0x00DA, 0x00DE, 0x00E2)


def verifier_exceptions(thumb, dll, rng):
    modele = fonction(dll, "moteur_pc_exception", c.c_uint32, c.c_uint32, c.c_uint32)
    operations = []

    def tracer(cpu, acces, adresse, taille, valeur, donnees):
        operations.append((acces, adresse, taille, valeur))

    garde = thumb.cpu.hook_add(UC_HOOK_MEM_READ | UC_HOOK_MEM_WRITE, tracer)
    try:
        for entree in GESTIONNAIRES:
            for _ in range(256):
                retour = RETOUR + 2 * rng.randrange(2048)
                thumb.cpu.reg_write(UC_ARM_REG_LR, retour | 1)
                attendu = modele(entree, retour | 1)
                pc = entree
                operations.clear()
                for _ in range(rng.randint(2, 8)):
                    thumb.cpu.emu_start(pc | 1, retour, count=1)
                    pc = thumb.cpu.reg_read(UC_ARM_REG_PC)
                    assert pc == attendu, (hex(entree), hex(pc), hex(attendu))
                    if pc == retour:
                        break
                assert not operations
    finally:
        thumb.cpu.hook_del(garde)
    return {entree: 256 for entree in GESTIONNAIRES}


def verifier_horloge(thumb, dll, rng):
    modele = fonction(dll, "moteur_lire_mot_horloge", c.c_uint32, c.POINTER(c.c_uint32))
    for valeur in (0, 1, 0xFFFFFFFF, 0x80000000, *(rng.getrandbits(32) for _ in range(512))):
        mots = (c.c_uint32 * 3)(rng.getrandbits(32), valeur, rng.getrandbits(32))
        contenu = pack("<3I", *mots)
        thumb.cpu.mem_write(HORLOGE, contenu)
        natif = thumb.executer(0x838C, 0x8392)
        assert natif == modele(mots)
        assert bytes(thumb.cpu.mem_read(HORLOGE, len(contenu))) == contenu
    return 516


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    dll = c.CDLL(str(parser.parse_args().bibliotheque.resolve()))
    image = image_moteur()
    vecteurs = unpack_from("<48I", image)
    assert tuple(vecteurs[i] & ~1 for i in (2, 11, 3, 14)) == GESTIONNAIRES[:4]
    assert vecteurs[16:].count(GESTIONNAIRES[4] | 1) == 27
    thumb = RoutineThumb(image, 0)
    rng = Random(0x45DC838C)
    comptes = verifier_exceptions(thumb, dll, rng)
    comptes[0x838C] = verifier_horloge(thumb, dll, rng)
    for adresse, nombre in comptes.items():
        print(f"0x{adresse:04X} : {nombre} cas concordants")
    print("Total :", sum(comptes.values()))


if __name__ == "__main__":
    main()
