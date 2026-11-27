"""Recalculer le tableau de progression du reverse à partir des index locaux."""

import argparse
import csv
import re
from pathlib import Path


RACINE = Path(__file__).resolve().parent
DEBUT = "<!-- progression-reverse:debut -->"
FIN = "<!-- progression-reverse:fin -->"
IMAGES = ("AppPatch", "RomPatch 1", "RomPatch 2", "MCU BMS", "MCU moteur")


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


def afficher_ratio(nombre, total):
    pourcentage = f"{100 * nombre / total:.1f}".replace(".", ",")
    return f"{nombre} ({pourcentage} %)"


def tableau_progression():
    stats = charger_progression()
    total = tuple(sum(ligne[position] for ligne in stats) for position in range(1, 5))
    lignes = [
        "| Image | Entrées connues | Avec C | Relues | Comparées en émulation |",
        "| --- | ---: | ---: | ---: | ---: |",
    ]
    for image, entrees, *comptes in [*stats, ("**Total**", *total)]:
        ratios = " | ".join(afficher_ratio(nombre, entrees) for nombre in comptes)
        lignes.append(f"| {image} | {entrees} | {ratios} |")
    return "\n".join(lignes)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="vérifier le tableau sans modifier le README")
    args = parser.parse_args()
    chemin = RACINE / "README.md"
    ancien = chemin.read_text(encoding="utf-8")
    motif = re.compile(rf"{re.escape(DEBUT)}\n.*?\n{re.escape(FIN)}", flags=re.S)
    bloc = f"{DEBUT}\n{tableau_progression()}\n{FIN}"
    nouveau, occurrences = motif.subn(lambda _: bloc, ancien)
    if occurrences != 1:
        raise SystemExit("Le README doit contenir un seul bloc de progression.")
    if args.check and nouveau != ancien:
        raise SystemExit("Tableau périmé. Exécuter python actualiser_progression.py.")
    if not args.check and nouveau != ancien:
        chemin.write_text(nouveau, encoding="utf-8")
    print("Tableau de progression à jour.")


if __name__ == "__main__":
    main()
