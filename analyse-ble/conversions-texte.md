# Entiers, caractères et classement flottant de l’AppPatch

Neuf auxiliaires du runtime de l’AppPatch BLE `2.7.0_0015` ont été reconstruits en C et exécutés en parallèle du Thumb d’origine. Les entrées couvrent la lecture d’entiers, le classement des caractères, la division décimale et la classification des motifs binary64. Les adresses reposent sur la base `0x0080E000` de l’AppPatch décompressé. [Pseudo-C](pseudo-source-ble-conversions-texte.c) · [Observations REA](preuves-rea-conversions-texte-ble.json)

## Lecture d’entiers

| Entrée | Comportement observé | Comparaisons |
| --- | --- | ---: |
| `0x0082A618` | Lit la partie non signée. En base automatique, un zéro initial choisit l’octal, le préfixe `0x` ou `0X` choisit l’hexadécimal et les autres débuts choisissent le décimal. Une base explicite 16 consomme également le préfixe hexadécimal. | 4 320 |
| `0x0082A020` | Saute les octets de tête dont le bit 0 de la classe est positionné, puis accepte un signe ASCII facultatif. Appelle la lecture non signée, applique le signe et borne le résultat à l’intervalle signé de 32 bits. | 8 640 |
| `0x00829314` | Lit un entier signé en base 10, omet le pointeur de fin et restaure le mot d’erreur à sa valeur d’entrée. La valeur calculée reste dans `r0`. | 8 640 |

La routine non signée accumule séparément les deux demi-mots et mémorise tout dépassement de 32 bits. Elle termine quand le premier caractère hors base est rencontré. En cas de dépassement, elle rend `0xFFFFFFFF` et écrit 2 dans le mot d’erreur. La routine signée écrit le même code pour son propre dépassement et renvoie `2147483647` ou `−2147483648` selon le signe. Une conversion réussie préserve le code d’erreur déjà présent.

Quand un pointeur de fin est demandé, il désigne le premier octet qui n’appartient plus au nombre. Si aucun chiffre n’est accepté, il conserve le début de la chaîne d’origine, y compris lorsque la routine signée a avancé sur des espaces ou un signe. Le préfixe `0x` sans chiffre qui le suit donne ce dernier cas en base automatique et en base 16. Dans le chemin sans préfixe hexadécimal, l’octet initial `0` compte comme un chiffre. Ainsi, la chaîne `08` en base automatique vaut zéro et le pointeur de fin désigne le `8`.

Le mot d’erreur en RAM est à `0x0020AF70` dans cette image. `0x00828B78` retourne l’emplacement `0x0020AF60` qui contient le pointeur vers la table des classes. Le C reçoit directement la table et le mot d’erreur. Les comparaisons injectent deux tables pour établir que la décision de sauter un caractère dépend bien du bit 0. Le chemin de démarrage installe la table originale qui reconnaît les codes ASCII 9 à 13 et 32 selon ce bit. La campagne de lecture couvre la base automatique et les bases 2 à 36. [Table originale vérifiée en émulation](locale-app.md#tables-installées-au-démarrage)

Les trois accesseurs utilisés par ce contexte et la sélection des descripteurs de locale ont été comparés dans un lot distinct. [Contexte et locale du runtime](locale-app.md)

## Caractères, quotient et classification

| Entrée | Comportement observé | Comparaisons |
| --- | --- | ---: |
| `0x00834C08` | Teste si le mot d’entrée est compris entre les codes ASCII de `0` et `9`. | 1 027 |
| `0x00829F98` | Convertit le caractère en valeur de chiffre selon la base. Pour les bases 2 à 36, les lettres des deux casses fournissent les valeurs de 10 à 35. Le rejet rend `0xFFFFFFFF`. | 11 297 |
| `0x0082A210` | Retourne le bit 0 de l’octet de classe dans la table du contexte. | 2 048 |
| `0x00829FB4` | Retourne l’octet à la position courante, puis déplace le curseur du nombre d’octets signé fourni par l’appelant. | 1 024 |
| `0x0082A154` | Divise un entier non signé de 64 bits par dix. Le quotient est dans `r1:r0` et le reste dans `r3:r2`. Le firmware utilise une suite de décalages et une correction. | 10 112 |
| `0x00834BD8` | Classe le motif binary64 d’après son exposant et sa fraction. Les codes sont 0 pour zéro, 4 pour un subnormal, 5 pour un normal, 3 pour un infini et 7 pour un NaN. Le signe et le type de NaN n’influent pas sur le code. | 22 528 |

Le formateur décimal `0x00829770` utilise le quotient pour continuer et le reste converti en chiffre ASCII pour remplir son tampon. L’export brut représente le quotient par un retour sur 64 bits et le reste par un registre supplémentaire. Le pseudo-C donne un nom aux deux résultats. [Export du runtime](decompilation/apppatch-source-15.c)

## Reproduction locale

Les **69 636 comparaisons** vérifient les retours, le reste de division, le déplacement du curseur et le mot d’erreur. Elles couvrent les signes et exposants binary64, les voisins des puissances de deux pour la division entière, les bornes signées et non signées ainsi que différents débuts et fins de chaînes. Le banc s’exécute en mémoire simulée à partir de l’image locale. [Vérificateur](verifier_conversions_texte_ble.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-conversions-texte.c -o "$env:TEMP/pro5-conversions-texte.dll"
python analyse-ble/verifier_conversions_texte_ble.py "$env:TEMP/pro5-conversions-texte.dll"
```
