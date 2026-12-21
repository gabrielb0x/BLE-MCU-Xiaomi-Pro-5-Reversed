"""Vérifier le calcul et la projection de la variation de tension du BMS."""

from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, unpack
import sys

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_PC

RACINE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(RACINE))
from verifier_routines import RETOUR, RoutineThumb


BASE = 0x08002000
COMPTE_GROUPE = 0x2000000C
REFERENCE = 0x20000010
SOMME_CELLULES = 0x20000F95
VARIATION = 0x20000F81
MARQUE = 0x2000008C
PROJECTION = 0x20001084


def estimer(groupes, reference, somme, variation):
    if groupes < 2160:
        return groupes, reference, variation, 0, False
    if somme >= reference:
        return 0, somme, variation, 0, False
    difference = reference - somme
    rapport = ((difference * 10000) & 0xFFFFFFFF) // 18200
    return 0, reference, max(40, min(10000, rapport)), difference, True


def projeter(variation):
    bornee = max(120, min(10000, variation))
    return bornee, (bornee & 0xFF) // 40


def lire(thumb, adresse):
    return unpack("<I", thumb.cpu.mem_read(adresse, 4))[0]


def ecrire(thumb, adresse, valeur):
    thumb.cpu.mem_write(adresse, pack("<I", valeur))


def verifier_calcul(thumb):
    tensions = (20000, 36400, 40000, 50000, 54600, 58000, 65000)
    cas = list(product((0, 1, 2159, 2160, 2161), tensions, tensions))
    for difference in (0, 1, 71, 72, 73, 74, 217, 218, 219, 220, 18199, 18200, 18201):
        cas.append((2160, 54600, 54600 - difference))
    hasard = Random(0x080132BC)
    cas.extend((hasard.choice((2159, 2160, 2161)), hasard.randrange(20000, 65001),
                hasard.randrange(20000, 65001)) for _ in range(4096))
    for groupes, reference, somme in cas:
        initial = hasard.randrange(10001)
        marque = hasard.getrandbits(32)
        for adresse, valeur in ((COMPTE_GROUPE, groupes), (REFERENCE, reference),
                                 (SOMME_CELLULES, somme), (VARIATION, initial), (MARQUE, marque)):
            ecrire(thumb, adresse, valeur)
        attendu = estimer(groupes, reference, somme, initial)
        resultat = thumb.executer(0x080132BC, 0x0801333A)
        assert (lire(thumb, COMPTE_GROUPE), lire(thumb, REFERENCE),
                lire(thumb, VARIATION), resultat) == attendu[:4]
        assert lire(thumb, MARQUE) == (marque | 0x8000 if attendu[4] else marque)
        assert lire(thumb, SOMME_CELLULES) == somme
    return len(cas)


def verifier_reference(thumb):
    tensions = (20000, 36400, 40000, 50000, 54600, 58000, 65000)
    for somme in tensions:
        ecrire(thumb, SOMME_CELLULES, somme)
        ecrire(thumb, COMPTE_GROUPE, 2160)
        ecrire(thumb, REFERENCE, 65432)
        ecrire(thumb, 0x20000008, 123)
        ecrire(thumb, VARIATION, 1000)
        thumb.executer(0x080194FC, 0x08019512)
        assert lire(thumb, 0x20000008) == lire(thumb, COMPTE_GROUPE) == 0
        assert lire(thumb, REFERENCE) == somme
        assert lire(thumb, VARIATION) == 1000
    return len(tensions)


def verifier_projection(thumb):
    debut, fin = 0x08015888, 0x080158BE
    crochet = thumb.cpu.hook_add(UC_HOOK_CODE, lambda cpu, pc, taille, _: cpu.emu_stop(),
                                 begin=fin, end=fin)
    cas = range(10002)
    try:
        for variation in cas:
            ecrire(thumb, VARIATION, variation)
            avant = bytes(range(10))
            thumb.cpu.mem_write(PROJECTION, avant)
            thumb.cpu.emu_start(debut | 1, RETOUR, count=32)
            assert thumb.cpu.reg_read(UC_ARM_REG_PC) == fin
            bornee, octet = projeter(variation)
            assert lire(thumb, VARIATION) == bornee
            assert thumb.cpu.mem_read(PROJECTION, 10) == avant[:7] + bytes((octet,)) + avant[8:]
    finally:
        thumb.cpu.hook_del(crochet)
    return len(cas)


def main():
    image = (RACINE / "xiaomi.scooter.5pro-mcu-0007.bin").read_bytes()[:0x19800]
    assert sha256(image).hexdigest() == "f60ef240f120317a2b9c02515ed3393a395e378ca039a7d86c0715a9533a46e3"
    thumb = RoutineThumb(image, BASE)
    print(f"{verifier_calcul(thumb)} calculs de variation et transitions de reference")
    print(f"{verifier_reference(thumb)} initialisations de reference")
    print(f"{verifier_projection(thumb)} projections de l'octet et des octets voisins")


if __name__ == "__main__":
    main()
