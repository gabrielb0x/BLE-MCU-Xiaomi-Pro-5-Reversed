# Conversion des flottants en chiffres décimaux dans l’AppPatch

L’AppPatch `2.7.0_0015` utilise une arithmétique étendue à 64 bits de significande pour préparer les chiffres de ses nombres flottants. Elle intervient dans le formateur à `0x00829920` des formes `e`, `f` et `g`. Cinq entrées supplémentaires ont été isolées et comparées à des modèles arithmétiques indépendants dans une mémoire synthétique. [Relevé REA](preuves-rea-conversion-decimale.json) · [Formateur et locale](locale-app.md#séparateur-décimal-et-rendu-des-flottants)

## Représentation intermédiaire

`0x00834440` prend les deux mots du binary64 dans l’ordre haut puis bas. Pour une valeur finie non nulle, les trois mots retournés dans `r0`, `r1` et `r2` sont structurés comme suit.

| Mot | Contenu observé |
| --- | --- |
| `r0` | Signe au bit 31 et exposant biaisé de 16 383 dans les bits bas. |
| `r1` | Partie haute du significande normalisé, avec le bit directeur à 1. |
| `r2` | Partie basse du significande normalisé. |

Si l'exposant déduit est `E` et les deux derniers mots forment l'entier positif `S`, la magnitude représentée est `S × 2^(E − 63)`. La conversion depuis le binary64 est exacte, y compris pour les subnormaux. Pour le zéro, les trois mots sont nuls à l'exception du signe conservé. Pour toute valeur finie non nulle, les 64 bits du significande intermédiaire suffisent pour représenter exactement les 53 bits du significande binary64.

`0x00834938` et `0x00834962` effectuent respectivement une division et une multiplication sur cette représentation. Les essais des deux routines portent sur des opérandes positifs normalisés et sur le quatrième argument égal à 1, comme lors du calcul de puissances de dix. Le troisième argument prend les valeurs −1, 0 ou 1. Il sélectionne respectivement l'arrondi inférieur, l’arrondi au plus proche avec égalités au pair, et l’arrondi supérieur. Les trois mots du résultat restent dans le même ordre.

## Construction des puissances de dix

L’auxiliaire `0x0082A6B8` produit le facteur qui permet de déplacer le séparateur décimal avant extraction des chiffres. Il emploie deux tables de facteurs et décompose l'exposant entier positif ou nul `n` en un quotient et un reste centré.

```text
q = plancher((n + 27) / 55)
r = n - 55 * q
```

Le reste vaut de −27 à 27. Les entrées à `0x00836C60` représentent exactement les puissances de dix aux exposants 1, 2, 4, 8 et 16. Quatre autres entrées à `0x00836C9C` représentent celles aux exposants 55, 110, 220 et 440. Ces derniers facteurs sont conservés à 64 bits de significande, avec un quatrième mot donnant le signe de leur écart vis-à-vis de leur valeur exacte. La routine corrige le dernier bit du significande du facteur selon le sens d’arrondi demandé.

Le modèle arithmétique reproduit le calcul par des fractions exactes et un arrondi après chaque opération.

```text
petit = 1
grand = 1
pour chaque bit i posé dans abs(r):
    petit = arrondir64(petit * 10^(2^i))
pour chaque bit i posé dans q:
    facteur = arrondir64(10^(55 * 2^i))
    grand = arrondir64(grand * facteur)
si r < 0:
    résultat = arrondir64(grand / petit)
sinon:
    résultat = arrondir64(grand * petit)
```

Ici `arrondir64` produit un significande normalisé à 64 bits en appliquant le sens d'arrondi de la routine. L'assemblage est comparé mot pour mot aux instructions d'origine pour les exposants 0 à 340. Sur cette plage, l'écart de la puissance calculée vis-à-vis de sa valeur mathématique exacte reste inférieur à une unité du dernier bit du significande en arrondi au plus proche. Les deux arrondis dirigés conservent le sens attendu avec des écarts inférieurs à cinq unités pour l'arrondi inférieur et à quatre pour l'arrondi supérieur. Ces écarts proviennent du calcul en plusieurs étapes.

## Suite de chiffres et précision

Le formateur appelle `0x00829770` avec un pointeur de descripteur de sortie, un pointeur de tampon de caractères, un pointeur de binary64, la précision demandée et un dernier argument qui sélectionne la convention de précision. Aucun signe, point ni exposant textuel ne figure dans le tampon produit. Celui-ci contient les chiffres ASCII et un zéro terminal. Le descripteur comporte trois mots de 32 bits.

| Offset | Valeur |
| --- | --- |
| 0 | Exposant décimal du premier chiffre significatif, signé. |
| 4 | Nombre de chiffres dans le tampon. |
| 8 | Convention effectivement utilisée, 0 pour les chiffres significatifs et 1 pour les positions fractionnaires. |

Lorsque le mode demandé vaut 0, la précision indique un nombre de chiffres significatifs. En mode 1, elle indique un nombre de positions après le séparateur. Si le nombre fixe nécessite plus de 17 chiffres, un chemin de repli recommence le calcul avec 17 chiffres significatifs et publie le mode 0. Le formateur appelant utilise ces indications pour composer le texte.

| Valeur | Mode demandé | Précision | Exposant | Chiffres | Mode obtenu |
| ---: | ---: | ---: | ---: | --- | ---: |
| 987,125 | 0 | 1 | 3 | `1` | 0 |
| 987,125 | 0 | 2 | 2 | `99` | 0 |
| 987,125 | 1 | 2 | 2 | `98712` | 1 |
| 0,0001234 | 1 | 2 | −3 | chaîne vide | 1 |
| 100 000 000 | 1 | 12 | 8 | `10000000000000000` | 0 |

Ces exemples utilisent un arrondi au plus proche. Le troisième cas illustre l'égalité au pair au moment de convertir 987,125 en deux positions fractionnaires. Lorsque le résultat fractionnaire est nul, le tampon est vide et l'exposant vaut −précision−1. En mode significatif, un zéro exact produit autant de chiffres zéro que la précision demandée. Pour une entrée non nulle, le registre `r0` retourne le pointeur du descripteur. Un zéro exact laisse dans ce registre le nombre de chiffres écrit.

La routine relit le mode d'arrondi du FPSCR et adapte le sens au signe d'origine pour travailler sur la magnitude. Dans les comparaisons, les quatre modes d'arrondi sélectionnables restent préservés après conversion. Le bit d'inexactitude peut être mis à 1 pendant les opérations intermédiaires. Le signe du nombre est traité en amont par le formateur.

## Vérification hors matériel

| Entrée | Cas en accord |
| --- | ---: |
| Conversion exacte de binary64 `0x00834440` | 2 062 |
| Division `0x00834938` | 3 072 |
| Multiplication `0x00834962` | 3 072 |
| Puissances de dix `0x0082A6B8` | 1 023 |
| Suite décimale `0x00829770` | 32 384 |
| **Total** | **41 613** |

Les essais d'arithmétique intermédiaire s'appuient sur les fractions exactes de Python. La dernière campagne compare les chiffres, le descripteur et le retour à un modèle `Decimal` qui part de la valeur binary64 exacte. Elle couvre les nombres ordinaires positifs et négatifs, les deux zéros, les positions de précision, les quatre modes du FPSCR et 104 passages par le repli à 17 chiffres inclus dans le total. La source et les zones voisines des tampons sont contrôlées. Le comportement complet des conversions décimales hors de ce jeu de nombres finis reste à établir. [Modèle et vérificateur](verifier_conversion_decimale_ble.py)

```powershell
python analyse-ble/verifier_conversion_decimale_ble.py
```
