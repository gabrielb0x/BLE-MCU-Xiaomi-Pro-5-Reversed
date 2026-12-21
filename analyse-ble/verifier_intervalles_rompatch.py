"""Vérification locale du lecteur d'intervalle et de l'arithmétique d'horloge."""

import csv
from collections import Counter
from hashlib import sha256
from itertools import product
from pathlib import Path
from struct import pack, unpack_from

from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_WRITE
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0
from unicorn.arm_const import UC_ARM_REG_R1, UC_ARM_REG_R3, UC_ARM_REG_R7

from verifier_rompatch_utilitaires import PILE, RETOUR, RomPatchThumb


CONTEXTE = 0x00202044
FREQUENCE = 0x002000FC
DESCRIPTION = 0x0020A000
DONNEES_ANNEXES = 0x0020B000
TEMPS_ROM = 0x0020C000
RACINE = Path(__file__).resolve().parents[1]


class IntervallesThumb(RomPatchThumb):
    def __init__(self, source):
        super().__init__(source)
        self.vm.mem_map(0, 0x1000)
        self.vm.mem_write(0x4CA, source[0x4CA:0x4E0])
        self.trace = []
        self.ecritures = []
        for adresse, lire in ((0x31DC4, self.lire_caracteristique), (0x4105E, self.lire_intervalle)):
            self.vm.mem_map(adresse & ~0xFFF, 0x1000)
            self.vm.hook_add(UC_HOOK_CODE, lire, begin=adresse, end=adresse)
        self.vm.hook_add(UC_HOOK_MEM_WRITE, self.observer_ecriture)

    def observer_ecriture(self, cpu, acces, adresse, taille, valeur, donnees):
        if not (PILE - 64 <= adresse and adresse + taille <= PILE):
            self.ecritures.append((adresse, taille, valeur))

    def retour_rom(self, cpu, valeur):
        cpu.reg_write(UC_ARM_REG_R0, valeur)
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    def lire_caracteristique(self, cpu, adresse, taille, donnees):
        self.trace.append((cpu.reg_read(UC_ARM_REG_R0), cpu.reg_read(UC_ARM_REG_R1)))
        self.retour_rom(cpu, self.caracteristique)

    def lire_intervalle(self, cpu, adresse, taille, donnees):
        self.trace.append((cpu.reg_read(UC_ARM_REG_R0),))
        self.retour_rom(cpu, self.intervalle)


def verifier_frequence(thumb):
    avant = b"\xA5" * 4
    for valeur in (0, 1, 12000000, 40000000, 0xFFFFFFFF):
        thumb.vm.mem_write(FREQUENCE - 4, avant + pack("<I", valeur) + avant)
        thumb.ecritures.clear()
        assert thumb.executer(0x4CA) == 40000000
        assert thumb.vm.mem_read(FREQUENCE - 4, 12) == avant + pack("<I", 40000000) + avant
        assert thumb.ecritures == [(FREQUENCE, 4, 40000000)]

    # Seul le calcul de la grandeur de temps est exécuté, hors de la
    # routine utilisant ce résultat. Aucun périphérique n'est mappé.
    for nombre in (1, 2):
        thumb.vm.mem_write(0x00200CB8, pack("<H", nombre))
        thumb.vm.reg_write(UC_ARM_REG_R7, 0x00200CB0)
        thumb.ecritures.clear()
        thumb.vm.emu_start(0x002184B9, 0x002184D2, count=16)
        assert thumb.vm.reg_read(UC_ARM_REG_PC) == 0x002184D2
        assert thumb.vm.reg_read(UC_ARM_REG_R3) == 1000000000 // (40000000 * nombre)
        assert not thumb.ecritures
    return 5, 2


def intervalle_attendu(indice, masque_a, masque_b, mesure_a, mesure_b, caracteristique,
                       lecture, actif, present):
    """Calcul sur les champs de mesure, sans accès ROM ni adresse physique."""
    if indice < 8 or indice < 11 and masque_a and masque_b:
        valeur = mesure_a
    elif indice < 11:
        valeur = 2 * (mesure_b if masque_a else caracteristique & 0xFF)
    elif indice == 11:
        valeur = lecture if present else 10
    elif indice in (12, 13):
        if actif:
            valeur = min(mesure_b, 320) if present else 0
        else:
            valeur = min(mesure_a, 160)
    else:
        valeur = 0
    return (valeur + 1) & 0xFFFFFFFF


def verifier_lecteur(thumb):
    valeurs = (0, 1, 159, 160, 161, 319, 320, 321, 65535)
    cas = list(product((*range(16), 255), (False, True), (False, True),
                       range(len(valeurs)), (False, True), (False, True)))
    for indice, masque_a, masque_b, rang, actif, present in cas:
        mesure_a, mesure_b = valeurs[rang], valeurs[(rang + 1) % len(valeurs)]
        thumb.caracteristique = (0xA5A50000 | (rang * 31 + 1))
        thumb.intervalle = mesure_b * 16
        thumb.vm.mem_write(CONTEXTE + 0x210 + 4 * (indice % 11), pack("<I", DESCRIPTION))
        thumb.vm.mem_write(DESCRIPTION + 0x2E, pack("<H", mesure_a))
        thumb.vm.mem_write(DESCRIPTION + 0xA0, pack("<H", mesure_b))
        bit = 1 << (indice % 16)
        for adresse, masque in ((0x0020683E, masque_a), (0x0020672C, masque_b)):
            autre_bit = bit ^ 0xFFFF
            thumb.vm.mem_write(adresse, pack("<H", autre_bit | bit if masque else autre_bit))

        thumb.vm.mem_write(0x00202AB8, pack("<I", TEMPS_ROM if present else 0))
        thumb.vm.mem_write(0x00202D3C, pack("<I", DONNEES_ANNEXES if present else 0))
        thumb.vm.mem_write(DONNEES_ANNEXES + 0x1C, pack("<H", mesure_b))
        thumb.vm.mem_write(CONTEXTE + 0x1BC, pack("<H", mesure_a))
        thumb.vm.mem_write(CONTEXTE + 0x60, pack("<H", mesure_a))
        for adresse in (0x00202D1C, 0x00202AD8):
            thumb.vm.mem_write(adresse, bytes([actif]))

        thumb.trace.clear()
        thumb.ecritures.clear()
        natif = thumb.executer(0x00218980, indice)
        attendu = intervalle_attendu(indice, masque_a, masque_b, mesure_a, mesure_b,
                                     thumb.caracteristique, thumb.intervalle, actif, present)
        assert natif == attendu, (indice, masque_a, masque_b, rang, actif, present, natif, attendu)
        if indice in (8, 9, 10) and not masque_a:
            assert thumb.trace == [(indice, 0x17)]
        elif indice == 11 and present:
            assert thumb.trace == [(TEMPS_ROM,)]
        else:
            assert not thumb.trace
        assert not thumb.ecritures
    return len(cas)


def compter_relais(source):
    """Vérifier le recensement des relais sans ajouter d'entrées à la couverture."""
    inventory = RACINE / "analyse-ble/inventaire-fonctions.tsv"
    with inventory.open(encoding="utf-8-sig", newline="") as fichier:
        lignes = [r for r in csv.DictReader(fichier, delimiter="\t") if r["image"] == "RomPatch 1"]
    assert len(lignes) == 168
    relais = [r for r in lignes if r["nom_outil"].startswith("thunk_EXT_FUN_")]

    def immediate(demi_mot_haut, demi_mot_bas):
        return (((demi_mot_haut & 15) << 12) | (((demi_mot_haut >> 10) & 1) << 11)
                | (((demi_mot_bas >> 12) & 7) << 8) | (demi_mot_bas & 255))

    classes = Counter()
    for r in relais:
        offset = int(r["offset_dans_image"], 16)
        a, b, d, e, f = unpack_from("<5H", source, offset)
        assert a & 0xFBF0 == 0xF240 and d & 0xFBF0 == 0xF2C0
        assert (b >> 8) & 15 == (e >> 8) & 15 == 12 and f == 0x4760
        cible = immediate(a, b) | (immediate(d, e) << 16)
        assert cible == (int(r["nom_outil"].split("_")[-1], 16) | 1)
        if cible < 0x80000:
            classes["ROM"] += 1
        elif 0x00200000 <= cible < 0x00217DCC:
            classes["autre_ram"] += 1
        elif 0x00217DCC <= cible < 0x0021BFF8:
            classes["rompatch_2"] += 1
        else:
            raise AssertionError("Plage inconnue")
    assert classes == {"ROM": 93, "autre_ram": 8, "rompatch_2": 14}
    print(f"{len(relais)} relais vérifiés sur {len(lignes)} entrées inventoriées du RomPatch 1")


def main():
    source = (RACINE / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    assert sha256(source).hexdigest() == "061d34cac06fb31d93ff8f47650cd09d61fa46e7a883b35c23f35cabff1e6df7"
    compter_relais(source)
    thumb = IntervallesThumb(source)
    initialisations, conversions = verifier_frequence(thumb)
    print(f"{initialisations} initialisations du mot de fréquence et {conversions} conversions concordantes")
    print(f"{verifier_lecteur(thumb)} lectures d'intervalle concordantes")


if __name__ == "__main__":
    main()
