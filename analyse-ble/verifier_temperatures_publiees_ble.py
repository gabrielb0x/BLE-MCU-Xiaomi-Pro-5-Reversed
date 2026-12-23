"""Comparer la projection thermique de lecture seule, dans une RAM simulée."""

from hashlib import sha256
from itertools import product
from struct import pack

from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R4, UC_ARM_REG_R6

from verifier_mesures_electriques_ble import (
    BATTERIE, INSTANTANE, PILE, RAM_MCU, RACINE, SOURCE_BLE, SOURCE_MOTEUR,
    SORTIE_MOTEUR, AppPatchCache, CACHE, DEMANDE, OBJET, RoutineThumb,
    extract_app_patch, quotient_signe, tranche, tranche_bms,
)


SONDES = RAM_MCU + 0x44
RESUME = RAM_MCU + 0x4A
RESUME_PUBLIE = RAM_MCU + 0xFC7
PUBLICATION = RAM_MCU + 0x106E


def verifier(bms, moteur, ble):
    temperatures = (-20, -11, -10, -3, -2, -1, 0, 1, 2, 3, 11, 20, 37, 42, 45, 60)
    n = 0
    for a, b in product(temperatures, repeat=2):
        mesures = (a, b)
        moyenne = quotient_signe(a + b, 2)
        minimum, maximum = min(mesures), max(mesures)
        resume = pack("<3b2B", moyenne, minimum, maximum,
                      mesures.index(minimum) + 1, mesures.index(maximum) + 1)
        bms.cpu.mem_write(SONDES, pack("<2b", *mesures))
        bms.executer(0x080070B0, 0x08007130, SONDES, 2, RESUME)
        assert bms.cpu.mem_read(RESUME, 5) == resume
        tranche_bms(bms, 0x0801293C, 0x0801295C)
        assert bms.cpu.mem_read(RESUME_PUBLIE, 5) == resume

        # Isoler chaque branche de copie de la mesure. La simulation ne fait
        # intervenir ni les indicateurs de supervision ni le matériel.
        for entree, valeur in ((0x08015444, moyenne), (0x08015420, minimum),
                               (0x0801543C, maximum)):
            code = abs(valeur) | (0x80 if valeur < 0 else 0)
            tranche_bms(bms, entree, 0x08015460)
            bloc = bytes((0, 50, 0, 0, 0, 0, 0, 0, 0))
            bms.cpu.mem_write(PUBLICATION, bloc)
            bms.cpu.reg_write(UC_ARM_REG_R1, PUBLICATION)
            tranche_bms(bms, 0x08015554, 0x0801555A)
            assert bms.cpu.mem_read(PUBLICATION + 6, 1) == bytes([code])

            champs = bytes(bms.cpu.mem_read(PUBLICATION, 9))
            moteur.cpu.mem_write(SOURCE_MOTEUR + 3, champs)
            tranche(moteur, 0x5674, 0x567A, RAM_MCU + 0x7FF0,
                    ((UC_ARM_REG_R1, SOURCE_MOTEUR),))
            assert moteur.cpu.mem_read(RAM_MCU + 0x30C, 1) == bytes([code])
            tranche(moteur, 0x7C78, 0x7C7E, RAM_MCU + 0x7FF0,
                    ((UC_ARM_REG_R0, SORTIE_MOTEUR),))
            relayee = bytes(moteur.cpu.mem_read(SORTIE_MOTEUR + 10, 1))
            assert relayee == bytes([code])

            ble.cpu.mem_write(SOURCE_BLE + 6, relayee)
            tranche(ble, 0x00812320, 0x0081235E, PILE, ())
            assert ble.cpu.mem_read(BATTERIE + 0x15, 2) == bytes((abs(valeur), valeur < 0))
            tranche(ble, 0x008274D0, 0x008274F0, PILE,
                    ((UC_ARM_REG_R4, INSTANTANE), (UC_ARM_REG_R6, BATTERIE)))
            assert ble.cpu.mem_read(INSTANTANE + 0x44, 1) == pack("<b", valeur)
            tranche(ble, 0x00826A1E, 0x00826A26, PILE,
                    ((UC_ARM_REG_R0, CACHE), (UC_ARM_REG_R4, INSTANTANE)))
            assert ble.cpu.mem_read(CACHE + 0x38, 1) == pack("<b", valeur)
            ble.cpu.mem_write(DEMANDE, pack("<HHII", 3, 2, 0, 0))
            ble.run(0x0081C256, DEMANDE)
            assert ble.cpu.mem_read(OBJET, 9) == pack("<b", valeur) + bytes(7) + b"\x81"
            n += 1
    print(f"{len(temperatures) ** 2} paires thermiques et {n} projections BMS → moteur → BLE concordantes")


def main():
    paquet = (RACINE / "xiaomi.scooter.5pro-mcu-0007.bin").read_bytes()
    bms, moteur = paquet[:0x19800], paquet[0x19880:0x24710]
    assert sha256(bms).hexdigest() == "f60ef240f120317a2b9c02515ed3393a395e378ca039a7d86c0715a9533a46e3"
    assert sha256(moteur).hexdigest() == "e655f3d61d4995b34294b87ca54d0b2b03ec523018d41e9be80e6bdc8527f4b6"
    source = (RACINE / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    apppatch = extract_app_patch(source)
    assert sha256(apppatch).hexdigest() == "95edba0d2d4a46405bfbb1a433b7ad4c1c72fc1787bc76eefe99a727c711bbae"
    verifier(RoutineThumb(bms, 0x08002000), RoutineThumb(moteur, 0),
             AppPatchCache(apppatch))


if __name__ == "__main__":
    main()
