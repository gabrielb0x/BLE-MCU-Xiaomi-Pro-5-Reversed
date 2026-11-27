# Calculs à deux composantes du MCU moteur

Quatre fonctions de l’image secondaire combinent une petite table trigonométrique, une paire de coefficients en RAM et une division entière. Les adresses sont relatives au début de l’image secondaire du paquet MCU `0007`. [Pseudo-C](calculs_q15_moteur.c) · [Relevés REA](preuves-image-secondaire/rea-calculs-q15-moteur.json)

## Table et quadrants

`0x4B90` traite le demi-mot bas de son argument comme une phase circulaire. Les deux bits de poids fort donnent le quadrant et les bits 6 à 13 donnent l’indice dans ce quadrant. Les six bits de poids faible sont ignorés. Le calcul travaille ainsi sur 1 024 positions de phase. Une table de 256 demi-mots commence à `0xA6C6`. Ses 256 valeurs correspondent à l’entier le plus proche de `32767 × sin(i × π / 512)`. La première valeur est zéro et la dernière vaut 32 766.

Le calcul lit la valeur directe `d = table[i]` et la valeur miroir `m = table[255 − i]`. Le miroir exact effectué par le code conserve le décalage d’un échantillon aux limites du quadrant. Les deux coefficients sont encodés en demi-mots signés dans un seul mot de retour.

| Quadrant | Demi-mot bas | Demi-mot haut |
| --- | ---: | ---: |
| 0 | `−m` | `−d` |
| 1 | `d` | `−m` |
| 2 | `m` | `d` |
| 3 | `−d` | `m` |

## Produit en virgule fixe et publication

`0x3F2C` reçoit une paire emballée et une phase. Il calcule le mot de coefficients par `0x4B90` et le publie sous forme de deux demi-mots à `0x2000010C` et `0x2000010E` avant de calculer le résultat. Le retour observé contient le même mot dans `r0` et `r1`. Le pseudo-C conserve cet effet des registres dans un retour de 64 bits.

`0x3F98` relit les deux coefficients depuis la RAM et applique le même calcul à une nouvelle paire. Avec `x, y` en entrée et `a, b` comme coefficients, le demi-mot bas vaut `tronquer(a × y / 32768) − tronquer(b × x / 32768)`. Le demi-mot haut vaut `tronquer(a × x / 32768) + tronquer(b × y / 32768)`. La troncature vers zéro intervient sur chaque produit avant la combinaison. Les deux résultats sont ramenés aux 16 bits bas. La fonction rend le mot combiné dans `r0` et conserve les coefficients en RAM.

## Quotient signé sur un demi-mot

`0x3FF4` écrit zéro à `0x20000104` si son deuxième argument vaut zéro. Dans l’autre branche, il calcule `48000 / diviseur` avec la routine signée `0x0114` et sa division logicielle `0x00E8`. Pour un diviseur nul, ce chemin produit un mot à tous les bits positionnés. Le firmware enregistre les 16 bits bas du résultat et les renvoie avec extension du signe dans `r0`. Ainsi, le diviseur `1` produit un retour de `−17536` avec l’écriture du demi-mot `0xBB80`.

## Comparaison au Thumb

| Entrée | Cas concordants |
| --- | ---: |
| `0x4B90` | 65 536 |
| `0x3F98` | 8 192 |
| `0x3F2C` | 9 216 |
| `0x3FF4` | 2 113 |
| **Total** | **85 057** |

La comparaison couvre les 65 536 phases sur 16 bits avec des poids forts variés, les cas limites sur chaque composante et des mots pseudo-aléatoires reproductibles. Le modèle reçoit la table de l’image d’origine. Les essais contrôlent aussi le contenu de la RAM autour des résultats. Le banc exécute les routines isolées et leurs auxiliaires arithmétiques avec une pile privée. L’utilisation des paires au-delà de ces routines reste hors de ce lot. [Vérificateur](verifier_calculs_q15_moteur.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/calculs_q15_moteur.c -o "$env:TEMP/pro5-calculs-q15-moteur.dll"
python analyse-mcu/verifier_calculs_q15_moteur.py "$env:TEMP/pro5-calculs-q15-moteur.dll"
```
