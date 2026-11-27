# MCU 0007 · Décompilation par adresse de l’image principale

Cette collection complète les 77 définitions du pseudo-C relu et annoté. Chaque entrée de l’inventaire est repérable avec son adresse d’exécution, son offset dans le `.bin`, son nom de décompilation et une position dans l’un des fichiers C. Commencer par le pseudo-C annoté pour lire les enchaînements confirmés. [Pseudo-C annoté](../image_principale_pseudo.c) · [Revue des mesures et diagnostics](../revue-fonctions-principales.md) · [Rapport MCU](../image-principale.md) · [Index TSV](index.tsv)

## Cartographie

- Source `xiaomi.scooter.5pro-mcu-0007.bin`, SHA-256 `ddcd65400c4fbdb45cb4cdbec2e812026d7bc6cb755fd9dd0180800caed5f9b8`.
- Tranche de fichier `[0x00000, 0x19800)`, base `0x08002000`. L’adresse d’exécution est l’offset du fichier augmenté de la base. L’adresse du code est affichée avec le bit Thumb effacé.
- Les corps résultent du passage Ghidra 12.1.3, processeur `ARM:LE:32:Cortex`. La transcription supplémentaire à `0x08018168` vient des instructions observées par REA/Rizin. [Inventaire d’origine](../inventaire-principal.txt) · [Preuves REA](../preuves-rea-principal.json) · [Relecture REA](../preuves-rea-principal-relecture.json)

## Couverture

L’index couvre **778 entrées**. Il contient 713 corps de fonctions rendus par Ghidra, 64 descriptions de routines de réception, programmation flash et gestion de la mise à jour, et une transcription du remplissage de la RAM. Les types `undefined*`, les symboles `FUN_*` et `DAT_*`, les variables reconstruites et les avertissements d’analyse sont ceux du rendu automatique. Les fichiers C servent à la lecture et au rapprochement avec le binaire. Des prototypes, renvois indirects et frontières de fonctions restent incertains.

| Plage d’adresses | Corps Ghidra | Descriptions | Transcriptions |
| --- | ---: | ---: | ---: |
| [`0x08002000 – 0x08003FFF`](08002000-08003fff.c) | 60 | 0 | 0 |
| [`0x08004000 – 0x08005FFF`](08004000-08005fff.c) | 57 | 3 | 0 |
| [`0x08006000 – 0x08007FFF`](08006000-08007fff.c) | 69 | 3 | 0 |
| [`0x08008000 – 0x08009FFF`](08008000-08009fff.c) | 20 | 11 | 0 |
| [`0x0800A000 – 0x0800BFFF`](0800a000-0800bfff.c) | 109 | 7 | 0 |
| [`0x0800C000 – 0x0800DFFF`](0800c000-0800dfff.c) | 37 | 11 | 0 |
| [`0x0800E000 – 0x0800FFFF`](0800e000-0800ffff.c) | 86 | 6 | 0 |
| [`0x08010000 – 0x08011FFF`](08010000-08011fff.c) | 41 | 0 | 0 |
| [`0x08012000 – 0x08013FFF`](08012000-08013fff.c) | 94 | 1 | 0 |
| [`0x08014000 – 0x08015FFF`](08014000-08015fff.c) | 70 | 2 | 0 |
| [`0x08016000 – 0x08017FFF`](08016000-08017fff.c) | 17 | 20 | 0 |
| [`0x08018000 – 0x08019FFF`](08018000-08019fff.c) | 53 | 0 | 1 |

Dans l’index, `taille_octets` correspond à l’étendue rapportée des instructions de la routine par l’outil indiqué. La colonne `ligne` désigne le commentaire d’adresse dans le fichier C. Ghidra a produit du texte pour les 777 fonctions qu’il a détectées. La couverture de ces entrées laisse ouvertes la découverte d’autres cibles indirectes, l’interprétation de certaines données et le rôle du chargeur après redémarrage.
