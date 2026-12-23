"""Vérifier les lectures de préférences d'unité et de distance de la 5 Pro."""

from itertools import product
from pathlib import Path
from struct import pack, unpack

from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_S1

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import PILE
from verifier_lecture_cache_ble import AppPatchCache, CACHE, DEMANDE, OBJET
from verifier_mesures_electriques_ble import tranche
from verifier_projection_trajet_ble import lire_propriete


CONTEXTE = 0x0020826C
VARIANTE = 0x002086E5
VUE = 0x00207E06
TABLE = 0x00207E09
MESURE = 0x002082CE
INDICATEURS = 0x002088B0
INSTANTANE = 0x0020ACAC


def lire_octet(thumb, service, propriete, attendu, type_objet):
    thumb.cpu.mem_write(DEMANDE, pack("<HHII", service, propriete, 0, 0))
    thumb.run(0x0081C256, DEMANDE)
    resultat = bytes(thumb.cpu.mem_read(OBJET, 9))
    assert resultat == bytes((attendu,)) + bytes(7) + bytes((type_objet,)), (
        service, propriete, attendu, resultat.hex())


def verifier(thumb):
    glyphes = bytes(range(1, 11))
    thumb.cpu.mem_write(TABLE, glyphes)
    cas = product((1, 4), (0, 1), (0, 1), (0, 1), (0, 10, 75, 160, 250),
                  ((0.0, 0.5, 0.0), (12.5, 30.5, 125.0), (20.25, 45.5, 1000.5)))
    nombre = 0
    for variante, ordinaire, autre_vue, indicateur, mesure, distances in cas:
        thumb.cpu.mem_write(CONTEXTE + 0x2D, bytes((ordinaire, autre_vue)))
        thumb.cpu.mem_write(CONTEXTE + 0x40, bytes((indicateur,)))
        thumb.cpu.mem_write(VARIANTE, bytes((variante,)))
        thumb.cpu.mem_write(VUE, b"\x02")
        thumb.cpu.mem_write(MESURE, pack("<H", mesure))
        thumb.cpu.mem_write(INDICATEURS, bytes(168))
        unite = autre_vue if variante == 4 else ordinaire

        # Rendu ordinaire à partir des préférences déjà présentes en RAM.
        thumb.run(0x00813984)
        facteur = 1.0 if unite else float.fromhex("0x1.3df3b6p-1")
        convertie = unpack("<f", pack("<f", mesure * facteur))[0]
        gauche, droite = int(convertie / 100), int(convertie / 10) % 10
        assert thumb.cpu.mem_read(INDICATEURS + 0x70, 1) == bytes((glyphes[gauche] if gauche else 0,))
        assert thumb.cpu.mem_read(INDICATEURS + 0x68, 1) == bytes((glyphes[droite],))
        assert thumb.cpu.mem_read(INDICATEURS + 0x91, 1) == bytes((unite,))
        assert thumb.cpu.mem_read(INDICATEURS + 0x99, 1) == bytes((1 - unite,))

        # Les fragments de lecture de l'instantané sélectionnent l'unité
        # de présentation et un booléen distinct.
        registres = ((UC_ARM_REG_R5, CONTEXTE), (UC_ARM_REG_R4, INSTANTANE))
        tranche(thumb, 0x008275A8, 0x008275B8, PILE, registres)
        tranche(thumb, 0x0082743C, 0x00827448, PILE, registres)
        assert thumb.cpu.mem_read(INSTANTANE + 0x47, 1) == bytes((unite,))
        assert thumb.cpu.mem_read(INSTANTANE + 0x24, 1) == bytes((indicateur,))
        registres_cache = ((UC_ARM_REG_R0, CACHE), (UC_ARM_REG_R4, INSTANTANE))
        tranche(thumb, 0x00826AEC, 0x00826AF4, PILE, registres_cache)
        tranche(thumb, 0x008269BC, 0x008269C2, PILE, registres_cache)
        lire_octet(thumb, 3, 5, unite, 0x80)
        lire_octet(thumb, 2, 11, indicateur, 0x01)

        # Les distances sont déjà en km dans l'instantané. Les trois
        # projections du cache appliquent chacune le facteur cent.
        for valeur, source, debut, fin, service, propriete in zip(
                distances, (0x18, 0x10, 0x30),
                (0x00826A36, 0x00826A80, 0x00826AA0),
                (0x00826A4A, 0x00826A90, 0x00826AB0),
                (1, 1, 2), (9, 7, 6), strict=True):
            thumb.cpu.mem_write(INSTANTANE + source, pack("<f", valeur))
            tranche(thumb, 0x00826A3A, 0x00826A3E, PILE, ())
            facteur_cache = thumb.cpu.reg_read(UC_ARM_REG_S1)
            assert facteur_cache == unpack("<I", pack("<f", 100.0))[0]
            tranche(thumb, debut, fin, PILE, registres_cache)
            lire_propriete(thumb, service, propriete, int(valeur * 100))
        nombre += 1
    print(f"{nombre} combinaisons d'unités, de rendu et de lectures concordantes")


if __name__ == "__main__":
    racine = Path(__file__).resolve().parents[1]
    source = (racine / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    verifier(AppPatchCache(extract_app_patch(source)))
