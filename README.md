# Xiaomi Electric Scooter 5 Pro

**Rétro-ingénierie des firmwares BLE, BMS et moteur, avec un banc d’émulation local.**

[English](README.en.md) · [Guide de fonctionnement](docs/COMMENT-CA-MARCHE.md) · [Sécurité](docs/securite.md) · [Licence MIT](LICENSE)

Le dépôt explique comment la trottinette mesure, calcule et transmet ses données. Il rassemble des rapports par composant, du pseudo-C lisible, des relevés REA et des vérificateurs qui comparent les modèles aux instructions ARM Thumb d’origine.

[Inventaire matériel de la 5 Pro](docs/REVERSE-MATERIEL-5-PRO.md) · [Catalogue des lectures BLE sur la 5 Pro](analyse-ble/donnees-lecture-5pro.md) · [Sélection du profil de vitesse US](docs/profil-vitesse-us.md) · [Comparaison de la 5, de la 5 Pro, de la 5 Max et de la 5 Plus](docs/COMPARAISON-SERIE-5.md)

| Composant | Ce que couvre l’analyse |
| --- | --- |
| **AppPatch et RomPatch BLE** | Télémétrie, tableau de bord, statistiques de trajet, traitement analogique et routines internes. [Architecture](analyse-ble/architecture-ble.md) · [Sorties](analyse-ble/telemetrie-sortante.md) |
| **MCU BMS** | Mesures de cellule et de température, estimation de charge et calculs sur les tables du firmware. [Image BMS](analyse-mcu/image-principale.md) · [Revue des mesures](analyse-mcu/revue-fonctions-principales.md) |
| **MCU moteur** | Démarrage, acquisition, conversions thermiques, compteurs et publication des mesures. [Image moteur](analyse-mcu/image-secondaire.md) · [Télémétrie](analyse-mcu/telemetrie-moteur.md) |

## Démarrage rapide

1. Installer Python 3.10 ou plus récent, le module [Unicorn](https://www.unicorn-engine.org/) 2 et [Zig](https://ziglang.org/). Zig doit être accessible par la commande `zig` ou par la variable `PRO5_ZIG`.
2. Placer les deux fichiers firmware indiqués ci-dessous à la racine du clone.
3. Depuis la racine, lancer le banc local et ouvrir le lien ci-dessous.

```sh
python -m dashboard.serveur
```

[Ouvrir le banc sur 127.0.0.1:8765](http://127.0.0.1:8765/) · [Scénarios et tests](dashboard/README.md)

Le banc compare le Thumb et le pseudo-C sur trois scénarios. Ils couvrent le calcul du trajet, le résumé des cellules de la batterie et les courbes de température du moteur.

### Entrées locales

| Fichier | SHA-256 |
| --- | --- |
| `xiaomi.scooter.5pro-ble-2.7.0_0015.bin` | `061d34cac06fb31d93ff8f47650cd09d61fa46e7a883b35c23f35cabff1e6df7` |
| `xiaomi.scooter.5pro-mcu-0007.bin` | `ddcd65400c4fbdb45cb4cdbec2e812026d7bc6cb755fd9dd0180800caed5f9b8` |

Ces binaires restent des entrées locales du banc. La licence MIT couvre les contributions originales au projet et le banc d’émulation. Les firmwares et autres éléments de tiers restent soumis à leurs propres droits. [Texte de la licence](LICENSE)

## Progression du reverse

<!-- progression-reverse:debut -->
| Image | Entrées connues | Avec C | Relues | Comparées en émulation |
| --- | ---: | ---: | ---: | ---: |
| AppPatch | 973 | 414 (42,5 %) | 329 (33,8 %) | 163 (16,8 %) |
| RomPatch 1 | 169 | 21 (12,4 %) | 23 (13,6 %) | 18 (10,7 %) |
| RomPatch 2 | 134 | 37 (27,6 %) | 38 (28,4 %) | 36 (26,9 %) |
| MCU BMS | 779 | 714 (91,7 %) | 214 (27,5 %) | 137 (17,6 %) |
| MCU moteur | 153 | 139 (90,8 %) | 106 (69,3 %) | 91 (59,5 %) |
| **Total** | 2208 | 1325 (60,0 %) | 710 (32,2 %) | 445 (20,2 %) |
<!-- progression-reverse:fin -->

**Avec C** inclut les exports bruts du décompilateur et les modèles réécrits. **Relues** compte les entrées revues avec une référence. **Comparées en émulation** compte les entrées dont au moins un comportement a été observé sur le Thumb d’origine. La ROM embarquée et une zone opaque du RomPatch limitent le périmètre mesurable. [Détail du suivi](suivi-reverse.tsv) · [Historique des lots](docs/HISTORIQUE.md)

## Se repérer dans le dépôt

```text
docs/           Guide, synthèse, sécurité et historique
analyse-ble/    Rapports, relevés et modèles BLE
analyse-mcu/    Rapports, relevés et modèles BMS et moteur
dashboard/      Banc d’émulation et interface web locale
tools/          Outils de maintenance du dépôt
```

[Index BLE](analyse-ble/README.md) · [Index MCU](analyse-mcu/README.md) · [Synthèse technique](docs/SYNTHESE.md) · [Arborescence et contribution](docs/ARBORESCENCE.md)
