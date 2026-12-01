# Lecture des mesures, seuils locaux et recherche sur axes du BMS

L’image BMS du MCU `0007` prépare plusieurs mesures déjà présentes en RAM avant de les transmettre aux calculs d’estimation. Le pseudo-C décrit les écritures des miroirs, le choix de la valeur thermique et l’appel à la grille d’origine. [Pseudo-C](lecture_mesures_bms.c) · [Relevés REA](preuves-rea-lecture-mesures-bms.json)

## Miroirs de mesure

| Adresse | Mesure ou valeur | Lecture RAM | Miroir RAM | Effet vérifié |
| --- | --- | --- | --- | --- |
| `0x0800AE50` | Maximum thermique publié | `0x20000FC9` | `0x2000300F` | Multiplie l’octet signé par 10 et rend le demi-mot signé écrit. |
| `0x0800AE70` | Minimum thermique publié | `0x20000FC8` | `0x20003011` | Applique la même mise à l’échelle. |
| `0x0800AEB4` | Compteur utilisé dans la préparation des mesures | `0x20000A4C` | `0x20001379` | Copie et rend exactement le mot. |
| `0x0800AECC` | Maximum de cellule | `0x20000F9D` | `0x2000135A` | Copie et rend le demi-mot non signé. |
| `0x0800AEE8` | Minimum de cellule | `0x20000F9B` | `0x2000135C` | Copie et rend le demi-mot non signé. |
| `0x0800AF24` | Courant déjà mis à l’échelle | `0x20000FBB` | `0x20001374` | Copie et rend le mot, que l’intégrateur interprète ensuite comme signé. |

`0x08009494` relit les deux extrêmes thermiques et traite des triplets conservés dans son bloc de suivi. `0x08008FC0` utilise les deux extrêmes de cellule au début de l’estimation. La provenance du mot à `0x20000A4C` et la durée physique de son unité restent ouvertes. [Amorce de l’estimation](amorce-bms.md) · [Mesures et intégration du courant](revue-fonctions-principales.md)

## Seuil local des mesures thermiques

Dans le calcul de `0x08009494`, le signe de la différence entre les valeurs du triplet choisit l’un des deux auxiliaires.

- `0x08011010` écrit la référence si `mesure < référence < mesure + 8`.
- `0x08011024` écrit la référence si `référence < mesure < référence + 8`.

Les autres cas écrivent la mesure. L’égalité ainsi que l’écart de huit unités suivent ces branches. Le firmware calcule les additions sur 32 bits, effectue les comparaisons signées puis conserve le demi-mot bas de la valeur choisie.

## Recherche sur axes et indice interpolé

`0x08018176` et `0x0801819E` cherchent un intervalle dans des nœuds croissants signés sur 16 et 32 bits, respectivement. Les deux prennent la valeur, l’axe, le premier milieu et l’indice supérieur en arguments. Ils initialisent l’indice inférieur à zéro. Un nœud inférieur ou égal à la valeur déplace la borne inférieure. Lorsque les bornes deviennent voisines, le registre `r0` contient l’indice inférieur, y compris si la valeur vaut exactement un nœud intérieur. Les appels `0x08019306` et `0x0801936A` traitent les bornes avant la recherche et calculent la fraction ensuite. [Calculs de l’estimation](estimation-bms.md)

`0x080102CC` soustrait les deux premières mesures sur 32 bits, puis transmet cet écart et la température à l’interpolateur `0x08018D8E`. L’appel supprime toute ambiguïté sur l’ordre des axes. X est l’écart et Y est la température. Le pas est de 12 et la sortie est un seul octet. `0x080089E4` appelle ce chemin avec une valeur de tension préparée localement, la référence issue de la grille à trois axes et le minimum thermique publié.

| Donnée | Adresse | Contenu observé |
| --- | --- | --- |
| Axe X | `0x08019EF0` | −200, −100, −50, −30, −20, −10, 0, 10, 20, 50, 70, 100 |
| Axe Y | `0x08019F20` | −10, 0, 10, 25 |
| Derniers indices | `0x08019F50` | 11 et 3 |
| Grille | `0x0801A4EF` | 48 octets ordonnés par ligne de température |

Le résultat est interpolé sur X avec troncature puis sur Y. Les sorties suivent les valeurs des bords quand une coordonnée les dépasse. Les unités exactes de l’écart et le sens physique de l’octet restent à établir. [Règles d’interpolation](grilles-mesures-bms.md)

## Comparaisons C et Thumb

| Entrée | Cas concordants |
| --- | ---: |
| `0x0800AE50` et `0x0800AE70` | 256 chacune |
| `0x0800AEB4` et `0x0800AF24` | 4 103 chacune |
| `0x0800AECC` et `0x0800AEE8` | 65 536 chacune |
| `0x080102CC` | 1 394 |
| `0x08011010` et `0x08011024` | 4 420 chacune |
| `0x08018176` | 24 325 |
| `0x0801819E` | 24 328 |
| **Total** | **198 677** |

Toutes les valeurs sur 8 et 16 bits sont testées pour les miroirs correspondants. Les autres cas couvrent les limites signées, les seuils à sept et huit unités, les nœuds et leurs voisins ainsi que trois premiers milieux par recherche lorsque la taille le permet. L’interpolation s’exécute avec les tables et les sous-appels du binaire. Les écritures sont vérifiées en RAM isolée, avec des octets sentinelles autour des destinations. [Vérificateur](verifier_lecture_mesures_bms.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/lecture_mesures_bms.c analyse-mcu/grilles_mesures_bms.c -o "$env:TEMP/pro5-lecture-mesures-bms.dll"
python analyse-mcu/verifier_lecture_mesures_bms.py "$env:TEMP/pro5-lecture-mesures-bms.dll"
```
