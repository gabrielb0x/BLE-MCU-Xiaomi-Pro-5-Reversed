"""Vérifier l'autonomie et les projections de trajet de la 5 Pro jusqu'aux getters."""

import argparse
import ctypes as c
from itertools import product
from pathlib import Path
from random import Random
from struct import pack, unpack

from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R4, UC_ARM_REG_R9, UC_ARM_REG_S1
from unicorn.arm_const import UC_ARM_REG_FPSCR

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import PILE
from verifier_lecture_cache_ble import AppPatchCache, CACHE, DEMANDE, OBJET
from verifier_mesures_electriques_ble import tranche
from verifier_trajet import BATTERIE, CONTEXTE, SUIVI, TRAJET


INSTANTANE = 0x0020ACAC
RATIOS_ARCHIVES = 0x00208824


class TrajetCache(AppPatchCache):
    def zero(self, cpu, adresse, taille, donnees):
        destination, longueur, _ = self.mots()
        if longueur == 20:
            cpu.mem_write(destination, bytes(longueur))
            self.retour()
        else:
            super().zero(cpu, adresse, taille, donnees)


def fonction(dll, nom, resultat, *types):
    fn = getattr(dll, nom)
    fn.restype = resultat
    fn.argtypes = types
    return fn


def lire_propriete(thumb, service, propriete, attendu):
    thumb.cpu.mem_write(DEMANDE, pack("<HHII", service, propriete, 0, 0))
    thumb.run(0x0081C256, DEMANDE)
    assert thumb.cpu.mem_read(OBJET, 9) == pack("<f", attendu) + bytes(4) + b"\x02"


def projection_cache(thumb, debut, fin, decalage, attendu):
    tranche(thumb, 0x00826A3A, 0x00826A3E, PILE, ())
    facteur = thumb.cpu.reg_read(UC_ARM_REG_S1)
    assert facteur == unpack("<I", pack("<f", 100.0))[0]
    tranche(thumb, debut, fin, PILE, ((UC_ARM_REG_R0, CACHE), (UC_ARM_REG_R4, INSTANTANE),
                                    (UC_ARM_REG_S1, facteur)))
    assert thumb.cpu.mem_read(CACHE + decalage, 4) == pack("<i", attendu)


def autonomie_vers_cache(thumb, cache, autonomie):
    assert thumb.cpu.mem_read(TRAJET + 0x34, 4) == pack("<f", autonomie)
    tranche(thumb, 0x00827570, 0x00827578, PILE,
            ((UC_ARM_REG_R9, TRAJET), (UC_ARM_REG_R4, INSTANTANE)))
    assert thumb.cpu.mem_read(INSTANTANE + 0x10, 4) == pack("<f", autonomie)
    centiemes = cache(autonomie)
    projection_cache(thumb, 0x00826A80, 0x00826A90, 4, centiemes)
    lire_propriete(thumb, 1, 7, centiemes)
    return centiemes


def verifier_autonomie(thumb, dll):
    estimer = fonction(dll, "ble_estimer_autonomie", c.c_float, c.c_uint8)
    variante = fonction(dll, "ble_trajet_estimation_entiere", c.c_float, c.c_uint8)
    cache = fonction(dll, "ble_cache_centiemes", c.c_int32, c.c_float)
    archives = ([0] * 10, [80] * 10, [160] * 10, [320] * 10, list(range(100, 200, 10)))
    total = 0
    for ratios in archives:
        thumb.cpu.mem_write(RATIOS_ARCHIVES, pack("<10I", *ratios))
        thumb.run(0x008177B8)
        tries = [v for v in sorted(ratios)[1:9] if v]
        moyenne = (sum(tries) // len(tries) if tries else 0) or 160
        assert thumb.cpu.mem_read(SUIVI + 0x10, 4) == pack("<HH", moyenne, moyenne)
        assert thumb.cpu.mem_read(TRAJET + 0x66, 2) == pack("<H", moyenne)
        for niveau, capacite, marche in product(range(101), (0, 5000, 9772), (0, 1)):
            thumb.cpu.mem_write(BATTERIE + 1, bytes((niveau,)))
            thumb.cpu.mem_write(BATTERIE + 0x4C, pack("<H", capacite))
            thumb.cpu.mem_write(CONTEXTE + 0x1D, bytes((marche,)))
            thumb.cpu.reg_write(UC_ARM_REG_FPSCR, 0)
            # Le calcul précède le reste du service de trajet.
            tranche(thumb, 0x00817898, 0x008178D4, PILE, ())
            attendu = autonomie_vers_cache(thumb, cache, estimer(niveau))
            if niveau in (0, 100):
                assert attendu == (50 if niveau == 0 else 6050)
            total += 1
    for niveau in range(101):
        thumb.cpu.mem_write(BATTERIE + 1, bytes((niveau,)))
        thumb.run(0x0081778A)
        autonomie_vers_cache(thumb, cache, variante(niveau))
    assert cache(variante(100)) == 1900
    return total, 101


def verifier_ratio(thumb):
    total = 0
    for distance, consommation, precedent in product((10, 20, 50, 100), (10, 30, 80, 160), (0, 160, 320)):
        thumb.cpu.mem_write(SUIVI, bytes(0x24))
        thumb.cpu.mem_write(SUIVI + 1, b"\x02")
        thumb.cpu.mem_write(SUIVI + 4, pack("<H", 9000))
        thumb.cpu.mem_write(SUIVI + 0x12, pack("<H", precedent))
        thumb.cpu.mem_write(BATTERIE + 0x4C, pack("<H", 9000 - consommation))
        thumb.cpu.mem_write(TRAJET + 0x5C, pack("<f", distance))
        thumb.run(0x00817824)
        recent = consommation * 100 // distance
        lisse = (recent + precedent) // 2 if precedent else recent
        assert thumb.cpu.mem_read(SUIVI + 0x12, 4) == pack("<HH", lisse, recent)
        assert thumb.cpu.mem_read(TRAJET + 0x66, 2) == pack("<H", lisse)
        total += 1
    return total


def verifier_duree_distance(thumb, dll):
    convertir_duree = fonction(dll, "ble_convertir_duree_trajet", c.c_float, c.c_float)
    convertir_distance = fonction(dll, "ble_convertir_distance_trajet", c.c_float, c.c_float)
    cache = fonction(dll, "ble_cache_centiemes", c.c_int32, c.c_float)
    rng = Random(0x00827512)
    cas = list(range(0, 7201, 5)) + [1, 35, 36, 3599, 3601, 36000, 86400]
    ecarts_duree = 0
    for secondes in cas:
        distance = rng.randrange(10001) / 10
        thumb.cpu.mem_write(TRAJET + 0x5C, pack("<ff", distance, secondes))
        thumb.cpu.reg_write(UC_ARM_REG_FPSCR, 0)
        tranche(thumb, 0x00827512, 0x0082754E, PILE,
                ((UC_ARM_REG_R9, TRAJET), (UC_ARM_REG_R4, INSTANTANE)))
        kilometres, duree = convertir_distance(distance), convertir_duree(secondes)
        assert thumb.cpu.mem_read(INSTANTANE + 0x18, 4) == pack("<f", kilometres)
        assert thumb.cpu.mem_read(INSTANTANE + 0x38, 4) == pack("<f", duree)
        projection_cache(thumb, 0x00826A36, 0x00826A5A, 0x0C, cache(kilometres))
        assert thumb.cpu.mem_read(CACHE + 0x2C, 4) == pack("<i", cache(duree))
        lire_propriete(thumb, 1, 9, cache(kilometres))
        lire_propriete(thumb, 2, 8, cache(duree))
        ecarts_duree += cache(duree) != secondes // 36
    assert [cache(convertir_duree(s)) for s in (3600, 36000, 86400)] == [100, 1004, 2409]
    return len(cas), ecarts_duree


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bibliotheque", type=Path)
    args = parser.parse_args()
    racine = Path(__file__).resolve().parents[1]
    source = (racine / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    thumb = TrajetCache(extract_app_patch(source))
    dll = c.CDLL(str(args.bibliotheque.resolve()))
    autonomie, variante = verifier_autonomie(thumb, dll)
    ratio = verifier_ratio(thumb)
    duree, ecarts = verifier_duree_distance(thumb, dll)
    print(f"{autonomie} projections d'autonomie périodique, {variante} variante entière")
    print(f"{ratio} calculs de consommation en mAh/km")
    print(f"{duree} projections de distance et de durée, {ecarts} écarts à la durée idéale")


if __name__ == "__main__":
    main()
