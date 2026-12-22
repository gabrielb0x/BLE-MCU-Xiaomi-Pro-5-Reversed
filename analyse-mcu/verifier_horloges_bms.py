"""Vérifier le calcul des six fréquences du BMS à partir de registres simulés."""

from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, unpack, unpack_from
import sys

from unicorn import UC_HOOK_MEM_WRITE, UC_PROT_READ

RACINE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(RACINE))
from verifier_routines import DONNEES, RAM, RoutineThumb


BASE = 0x08002000
LECTEUR = (0x0800E708, 0x0800E836)
RCC = 0x40021000
FREQUENCE_OSCILLATEUR = (100000, 200000, 400000, 800000, 1000000, 2000000, 4000000)
DECALAGES = (0, 0, 0, 0, 1, 2, 3, 4, 1, 2, 3, 4, 6, 7, 8, 9)
DIVISEURS_AHB = (1, 2, 4, 6, 8, 10, 12, 16, 32, 32, 32, 32, 32, 32, 32, 32)
DIVISEURS_PLL = (1, 2, 4, 6, 8, 10, 12, 16, 32, 64, 128, 256, 256, 256, 256, 256)


def frequences(config, oscillateur, derivees, pll):
    """Calcul sur des valeurs instantanées de registre, en unités de fréquence."""
    multiplicateur = ((config >> 18) & 15) + (17 if config & (1 << 27) else 2)
    if config & (1 << 16):
        source = 8000000 if config & (1 << 17) else 16000000
    else:
        source = 8000000 if pll & 1 else 16000000
    horloge_pll = multiplicateur * source // (2 if pll & 2 else 1)

    selection = (config >> 2) & 3
    if selection == 0:
        systeme = FREQUENCE_OSCILLATEUR[(oscillateur >> 4) & 7]
    elif selection == 3:
        systeme = horloge_pll
    else:
        systeme = 16000000
    ahb = systeme >> DECALAGES[(config >> 4) & 15]
    apb1 = ahb >> DECALAGES[(config >> 8) & 7]
    apb2 = ahb >> DECALAGES[(config >> 11) & 7]
    derivee_pll = horloge_pll // DIVISEURS_PLL[(derivees >> 4) & 15]
    derivee_ahb = ahb // DIVISEURS_AHB[derivees & 15]
    return systeme, ahb, apb1, apb2, derivee_pll, derivee_ahb


def verifier_tables(image):
    for adresse, format_, attendu in (
        (0x0801A8E0, "<16B", DECALAGES),
        (0x0801A8F0, "<16B", DIVISEURS_AHB),
        (0x0801A900, "<16H", DIVISEURS_PLL),
        (0x0801A920, "<7I", FREQUENCE_OSCILLATEUR),
    ):
        assert unpack_from(format_, image, adresse - BASE) == attendu


def verifier_lectures(thumb):
    # La page de registres simulés est en lecture seule du point de vue du Thumb.
    # Seul le tableau de six mots produit par le lecteur est dans une RAM de sortie.
    thumb.cpu.mem_map(RCC, 0x1000, UC_PROT_READ)
    ecritures = []
    limite_pile = RAM + 0x7FF0

    def controler_ecriture(cpu, acces, adresse, taille, valeur, donnees):
        if not (limite_pile - 32 <= adresse and adresse + taille <= limite_pile):
            ecritures.append((adresse, taille))

    crochet = thumb.cpu.hook_add(UC_HOOK_MEM_WRITE, controler_ecriture)
    rng = Random(0x0800E708)
    cas = []
    for selection, source, division, extension, multiplicateur in product(
            range(4), range(4), range(4), range(2), (0, 1, 7, 15)):
        config = ((selection << 2) | (source << 16) | (extension << 27)
                  | (multiplicateur << 18) | (division << 4))
        cas.append((config, 0x60, 0, division))
    for _ in range(4096):
        config = rng.getrandbits(32)
        oscillateur = (rng.getrandbits(32) & ~0x70) | (rng.randrange(7) << 4)
        derivees, pll = rng.getrandbits(32), rng.getrandbits(32)
        cas.append((config, oscillateur, derivees, pll))
    # État nominal retenu juste avant la configuration de SysTick.
    cas.append((0xC, 0x60, 0, 1))
    assert frequences(*cas[-1]) == (16000000,) * 6

    try:
        for config, oscillateur, derivees, pll in cas:
            for offset, mot in ((4, config), (0x24, oscillateur),
                                (0x2C, derivees), (0x40, pll)):
                thumb.cpu.mem_write(RCC + offset, pack("<I", mot))
            avant = rng.randbytes(32)
            thumb.cpu.mem_write(DONNEES - 4, avant)
            ecritures.clear()
            thumb.executer(*LECTEUR, DONNEES)
            sortie = bytes(thumb.cpu.mem_read(DONNEES - 4, 32))
            attendu = frequences(config, oscillateur, derivees, pll)
            assert unpack("<6I", sortie[4:28]) == attendu
            assert sortie[:4] == avant[:4] and sortie[28:] == avant[28:]
            assert sorted(ecritures) == [(DONNEES + 4 * i, 4) for i in range(6)]
    finally:
        thumb.cpu.hook_del(crochet)
    return len(cas)


def main():
    image = (RACINE / "xiaomi.scooter.5pro-mcu-0007.bin").read_bytes()[:0x19800]
    assert sha256(image).hexdigest() == "f60ef240f120317a2b9c02515ed3393a395e378ca039a7d86c0715a9533a46e3"
    verifier_tables(image)
    print(f"{verifier_lectures(RoutineThumb(image, BASE))} lectures de six fréquences concordantes")


if __name__ == "__main__":
    main()
