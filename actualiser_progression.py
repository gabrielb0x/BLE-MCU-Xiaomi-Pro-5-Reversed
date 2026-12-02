"""Recalculer le tableau de progression du reverse à partir des index locaux."""

import argparse
import csv
import re
from pathlib import Path


RACINE = Path(__file__).resolve().parent
DEBUT = "<!-- progression-reverse:debut -->"
FIN = "<!-- progression-reverse:fin -->"
IMAGES = ("AppPatch", "RomPatch 1", "RomPatch 2", "MCU BMS", "MCU moteur")
README_FR = "README.md"
README_EN = "README.en.md"


def lire_tsv(chemin):
    with (RACINE / chemin).open(encoding="utf-8-sig", newline="") as fichier:
        return list(csv.DictReader(fichier, delimiter="\t"))


def charger_progression():
    entrees = {image: set() for image in IMAGES}
    sources_c = {image: set() for image in IMAGES}
    revues = {image: set() for image in IMAGES}
    comparees = {image: set() for image in IMAGES}

    for ligne in lire_tsv("analyse-ble/decompilation/index-routines.tsv"):
        image = ligne["image"]
        adresse = int(ligne["entree"], 16)
        entrees[image].add(adresse)
        if ligne["restitution"] in ("corps C", "corps C avec appels abstraits", "pseudo-code annote"):
            sources_c[image].add(adresse)
        if ligne["restitution"] == "pseudo-code annote":
            revues[image].add(adresse)

    for image, dossier, colonne, types_c in (
        ("MCU BMS", "decompilation-principale", "type", ("corps", "transcription")),
        ("MCU moteur", "decompilation-secondaire", "contenu", ("Rendu Ghidra",)),
    ):
        for ligne in lire_tsv(f"analyse-mcu/{dossier}/index.tsv"):
            adresse = int(ligne["adresse"], 16)
            entrees[image].add(adresse)
            if ligne[colonne] in types_c:
                sources_c[image].add(adresse)

    runtime = {int(ligne["adresse"], 16) for ligne in lire_tsv("analyse-mcu/index-runtime-secondaire.tsv")}
    for groupe in (entrees, sources_c, revues, comparees):
        groupe["MCU moteur"].update(runtime)

    for ligne in lire_tsv("suivi-reverse.tsv"):
        image, niveau, document = ligne["image"], ligne["niveau"], ligne["document"]
        if image not in entrees or niveau not in {"relue", "comparee", "entree", "entree_comparee"}:
            raise ValueError(f"Image ou niveau inconnu dans suivi-reverse.tsv : {image!r}, {niveau!r}")
        if not (RACINE / document).is_file():
            raise ValueError(f"Document de preuve introuvable : {document}")
        adresses = {int(mot, 16) for mot in ligne["adresses"].split()}
        if not adresses or any(adresse % 2 for adresse in adresses):
            raise ValueError(f"Adresses d’entrée Thumb invalides : {ligne['adresses']}")
        inconnues = adresses - entrees[image]
        if inconnues and niveau not in {"entree", "entree_comparee"}:
            raise ValueError(f"Entrées absentes de l’index pour {image}: {sorted(map(hex, inconnues))}")
        if niveau in {"entree", "entree_comparee"}:
            entrees[image].update(adresses)
        if niveau in {"comparee", "entree_comparee"}:
            sources_c[image].update(adresses)
            comparees[image].update(adresses)
        revues[image].update(adresses)

    return [
        (image, len(entrees[image]), len(sources_c[image]), len(revues[image]), len(comparees[image]))
        for image in IMAGES
    ]


def afficher_ratio(nombre, total, anglais=False):
    pourcentage = f"{100 * nombre / total:.1f}"
    if anglais:
        return f"{nombre} ({pourcentage}%)"
    return f"{nombre} ({pourcentage.replace('.', ',')} %)"


def tableau_progression(stats, anglais=False):
    total = tuple(sum(ligne[position] for ligne in stats) for position in range(1, 5))
    titre = (
        "| Image | Known entries | With C | Reviewed | Compared in emulation |"
        if anglais else "| Image | Entrées connues | Avec C | Relues | Comparées en émulation |"
    )
    lignes = [
        titre,
        "| --- | ---: | ---: | ---: | ---: |",
    ]
    for image, entrees, *comptes in [*stats, ("**Total**", *total)]:
        if anglais:
            image = {"MCU BMS": "BMS MCU", "MCU moteur": "Motor MCU"}.get(image, image)
        ratios = " | ".join(afficher_ratio(nombre, entrees, anglais) for nombre in comptes)
        lignes.append(f"| {image} | {entrees} | {ratios} |")
    return "\n".join(lignes)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="vérifier les tableaux sans modifier les README")
    args = parser.parse_args()
    stats = charger_progression()
    motif = re.compile(rf"^{re.escape(DEBUT)}\n.*?^{re.escape(FIN)}$", flags=re.S | re.M)
    modifications = {}
    for nom, anglais in ((README_FR, False), (README_EN, True)):
        chemin = RACINE / nom
        ancien = chemin.read_text(encoding="utf-8")
        bloc = f"{DEBUT}\n{tableau_progression(stats, anglais)}\n{FIN}"
        if ancien.splitlines().count(DEBUT) != 1 or ancien.splitlines().count(FIN) != 1:
            raise SystemExit(f"{nom} doit contenir un seul bloc de progression.")
        nouveau, occurrences = motif.subn(lambda _: bloc, ancien)
        if occurrences != 1:
            raise SystemExit(f"Bloc de progression invalide dans {nom}.")
        if nouveau != ancien:
            modifications[chemin] = nouveau
    if args.check and modifications:
        noms = ", ".join(chemin.name for chemin in modifications)
        raise SystemExit(f"Tableaux périmés dans {noms}. Exécuter python actualiser_progression.py.")
    for chemin, texte in modifications.items():
        chemin.write_text(texte, encoding="utf-8")
    print("Tableaux de progression à jour.")


if __name__ == "__main__":
    main()
