"""Vérifier le bornage et les classes de récupération dans la RAM émulée."""

from itertools import product
from struct import unpack

from verifier_pilote_acquisition_moteur import DONNEES, RAM, RoutineThumb, image_moteur
from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R4


REGLAGE = RAM + 0x235
NIVEAU_BATTERIE = RAM + 0x306
TEMOIN = RAM + 0x32A
INDICATEUR = RAM + 0x22E


def verifier():
    thumb = RoutineThumb(image_moteur(), 0)
    cpu = thumb.cpu
    sorties = (0x6C82, 0x1296, 0x136E)

    def arreter(machine, adresse, taille, donnees):
        machine.emu_stop()

    def executer(debut, fin):
        cpu.emu_start(debut | 1, fin, count=64)
        assert cpu.reg_read(UC_ARM_REG_PC) == fin, hex(debut)

    def lire_selection(niveau, temoin, indicateur=0):
        cpu.mem_write(NIVEAU_BATTERIE, bytes([niveau]))
        cpu.mem_write(TEMOIN, bytes([temoin]))
        cpu.mem_write(INDICATEUR, bytes([indicateur]))
        cpu.mem_write(DONNEES, bytes([0xA5]) * 32)
        cpu.reg_write(UC_ARM_REG_R4, DONNEES)
        cpu.emu_start(0x126C | 1, 0x136E, count=64)
        pc = cpu.reg_read(UC_ARM_REG_PC)
        assert pc == (0x1296 if indicateur == 1 else 0x136E)
        ram = bytes(cpu.mem_read(DONNEES, 32))
        assert ram[:0x12] + ram[0x14:] == bytes([0xA5]) * 30
        return unpack("<H", ram[0x12:0x14])[0]

    crochets = [cpu.hook_add(UC_HOOK_CODE, arreter, begin=fin, end=fin) for fin in sorties]
    try:
        mesures = {}
        etats = tuple(product((0, 89, 90, 91, 100), (0, 1, 2, 255)))
        for raw in range(256):
            cpu.mem_write(DONNEES + 8, bytes([raw]))
            cpu.reg_write(UC_ARM_REG_R0, DONNEES)
            executer(0x6C74, 0x6C82)
            assert cpu.mem_read(REGLAGE, 1) == bytes([min(100, raw)])
            for niveau, temoin in etats:
                mesures[raw, niveau, temoin] = lire_selection(niveau, temoin)
            assert lire_selection(90, 0, indicateur=1) == 0xA5A5

        for niveau, temoin in etats:
            faible = mesures[30, niveau, temoin]
            moyen = mesures[60, niveau, temoin]
            fort = mesures[90, niveau, temoin]
            assert 0 < faible < moyen <= fort
            assert (moyen == fort) == (niveau > 90)
            for raw in range(256):
                attendu = faible if raw <= 30 else moyen if raw <= 60 else fort
                assert mesures[raw, niveau, temoin] == attendu, (raw, niveau, temoin)
    finally:
        for crochet in crochets:
            cpu.hook_del(crochet)
    print(f"256 bornages, {len(mesures)} sélections et 256 chemins distincts concordants")


if __name__ == "__main__":
    verifier()
