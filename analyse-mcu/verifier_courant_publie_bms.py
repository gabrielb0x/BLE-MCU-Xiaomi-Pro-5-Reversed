"""Vérifier le lissage et la conversion de la mesure de courant du BMS."""

from hashlib import sha256
from pathlib import Path
from random import Random
from struct import pack, unpack
import sys

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_PC, UC_ARM_REG_R1, UC_ARM_REG_R5, UC_ARM_REG_R9, UC_ARM_REG_SP

RACINE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(RACINE))
from verifier_routines import DONNEES, RAM, RETOUR, RoutineThumb


BASE = 0x08002000
COMPTEUR = RAM + 0x7A
FENETRE = RAM + 0xF3C
SOURCE = RAM + 0x162F
PUBLICATION = RAM + 0x106E


def quotient_signe(numerateur, diviseur):
    magnitude = abs(numerateur) // diviseur
    return -magnitude if numerateur < 0 else magnitude


def tranche(thumb, debut, fin, appels=()):
    plages = ((debut, fin), *appels)

    def controler(cpu, pc, taille, donnees):
        if pc == fin:
            cpu.emu_stop()
        else:
            assert any(a <= pc and pc + taille <= b for a, b in plages), hex(pc)

    thumb.cpu.reg_write(UC_ARM_REG_SP, RAM + 0x7FF0)
    hook = thumb.cpu.hook_add(UC_HOOK_CODE, controler)
    try:
        thumb.cpu.emu_start(debut | 1, RETOUR, count=256)
        assert thumb.cpu.reg_read(UC_ARM_REG_PC) == fin
    finally:
        thumb.cpu.hook_del(hook)


def verifier_sequence(thumb, sequence):
    thumb.cpu.mem_write(COMPTEUR - 1, bytes((0xA5, 0, 0, 0x5A)))
    avant_fenetre = b"\xA5" * 44
    thumb.cpu.mem_write(FENETRE - 2, avant_fenetre)
    bloc = bytes(range(9))
    mesures = []

    for passage, mesure_brute in enumerate(sequence, start=1):
        mesures.append(mesure_brute * 10)
        fenetre = mesures[-10:]
        moyenne = quotient_signe(sum(fenetre), len(fenetre))
        indice = max(passage - 10, 0) % 10
        courant = abs(moyenne) // 10
        if moyenne < 0:
            courant |= 0x8000

        # Le producteur charge le demi-mot d'origine et appelle le filtre.
        thumb.cpu.mem_write(SOURCE, pack("<h", mesure_brute))
        tranche(thumb, 0x080153DA, 0x0801540C, ((0x08006D48, 0x08006DD2),))
        assert thumb.cpu.reg_read(UC_ARM_REG_R5) == moyenne & 0xFFFFFFFF
        assert thumb.cpu.reg_read(UC_ARM_REG_R9) == courant
        assert thumb.cpu.mem_read(COMPTEUR - 1, 4) == bytes((0xA5, len(fenetre), indice, 0x5A))

        # La chronologie du modèle détermine directement la position de chaque
        # échantillon récent dans le tampon circulaire physique.
        attendu = bytearray(avant_fenetre)
        for rang in range(passage - len(fenetre), passage):
            position = 2 + 4 * (rang % 10)
            attendu[position:position + 4] = pack("<i", mesures[rang])
        assert thumb.cpu.mem_read(FENETRE - 2, len(attendu)) == attendu

        thumb.cpu.mem_write(PUBLICATION, bloc)
        thumb.cpu.reg_write(UC_ARM_REG_R1, PUBLICATION)
        tranche(thumb, 0x0801554A, 0x08015554)
        assert thumb.cpu.mem_read(PUBLICATION, 9) == bloc[:4] + pack(">H", courant) + bloc[6:]

    return len(sequence)


def main():
    image = (RACINE / "xiaomi.scooter.5pro-mcu-0007.bin").read_bytes()[:0x19800]
    assert sha256(image).hexdigest() == "f60ef240f120317a2b9c02515ed3393a395e378ca039a7d86c0715a9533a46e3"
    thumb = RoutineThumb(image, BASE)
    thumb.executer(0x0800352A, 0x08003580, 0x0801AD48, RAM, 0xF10)
    assert thumb.cpu.mem_read(COMPTEUR, 2) == b"\x00\x00"
    thumb.cpu.mem_write(DONNEES, b"\x00")
    entree = thumb.executer(0x0800783C, 0x08007870, 0x44, DONNEES)
    assert entree == RAM + 0x94C
    assert thumb.cpu.mem_read(DONNEES, 1) == b"\x01"
    descripteur = unpack("<I", thumb.cpu.mem_read(entree, 4))[0]
    assert descripteur == RAM + 0x828
    assert unpack("<5I", thumb.cpu.mem_read(descripteur, 20)) == (0x100, PUBLICATION, 9, 0, 0)

    hasard = Random(0x08006D48)
    sequences = (
        [1000] * 16 + [0] * 16,
        [-1000] * 16 + [0] * 16,
        [-1] + [0] * 12,
        [1] + [0] * 12,
        [0] * 10 + [2000] * 10 + [-2000] * 10 + [0] * 10,
        list(range(-20, 21)),
        [hasard.randrange(-4000, 4001) for _ in range(4096)],
    )
    total = sum(verifier_sequence(thumb, sequence) for sequence in sequences)
    print(f"{total} mesures lissées et publiées concordantes ({len(sequences)} séquences)")


if __name__ == "__main__":
    main()
