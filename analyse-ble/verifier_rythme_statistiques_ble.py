"""Comparer les lectures BLE de trajet au fil d'un parcours fictif avec un arrêt."""

from pathlib import Path
from struct import pack, unpack

from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R4, UC_ARM_REG_R9

from extraire_apppatch import extract_app_patch
from verifier_arithmetique_ble import PILE
from verifier_lecture_cache_ble import CACHE, DEMANDE, OBJET
from verifier_mesures_electriques_ble import tranche
from verifier_projection_trajet_ble import INSTANTANE, TrajetCache
from verifier_trajet import TRAJET, TAILLE_TRAJET, TrajetThumb


def lire_nombre(cache, service, propriete):
    cache.cpu.mem_write(DEMANDE, pack("<HHII", service, propriete, 0, 0))
    cache.run(0x0081C256, DEMANDE)
    objet = cache.cpu.mem_read(OBJET, 9)
    assert objet[4:9] == bytes(4) + b"\x02"
    valeur = unpack("<f", objet[:4])[0]
    assert valeur == int(valeur)
    return int(valeur)


def projeter(trajet, cache):
    # Même bloc de résultats en entrée des fragments d'instantané et du cache.
    cache.cpu.mem_write(TRAJET, bytes(trajet.cpu.mem_read(TRAJET, TAILLE_TRAJET)))
    registres = ((UC_ARM_REG_R9, TRAJET), (UC_ARM_REG_R4, INSTANTANE))
    tranche(cache, 0x00827512, 0x0082754E, PILE, registres)
    tranche(cache, 0x00827568, 0x00827588, PILE, registres)
    registres = ((UC_ARM_REG_R0, CACHE), (UC_ARM_REG_R4, INSTANTANE))
    tranche(cache, 0x0082692C, 0x00826930, PILE, ())
    tranche(cache, 0x00826A36, 0x00826A5A, PILE, registres)
    tranche(cache, 0x00826A70, 0x00826AA0, PILE, registres)
    return tuple(lire_nombre(cache, s, p) for s, p in ((1, 9), (2, 8), (2, 1), (2, 9)))


def verifier(image, arret):
    trajet = TrajetThumb(image)
    cache = TrajetCache(image)

    def avancer(vitesse, echantillons):
        # Entrées fictives provenant d'une mesure de vitesse post-réception.
        trajet.entrees(1, 0, 80, vitesse, 8000)
        for _ in range(101 * echantillons):
            trajet.executer(0x00817898)
        return projeter(trajet, cache)

    # Les résultats correspondent aux centièmes de km, d'heure et de km/h.
    lignes = [projeter(trajet, cache)]
    lignes.append(avancer(200, 1))
    lignes.append(avancer(200, 18))
    lignes.append(avancer(200, 1))
    lignes.append(avancer(50, 1))
    lignes.append(avancer(0, arret))
    lignes.append(avancer(50, 78))
    lignes.append(avancer(50, 1))
    return lignes


def main():
    racine = Path(__file__).resolve().parents[1]
    source = (racine / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    image = extract_app_patch(source)
    avec_arret = verifier(image, 30)
    sans_arret = verifier(image, 0)
    attendu = [
        (0, 0, 0, 0),
        (0, 0, 0, 2000),
        (0, 0, 0, 2000),
        (10, 0, 1940, 2000),
        (10, 0, 1940, 500),
        (10, 0, 1940, 500),
        (10, 0, 1940, 500),
        (20, 2, 730, 500),
    ]
    assert avec_arret == sans_arret == attendu
    print("16 instantanés, 64 objets BLE conformes")
    for ligne in avec_arret:
        print(ligne)


if __name__ == "__main__":
    main()
