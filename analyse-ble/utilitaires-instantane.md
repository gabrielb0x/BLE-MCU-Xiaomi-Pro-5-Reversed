# Auxiliaires de l’instantané, du trajet et de l’afficheur BLE

Cinq auxiliaires de l’AppPatch `2.7.0_0015` ont été isolés et comparés en RAM simulée. Le code couvre la construction du texte de version, la représentation hexadécimale, une variante entière de l’autonomie et deux préparations de glyphes. [Pseudo-C](pseudo-source-ble-utilitaires-instantane.c) · [Relevés REA](preuves-rea-utilitaires-instantane-ble.json)

## Concaténation et représentation des octets

`0x00827220` parcourt la destination jusqu’au zéro qui la termine, recopie les octets de la source à cet emplacement et pose un nouveau zéro final. Elle retourne toujours le pointeur initial de destination. Dans `0x00827242`, les appels à `0x008272F4` et `0x008272FE` ajoutent successivement le point séparateur et le suffixe de version au texte déjà préparé. Le pseudo-C représente le contrat sur deux tampons disjoints et une destination assez grande.

`0x00827162` convertit chaque octet selon son demi-octet haut puis bas avec l’alphabet `0123456789ABCDEF`. Il écrit exactement deux octets par entrée, y compris les zéros en tête, et la longueur nulle conserve toute la destination. Le caractère de fin éventuel appartient à l’appelant. Le compteur d’index est ramené à 16 bits après chaque octet. Le banc teste des tailles de 0 à 128. Cette entrée possède son prologue et son propre retour et reste absente de l’index automatique. Aucun appel Thumb direct n’a été retrouvé dans l’image décodée.

## Variante de l’estimation

`0x0081778A` relit l’octet de niveau également utilisé par le calcul d’autonomie périodique. Il multiplie le niveau par 5 000, divise par 3 750, multiplie le quotient par 15 et divise par 100. Les deux divisions tronquent le résultat. La routine convertit alors l’entier restant en binary32 et le stocke dans le même champ RAM que l’estimation périodique. Un niveau de 100 donne ainsi 19 pour cette entrée isolée. La fonction de trajet appelée par le rappel périodique utilise une autre formule flottante pour le même champ. L’appelant éventuel de la variante entière reste à confirmer et les comparaisons portent sur son entrée autonome. Celle-ci vient après le retour du tri de demi-mots et dispose de sa propre instruction de retour. [Calcul de trajet](trajet.md#cadence-et-acceptation-des-mesures)

## Deux glyphes dans la vue locale

`0x008138BE` relit un demi-mot de mesure et applique un facteur binary32, égal à 1 ou proche de 0,621 selon le second argument. Après division par 100, le code tronque le quotient et garde son octet bas comme indice du glyphe gauche. L’indice zéro laisse ce glyphe vide. Pour le glyphe droit, le code divise par 10, tronque le quotient, garde son octet bas, puis prend le reste modulo 10. Les deux indicateurs voisins suivent le test initial de l’argument d’échelle, dont le drapeau est conservé jusqu’au branchement. Le banc couvre aussi les indices de glyphe supérieurs à 9 au moyen d’une table synthétique de 256 octets. L’exécution comparée utilise le mode d’arrondi flottant par défaut.

Lorsque l’octet de vue diffère de 4, `0x00813B14` lui attribue cette valeur et efface les 21 indicateurs via `0x00813846`. Le code active ensuite trois indicateurs et copie deux glyphes déjà préparés en RAM. Avec une vue déjà égale à 4, la routine retourne sans modifier les octets. [Relevé REA des deux fonctions d’affichage](preuves-rea-affichage-instantane-ble.json)

Le saut à `0x00813B0A` rejoint le calcul des chiffres de `0x008138BE`. Il reprend l’un des deux octets d’échelle du contexte en fonction de la variante courante. L’autre fonction est appelée à `0x00814166` dans la sélection des vues du tableau de bord. [Relevé REA des appels](preuves-rea-affichage-instantane-ble.json)

## Comparaison hors matériel

| Entrée | Cas concordants |
| --- | ---: |
| `0x00827162` | 2 560 |
| `0x00827220` | 1 296 |
| `0x0081778A` | 256 |
| `0x008138BE` | 11 748 |
| `0x00813B14` | 1 536 |
| **Total** | **17 396** |

Le banc utilise des suites d’octets fictives. Il compare le contenu complet du tampon de destination et vérifie que la source est conservée. L’estimation est comparée bit à bit pour les 256 valeurs du niveau avec contrôle des mots voisins. Pour l’afficheur, le banc compare la vue entière, chaque valeur initiale de l’octet de vue et quatre valeurs de l’argument d’échelle. [Vérificateur](verifier_utilitaires_instantane_ble.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-utilitaires-instantane.c -o "$env:TEMP/pro5-utilitaires-instantane.dll"
python analyse-ble/verifier_utilitaires_instantane_ble.py "$env:TEMP/pro5-utilitaires-instantane.dll"
```
