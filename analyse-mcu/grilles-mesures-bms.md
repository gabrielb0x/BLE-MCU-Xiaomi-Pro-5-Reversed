# Interpolation et lecture des grilles du MCU BMS

L’image DEPRD5C contient cinq variantes d’interpolation sur un axe, deux interpolateurs sur deux axes et deux lecteurs directs de grilles. Les appels retrouvés relient ces fonctions à des calculs de mesure et d’estimation. Les adresses incluent la base `0x08002000`. [Pseudo-C](grilles_mesures_bms.c) · [Relevés REA](preuves-rea-grilles-mesures-bms.json)

## Arithmétique commune

`0x080181EA` calcule le quotient entier non signé et son reste. Chaque passage double le quotient et le reste, puis ajoute au quotient le bit obtenu en comparant le reste doublé au diviseur. La retenue du doublement du reste intervient dans la comparaison. Le mot rendu contient les 32 bits bas de la valeur mise à l’échelle. Avec un diviseur nul, l’instruction initiale donne zéro dans la VM employée, puis chaque passage ajoute un bit à 1.

`0x080192B8` forme un produit non signé sur 64 bits à partir des quatre produits de demi-mots et écrit le mot haut puis le mot bas. `0x0801912C` forme le mot bas du produit décalé à droite pour un décalage compris entre 0 et 32. Le C reproduit également les masques et les règles de décalage sur chaque mot. `0x08019150` rend le produit tant qu’il tient sur 32 bits et sature à `0xFFFFFFFF` sinon.

## Tables à un axe

Les interpolateurs attendent des nœuds strictement croissants et au moins un intervalle. La recherche dichotomique sélectionne un intervalle. Les valeurs sous le premier nœud et au-dessus du dernier produisent les ordonnées de ces extrémités. Au milieu, la fraction est tronquée avant la multiplication par l’écart de deux ordonnées. La routine tronque de nouveau le résultat de la multiplication, puis ajoute ou soustrait cet incrément suivant le sens de l’écart.

| Entrée | Axe | Ordonnée | Fraction | Appelant et table dans l’image |
| --- | --- | --- | --- | --- |
| `0x080187B6` | Signé 16 bits | Non signée 8 bits | Q8 | `0x08010808` lit trois nœuds pour traiter un écart signé d’estimation. |
| `0x08018880` | Signé 16 bits | Signée 32 bits | Q31 | `0x08010160` lit la table de correction thermique à sept nœuds. |
| `0x08018938` | Signé 16 bits | Non signée 32 bits | Q31 | `0x08010200` examine le minimum thermique, calcule un coefficient à sept nœuds et le multiplie avec saturation. |
| `0x080189F0` | Signé 32 bits | Non signée 16 bits | Q16 | `0x08010808` utilise onze nœuds pour une valeur dérivée de la tension. |
| `0x08018B22` | Non signé 32 bits | Non signée 16 bits | Q16 | `0x080090D8` utilise dix nœuds en fonction de la variation d’une valeur de suivi. |

Les entrées signées et non signées déclenchent des comparaisons distinctes. Les coefficients Q31 utilisent le produit sur deux mots. Pour Q8 et Q16, les produits des valeurs de la table et de la fraction tiennent dans le mot bas avec les plages de la fonction.

## Grilles à deux axes

Les interpolateurs `0x08018BD4` et `0x08018D8E` prennent une coordonnée sur chaque axe et un pas de ligne indépendant du nombre de nœuds. Ils interpolent d’abord deux paires selon X. Le résultat est ensuite interpolé selon Y, à partir des résultats déjà tronqués. Cet ordre donne un comportement différent de celui d’une interpolation en flottant suivie d’une seule conversion entière.

Les lecteurs `0x08018F42` et `0x08018FDE` choisissent le nœud inférieur sur chaque axe. Une égalité sélectionne exactement ce nœud, y compris le dernier. Ils rendent le contenu de la case sans interpolation.

| Entrée | Traitement | Types des axes X et Y | Type de la case | Table dans l’image |
| --- | --- | --- | --- | --- |
| `0x08018BD4` | Interpolation Q16 | Signés 16 et 32 bits | Non signée 16 bits | `0x080089E4` utilise le minimum thermique et la magnitude du courant sur une grille de 5 × 4 nœuds. |
| `0x08018D8E` | Interpolation Q8 | Signés 32 et 32 bits | Non signée 8 bits | `0x080102CC` transmet la différence de deux valeurs et une température à une grille de 12 × 4 nœuds. |
| `0x08018F42` | Lecture du nœud inférieur | Signés 32 et 16 bits | Non signée 8 bits | `0x080089E4` utilise une seconde grille de 5 × 5 nœuds. |
| `0x08018FDE` | Lecture du nœud inférieur | Non signé 16 bits puis signé 16 bits | Signée 16 bits | `0x08009494` effectue deux lectures dans une grille de 11 × 9 nœuds. |

L’émulation donne **123 155 comparaisons concordantes** sur treize entrées. Les essais synthétiques couvrent les nœuds, leurs voisins, des milieux, les saturations aux bornes et des pas de ligne supérieurs à la largeur. Les **3 379 comparaisons** restantes relisent les pointeurs, axes et valeurs des neuf usages de tables d’origine. Toutes les fonctions auxiliaires s’exécutent en Thumb. Le sens physique de plusieurs coefficients et le comportement des consommateurs en aval restent ouverts. [Comparaison C/Thumb](verifier_grilles_mesures_bms.py) · [Estimation BMS et grille à trois axes](estimation-bms.md)

## Reproduction locale

Sous Windows, le module se compile depuis la racine avec Zig et le vérificateur utilise Unicorn.

```powershell
zig cc -std=c11 -O2 -shared '-Wl,--export-all-symbols' analyse-mcu/grilles_mesures_bms.c -o "$env:TEMP/grilles-mesures-bms.dll"
python analyse-mcu/verifier_grilles_mesures_bms.py "$env:TEMP/grilles-mesures-bms.dll"
```
