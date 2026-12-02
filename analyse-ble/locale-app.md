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

Les **3 092 comparaisons** couvrent les registres d’entrée variés, les 256 valeurs possibles du premier octet et les chaînes terminées par zéro. Pour les deux sélecteurs, le banc vérifie aussi l’adresse du littéral et les arguments du comparateur ROM simulé. Le rôle des champs du second descripteur et le contenu du pointeur de classes après l’initialisation sur carte restent à vérifier. [Vérificateur](verifier_locale_ble.py) · [Consommateurs des classes et du mot d’erreur](conversions-texte.md)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-locale.c -o "$env:TEMP/pro5-locale.dll"
python analyse-ble/verifier_locale_ble.py "$env:TEMP/pro5-locale.dll"
```
