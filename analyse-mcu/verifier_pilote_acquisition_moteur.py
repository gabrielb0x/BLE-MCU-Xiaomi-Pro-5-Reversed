"""Comparer les états du pilote ADC et de son transfert, en RAM et registres simulés."""

import argparse
import ctypes as c
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from struct import pack
import sys

RACINE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(RACINE))
from verifier_routines import DONNEES, RAM, RETOUR, RoutineThumb  # noqa: E402
from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_WRITE  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_PRIMASK, UC_ARM_REG_R0, UC_ARM_REG_R1,
    UC_ARM_REG_SP,
)


ADC = 0x40012400
TRANSFERT = 0x40020000
DESCRIPTION = DONNEES
RANG = DONNEES + 0x80
MotsAdc = c.c_uint32 * 32
MotsTransfert = c.c_uint32 * 128
Description = c.c_uint8 * 0x50
DescriptionRang = c.c_uint8 * 0x10


class Instantane(c.Structure):
    _fields_ = [
        ("adc", MotsAdc),
        ("transfert", MotsTransfert),
        ("activation_irq", c.c_uint32),
        ("attente_irq", c.c_uint32),
        ("priorite_irq12", c.c_uint32),
        ("priorite_groupe_08", c.c_uint32),
    ]


REGISTRES = (
    ("adc", ADC, 128),
    ("transfert", TRANSFERT, 512),
    ("activation_irq", 0xE000E100, 4),
    ("attente_irq", 0xE000E280, 4),
    ("priorite_irq12", 0xE000E40C, 4),
    ("priorite_groupe_08", 0xE000E408, 4),
)


def image_moteur():
    paquet = (RACINE / "xiaomi.scooter.5pro-mcu-0007.bin").read_bytes()
    moteur = paquet[0x19880:0x24710]
    empreinte = "e655f3d61d4995b34294b87ca54d0b2b03ec523018d41e9be80e6bdc8527f4b6"
    if sha256(moteur).hexdigest() != empreinte:
        raise ValueError("Empreinte inattendue pour l'image secondaire")
    return moteur


def fonction(dll, nom, retour, *arguments):
    modele = getattr(dll, nom)
    modele.argtypes = arguments
    modele.restype = retour
    return modele


def description_compatible(rng):
    octets = bytearray(rng.randbytes(0x50))
    octets[:4] = pack("<I", ADC)
    for index, cardinal in ((4, 2), (0x0b, 5), (0x0c, 6), (0x0a, 4), (6, 16), (9, 8)):
        octets[index] = rng.randrange(cardinal)
    octets[8] = rng.choice((0, 1, 2, 3, 255))
    octets[0x39] = rng.choice((0, 1, 2, 255))
    return Description.from_buffer_copy(octets)


def description_rang(rng, canal, rang, classe, option, champ, seuil):
    octets = bytes([canal, rang]) + rng.randbytes(2) + pack("<II", champ, seuil)
    octets += bytes([classe, option]) + rng.randbytes(2)
    return DescriptionRang.from_buffer_copy(octets)


def atteindre_assertion(thumb, adresse, boucle, *arguments):
    cpu = thumb.cpu
    cpu.reg_write(UC_ARM_REG_PRIMASK, 0)
    cpu.reg_write(UC_ARM_REG_LR, RETOUR | 1)
    cpu.reg_write(UC_ARM_REG_SP, RAM + 0x7FF0)
    for registre, valeur in zip((UC_ARM_REG_R0, UC_ARM_REG_R1), arguments):
        cpu.reg_write(registre, valeur)
    garde = cpu.hook_add(UC_HOOK_CODE, lambda cpu, *_: cpu.emu_stop(), begin=boucle, end=boucle)
    try:
        cpu.emu_start(adresse | 1, RETOUR, count=1000)
        assert cpu.reg_read(UC_ARM_REG_PC) == boucle, hex(adresse)
        assert cpu.reg_read(UC_ARM_REG_PRIMASK) & 1
    finally:
        cpu.hook_del(garde)
        cpu.reg_write(UC_ARM_REG_PRIMASK, 0)


def verifier_pilote(thumb, dll, rng):
    u32 = c.c_uint32
    reset = fonction(dll, "moteur_adc_reinitialiser", u32, MotsAdc, Description)
    preparer = fonction(dll, "moteur_adc_preparer", u32, MotsAdc, Description)
    ajouter = fonction(dll, "moteur_adc_decrire_rang", u32, MotsAdc, Description, DescriptionRang)
    selectionner = fonction(dll, "moteur_adc_selectionner", u32, MotsAdc, u32)
    comptes = {a: 0 for a in (0x8738, 0x8428, 0x8598, 0x83F4)}

    def comparer(adresse, fin, modele, description, rang=None, selection=None, boucle=None):
        registres = MotsAdc.from_buffer_copy(rng.randbytes(128))
        avant = bytes(registres), bytes(description)
        thumb.cpu.mem_write(ADC, avant[0])
        thumb.cpu.mem_write(DESCRIPTION, avant[1])
        if rang is not None:
            thumb.cpu.mem_write(RANG, bytes(rang))
        arguments = (DESCRIPTION, RANG) if rang is not None else (DESCRIPTION,)
        if selection is not None:
            arguments = (DESCRIPTION, selection)
            resultat = modele(registres, selection)
        elif rang is not None:
            resultat = modele(registres, description, rang)
        else:
            resultat = modele(registres, description)
        if boucle is not None:
            atteindre_assertion(thumb, adresse, boucle, *arguments)
            assert resultat == 2
            assert (bytes(registres), bytes(description)) == avant
        else:
            appels = ((0x8738, 0x877C),) if adresse == 0x8428 else ()
            natif = thumb.executer(adresse, fin, *arguments, appels=appels)
            if selection is None:
                assert natif == resultat, (hex(adresse), resultat, natif)
        assert thumb.cpu.mem_read(ADC, 128) == bytes(registres), (
            hex(adresse), avant[0].hex(), bytes(registres).hex(), thumb.cpu.mem_read(ADC, 128).hex()
        )
        assert thumb.cpu.mem_read(DESCRIPTION, 80) == bytes(description), hex(adresse)
        comptes[adresse] += 1

    for _ in range(384):
        description = Description.from_buffer_copy(rng.randbytes(80))
        description[:4] = pack("<I", ADC)
        comparer(0x8738, 0x877C, reset, description)

    for mode, etat in product((0, 1, 2, 3, 255), (0, 1, 2, 255)):
        for _ in range(32):
            description = description_compatible(rng)
            description[8] = mode
            description[0x39] = etat
            comparer(0x8428, 0x8594, preparer, description)
    for index, premier_invalide, boucle in (
        (0, 1, 0x8436), (4, 2, 0x8444), (0x0b, 5, 0x845E), (0x0c, 6, 0x847C),
        (0x0a, 4, 0x8492), (6, 16, 0x849C), (9, 8, 0x84A6),
    ):
        for valeur in (premier_invalide, 255):
            description = description_compatible(rng)
            description[index] = valeur
            comparer(0x8428, 0x8594, preparer, description, boucle=boucle)

    for canal, numero, classe, option, mode in product(
        range(19), range(5), range(4), (0, 1, 2, 255), (0, 2)
    ):
        description = description_compatible(rng)
        description[8] = mode
        champ = rng.choice((0, 4, 255, 256, 0xFFFFFFFF, rng.getrandbits(32)))
        rang = description_rang(rng, canal, numero, classe, option, champ, rng.randrange(4096))
        comparer(0x8598, 0x8734, ajouter, description, rang=rang)
    for index, format_entree, valeur, boucle in (
        (0, "B", 19, 0x85A4), (1, "B", 5, 0x85AE),
        (8, "I", 4096, 0x85BA), (0x0c, "B", 4, 0x85C4),
    ):
        rang = description_rang(rng, 18, 4, 3, 1, 0, 4095)
        entree = pack("<" + format_entree, valeur)
        rang[index:index + len(entree)] = entree
        comparer(0x8598, 0x8734, ajouter, description_compatible(rng), rang=rang, boucle=boucle)

    acceptes = tuple(1 << i for i in range(8)) + (0x8000,)
    rejets = tuple(v for v in range(0x100) if v not in acceptes) + (0x100, 0x8001, 0xFFFFFFFF)
    for valeur in (*acceptes, *rejets):
        comparer(0x83F4, 0x8426, selectionner, description_compatible(rng), selection=valeur,
                 boucle=None if valeur in acceptes else 0x841E)
    return comptes


def verifier_appelants(thumb, dll, rng):
    preparer_adc = fonction(dll, "moteur_preparer_acquisition", None, c.POINTER(Instantane))
    preparer_dma = fonction(dll, "moteur_preparer_transfert_acquisition", None, c.POINTER(Instantane))
    copier_dma = fonction(dll, "moteur_memoire_transfert", None, MotsTransfert, c.c_uint32, c.c_uint32)
    appels = (
        (0x020C, 0x021E), (0x83F4, 0x8426), (0x8428, 0x8594), (0x8598, 0x8734),
        (0x8738, 0x877C), (0x8304, 0x8340), (0x9CC4, 0x9D14),
    )
    comptes = {0x2830: 0, 0x292C: 0, 0x9D1C: 0}

    def lire_champ(instantane, nom, taille):
        return c.string_at(c.addressof(instantane) + getattr(Instantane, nom).offset, taille)

    for adresse, fin, modele, dependances in (
        (0x2830, 0x291E, preparer_adc, appels),
        (0x292C, 0x2996, preparer_dma, ((0x9D1C, 0x9D30),)),
    ):
        for essai in range(512):
            instantane = Instantane.from_buffer_copy(rng.randbytes(c.sizeof(Instantane)))
            if adresse == 0x292C and essai % 2 == 0:
                instantane.transfert[0x100 // 4] = 0x40012450
                instantane.transfert[0x104 // 4] = 0x20001692
                instantane.transfert[0x108 // 4] = 0x5D000041
            for nom, region, taille in REGISTRES:
                thumb.cpu.mem_write(region, lire_champ(instantane, nom, taille))
            thumb.executer(adresse, fin, appels=dependances)
            modele(c.byref(instantane))
            for nom, region, taille in REGISTRES:
                assert thumb.cpu.mem_read(region, taille) == lire_champ(instantane, nom, taille), (
                    hex(adresse), nom,
                )
            comptes[adresse] += 1

    for groupe in range(16):
        for _ in range(48):
            registres = MotsTransfert.from_buffer_copy(rng.randbytes(512))
            relatif = 0x108 + 16 * groupe
            precedent = registres[relatif // 4]
            valeur = rng.choice((precedent, rng.getrandbits(32)))
            thumb.cpu.mem_write(TRANSFERT, bytes(registres))
            ecritures = []

            def observer(cpu, acces, adresse, taille, valeur, _):
                ecritures.append((adresse, taille, valeur & 0xFFFFFFFF))

            garde = thumb.cpu.hook_add(UC_HOOK_MEM_WRITE, observer,
                                       begin=TRANSFERT, end=TRANSFERT + 511)
            try:
                thumb.executer(0x9D1C, 0x9D30, TRANSFERT, groupe, valeur)
            finally:
                thumb.cpu.hook_del(garde)
            attendu = [] if valeur == precedent else [(TRANSFERT + relatif, 4, valeur)]
            assert ecritures == attendu, (groupe, ecritures, attendu)
            copier_dma(registres, groupe, valeur)
            assert thumb.cpu.mem_read(TRANSFERT, 512) == bytes(registres), groupe
            comptes[0x9D1C] += 1
    return comptes


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    options = parser.parse_args()
    dll = c.CDLL(str(options.bibliotheque.resolve()))
    thumb = RoutineThumb(image_moteur(), 0)
    for page in (0x40012000, 0x40020000, 0xE000E000):
        thumb.cpu.mem_map(page, 0x1000)
    rng = Random(8598)
    comptes = verifier_pilote(thumb, dll, rng) | verifier_appelants(thumb, dll, rng)
    for adresse, nombre in comptes.items():
        print(f"0x{adresse:04X} : {nombre} états concordants")
    print(f"Total : {sum(comptes.values())} états concordants")


if __name__ == "__main__":
    main()
