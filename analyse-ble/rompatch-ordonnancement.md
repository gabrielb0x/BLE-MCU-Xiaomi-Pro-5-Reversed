# Horloges, liste de phases et descripteur de file du RomPatch

Ce lot approfondit dix entrées de la seconde plage lisible du RomPatch BLE `2.7.0_0015`. Les adresses suivent la cartographie `VA = offset + 0x00212004`. Les essais utilisent les instructions Thumb d’origine avec des entrées en RAM et des lecteurs ROM simulés. [Relevés REA](preuves-rea-rompatch-ordonnancement.json) · [Utilitaires et premier calcul de phase](rompatch-utilitaires.md)

## Lectures de compteurs

| Entrée | Contrat observé | Comparaisons |
| --- | --- | ---: |
| `0x00219C58` | Lit d’abord le demi-mot haut, puis le demi-mot bas aux offsets `0x66` et `0x64` du registre de base `0x40050000`. Renvoie le mot de 32 bits assemblé. | 512 |
| `0x00219C68` | Répète cette lecture jusqu’à obtenir deux observations consécutives avec le même demi-mot haut. Renvoie la **première** des deux, y compris son demi-mot bas. | 1 000 |
| `0x00219C80` | Pour les index 0 à 2, appelle un lecteur ROM jusqu’à obtenir deux observations successives dont les bits 16 et 17 concordent. Renvoie la première. Pour tout autre index, renvoie `0xFFFFFFFF` dès l’entrée. | 1 130 |

Les comparaisons de compteur enregistrent aussi l’ordre et le nombre des lectures. Les séquences incluent jusqu’à sept changements avant la paire qui concorde. Le rythme et l’unité des compteurs sur la carte restent à confirmer.

## Liste et tableau de phases

`0x0021ABFE` lit l’horloge une fois et divise sa valeur par deux par décalage. Il parcourt une liste chaînée dans son ordre naturel. Le pointeur passé par l’appelant désigne l’entrée à ignorer, si elle figure dans la liste.

Chaque ligne de travail contient deux demi-mots suivis d’un qualifiant sur un octet. Le code double le demi-mot d’intervalle, réduit le résultat à 16 bits et calcule la phase par `0x0021ABB4` avec l’instant de l’entrée et l’horloge divisée. Il extrait ensuite deux champs de deux bits d’un résultat ROM, les combine à deux demi-mots de l’entrée par un autre appel et conserve l’octet bas du résultat dans la ligne. L’appel final reçoit le tableau avec un pas de 6 octets, le nombre de lignes et deux paramètres de la demande. Le demi-mot bas de son résultat devient la réponse.

Les **864 comparaisons** couvrent des listes de zéro à onze entrées, l’exclusion à différentes positions, des intervalles qui rebouclent au doublement et les trois positions autour du seuil de phase à `2^26`. Le lecteur de l’horloge, les deux calculs de qualification et l’évaluateur final sont remplacés par des fonctions déterministes. Les essais comparent leurs arguments, leur ordre, les cinq octets définis de chaque ligne et la réponse de la demande. La signification physique de la qualification et la logique de l’évaluateur ROM restent ouvertes. [Pseudo-C de l’ordonnancement](pseudo-source-rompatch-ordonnancement.c)

## Masques et initialisation des tables

Les entrées `0x0021B338` et `0x0021B34C` testent un bit dans deux masques distincts de 16 bits. L’octet bas de l’index détermine le bit et les positions 16 à 255 rendent faux. Les opérateurs donnent le même résultat C et Thumb sur **5 632 cas par entrée**, dont les seize masques à bit unique.

`0x00219522` efface des plages de mots selon un octet du contexte. Les plages sont cumulatives. Si l’octet est inférieur à 10, les indices 79 à 88 sont mis à zéro. Les seuils inférieurs à 9, 8 et 7 effacent respectivement 48 à 77, 34 à 47 avec le mot 78, puis 32 à 33. Pour les autres indices, la mémoire initiale reste disponible. Les **512 comparaisons** vérifient la table complète pour les 256 valeurs d’entrée et deux tables initiales par valeur.

`0x00219578` initialise le descripteur de la file fixe revue avec les utilitaires. Son premier mot pointe vers les données, à 16 octets de la base du bloc. Les quatre octets suivants donnent la capacité 11, l’index de lecture zéro, l’index d’écriture zéro et le nombre d’éléments zéro. Les **256 comparaisons** vérifient aussi les octets entourant le descripteur. [Producteurs et consommateur de la file](rompatch-utilitaires.md#files-dévénements-internes)

## Deux fonctions numériques

- `0x0021A4DA` transforme les codes de 0 à 4 en `0, 1, 6, 2, 1`, puis renvoie 0 pour toute autre valeur. L’appelant étudié lit un champ de trois bits. Les **4 108 comparaisons** distinguent tous les codes de ce champ et des valeurs hors plage.
- `0x0021BB64` multiplie un facteur de 16 bits fourni par la ROM par une différence entre deux octets non signés. Il ajoute 100 fois une seconde différence, dont le premier terme est signé. Le code ajoute ou retranche 500 selon le signe de la somme, divise par 1 000 et étend le signe de l’octet bas du quotient. Les **5 696 comparaisons** testent les signes, les valeurs extrêmes et les demi-unités d’arrondi. Le facteur est injecté et l’unité physique de la correction reste ouverte.

## Reproduction

Les dix entrées totalisent **25 342 comparaisons concordantes**. Les traces des routines de lecture, de phase et de correction sont comparées en plus des valeurs retournées. Sous Windows, avec Zig et Unicorn disponibles localement, exécuter les deux commandes depuis la racine du projet. [Vérificateur](verifier_rompatch_ordonnancement.py)

```powershell
zig cc -std=c11 -Wall -Wextra -Werror -O2 -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-rompatch-ordonnancement.c analyse-ble/pseudo-source-rompatch-utilitaires.c -o "$env:TEMP/pro5-rom-ordonnancement.dll"
python analyse-ble/verifier_rompatch_ordonnancement.py "$env:TEMP/pro5-rom-ordonnancement.dll"
```
