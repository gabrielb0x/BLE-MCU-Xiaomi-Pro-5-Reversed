"""Vérifier la projection de deux observations GPIO vers les indicateurs locaux."""

from pathlib import Path
from random import Random
from struct import pack

from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_READ
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0

from extraire_apppatch import extract_app_patch
from verifier_afficheur import AfficheurThumb, GPIO, SERIE_ECRAN, COMMANDE_ECRAN


CONTEXTE = 0x00208660
INDICATEURS = 0x002088B0
MASQUES = (1 << 28, 1 << 4)


def observer(deux_niveaux):
    premier, second = deux_niveaux
    return bytes((0x80 if premier and not second else 0,
                  0x80 if second and not premier else 0))


def verifier(thumb):
    rng = Random(0x008136F8)
    lectures = []
    masques_lus = []

    def relever_lecture(cpu, acces, adresse, taille, valeur, donnees):
        lectures.append((adresse, taille))

    def relever_masque(cpu, adresse, taille, donnees):
        masques_lus.append(cpu.reg_read(UC_ARM_REG_R0))

    def auxiliaire_simule(cpu, adresse, taille, donnees):
        cpu.reg_write(UC_ARM_REG_R0, 0)
        cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    lecture = thumb.cpu.hook_add(UC_HOOK_MEM_READ, relever_lecture, begin=GPIO, end=GPIO + 3)
    masque = thumb.cpu.hook_add(UC_HOOK_CODE, relever_masque, begin=0x0081427E, end=0x0081427E)
    # Les autres producteurs d'indicateurs sont indépendants des deux
    # observations. Le vrai rendu est appelé ensuite avec sa sortie simulée.
    auxiliaires = (0x008135C8, 0x008136E8, 0x0081368A, 0x008136AE, 0x00813FE0)
    crochets = [thumb.cpu.hook_add(UC_HOOK_CODE, auxiliaire_simule, begin=a, end=a)
                for a in auxiliaires]
    transmissions = [thumb.cpu.hook_add(UC_HOOK_CODE, thumb.relever_octet, begin=a, end=a)
                     for a in (SERIE_ECRAN, COMMANDE_ECRAN)]

    try:
        # Le lecteur générique réalise un seul test de masque.
        for i in range(1024):
            registre = rng.getrandbits(32)
            masque_test = 1 << (i // 4 % 32) if i % 4 < 2 else rng.getrandbits(32)
            if i % 2 == 0:
                registre &= ~masque_test
            else:
                registre |= masque_test
            thumb.cpu.mem_write(GPIO, pack("<I", registre))
            lectures.clear()
            masques_lus.clear()
            assert thumb.executer(0x0081427E, masque_test) == int(bool(registre & masque_test))
            assert lectures == [(GPIO, 4)] and masques_lus == [masque_test]
            assert not thumb.gpio

        # Quatre combinaisons nominales, avec des états différents des autres
        # bits du registre et un ancien contexte différent à chaque passage.
        for premier, second in ((0, 0), (0, 1), (1, 0), (1, 1)):
            attendu = observer((premier, second))
            for _ in range(256):
                registre = rng.getrandbits(32) & ~(MASQUES[0] | MASQUES[1])
                registre |= (MASQUES[0] if premier else 0) | (MASQUES[1] if second else 0)
                thumb.cpu.mem_write(GPIO, pack("<I", registre))
                avant = bytearray(rng.randbytes(12))
                # Aucun autre producteur ne place le bit haut dans une
                # case dans ce scénario. Les autres motifs restent présents.
                aux = bytearray(avant)
                aux[0] &= 0x7F
                aux[2] &= 0x7F
                thumb.cpu.mem_write(CONTEXTE, bytes(aux))
                lectures.clear()
                masques_lus.clear()
                thumb.executer(0x008136F8)
                aux[7:9] = attendu
                assert thumb.cpu.mem_read(CONTEXTE, len(aux)) == aux
                assert lectures == [(GPIO, 4)] * 2 and masques_lus == list(MASQUES)
                assert not thumb.gpio

                motifs = [rng.randrange(128) for _ in range(21)]
                fiches = b"".join(pack("<6BH", valeur, 1, 0, 0, 0, 0, 0) for valeur in motifs)
                thumb.cpu.mem_write(INDICATEURS, fiches)
                lectures.clear()
                masques_lus.clear()
                thumb.executer(0x008140F4)
                assert not thumb.gpio
                assert lectures == [(GPIO, 4)] * 2 and masques_lus == list(MASQUES)
                for emplacement, valeur in ((1, 0), (2, 0), (3, 0), (4, 0), (5, 0),
                                             (8, aux[2]), (9, attendu[1]), (10, attendu[0]),
                                             (12, aux[0])):
                    motifs[emplacement] = valeur
                fiches_attendues = b"".join(pack("<6BH", valeur, 1, 0, 0, 0, 0, 0)
                                          for valeur in motifs)
                assert thumb.cpu.mem_read(INDICATEURS, len(fiches)) == fiches_attendues

                thumb.executer(0x0081A6B2)
                assert not thumb.gpio
                for commande, valeur in ((0xC2, motifs[14] | motifs[9]),
                                         (0xC6, motifs[13] | motifs[10])):
                    indice = thumb.operations.index((0, commande))
                    assert thumb.operations[indice + 1] == (1, valeur)
    finally:
        for crochet in (lecture, masque, *crochets, *transmissions):
            thumb.cpu.hook_del(crochet)


if __name__ == "__main__":
    racine = Path(__file__).resolve().parents[1]
    source = (racine / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin").read_bytes()
    verifier(AfficheurThumb(extract_app_patch(source)))
    print("1024 lectures de masque, 1024 projections et 1024 rendus concordants")
