# Sauvegardes de contexte et rappels du RomPatch 2

Six entrées du second RomPatch BLE `2.7.0_0015` ont le même déroulement. Chacune enregistre `r4`, `r5` et l’adresse de retour dans trois mots consécutifs d’une zone distincte. Elle lit ensuite l’emplacement correspondant dans une table de rappels en RAM. Un pointeur nul saute l’appel. Sinon, le rappel reçoit les quatre registres d’arguments conservés. [Pseudo-C](pseudo-source-rompatch-relais-contextes.c) · [Relevés REA](preuves-rea-rompatch-relais-contextes.json)

| Entrée | Sauvegarde de trois mots | Emplacement du pointeur de rappel |
| --- | --- | --- |
| `0x0021800C` | `0x20201F20` | `0x00206970` |
| `0x00218038` | `0x20201F30` | `0x00206974` |
| `0x00218064` | `0x20201F40` | `0x00206978` |
| `0x00218090` | `0x20201F50` | `0x0020697C` |
| `0x002180BC` | `0x20201F60` | `0x00206980` |
| `0x002180E8` | `0x20201F70` | `0x00206984` |

Au retour, `r2` reçoit la base de sauvegarde et `r3` reçoit le mot de retour relu en RAM. Les deux mots précédents rechargent `r4` et `r5`. Le retour s’effectue par `bx r3`. Les mots `r0` et `r1` reprennent ce que le rappel laisse dans ces registres. Avec un pointeur nul, ce sont les arguments initiaux. Les quatre octets entre deux sauvegardes restent intacts.

Les **3 072 comparaisons** couvrent le rappel absent et présent, les écritures dans leur ordre, les registres après retour et le contenu des 96 octets de la zone. Le rappel synthétique peut modifier les deux premiers mots de sauvegarde pour vérifier qu’ils sont relus. Les destinations réelles des six rappels et les conditions dans lesquelles leurs appelants entrent dans ces relais restent à établir. [Vérificateur](verifier_rompatch_relais_contextes.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-rompatch-relais-contextes.c -o "$env:TEMP/pro5-rom-relais-contextes.dll"
python analyse-ble/verifier_rompatch_relais_contextes.py "$env:TEMP/pro5-rom-relais-contextes.dll"
```
