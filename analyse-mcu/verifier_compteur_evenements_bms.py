"""Comparer uniquement la projection du compteur d'événements sur deux octets."""

from hashlib import sha256
from pathlib import Path
import sys

from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_PC, UC_ARM_REG_R1

RACINE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(RACINE))
from verifier_routines import RETOUR, RoutineThumb


def verifier_projection(thumb):
    compteur = 0x20000FAA
    projection = 0x20001084
    debut, fin = 0x08015878, 0x08015888
    crochet = thumb.cpu.hook_add(
        UC_HOOK_CODE, lambda cpu, pc, taille, _: cpu.emu_stop(),
        begin=fin, end=fin,
    )
    avant = bytes(range(10))
    cas = range(65536)
    try:
        for valeur in cas:
            source = valeur.to_bytes(2, "little")
            thumb.cpu.mem_write(compteur, source)
            thumb.cpu.mem_write(projection, avant)
            thumb.cpu.reg_write(UC_ARM_REG_R1, projection)
            thumb.cpu.emu_start(debut | 1, RETOUR, count=16)
            assert thumb.cpu.reg_read(UC_ARM_REG_PC) == fin
            attendu = avant[:5] + valeur.to_bytes(2, "big") + avant[7:]
            assert thumb.cpu.mem_read(projection, 10) == attendu
            assert thumb.cpu.mem_read(compteur, 2) == source
    finally:
        thumb.cpu.hook_del(crochet)
    return len(cas)


def main():
    image = (RACINE / "xiaomi.scooter.5pro-mcu-0007.bin").read_bytes()[:0x19800]
    assert sha256(image).hexdigest() == "f60ef240f120317a2b9c02515ed3393a395e378ca039a7d86c0715a9533a46e3"
    thumb = RoutineThumb(image, 0x08002000)
    print(f"{verifier_projection(thumb)} projections exactes, source et octets voisins intacts")


if __name__ == "__main__":
    main()
