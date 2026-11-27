# Calculs entiers de l’estimation BMS

Ce lot porte sur l’image BMS du paquet MCU `0007`. Le pseudo-C reconstruit un calcul de coefficient à partir de deux progressions de mesure, la lecture du minimum thermique et huit opérations arithmétiques. Les routines Thumb s’exécutent en RAM isolée, avec la table d’origine pour le coefficient. [Pseudo-C](entiers_estimation_bms.c) · [Relevés REA](preuves-rea-entiers-estimation-bms.json)

## Divisions et produits signés

| Adresse | Contrat observé | Cas concordants |
| --- | --- | ---: |
| `0x080181C6` | Division signée vers le plancher. Le code soustrait un au quotient tronqué si les signes diffèrent et si le reste est non nul. Avec un diviseur nul et `DIV_0_TRP` effacé, il rend `−1` pour un numérateur négatif et `0` autrement. | 6 468 |
| `0x08018266` | Division non signée arrondie à l’entier le plus proche. Le demi-cas s’arrondit vers le haut. Avec un diviseur nul et `DIV_0_TRP` effacé, le quotient matériel vaut zéro et la comparaison du reste l’incrémente à `1`. | 6 468 |
| `0x08018288` | Division signée vers zéro. Pour un diviseur nul, rend `INT32_MIN` si le numérateur est négatif et `INT32_MAX` autrement. Le quotient `INT32_MIN / −1` garde le motif `0x80000000`. | 6 468 |
| `0x0801838A` | Même arrondi non signé que `0x08018266` pour les diviseurs positifs. Le test explicite du zéro donne `0xFFFFFFFF` dans ce cas. | 6 468 |
| `0x08019094` | Produit de deux mots signés, borné à `[INT32_MIN, INT32_MAX]`. Appelle `0x08019170` avec deux pointeurs de sortie locaux. | 6 468 |
| `0x080190E0` | Même produit borné, avec `0x08019214` comme auxiliaire. | 6 468 |
| `0x08019170` | Produit signé complet sur 64 bits. Écrit le mot haut au troisième argument, puis le mot bas au quatrième. | 6 792 |
| `0x08019214` | Seconde implantation du même produit complet et du même ordre d’écriture. | 6 792 |

Les deux produits complets calculent les magnitudes, développent quatre produits de demi-mots et propagent les retenues. Lorsque les signes des opérandes non nulles diffèrent, ils rétablissent le signe dans les deux mots. Les deux variantes saturées reçoivent leurs opérandes dans `r0` et `r1`. Elles utilisent `r2` et `r3` pour transmettre les pointeurs de sortie à leur auxiliaire. En cas d’alias des deux pointeurs du produit complet, la dernière écriture laisse le mot bas, comportement vérifié sur 324 couples pour chaque entrée.

La division tronquée participe au calcul du reste dans l’intégrateur de courant `0x08008618`. Le produit saturé `0x08019094` alimente notamment les calculs intermédiaires de `0x080089E4` et `0x08010808`. [Intégration du courant](revue-fonctions-principales.md#intégration-du-courant-et-publication) · [Grilles de mesure](grilles-mesures-bms.md)

## Coefficient des écarts de progression

Le passage de `0x08008CCC` à `0x08010200` utilise deux instantanés d’une paire de mots. Les lecteurs `0x080184D4` et `0x080184E0` renvoient les mots d’origine aux adresses `0x2000139B` et `0x2000139F`. L’ancien instantané est conservé dans le bloc de suivi. L’appel reçoit les quatre mots ainsi que deux pointeurs de sortie, pour un coefficient et un octet de validité. Les unités physiques de ces deux mots restent ouvertes.

1. Si le premier mot a baissé ou si le second n’a pas strictement augmenté, le coefficient vaut `0xFFFFFFEA` et l’octet vaut `0`.
2. Sinon, le binaire compare les deux progressions. Si la seconde est inférieure ou égale à la première, ou si le minimum thermique est inférieur ou égal à `30`, il écrit `0xFFFFFFF4` et `0`. Il consulte la température uniquement si la comparaison des progressions réussit.
3. Dans le cas restant, il relit le minimum thermique, interpole la table, puis multiplie l’ordonnée interpolée par quatre avec saturation non signée. Il divise `9772 × (progression 2 − progression 1)` par ce produit avec arrondi au plus proche. Le numérateur conserve les 32 bits bas. Le coefficient est borné à `[1954, 19544]` et l’octet vaut `1`.

| Adresse de la table | Nœuds et valeurs |
| --- | --- |
| Axe signé à `0x08019FD8` | −10, −5, 0, 10, 25, 40, 50 |
| Valeurs à `0x08019F68` | 1 879, 1 909, 2 037, 2 323, 2 443, 2 551, 2 622 |

La lecture `0x0800AF58` prend l’octet signé à `0x20000FC8`, l’étend sur 16 bits, l’écrit à `0x2000135E` et rend ce demi-mot signé. Dans le calcul du coefficient, cette écriture intervient zéro, une ou deux fois suivant la branche. Les **256** essais de lecture couvrent tous les octets signés. Les **3 576** essais de coefficient utilisent la table de l’image au travers des sous-appels Thumb d’origine et vérifient les deux sorties, la conservation des sentinelles et le nombre d’écritures du miroir. Ils atteignent les deux codes de repli, les deux bornes et l’intérieur de la plage. Le rôle physique du coefficient et l’activation matérielle du piège de division par zéro restent hors de cette émulation.

## Reproduire les comparaisons

La campagne totalise **56 224 comparaisons exactes** sur dix entrées. Le vérificateur utilise Unicorn et contrôle l’empreinte SHA-256 des octets de l’image BMS. [Vérificateur](verifier_entiers_estimation_bms.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/entiers_estimation_bms.c analyse-mcu/grilles_mesures_bms.c -o "$env:TEMP/pro5-entiers-estimation-bms.dll"
python analyse-mcu/verifier_entiers_estimation_bms.py "$env:TEMP/pro5-entiers-estimation-bms.dll"
```
