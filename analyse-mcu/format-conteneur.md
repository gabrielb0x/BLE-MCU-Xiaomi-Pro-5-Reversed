# MCU 0007 — structure du fichier

L'analyse porte sur `xiaomi.scooter.5pro-mcu-0007.bin` (149 504 octets, SHA-256 `ddcd65400c4fbdb45cb4cdbec2e812026d7bc6cb755fd9dd0180800caed5f9b8`). Les intervalles ci-dessous sont exprimés en offsets de fichier, borne de fin exclue. Les adresses d'exécution des deux images sont indépendantes.

| Plage | Taille | Contenu observé |
| --- | ---: | --- |
| `[0x00000, 0x00800)` | `0x800` | Descripteur externe avec les chaînes `0108` et `000700010001`, puis remplissage. |
| `[0x00800, 0x01000)` | `0x800` | Descripteur de l'image principale, identifiant `DEPRD5C`. |
| `[0x01000, 0x19800)` | `0x18800` | Image principale et remplissage. Vecteurs à `0x1000`, cartographiés à `0x08003000`. |
| `[0x19800, 0x19880)` | `0x80` | Descripteur de l'image secondaire, identifiant `SZMC-ES-ZM-0283M`. |
| `[0x19880, 0x24710)` | `0xAE90` | Image secondaire. Table de vecteurs liée à la base `0x00000000`. |
| `[0x24710, 0x24800)` | `0xF0` | Remplissage `0xFF`. Il appartient au bloc externe secondaire. |

## Contrôles reproductibles sur le fichier d'origine

Les longueurs sont cohérentes en big-endian. Le champ `0x00` (u32) vaut `0x24000`, soit la taille des deux blocs après le descripteur de `0x800` octets. Le champ `0x0C` (u32) vaut `0x19000`, soit la taille du bloc principal avec son descripteur. Le champ `0x08` (u16) vaut `0xB000`, soit la taille du bloc secondaire avec son descripteur et son remplissage. Les longueurs des contenus sont `0x18800` à `0x808` (u24) et `0xAE90` à `0x19804` (u32). Le mot à `0x19800` vaut 7, compatible avec le suffixe `0007`.

Les quatre champs u16 suivants concordent avec un CRC-16/XMODEM calculé sur les plages indiquées. Ces résultats établissent les frontières du format et des contrôles d'intégrité. La politique d'acceptation d'une mise à jour doit être établie dans le code chargé de la vérifier.

| Champ stocké, big-endian | Valeur | Plage couverte |
| --- | ---: | --- |
| `0x10` | `0x07BC` | `[0x800, 0x19800)` |
| `0x0A` | `0x7487` | `[0x19800, 0x24800)` |
| `0x80B` | `0xB9FE` | `[0x1000, 0x19800)` |
| `0x19830` | `0x3426` | `[0x19880, 0x24710)` |

La cartographie de l'image principale est corroborée par deux cibles de la table. Le vecteur reset `0x0800315D` cible le code Thumb à l'offset `0x115C`, et le gestionnaire par défaut `0x08003177` cible une boucle infinie à l'offset `0x1176`. Le vecteur reset de l'image secondaire `0x000000D5` cible les instructions Thumb à `0x19954`. Ces correspondances séparent les images sans attribuer d'adresse d'exécution au descripteur externe du fichier.

REA a mesuré l'entropie sur l'intégralité du fichier dans `ev_a2ab4056e9dccd7b0fa05bd4333cf5aed20a38d3cc3966c664ad3fb6019ac178`. Les offsets, longueurs, vecteurs et CRC ci-dessus ont été vérifiés indépendamment par lecture des octets.
