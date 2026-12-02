# Tables de rappels en RAM du RomPatch 1

Six entrées du premier RomPatch BLE `2.7.0_0015` installent des mots d’adresse dans la RAM. Les relevés REA se fondent sur les premiers `0x2FC8` octets du fichier BLE. Chaque valeur écrite conserve le bit bas à 1, qui désigne l’état Thumb. [Pseudo-C](pseudo-source-rompatch-tables-rappels.c) · [Premiers relevés REA](preuves-rea-rompatch-tables-rappels.json)

| Entrée | Écritures observées |
| --- | --- |
| `0x00001862` | Écrit `0x002041A5` dans `0x00201100`. |
| `0x00001D22` | Écrit `0x00203899` dans `0x002012C4`. |
| `0x00001A60` | Écrit 29 pointeurs dans les deux chemins. Si le bit 2 de l’octet à `0x0020674C` vaut 1, écrit aussi `0x0020527D` dans deux mots RAM entre les deux groupes. Si ce bit vaut 0, ces deux mots conservent leur valeur d’entrée. |
| `0x00001FB8` | Écrit onze pointeurs. Sept visent le premier RomPatch et quatre visent la seconde plage lisible. |
| `0x000024CE` | Écrit quatre pointeurs vers le premier RomPatch, à quatre emplacements voisins en RAM. |
| `0x00001816` | Écrit six pointeurs Thumb vers la plage intermédiaire, dont trois dans un même bloc RAM. |

`0x00001FB8` installe notamment les rappels `0x00001E74`, `0x00001F10` et `0x00001F4A`, déjà comparés pour les deux copies d’octet et l’assemblage des demi-mots. La même routine installe aussi le pointeur vers `0x0021BB64`, qui arrondit un calcul pondéré. `0x00001A60` installe le rappel `0x0000196E` qui traite le compteur impair. Ces affectations établissent le lien entre les emplacements RAM et le code. Le moment où le reste du système lit ces emplacements et les corps des cibles situées dans les zones opaques restent à déterminer. [Rappels du premier bloc](rompatch-rappels.md) · [Calcul pondéré du second bloc](rompatch-ordonnancement.md#deux-fonctions-numériques)

## Vérification

Les **1 536 cas** couvrent les 256 valeurs de l’octet d’options sur les six entrées, avec des mots de RAM et des arguments initiaux variables. Le vérificateur compare l’ordre, la destination et la valeur de chaque écriture, la seule lecture RAM conditionnante et l’état final des 64 Kio de RAM simulée. Les six routines s’exécutent jusqu’au retour dans le Thumb d’origine.

Les entrées `0x00001814`, `0x00001860` et `0x00001D20` exécutent chacune une seule instruction de retour. Les **768 comparaisons** supplémentaires vérifient la conservation des arguments et l’absence d’accès à la RAM. [Vérificateur](verifier_rompatch_tables_rappels.py) · [Relevé complémentaire REA](preuves-rea-rompatch-rappels-complement.json)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-rompatch-tables-rappels.c -o "$env:TEMP/pro5-rom-tables-rappels.dll"
python analyse-ble/verifier_rompatch_tables_rappels.py "$env:TEMP/pro5-rom-tables-rappels.dll"
```
