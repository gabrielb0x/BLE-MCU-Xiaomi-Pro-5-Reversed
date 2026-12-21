"""Vérifier en RAM synthétique les cumuls de consommation publiés par le BMS."""

from dataclasses import dataclass
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import pack_into, unpack_from
import sys

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_PC

RACINE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(RACINE))
from verifier_routines import RETOUR, RoutineThumb


BASE = 0x08002000
RAM = 0x20000000
TAILLE = 0x1400
MASQUE = 0xFFFFFFFF


@dataclass(frozen=True)
class Cumul:
    total: int
    reste: int
    depuis_save: int
    rappel: int = 0


@dataclass(frozen=True)
class Compteur:
    debut: int
    fin: int
    total: int
    reste: int
    depuis_save: int
    rappel: int
    diviseur: int
    seuil_save: int
    facteur_depart: int
    bit_save: int


ENERGIE = Compteur(0x0800B57C, 0x0800B64E, 0xF79, 0x64, 0x68, 0x59,
                   1800000, 40, 954, 0x2000)
CHARGE = Compteur(0x0800B490, 0x0800B55C, 0xF7D, 0x6C, 0x70, 0x5A,
                  3600, 1000, 10000, 0x4000)


def pas(compteur, etat, reference, classe, echantillon):
    """Un appel de l'accumulateur, à partir de la mesure instantanée déjà publiée."""
    total, reste, depuis_save = etat.total, etat.reste, etat.depuis_save
    sauvegarder = False
    if etat.rappel and reference and total < compteur.facteur_depart:
        total = (reference * compteur.facteur_depart) & MASQUE
        sauvegarder = True
    if classe == 1:
        reste = (reste + echantillon) & MASQUE
        if reste > compteur.diviseur:
            increment, reste = divmod(reste, compteur.diviseur)
            total = (total + increment) & MASQUE
            depuis_save = (depuis_save + increment) & MASQUE
            if depuis_save > compteur.seuil_save:
                depuis_save %= compteur.seuil_save
                sauvegarder = True
    return Cumul(total, reste, depuis_save), sauvegarder


def deposer(ram, compteur, etat):
    for offset, mot in ((compteur.total, etat.total), (compteur.reste, etat.reste),
                        (compteur.depuis_save, etat.depuis_save)):
        pack_into("<I", ram, offset, mot)
    ram[compteur.rappel] = etat.rappel


def projeter(energie, charge):
    energie = (energie // 2 + energie % 2) & 0xFFFFFF
    charge = (charge // 1000 + (charge % 1000 >= 500)) & 0xFFFF
    return energie.to_bytes(3, "big") + charge.to_bytes(2, "big")


def verifier_pas(thumb, ram, etats, reference, courant, somme):
    classe = 1 if courant <= -100 else (0 if courant >= 100 else 2)
    magnitude = abs(courant)
    ram[0x80] = classe
    pack_into("<I", ram, 0xFBF, magnitude)
    pack_into("<I", ram, 0xF95, somme)
    pack_into("<I", ram, 0x136A, reference)
    for compteur, etat in zip((ENERGIE, CHARGE), etats):
        deposer(ram, compteur, etat)
    thumb.cpu.mem_write(RAM, bytes(ram))

    echantillon_energie = ((magnitude * somme) & MASQUE) // 1000
    nouveaux = []
    for compteur, etat, echantillon in zip((ENERGIE, CHARGE), etats,
                                          (echantillon_energie, magnitude)):
        nouveau, sauvegarder = pas(compteur, etat, reference, classe, echantillon)
        deposer(ram, compteur, nouveau)
        if sauvegarder:
            marque = unpack_from("<I", ram, 0x8C)[0]
            pack_into("<I", ram, 0x8C, marque | compteur.bit_save)
        thumb.executer(compteur.debut, compteur.fin)
        assert thumb.cpu.mem_read(RAM, TAILLE) == ram
        nouveaux.append(nouveau)
    return tuple(nouveaux)


def verifier_etats(thumb, rng):
    tensions = (36000, 50000, 54600)
    courants = (-18000, -3600, -100, 0, 50, 100, 10000)
    cas = list(product(tensions, courants, (-1, 0, 1), (-1, 0, 1)))
    for somme, courant, reste, save in cas:
        energie = Cumul(5000, ENERGIE.diviseur + reste, ENERGIE.seuil_save + save)
        charge = Cumul(20000, CHARGE.diviseur + reste, CHARGE.seuil_save + save)
        verifier_pas(thumb, bytearray(rng.randbytes(TAILLE)), (energie, charge), 0, courant, somme)

    # Vérifier aussi les valeurs d'entrée antérieures consultées au premier passage.
    initiaux = list(product((0, 1), (0, 1, 20), (0, 1, 2), (-2000, 0, 2000)))
    for decalage, reference, rappel, courant in initiaux:
        energie = Cumul(ENERGIE.facteur_depart + decalage, 0, 0, rappel)
        charge = Cumul(CHARGE.facteur_depart + decalage, 0, 0, rappel)
        verifier_pas(thumb, bytearray(rng.randbytes(TAILLE)), (energie, charge),
                     reference, courant, 50000)

    for _ in range(2048):
        etats = tuple(Cumul(rng.randrange(10000000), rng.randrange(c.diviseur + 1),
                            rng.randrange(c.seuil_save + 1)) for c in (ENERGIE, CHARGE))
        verifier_pas(thumb, bytearray(rng.randbytes(TAILLE)), etats, 0,
                     rng.randrange(-20000, 20001), rng.randrange(36400, 54601))
    return len(cas) + len(initiaux) + 2048


def verifier_sequence(thumb):
    ram = bytearray(TAILLE)
    etats = (Cumul(0, 0, 0), Cumul(0, 0, 0))
    for _ in range(3600):
        etats = verifier_pas(thumb, ram, etats, 0, -2000, 50000)
    assert etats[0].total == 199 and etats[0].reste == ENERGIE.diviseur
    assert etats[1].total == 1999 and etats[1].reste == CHARGE.diviseur
    for _ in range(10):
        etats = verifier_pas(thumb, ram, etats, 0, 2000, 50000)
    assert etats[0].total == 199 and etats[1].total == 1999
    assert projeter(etats[0].total, etats[1].total) == bytes.fromhex("0000640002")
    return 3610


def verifier_projection(thumb, rng):
    debut, fin = 0x08015810, 0x08015878
    crochet = thumb.cpu.hook_add(UC_HOOK_CODE, lambda cpu, pc, taille, _: cpu.emu_stop(),
                                 begin=fin, end=fin)
    bornes_energie = (0, 1, 2, 3, 199, 200, 201, 1999999, 2000000)
    bornes_charge = (0, 1, 499, 500, 501, 999, 1000, 1499, 1500, 1501, 1999, 2000)
    cas = list(product(bornes_energie, bornes_charge))
    cas.extend((rng.randrange(5000000), rng.randrange(50000000)) for _ in range(1024))
    try:
        for energie, charge in cas:
            ram = bytearray(rng.randbytes(TAILLE))
            pack_into("<II", ram, ENERGIE.total, energie, charge)
            thumb.cpu.mem_write(RAM, bytes(ram))
            ram[0x1084:0x1089] = projeter(energie, charge)
            thumb.cpu.emu_start(debut | 1, RETOUR, count=64)
            assert thumb.cpu.reg_read(UC_ARM_REG_PC) == fin
            assert thumb.cpu.mem_read(RAM, TAILLE) == ram
    finally:
        thumb.cpu.hook_del(crochet)
    return len(cas)


def main():
    image = (RACINE / "xiaomi.scooter.5pro-mcu-0007.bin").read_bytes()[:0x19800]
    assert sha256(image).hexdigest() == "f60ef240f120317a2b9c02515ed3393a395e378ca039a7d86c0715a9533a46e3"
    thumb = RoutineThumb(image, BASE)
    rng = Random(0x0800B490)
    print(f"{verifier_etats(thumb, rng)} états des deux cumuls concordants")
    print(f"{verifier_sequence(thumb)} passages successifs concordants")
    print(f"{verifier_projection(thumb, rng)} projections de métadonnées concordantes")


if __name__ == "__main__":
    main()
