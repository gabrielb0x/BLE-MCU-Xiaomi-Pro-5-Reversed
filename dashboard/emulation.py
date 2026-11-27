"""Scénarios locaux à entrées bornées, exécutés en Thumb et dans le pseudo-C."""

from copy import deepcopy
from ctypes import CDLL, POINTER, Structure, c_float, c_uint8, c_uint16, c_uint32, c_void_p, create_string_buffer
from functools import lru_cache
from hashlib import sha256
from pathlib import Path
from struct import pack, unpack, unpack_from
from tempfile import TemporaryDirectory, gettempdir
from threading import Lock
import atexit
import importlib.util
import os
import shutil
import subprocess
import sys


ROOT = Path(__file__).resolve().parent.parent
EXISTANT = Path(gettempdir()) / "pro5-verification-rea"
COMPILATION = Lock()
BLE_SOURCE = ROOT / "xiaomi.scooter.5pro-ble-2.7.0_0015.bin"
MCU_SOURCE = ROOT / "xiaomi.scooter.5pro-mcu-0007.bin"
MCU_SHA256 = "ddcd65400c4fbdb45cb4cdbec2e812026d7bc6cb755fd9dd0180800caed5f9b8"


def _champ(id, nom, mini, maxi, defaut, unite, note=None):
    champ = {"id": id, "nom": nom, "min": mini, "max": maxi, "pas": 1, "defaut": defaut, "unite": unite}
    if note:
        champ["note"] = note
    return champ


SCENARIOS = (
    {
        "id": "ble-trajet", "nom": "Trajet et autonomie", "image": "AppPatch BLE", "adresse": "0x00817898",
        "description": "Intégration par lots de cinq mesures à vitesse constante et estimation de l’autonomie.",
        "champs": [
            _champ("batterie", "Batterie", 0, 100, 73, "%"),
            _champ("vitesse", "Vitesse lue", 0, 32, 22, "km/h"),
            _champ("duree", "Passages d’échantillonnage", 1, 40, 28, "", "Un passage nominal toutes les 1,01 s."),
        ],
        "graphique": {"titre": "Distance de trajet publiée", "axe_x": "Temps nominal", "axe_y": "Distance"},
        "note": "Le graphe montre la dernière publication du compteur à chaque échantillonnage. L’historique et le stockage sont simulés.",
    },
    {
        "id": "bms-cellules", "nom": "Résumé des cellules", "image": "MCU BMS", "adresse": "0x08007134",
        "description": "Treize lectures synthétiques avec une cellule choisie. Le calcul corrige la lecture avant de chercher les extrêmes.",
        "champs": [
            _champ("tension", "Mesure de base", 300, 4499, 3730, "brut"),
            _champ("ecart", "Variation", 0, 200, 38, "brut"),
            _champ("cellule", "Cellule isolée", 1, 13, 9, ""),
            _champ("mesure", "Mesure de la cellule isolée", 0, 4499, 3260, "brut"),
        ],
        "graphique": {"titre": "Lectures des 13 cellules", "axe_x": "Cellule", "axe_y": "Mesure brute"},
        "note": "Une lecture nulle devient 300. À égalité, le premier indice l’emporte pour chaque extrême.",
    },
    {
        "id": "moteur-thermistance", "nom": "Courbes de thermistance", "image": "MCU moteur",
        "adresse": "0x4704 / 0x458C / 0x0DB8",
        "description": "Interpolation du firmware moteur sur l’une des trois tables de thermistance.",
        "champs": [
            _champ("voie", "Voie thermique", 1, 3, 3, ""),
            _champ("resistance", "Résistance calculée", 0, 300000, 18000, "brut"),
        ],
        "graphique": {"titre": "Courbe de conversion", "axe_x": "Résistance calculée", "axe_y": "Température"},
        "note": "Les résistances sont exprimées dans l’échelle interne du firmware.",
    },
)


def catalogue():
    return deepcopy(list(SCENARIOS))


def _parametres(identifiant, valeurs):
    scenario = next((s for s in SCENARIOS if s["id"] == identifiant), None)
    if scenario is None:
        raise ValueError("Scénario inconnu.")
    if type(valeurs) is not dict:
        raise ValueError("Les paramètres doivent former un objet.")
    champs = {champ["id"]: champ for champ in scenario["champs"]}
    if not valeurs.keys() <= champs.keys():
        raise ValueError("Paramètre inconnu pour ce scénario.")
    parametres = {}
    for id, champ in champs.items():
        valeur = valeurs.get(id, champ["defaut"])
        if type(valeur) is not int or not champ["min"] <= valeur <= champ["max"]:
            raise ValueError(f"{champ['nom']} doit être un entier entre {champ['min']} et {champ['max']}.")
        parametres[id] = valeur
    return parametres


def _compiler_emplacement():
    if zig := os.environ.get("PRO5_ZIG"):
        return zig
    if zig := shutil.which("zig"):
        return zig
    candidat = EXISTANT / "zig" / "ziglang" / ("zig.exe" if os.name == "nt" else "zig")
    if candidat.is_file():
        return str(candidat)
    raise RuntimeError("Zig est requis pour compiler le pseudo-C. Configure PRO5_ZIG ou ajoute zig au PATH.")


def _enveloppe_bms():
    # Le calcul BMS est interne au module. L’enveloppe exporte uniquement ce calcul.
    source = (ROOT / "analyse-mcu" / "image_principale_pseudo.c").read_text(encoding="utf-8")
    retour = source.index("} CellVoltageSummary;")
    type_c = source[source.rfind("typedef struct {", 0, retour):retour + len("} CellVoltageSummary;")]
    debut = source.index("static CellVoltageSummary summarize_cell_voltages(")
    modele = source[debut:source.index("\n}", debut) + 2]
    return """#include <stddef.h>
#include <stdint.h>
enum { REMOTE_CELL_COUNT = 13 };
""" + type_c + "\n" + modele + """
void dashboard_resume_cellules(uint16_t cellules[13], CellVoltageSummary *resultat)
{
    *resultat = summarize_cell_voltages(cellules);
}
"""


@lru_cache(maxsize=1)
def _bibliotheque():
    zig = _compiler_emplacement()
    temporaire = TemporaryDirectory(prefix="pro5-dashboard-", ignore_cleanup_errors=True)
    dossier = Path(temporaire.name)
    suffixe = ".dll" if os.name == "nt" else ".dylib" if sys.platform == "darwin" else ".so"
    mode = ["-Wl,--export-all-symbols"] if os.name == "nt" else []
    sortie = dossier / f"modeles{suffixe}"
    entree_bms = dossier / "cellules.c"
    try:
        entree_bms.write_text(_enveloppe_bms(), encoding="utf-8")
        sources = (
            ROOT / "analyse-ble" / "pseudo-source-ble-trajet.c",
            ROOT / "analyse-ble" / "pseudo-source-ble-telemetrie.c",
            ROOT / "analyse-mcu" / "image_secondaire_telemetrie.c",
            entree_bms,
        )
        subprocess.run([zig, "cc", *mode, "-std=c11", "-O2", "-ffp-contract=off", "-shared",
                        *(str(s) for s in sources), "-o", str(sortie)],
                       cwd=dossier, capture_output=True, check=True, timeout=180)
        lib = CDLL(str(sortie))
    except subprocess.CalledProcessError as erreur:
        temporaire.cleanup()
        raison = erreur.stderr.decode(encoding="utf-8", errors="replace").strip()
        raise RuntimeError(f"La compilation du pseudo-C a échoué. {raison}") from erreur
    except (OSError, ValueError, subprocess.TimeoutExpired) as erreur:
        temporaire.cleanup()
        raise RuntimeError(f"Impossible de préparer le pseudo-C compilé. {erreur}") from erreur
    atexit.register(temporaire.cleanup)
    return lib


@lru_cache(maxsize=1)
def _unicorn():
    if importlib.util.find_spec("unicorn") is None and (EXISTANT / "deps" / "unicorn").is_dir():
        sys.path.append(str(EXISTANT / "deps"))
    for dossier in (str(ROOT), str(ROOT / "analyse-ble")):
        if dossier not in sys.path:
            sys.path.append(dossier)
    try:
        import unicorn
        import verifier_routines
        import verifier_trajet
    except (ImportError, OSError) as erreur:
        raise RuntimeError("Unicorn est requis. Active un environnement Python disposant d’Unicorn 2.") from erreur
    return unicorn, verifier_routines, verifier_trajet


@lru_cache(maxsize=1)
def _image_ble():
    from extraire_apppatch import extract_app_patch

    return extract_app_patch(BLE_SOURCE.read_bytes())


@lru_cache(maxsize=1)
def _image_mcu():
    contenu = MCU_SOURCE.read_bytes()
    if sha256(contenu).hexdigest() != MCU_SHA256:
        raise RuntimeError("L’empreinte du paquet MCU diffère de l’original analysé.")
    return contenu


def _graphique(x, unite_x, unite_y, thumb, c, entree=None):
    series = [
        {"nom": "Thumb", "moteur": "thumb", "valeurs": thumb},
        {"nom": "Pseudo-C", "moteur": "c", "valeurs": c},
    ]
    if entree is not None:
        series.insert(0, {"nom": "Entrée brute", "moteur": "entree", "valeurs": entree})
    return {"x": x, "unite_x": unite_x, "unite_y": unite_y, "series": series}


def _mesures(noms, thumb, c):
    return [{"nom": nom, "unite": unite, "thumb": a, "c": b}
            for (nom, unite), a, b in zip(noms, thumb, c, strict=True)]


def _reponse(concordant, cas, graphique, mesures, journal):
    return {"concordant": concordant, "cas": cas, "graphique": graphique,
            "mesures": mesures, "journal": journal}


def _trajet(lib, racine, trajet, p):
    adresse = 0x00817898
    natif = trajet.TrajetThumb(_image_ble())
    modele = lib.ble_actualiser_trajet
    modele.argtypes = (c_void_p, c_void_p, c_void_p, c_uint8, c_uint8, c_uint8,
                       c_uint16, c_uint16, trajet.Observer)
    modele.restype = None
    suivi = create_string_buffer(trajet.TAILLE_SUIVI)
    stats = create_string_buffer(trajet.TAILLE_TRAJET)
    cumul = create_string_buffer(6)
    effets = []

    @trajet.Observer
    def observer(indice, adresse_stats):
        effets.append(indice)
        if indice == 1:
            # Même effet RAM que le substitut de rotation dans la campagne de comparaison.
            stats[0x58:0x5C] = pack("<f", 9.0)

    def mesures(ram):
        return (
            unpack_from("<f", ram, 0x5C)[0] * 10,  # Centièmes de km vers mètres.
            unpack_from("<f", ram, 0x34)[0],
            unpack_from("<f", ram, 0x60)[0],
            unpack_from("<H", ram, 0x42)[0] / 10,
        )

    entree = (1, 0, p["batterie"], 10 * p["vitesse"], 2000)
    natif.entrees(*entree)
    distances_thumb, distances_c = [0.0], [0.0]
    concordant = True
    historiques = sauvegardes = 0
    for _ in range(p["duree"]):
        for _ in range(101):
            natif.executer(adresse)
            effets.clear()
            modele(suivi, stats, cumul, *entree, observer)
            appels_thumb = [i for i, _ in natif.appels]
            historiques += appels_thumb.count(0)
            sauvegardes += appels_thumb.count(2)
            ram_thumb = bytes(natif.cpu.mem_read(trajet.TRAJET, trajet.TAILLE_TRAJET))
            suivi_thumb = bytes(natif.cpu.mem_read(trajet.SUIVI, trajet.TAILLE_SUIVI))
            concordant &= ram_thumb == stats.raw and suivi_thumb == suivi.raw and appels_thumb == effets
        mesures_thumb, mesures_c = mesures(ram_thumb), mesures(stats.raw)
        distances_thumb.append(mesures_thumb[0])
        distances_c.append(mesures_c[0])

    duree = p["duree"] * 101
    return _reponse(
        concordant, duree,
        _graphique([n * 1.01 for n in range(p["duree"] + 1)], "s", "m", distances_thumb, distances_c),
        _mesures((("Distance publiée", "m"), ("Autonomie estimée", "km"), ("Durée publiée", "s"),
                  ("Vitesse dérivée", "km/h")), mesures_thumb, mesures_c),
        [f"{duree:,} appels à la routine de trajet.".replace(",", " "),
         f"Historique actualisé {historiques} fois. Sauvegarde demandée {sauvegardes} fois.",
         f"Mesures synthétiques à {p['vitesse']} km/h."],
    )


class ResumeCellules(Structure):
    _fields_ = (("somme", c_uint32), ("moyenne", c_uint16), ("minimum", c_uint16), ("maximum", c_uint16),
                ("indice_min", c_uint8), ("indice_max", c_uint8))


def _cellules(lib, racine, trajet, p):
    variations = (0, 2, -2, 4, -1, 1, -4, 2, -2, 3, -3, 1, 0)
    lectures = [p["tension"] + p["ecart"] * n // 4 for n in variations]
    lectures[p["cellule"] - 1] = p["mesure"]
    modele = lib.dashboard_resume_cellules
    modele.argtypes = (POINTER(c_uint16), POINTER(ResumeCellules))
    modele.restype = None
    summary_c = ResumeCellules()
    corrige_c = (c_uint16 * 13)(*lectures)
    modele(corrige_c, summary_c)

    natif = racine.RoutineThumb(_image_mcu()[:0x19800], 0x08002000)
    natif.cpu.mem_write(racine.RAM + 0xF10, pack("<13H", *lectures))
    natif.executer(0x08007134, 0x080071D6, racine.RAM + 0xF10, 13, racine.RAM + 0xF2C,
                   appels=((0x080031A4, 0x080031C8), (0x0800AAF0, 0x0800AAF6)))
    corrige_thumb = list(unpack("<13H", natif.cpu.mem_read(racine.RAM + 0xF10, 26)))
    resume_thumb = unpack("<IHHHBB", natif.cpu.mem_read(racine.RAM + 0xF2C, 12))
    resume_c = tuple(getattr(summary_c, nom) for nom, _ in ResumeCellules._fields_)
    corrections = sum(a != b for a, b in zip(lectures, corrige_thumb, strict=True))
    return _reponse(
        corrige_thumb == list(corrige_c) and resume_thumb == resume_c, 1,
        _graphique(list(range(1, 14)), "", "brut", corrige_thumb, list(corrige_c), lectures),
        _mesures((("Somme", "brut"), ("Moyenne", "brut"), ("Minimum", "brut"), ("Maximum", "brut"),
                  ("Cellule minimale", ""), ("Cellule maximale", "")), resume_thumb, resume_c),
        ["Treize entrées présentées au calcul natif.",
         f"Le firmware a corrigé {corrections} lecture{'s' if corrections != 1 else ''}."],
    )


THERMISTANCES = (
    (0x4704, 0x4748, 42, "mcu_temperature_premiere_sonde"),
    (0x458C, 0x45D0, 46, "mcu_temperature_seconde_sonde"),
    (0x0DB8, 0x0DFC, 54, "mcu_temperature_troisieme_sonde"),
)
RUNTIME_MOTEUR = ((0xE8, 0x13C), (0x230, 0x3D8), (0x728, 0x74C), (0x790, 0x7C4),
                  (0x868, 0x8EA), (0x82A4, 0x82D2), (0x45DE, 0x4624))


def _thermistance(lib, racine, trajet, p):
    adresse, fin, taille, symbole = THERMISTANCES[p["voie"] - 1]
    modele = getattr(lib, symbole)
    modele.argtypes = (c_uint32,)
    modele.restype = c_float
    image = _image_mcu()[0x19880:0x24710]
    donnees_ram, _ = racine.developper_donnees_initiales(image[0xAB34:], 0x838)
    memoire = racine.RoutineThumb(image, 0)
    memoire.cpu.mem_write(racine.RAM, donnees_ram)
    position = unpack_from("<I", image, fin)[0] - racine.RAM
    noeuds = unpack_from(f"<{taille}I", donnees_ram, position)
    x = sorted({0, 300000, p["resistance"], *noeuds,
                *((a + b) // 2 for a, b in zip(noeuds, noeuds[1:]))})
    valeurs_thumb, valeurs_c = [], []
    concordant = True
    for resistance in x:
        bits_natifs = memoire.executer(adresse, fin, resistance, appels=RUNTIME_MOTEUR)
        valeur_c = modele(resistance)
        valeurs_thumb.append(unpack("<f", pack("<I", bits_natifs))[0])
        valeurs_c.append(valeur_c)
        concordant &= pack("<I", bits_natifs) == pack("<f", valeur_c)
    point = x.index(p["resistance"])
    return _reponse(
        concordant, len(x), _graphique(x, "brut", "°C", valeurs_thumb, valeurs_c),
        _mesures((("Température du point choisi", "°C"), ("Nœuds de table", "")),
                 (valeurs_thumb[point], taille), (valeurs_c[point], taille)),
        [f"Voie {p['voie']} · entrée Thumb 0x{adresse:04X}.",
         "Les nœuds et leurs milieux sont lus depuis les données RAM de l’image.",
         f"{len(x)} points calculés et comparés bit à bit en binary32."],
    )


EXECUTIONS = {"ble-trajet": _trajet, "bms-cellules": _cellules, "moteur-thermistance": _thermistance}


def executer(identifiant, valeurs):
    parametres = _parametres(identifiant, valeurs)
    unicorn, racine, trajet = _unicorn()
    with COMPILATION:
        lib = _bibliotheque()
    try:
        resultat = EXECUTIONS[identifiant](lib, racine, trajet, parametres)
    except (unicorn.UcError, AssertionError, OSError, ValueError) as erreur:
        raise RuntimeError(f"L’émulation de {identifiant} a échoué. {erreur}") from erreur
    return {"id": identifiant, **resultat}
