# Variations et pas de correction de l’estimation du BMS

L’image BMS du MCU `0007` calcule un indicateur de changement à partir de deux valeurs mémorisées. Un autre chemin calcule un pas de correction sur un octet à partir de la tension, du courant, d’une estimation et d’un suivi en RAM. Les comparaisons utilisent l’image Thumb et des instantanés synthétiques stables, sans périphérique. [Pseudo-C](variations_estimation_bms.c) · [Relevés REA](preuves-rea-variations-estimation-bms.json)

## Comparaison des instantanés

| Adresse | Effet observé |
| --- | --- |
| `0x08010740` | Écrit d’abord zéro en sortie. Compare une mesure sur 16 bits non signée au demi-mot de référence à `0x2000130A`, puis une estimation signée à celui de `0x20001302`. Si l’écart non signé atteint 500, ou si l’écart signé dépasse 500 après saturation sur 16 bits, écrit 1 et remplace les deux références. |
| `0x08008978` | Pose le marqueur de publication à 1. Au premier passage, initialise le suivi, pose la phase à 2, mémorise les deux valeurs et publie zéro. Les passages suivants mettent la phase à 1 si nécessaire et appellent `0x08010740`. Ils repassent ensuite le marqueur à zéro avant de publier le résultat. |
| `0x08014650` | Exécute ce rappel si le mode vaut 0, 1 ou 2 et que le drapeau à `0x20000A49` vaut exactement 1. |
| `0x08012FC8` | Écrit l’octet du marqueur à `0x200013C8`. |
| `0x08012F88` | Écrit l’octet de résultat à `0x200013C9`. Une valeur de 1 pose aussi le drapeau à `0x20000A50`. Toute autre valeur préserve ce drapeau. |

Chaque comparateur lit une première fois pour fixer le sens de la soustraction et relit la donnée pour la calculer. Le chemin qui actualise les références relit de nouveau les entrées. Le pseudo-C prend un instantané cohérent des deux entrées. Les comparaisons vérifient les états des deux blocs RAM, la sortie et l’ordre des écritures de publication.

| Lecteur | Adresse en RAM | Type |
| --- | --- | --- |
| `0x080184F8` | `0x200013A4` | Estimation sur 16 bits signés. |
| `0x08018504` | `0x200013AB` | Mesure sur 16 bits non signés. |
| `0x0801854C` | `0x2000138A` | Mot de courant, interprété comme signé par les calculs de ce lot. |
| `0x08018570` | `0x200013A8` | Estimation corrigée sur 16 bits signés. |

`0x08010704` relit le courant et efface l’octet `0x20001310` si sa magnitude dépasse 200. La magnitude de `INT32_MIN` sature à `INT32_MAX`.

## Calcul du pas de correction

`0x08010808` reçoit le pointeur de sortie puis celui d’une tension sur 16 bits non signés. Voici les dépendances confirmées dans son bloc de suivi à `0x200012BA`.

1. Au compteur 500, la routine mémorise la tension et remet le compteur à zéro. Un écart d’au plus une unité fait monter le score de stabilité de deux points s’il est inférieur à 12. Un écart plus grand retire un point si le score est non nul. Quand le score atteint 12 ou plus sur un échantillon stable avec courant inférieur ou égal à 200, le score revient à zéro et la référence de tension prend la tension courante diminuée de 14. Aux autres valeurs du compteur, la routine l’incrémente avec saturation sur 32 bits. Le compteur d’âge distinct avance jusqu’à 3 001.
2. Le firmware calcule `tension − produit_saturé(courant, 50) / 1000` avec troncature de la division vers zéro. Il conserve le maximum avec sa référence. Au-dessus de 3 900, il applique `3900 + produit_saturé(tension_corrigée − 3900, 291) / (maximum − 3900)` avec la division et l’addition bornées.
3. La sortie vaut 100 si l’estimation est inférieure à 9 850 et si la tension corrigée dépasse 4 185 avec courant au plus 100, ou dépasse 4 170 avec courant au plus 60. Une tension corrigée inférieure à 3 987 produit 10. Les autres cas interpolent une cible à partir de la tension, puis un pas à partir de la différence cible-estimation.
4. Les pas de 10 ou moins sortent directement. Pour les autres, la routine divise la part au-dessus de 10 par cinq lorsque l’âge reste sous 3 000. Ensuite, elle borne d’abord le courant entre 500 et 3 000, puis prend comme diviseur `1 + plancher((courant_borné − 500) / 625)`. La base de 10 est ajoutée au quotient.

| Table | Axe | Ordonnées |
| --- | --- | --- |
| Tension corrigée | 11 mots à `0x08019EC4`, de 3 986 à 4 191 | 11 demi-mots à `0x0801A49A`, de 8 000 à 10 000 |
| Écart d’estimation | −100, 0, 100 à `0x0801A026` | 1, 10, 50 à `0x0801A4EC` |

L’auxiliaire `0x08018328` tronque le quotient signé vers zéro et sature le résultat. Avec un diviseur nul, il rend le minimum signé pour un numérateur négatif et le maximum signé autrement. Les unités exactes de courant et le temps physique entre appels restent à confirmer. [Calculs entiers](entiers-estimation-bms.md) · [Tables et interpolation](grilles-mesures-bms.md)

## Comparaisons C et Thumb

| Entrée | Cas concordants |
| --- | ---: |
| `0x08008978`, `0x08010740` et `0x08014650` | 1 339 chacune |
| `0x08010704` et `0x08018328` | 2 244 chacune |
| `0x08010808` | 7 963 |
| `0x08012F88` et `0x08012FC8` | 768 chacune |
| `0x080184F8`, `0x08018504` et `0x08018570` | 65 536 chacune |
| `0x0801854C` | 4 104 |
| **Total** | **218 716** |

Les essais couvrent toutes les entrées possibles des lecteurs à 16 bits, les écarts juste en dessous et au-dessus des seuils, les modes du rappel, les changements de score et les bornes arithmétiques. Le calcul du pas exécute les sous-appels Thumb avec les tables originales. Les octets de garde, la sortie et l’ensemble du bloc de suivi sont comparés après chaque appel. [Vérificateur](verifier_variations_estimation_bms.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/variations_estimation_bms.c analyse-mcu/grilles_mesures_bms.c analyse-mcu/entiers_estimation_bms.c -o "$env:TEMP/pro5-variations-estimation-bms.dll"
python analyse-mcu/verifier_variations_estimation_bms.py "$env:TEMP/pro5-variations-estimation-bms.dll"
```
