# Descripteurs de locale et contexte du runtime BLE

Cinq entrées de l’AppPatch `2.7.0_0015` sélectionnent les descripteurs de locale ou exposent l’adresse de mots de contexte. Les adresses de retour du pseudo-C désignent la mémoire de l’image analysée. [Pseudo-C](pseudo-source-ble-locale.c) · [Relevé REA](preuves-rea-locale-ble.json)

| Entrée | Comportement comparé | Cas concordants |
| --- | --- | ---: |
| `0x008296AC` | Renvoie la base `0x0020AF5C` du bloc de contexte. | 512 |
| `0x00828B78` | Appelle le lecteur de base et ajoute quatre octets. L’emplacement à `0x0020AF60` contient le pointeur utilisé par le classement des caractères. | 512 |
| `0x008296B4` | Renvoie `0x0020AF70`, l’adresse du mot d’erreur des conversions entières. | 512 |
| `0x00834DA0` | Si le nom est absent, vide ou égal à `C`, renvoie `0x00839DE0`. Sinon renvoie zéro. | 778 |
| `0x00834DCC` | Applique le même test et renvoie le second descripteur à `0x00839EF0`. | 778 |

Une locale définit des conventions de traitement des caractères et des nombres. Les deux sélecteurs comparent chaque nom non vide au littéral `C`. Les chaînes `c`, `POSIX` et `C.utf8` sont rejetées dans ce banc. Un pointeur nul ou un premier octet nul évite l’appel au comparateur.

Les **3 092 comparaisons** couvrent les registres d’entrée variés, les 256 valeurs possibles du premier octet et les chaînes terminées par zéro. Pour les deux sélecteurs, le banc vérifie aussi l’adresse du littéral et les arguments du comparateur ROM simulé. [Vérificateur](verifier_locale_ble.py) · [Consommateurs des classes et du mot d’erreur](conversions-texte.md)

## Tables installées au démarrage

Le chemin `0x0080E4C8` appelle `0x0080E4A0` avant d’entrer dans `0x0080FE9E`. L’initialiseur remet le FPSCR à zéro, appelle un autre auxiliaire d’initialisation, puis choisit les deux descripteurs avec un nom nul. Il conserve le premier à son adresse augmentée d’un octet et le second à son adresse initiale.

| Champ RAM du contexte | Adresse installée |
| --- | --- |
| `0x0020AF60` | `0x00839DE1`, début des classes de caractères indexées à partir de zéro. |
| `0x0020AF68` | `0x00839EF0`, descripteur numérique. |

Le premier octet de la table renvoyée par le sélecteur reste juste avant les classes. Voici les classes originales relevées dans l’AppPatch décompressé. Les intervalles sont exprimés en hexadécimal.

| Codes | Classe |
| --- | --- |
| `00–08`, `0E–1F`, `7F` | `0x40` |
| `09–0D` | `0x41` |
| `20` | `0x05` |
| `21–2F`, `3A–40`, `5B–60`, `7B–7E` | `0x02` |
| `30–39` | `0x20` |
| `41–46`, `47–5A` | `0x90`, `0x10` |
| `61–66`, `67–7A` | `0x88`, `0x08` |
| `80–FF` | `0x00` |

Le bit 0, lu par `0x0082A210` et le parseur d’entiers, reconnaît les codes 9 à 13 et 32, soit les espaces ASCII. Dans cette même configuration, l’octet à l’offset `0x101` du pointeur de classes vaut zéro. L’encodeur `0x0082A090` rend 1 et recopie le code de 16 bits pour les 128 valeurs ASCII. Pour les codes de 128 à 65 535, il renvoie `0xFFFFFFFF` et conserve la destination. Ce contrat décrit l’encodeur local du runtime et les descripteurs de la 5 Pro. [Relevé des tables originales et de l’initialisation](preuves-rea-locale-initiale.json)

## Séparateur décimal et rendu des flottants

Le mot situé au début du descripteur numérique vaut 12 et l’octet à son offset 12 vaut `0x2E`, le point ASCII. La branche de rendu `0x00829B48–0x00829B5C` charge ces deux valeurs, transmet le point à la fonction de sortie et incrémente le compteur d’octets du contexte.

L’entrée `0x00829920`, retrouvée entre la conversion de chiffres et la suite du formatage, lit un binary64 depuis l’argument aligné sur huit octets. Elle distingue les formes décimales `f`, exponentielles `e` et générales `g`. Avec la locale installée, les nombres synthétiques 1,25 et −0,5 sont rendus sous forme de `1.250` et `-0.500` lorsque la précision de la forme `f` vaut trois.

Les **128 initialisations** emploient les sélecteurs Thumb et vérifient les deux pointeurs, le FPSCR, les registres préservés et la mémoire adjacente. Le second auxiliaire du démarrage est simulé. Les **256 classifications**, **65 536 conversions de caractères** et **128 émissions du séparateur** utilisent les tables originales. Les **2 910 rendus flottants** comparent le texte, le compteur et la valeur de retour sur les trois formes, cinq précisions et des valeurs dyadiques positives et négatives, y compris les deux zéros signés. Les essais sont réalisés en mémoire sans affichage ou radio. [Vérificateur](verifier_locale_ble.py) · [Désassemblage](preuves-rea-locale-initiale.json)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-locale.c -o "$env:TEMP/pro5-locale.dll"
python analyse-ble/verifier_locale_ble.py "$env:TEMP/pro5-locale.dll"
```
