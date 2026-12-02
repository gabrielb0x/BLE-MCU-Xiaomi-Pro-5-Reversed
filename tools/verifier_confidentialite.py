"""Vérifier que les fichiers publiables ne contiennent pas de chemin personnel."""

import argparse
import codecs
import json
import re
import subprocess
from pathlib import Path, PureWindowsPath


RACINE = Path(__file__).resolve().parents[1]
CHEMIN_LOCAL = re.compile(
    r"(?i)(?<![\w/.-])(?:[a-z]:[\\/]+[^\s\\/]|"
    r"\\{2,}[A-Za-z0-9][A-Za-z0-9_.-]*\\+[^\s\\/]|"
    r"(?<!:)//[A-Za-z0-9][A-Za-z0-9_.-]*/[^\s/]|"
    r"/(?:home|Users|root|tmp|private/tmp|var/folders|mnt/[a-z]/Users)/[^\s/]|"
    r"file:/{2,}[^\s/])"
)
CHAINE_JSON = re.compile(r'"(?:[^"\\]|\\.)*"')
CHAMPS_REA = {"path", "local_path", "provider_executable", "caller_input_path"}
FORMATS_TEXTE = {
    "", ".c", ".cfg", ".css", ".csv", ".h", ".html", ".ini", ".js", ".json", ".md",
    ".ps1", ".py", ".sh", ".toml", ".ts", ".tsv", ".txt", ".xml", ".yaml", ".yml",
}


def fichiers_du_depot():
    sortie = subprocess.check_output(
        ["git", "ls-files", "-z", "--cached", "--others", "--exclude-standard"], cwd=RACINE
    )
    return sorted({Path(nom) for nom in sortie.decode("utf-8").split("\0") if nom})


def valeurs_json(document, contexte=""):
    if isinstance(document, dict):
        for cle, valeur in document.items():
            yield "", cle
            yield from valeurs_json(valeur, cle)
    elif isinstance(document, list):
        for valeur in document:
            yield from valeurs_json(valeur, contexte + "[]")
    elif isinstance(document, str):
        yield contexte, document


def normaliser_json(texte, valeurs):
    remplacements = {}
    a_conserver = set()
    for contexte, valeur in valeurs:
        if not CHEMIN_LOCAL.search(valeur):
            continue
        if contexte not in CHAMPS_REA and contexte != "command_arguments[]":
            a_conserver.add(valeur)
            continue
        if not CHEMIN_LOCAL.match(valeur) or any(c in valeur for c in ('\n', '\r', '"')):
            continue
        if " --" in valeur:
            continue
        nom = PureWindowsPath(valeur).name
        if re.fullmatch(r"[a-zA-Z0-9_.-]{1,120}", nom) and nom not in (".", ".."):
            remplacements[valeur] = nom
    for valeur in a_conserver:
        remplacements.pop(valeur, None)

    def remplacer(motif):
        valeur = json.loads(motif.group())
        nom = remplacements.get(valeur)
        return json.dumps(nom) if nom is not None else motif.group()

    return CHAINE_JSON.sub(remplacer, texte) if remplacements else texte


def verifier_fichier(chemin, nettoyer):
    donnees = chemin.read_bytes()
    texte = donnees.decode("utf-8-sig")
    if chemin.suffix.lower() != ".json":
        return bool(CHEMIN_LOCAL.search(texte)), False

    valeurs = list(valeurs_json(json.loads(texte)))
    if nettoyer:
        portable = normaliser_json(texte, valeurs)
        if portable != texte:
            valeurs = list(valeurs_json(json.loads(portable)))
            bom = codecs.BOM_UTF8 if donnees.startswith(codecs.BOM_UTF8) else b""
            chemin.write_bytes(bom + portable.encode("utf-8"))
    else:
        portable = texte
    return any(CHEMIN_LOCAL.search(v) for _, v in valeurs), portable != texte


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--nettoyer", action="store_true", help="normaliser les champs de chemin REA")
    parser.add_argument("fichiers", nargs="*", type=Path, help="fichiers du dépôt à vérifier")
    args = parser.parse_args()
    fichiers = args.fichiers or fichiers_du_depot()
    inspectes = corriges = anomalies = 0
    for nom in fichiers:
        chemin = (RACINE / nom).resolve()
        if not chemin.is_relative_to(RACINE):
            parser.error("les fichiers doivent se trouver dans le dépôt")
        if not chemin.is_file() or chemin.suffix.lower() not in FORMATS_TEXTE:
            continue
        inspectes += 1
        try:
            probleme, modifie = verifier_fichier(chemin, args.nettoyer)
        except (UnicodeError, ValueError):
            probleme, modifie = True, False
        corriges += int(modifie)
        if probleme:
            anomalies += 1
            print(f"À vérifier : {chemin.relative_to(RACINE).as_posix()}")
    print(f"{inspectes} fichiers vérifiés, {corriges} normalisés, {anomalies} à vérifier.")
    return int(anomalies != 0)


if __name__ == "__main__":
    raise SystemExit(main())
