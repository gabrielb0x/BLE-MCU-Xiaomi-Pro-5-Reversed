"""Comparer l'amorce BMS et sa contribution périodique au firmware Thumb."""

import argparse
import ctypes as c
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
import re
from struct import pack_into, unpack_from
import subprocess
import sys
from tempfile import TemporaryDirectory

from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_WRITE
from unicorn.arm_const import UC_ARM_REG_PC, UC_ARM_REG_LR

RACINE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(RACINE))
from verifier_routines import DONNEES, RAM, RoutineThumb  # noqa: E402


IMAGE = "xiaomi.scooter.5pro-mcu-0007.bin"
EMPREINTE = "f60ef240f120317a2b9c02515ed3393a395e378ca039a7d86c0715a9533a46e3"
SOURCE = 0x1359
MESURES = 0x0F95
THERMIQUE = 0x0FC7
SORTIE = 0x128B
PUBLICATION = 0x1384
TAILLE_RAM = 0x1800


class Source(c.Structure):
    _fields_ = (
        ("maximum", c.c_uint16), ("minimum", c.c_uint16), ("temperature", c.c_int8),
        ("echec", c.c_uint8), ("invalide_cumuls", c.c_uint8), ("invalide_resume", c.c_uint8),
        ("invalide_reference", c.c_uint8), ("cumuls", c.c_uint32 * 2), ("resume", c.c_uint32),
        ("champ_resume", c.c_uint16), ("associee", c.c_uint32), ("reference", c.c_uint16),
        ("indicateur", c.c_uint8),
    )


class Etat(c.Structure):
    _fields_ = (
        ("en_cours", c.c_uint8), ("brute", c.c_int16), ("corrigee", c.c_uint16),
        ("miroir_max", c.c_uint16), ("miroir_min", c.c_uint16), ("miroir_temperature", c.c_int16),
        ("cumuls", c.c_uint32 * 2), ("resume", c.c_uint32), ("champ_resume", c.c_uint16),
        ("associee", c.c_uint32), ("reference", c.c_uint16), ("indicateur", c.c_uint8),
    )


class Progression(c.Structure):
    _fields_ = (
        ("attente", c.c_uint16), ("phase", c.c_uint8), ("essais", c.c_uint8),
        ("redemarrage", c.c_uint8), ("termine", c.c_uint8), ("echec", c.c_uint8),
    )


ADAPTATEUR = r"""
typedef struct {
    uint16_t attente;
    uint8_t phase, essais, redemarrage, termine, echec;
} Progression;

static bool admis;
static unsigned journal;
static void tracer(unsigned appel) { journal = 10 * journal + appel; }
void reset_measurement_context(void) { tracer(1); }
void restore_initial_measurement_data(void) { tracer(2); }
static bool initial_measurements_in_range(void) { tracer(3); return admis; }
void apply_initial_measurement_state(void) { tracer(4); }

unsigned verifier_progression(Progression *p, bool qualification)
{
    admis = qualification;
    journal = 0;
    measurement_wait = p->attente;
    measurement_stage = p->phase;
    measurement_failed_checks = p->essais;
    restart_measurement_startup = p->redemarrage;
    measurement_startup_complete = p->termine;
    measurement_check_failed = p->echec;
    advance_measurement_startup();
    p->attente = measurement_wait;
    p->phase = measurement_stage;
    p->essais = measurement_failed_checks;
    p->redemarrage = restart_measurement_startup;
    p->termine = measurement_startup_complete;
    p->echec = measurement_check_failed;
    return journal;
}
"""


def compiler(zig, dossier):
    source = (RACINE / "analyse-mcu/image_principale_pseudo.c").read_text(encoding="utf-8")
    noms = (
        "magnitude_s32", "rounded_division", "saturated_truncating_division", "signed_word",
        "battery_temperature_reference", "adjust_battery_estimate", "estimate_battery_at_temperature",
    )
    fonctions = [
        re.search(rf"^(?:static )?\w+ {nom}\([^;]*?\)\n\{{.*?^\}}", source, re.M | re.S)[0]
        for nom in noms
    ]
    calcul_par_tension = source.split("/* 0x08018AA2.", 1)[1].split(
        "/* == Données d'horloge persistantes", 1
    )[0]
    etats = source.split("/* Les noms d'étape suivent", 1)[1].split("/* Les quatre blocs RAM", 1)[0]
    liaison = dossier / "publier.c"
    liaison.write_text(
        "#include <stdint.h>\n#include <stdbool.h>\n\n"
        + "\n\n".join(fonctions) + "\n\n/* 0x08018AA2." + calcul_par_tension
        + "\n/* Les noms d'étape suivent" + etats + ADAPTATEUR,
        encoding="utf-8",
    )
    windows = sys.platform == "win32"
    bibliotheque = dossier / ("amorce.dll" if windows else "amorce.so")
    commande = [str(zig), "cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror", "-shared"]
    if windows:
        commande.append("-Wl,--export-all-symbols")
    subprocess.run(
        commande + [str(liaison), str(RACINE / "analyse-mcu/amorce_bms.c"), "-o", str(bibliotheque)],
        check=True,
    )
    return bibliotheque


def verifier_calcul(thumb, modele):
    appliquer = modele.bms_appliquer_amorce
    appliquer.argtypes = (c.POINTER(Source), c.POINTER(Etat))
    appliquer.restype = None
    generateur = Random(0x8FC0)
    traces = []

    def relever(cpu, acces, adresse, taille, valeur, donnees):
        assert taille == 1
        traces.append(valeur)

    # Quatre indicateurs parcourent 0, 1 et 2 pour distinguer les tests exacts.
    hook = thumb.cpu.hook_add(UC_HOOK_MEM_WRITE, relever, begin=RAM + PUBLICATION, end=RAM + PUBLICATION)
    cas = 0
    try:
        for echec, cumuls, resume, reference in product(range(3), repeat=4):
            for numero in range(32):
                memoire = bytearray(generateur.randbytes(TAILLE_RAM))
                mesures = (300, 3300, 3412, 3446, 3650, 3713, 4004, 4111, 4499, 65535)
                maximum, minimum = (generateur.choice(mesures), generateur.choice(mesures))
                temperature = generateur.choice((-128, -10, 0, 25, 50, 127))
                pack_into("<2H", memoire, MESURES + 6, minimum, maximum)
                pack_into("<b", memoire, THERMIQUE + 1, temperature)
                for offset, valeur in ((0, echec), (7, cumuls), (0x10, resume), (0x17, reference)):
                    memoire[SOURCE + offset] = valeur
                thumb.cpu.mem_write(RAM, bytes(memoire))
                traces.clear()
                thumb.executer(0x08008FC0, 0x080090D2, appels=(
                    (0x0800AB98, 0x0800AF7C), (0x08012FF8, 0x080130F0),
                    (0x08010160, 0x08010408), (0x08018176, 0x08018BA0), (0x0801912C, 0x080193CA),
                ))
                assert traces == [1, 0]

                def lire(format, offset):
                    return unpack_from("<" + format, memoire, SOURCE + offset)[0]

                entrees = Source(
                    maximum, minimum, temperature, echec, cumuls, resume, reference,
                    (c.c_uint32 * 2)(lire("I", 8), lire("I", 0xC)), lire("I", 0x11),
                    lire("H", 0x15), lire("I", 0x27), lire("H", 0x18), lire("B", 0x1A),
                )
                etat = Etat(miroir_max=lire("H", 1), miroir_min=lire("H", 3), miroir_temperature=lire("h", 5))
                appliquer(c.byref(entrees), c.byref(etat))
                pack_into("<BhH", memoire, PUBLICATION, etat.en_cours, etat.brute, etat.corrigee)
                pack_into("<HHh", memoire, SOURCE + 1, etat.miroir_max, etat.miroir_min, etat.miroir_temperature)
                pack_into("<4I", memoire, SORTIE + 4, *etat.cumuls, etat.resume, etat.associee)
                pack_into("<HH", memoire, SORTIE + 0x20, etat.reference, etat.champ_resume)
                memoire[SORTIE + 0x2B] = etat.indicateur
                assert thumb.cpu.mem_read(RAM, TAILLE_RAM) == memoire, (echec, cumuls, resume, reference, numero)
                cas += 1
    finally:
        thumb.cpu.hook_del(hook)
    return cas


def verifier_etats(thumb, modele):
    progresser = modele.verifier_progression
    progresser.argtypes = (c.POINTER(Progression), c.c_bool)
    progresser.restype = c.c_uint
    evenements = {0x08010C70: 1, 0x08011038: 2, 0x080064C0: 3, 0x08008FC0: 4}
    traces = []

    def relever(cpu, adresse, taille, donnees):
        if adresse in evenements:
            traces.append(evenements[adresse])
            if adresse != 0x080064C0:
                cpu.reg_write(UC_ARM_REG_PC, cpu.reg_read(UC_ARM_REG_LR))

    adresses = (0xA52, 0xA51, 0xA54, 0xA48, 0xA49, 0x1359)
    formats = ("H", "B", "B", "B", "B", "B")
    hook = thumb.cpu.hook_add(UC_HOOK_CODE, relever)
    cas = 0
    try:
        for attente, phase, essais, reprise, accepte in product(
            (0, 49, 50, 51, 99, 100, 101, 65534, 65535), (*range(5), 5, 255),
            (0, 8, 9, 10, 255), (0, 1, 2), (False, True),
        ):
            champs = (attente, phase, essais, reprise, 0xA5, 0x5A)
            etat = Progression(*champs)
            journal = progresser(c.byref(etat), accepte)
            ram = bytearray(TAILLE_RAM)
            for adresse, fmt, valeur in zip(adresses, formats, champs):
                pack_into("<" + fmt, ram, adresse, valeur)
            ram[0xA73] = accepte
            pack_into("<2H", ram, MESURES + 6, 3400, 4100)
            pack_into("<2b", ram, THERMIQUE + 1, 16, 24)
            thumb.cpu.mem_write(RAM, bytes(ram))
            traces.clear()
            thumb.executer(0x08013894, 0x08013960, appels=(
                (0x080064C0, 0x080064FA), (0x08010C70, 0x08010C74),
                (0x08011038, 0x0801103C), (0x08008FC0, 0x08008FC2),
            ))
            for adresse, fmt, (nom, _) in zip(adresses, formats, Progression._fields_):
                pack_into("<" + fmt, ram, adresse, getattr(etat, nom))
            assert thumb.cpu.mem_read(RAM, TAILLE_RAM) == ram, champs
            assert "".join(map(str, traces)) == (str(journal) if journal else ""), champs
            cas += 1
    finally:
        thumb.cpu.hook_del(hook)
    return cas


def verifier_contribution(thumb, modele):
    appliquer = modele.bms_appliquer_contribution
    appliquer.argtypes = (c.c_int32, c.c_int32, c.c_int32, c.POINTER(c.c_int32), c.POINTER(c.c_uint32))
    appliquer.restype = None
    generateur = Random(0x10A64)
    bornes = (-2**31, -50001, -50000, -49999, 0, 99399, 99400, 99401, 99999, 100000, 2**31 - 1)
    courants = (-2**31, -200, -199, -100, -99, 0, 99, 100, 199, 200, 2**31 - 1)
    cas = [
        (precedente, delta, courant, generateur.choice((0, 99, 100, 101, 36000, 2**32 - 1)))
        for precedente, delta, courant in product(bornes, (-2**31, -1, 0, 1, 2**31 - 1), courants)
    ]
    for _ in range(2048):
        cas.append(tuple(generateur.randint(-2**31, 2**31 - 1) for _ in range(3)) + (generateur.getrandbits(32),))
    for precedente, delta, courant, compteur_initial in cas:
        ram = bytearray(TAILLE_RAM)
        pack_into("<i", ram, 0x1344, precedente)
        pack_into("<i", ram, PUBLICATION + 6, courant)
        pack_into("<I", ram, 0x12FE, compteur_initial)
        thumb.cpu.mem_write(RAM, bytes(ram))
        thumb.cpu.mem_write(DONNEES, delta.to_bytes(4, "little", signed=True))
        thumb.executer(0x08010A64, 0x08010C5C, DONNEES, appels=(
            (0x0800AD90, 0x0800AD98), (0x08012E5C, 0x08012E64), (0x0801854C, 0x08018554),
        ))
        estimation, compteur = c.c_int32(), c.c_uint32(compteur_initial)
        appliquer(precedente, delta, courant, c.byref(estimation), c.byref(compteur))
        pack_into("<i", ram, 0x1344, estimation.value)
        pack_into("<i", ram, SORTIE + 0x18, estimation.value)
        pack_into("<I", ram, 0x12FE, compteur.value)
        assert thumb.cpu.mem_read(RAM, TAILLE_RAM) == ram, (precedente, delta, courant, compteur_initial)
    return len(cas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--zig", default="zig", help="Chemin du compilateur Zig")
    args = parser.parse_args()
    image = (RACINE / IMAGE).read_bytes()[:0x19800]
    if sha256(image).hexdigest() != EMPREINTE:
        parser.error("L'image DEPRD5C ne correspond pas à la référence.")
    with TemporaryDirectory(prefix="bms-amorce-", ignore_cleanup_errors=True) as nom:
        modele = c.CDLL(str(compiler(args.zig, Path(nom))))
        thumb = RoutineThumb(image, 0x08002000)
        try:
            print("Estimation initiale et trois groupes RAM", verifier_calcul(thumb, modele))
            print("Transitions du démarrage", verifier_etats(thumb, modele))
            print("Contribution et compteur", verifier_contribution(thumb, modele))
        finally:
            if sys.platform == "win32":
                c.WinDLL("kernel32").FreeLibrary(c.c_void_p(modele._handle))


if __name__ == "__main__":
    main()
