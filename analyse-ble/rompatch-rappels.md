# Rappels et valeurs intermédiaires du premier RomPatch

Quatre entrées sont étudiées dans le premier RomPatch BLE `2.7.0_0015`. Dans cette plage, les adresses correspondent aux offsets du fichier BLE. Le bloc fourni à REA reproduit les premiers `0x2FC8` octets du fichier. [Relevé REA et empreintes](preuves-rea-rompatch-rappels.json)

| Entrée | Comportement observé | Comparaisons |
| --- | --- | ---: |
| `0x0000196E` | Lit un compteur de 16 bits. S’il est impair, journalise la valeur, relit le compteur puis ajoute un modulo `65536`. S’il est pair, le conserve. Le retour vaut toujours zéro. | 2 048 |
| `0x00001E74` | Si le bit 3 ou 4 des drapeaux initiaux est positionné, délègue à un rappel. Sinon, exécute deux rappels, puis relit la source et ses drapeaux. Le bit 2 de cette nouvelle lecture détermine si la fonction journalise ou copie l’octet à l’offset `+5` vers le premier octet de résultat. | 2 048 |
| `0x00001F10` | Si le bit 6 des drapeaux initiaux est positionné, délègue à un rappel. Sinon, exécute un rappel puis relit la source et ses drapeaux. Le bit 2 de cette nouvelle lecture détermine si la fonction journalise ou copie l’octet à l’offset `+5` vers le deuxième octet de résultat. | 2 048 |
| `0x00001F4A` | Selon deux bits du contexte, assemble un mot de 32 bits à partir de deux octets et du demi-octet haut d’un troisième. La routine transmet le demi-mot bas puis le demi-mot haut à un rappel. Le rappel final est exécuté dans les deux branches. | 2 048 |

Pour `0x00001F4A`, le premier octet occupe les bits 31 à 24, le deuxième les bits 23 à 16 et le demi-octet haut du troisième les bits 15 à 12. Les bits 11 à 0 restent à zéro. Par exemple, les octets `AB CD EF` donnent le mot `0xABCDE000` et les deux appels portent les valeurs `0xE000` puis `0xABCD`. La destination physique et le rôle de la valeur restent à confirmer.

Deux routines du premier bloc installent les adresses de ces quatre rappels dans leurs emplacements en RAM. [Installation des rappels](rompatch-tables-rappels.md)

Le rappel `0x00001E36`, retrouvé à partir du pointeur Thumb `0x00001E37` de la table, exécute une préparation inconditionnelle, précédée d’un appel supplémentaire lorsqu’un mot auxiliaire est renseigné. Il charge ensuite la source et teste le bit 2 de son octet de drapeaux. Si le bit est à zéro, il copie deux octets provenant des offsets `+5` et `+6` vers deux emplacements RAM distincts et les transmet au journal. Si le bit vaut un, il conserve les deux valeurs précédentes. Les **2 048 comparaisons** de cette entrée couvrent les deux chemins, les voisins des emplacements écrits et le remplacement de la source pendant l’un des rappels simulés. [Relevé complémentaire REA](preuves-rea-rompatch-rappels-complement.json)

## Vérification hors matériel

Les **8 192 comparaisons** confrontent le modèle C au Thumb d’origine. Elles vérifient le contenu final des deux octets en RAM, le compteur, l’ordre des rappels et leurs arguments. Les cas remplacent aussi la source pendant un rappel et mutent le compteur pendant la journalisation pour confirmer les relectures. Les rappels dont les effets dépendent du contexte sont simulés. [Pseudo-C](pseudo-source-rompatch-rappels.c) · [Vérificateur](verifier_rompatch_rappels.py)

Depuis la racine du projet sous Windows, avec Zig et Unicorn disponibles localement, exécuter les commandes suivantes.

```powershell
zig cc -std=c11 -Wall -Wextra -Werror -O2 -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-rompatch-rappels.c -o "$env:TEMP/pro5-rom-rappels.dll"
python analyse-ble/verifier_rompatch_rappels.py "$env:TEMP/pro5-rom-rappels.dll"
```
