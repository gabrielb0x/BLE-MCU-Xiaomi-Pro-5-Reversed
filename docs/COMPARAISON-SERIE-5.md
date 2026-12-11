# Comparaison des firmwares Xiaomi Scooter série 5

La 5 (`0005`), la 5 Pro et la 5 Max partagent exactement le même firmware BMS. Les quatre modèles, 5 Plus comprise, partagent exactement le même RomPatch BLE. Les quatre AppPatch et les quatre images moteur sont distincts. La 5 Plus étudiée utilise aussi une autre organisation du paquet MCU et une autre cartographie de propriétés BLE. [Empreintes et limites de chaque image](empreintes-serie-5.json) · [Comparaison du code BLE](../analyse-ble/comparaison-serie-5.md) · [Comparaison du code MCU](../analyse-mcu/comparaison-serie-5.md)

## Les fichiers fournis

| Modèle dans les noms de fichier | Version BLE | Taille BLE | Version MCU | Taille MCU |
| --- | --- | ---: | --- | ---: |
| 5 (`0005`) | `2.7.0_0015` | 152 056 o | `0015` | 141 312 o |
| 5 Pro | `2.7.0_0015` | 152 552 o | `0007` | 149 504 o |
| 5 Max | `2.7.0_0015` | 152 476 o | `0016` | 147 456 o |
| 5 Plus | `2.7.0_0039` | 149 656 o | `0035` | 125 371 o |

Une version BLE identique dans le nom du fichier peut masquer un AppPatch compilé différemment. Comme la 5 Plus représente aussi une autre révision BLE dans ce lot, les différences relevées n’isolent pas la part du modèle et celle de la version.

## BLE

Le RomPatch correspond à la plage `[0x00000, 0x0A000)` sur les quatre fichiers. L’identité octet par octet inclut l’en-tête et le remplissage avant l’AppPatch. Son SHA-256 est `e25284f904f5a620caf77065d1a33464ed7d5ca05ed535dae0ce22b6de670bf5`.

L’AppPatch commence à `0x0A000` dans les quatre fichiers. Les blocs LZMA-Alone commencent à `0x0A060`. Le script vérifie la fin de chaque flux, la longueur annoncée par son bloc et la longueur déclarée dans l’en-tête décompressé. Les tailles décompressées comprennent cet en-tête de `0x400` octets.

| Modèle | Blocs | Taille décompressée | Remplissage final |
| --- | ---: | ---: | ---: |
| 5 | 12 | 181 068 o | 2 octets `FF` |
| 5 Pro | 12 | 181 612 o | 3 octets `FF` |
| 5 Max | 12 | 181 540 o | 2 octets `FF` |
| 5 Plus | 11 | 171 464 o | 2 octets `FF` |

Les écarts de taille mesurent la différence de représentation. Les comparaisons de fonctions et de propriétés dans le rapport BLE établissent les effets applicatifs. [Comparaison du code BLE](../analyse-ble/comparaison-serie-5.md)

## MCU

Sur la 5, la 5 Pro et la 5 Max, l’en-tête externe annonce un bloc principal de `0x19000` octets. La plage complète `[0x00800, 0x19800)`, en-tête `DEPRD5C` compris, est identique octet par octet. La table de vecteurs BMS commence au même offset fichier (`0x01000`) et le vecteur de reset vaut `0x0800315D`. Les variantes de pack ou d’étalonnage au montage ne peuvent pas être déduites de cette identité binaire.

| Modèle | Offset des vecteurs BMS | Offset des vecteurs moteur | Taille de l’image moteur | Reset moteur | Identifiant du bloc moteur |
| --- | ---: | ---: | ---: | ---: | --- |
| 5 | `0x01000` | `0x19818` | `0x89F8` | `0x00002985` | `LKS32MC071CBT8FF` |
| 5 Pro | `0x01000` | `0x19880` | `0xAE90` | `0x000000D5` | `SZMC-ES-ZM-0283M` |
| 5 Max | `0x01000` | `0x19818` | `0xA004` | `0x00002985` | `LKS32MC071CBT8FF` |
| 5 Plus | `0x08D00` | `0x00100` | `0x8C00` | `0x000000D5` | `SZMC-ES-02664-LQ` |

Les images de la 5 et de la 5 Max ont toutes deux un en-tête moteur de `0x18` octets et des tailles little-endian. La 5 Pro emploie un en-tête de `0x80` et une taille big-endian. Le CRC-16/XMODEM du bloc moteur complet correspond au champ externe big-endian à `0x0A` sur les trois fichiers (respectivement `2996`, `7487`, `C01F`). L’identifiant et le vecteur de reset communs à la 5 et la 5 Max coexistent avec deux binaires distincts.

Le conteneur 5 Plus commence par les descripteurs `EU1` et `BU1`. Leurs longueurs big-endian à `0x0D` et `0x1B` délimitent deux plages contiguës, dans l’ordre moteur puis BMS.

| Bloc 5 Plus | Plage en offsets fichier | CRC-16/XMODEM |
| --- | --- | --- |
| Moteur, en-tête local compris | `[0x00080, 0x08D00)` | `D51A`, stocké little-endian à `0x11` |
| BMS, dès ses vecteurs | `[0x08D00, 0x1E480)` | `4D44`, stocké little-endian à `0x1F` |
| Pied de conteneur | `[0x1E480, 0x1E9BB)` | 1 339 octets hors des deux plages |

Le BMS 5 Plus conserve le vecteur de reset `0x0800315D` mais change le pointeur de pile initial et plusieurs autres vecteurs. Le code confirme des différences de représentation des mesures malgré certaines formules et tables communes. [Comparaison du code MCU](../analyse-mcu/comparaison-serie-5.md)

## Reproduire les mesures

Depuis la racine contenant les huit fichiers binaires, le script recalcule les tailles, les empreintes, les premiers vecteurs et les CRC. Il émet le résultat JSON sur la sortie standard et utilise uniquement la bibliothèque standard de Python.

```text
python tools/comparer_conteneurs_serie5.py
```

[Script de comparaison](../tools/comparer_conteneurs_serie5.py) · [Empreintes des huit fichiers et des images extraites](empreintes-serie-5.json)
