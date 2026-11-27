# BLE 2.7.0_0015 — structure du fichier

Le fichier `xiaomi.scooter.5pro-ble-2.7.0_0015.bin` fait 152 552 octets (SHA-256 `061d34cac06fb31d93ff8f47650cd09d61fa46e7a883b35c23f35cabff1e6df7`). Deux en-têtes possèdent le type de puce 5, attribué à la famille RTL8762C/RTL8752C, avec des identifiants d'image différents. Les correspondances proviennent des valeurs du fichier et de la table Realtek. [Realtek, RTL8762C OTA User Manual, section 3](https://www.realmcu.com/img/ipd/en_638290111802009694.pdf#page=11)

| Offset | ID | Image | Taille déclarée après l'en-tête | Structure observée |
| --- | --- | --- | ---: | --- |
| `0x00000` | `0x2792` | RomPatch | `0x9BF4` | En-tête de `0x400`, données jusqu'à `0x9FF4`, puis 12 octets avant l'image suivante. |
| `0x0A000` | `0x2793` | AppPatch compressé | `0x1B388` | En-tête de transport de `0x60`, puis douze blocs LZMA-Alone et 3 octets `FF`. Fin de fichier à `0x253E8`. |

## AppPatch

REA classe la zone à partir de `0xA000` à haute entropie (`ev_3d4165785e630f71331a57eb744b1e43e7249b2605094288bc43e1c62556e100`). La lecture des préfixes et le décodage de chaque flux établissent qu'elle contient des données LZMA. Chaque bloc commence par un marqueur little-endian u32, une taille décompressée u16 et une taille compressée u16. Le marqueur distingue les onze blocs de `0x4000` octets du dernier bloc de `0x56C` octets. Chaque flux termine exactement à sa longueur déclarée.

| Offset du flux LZMA | Taille compressée | Taille décompressée |
| --- | ---: | ---: |
| `0x0A068` | `0x2B4D` | `0x4000` |
| `0x0CBBD` | `0x2A0A` | `0x4000` |
| `0x0F5CF` | `0x238B` | `0x4000` |
| `0x11962` | `0x1B48` | `0x4000` |
| `0x134B2` | `0x259C` | `0x4000` |
| `0x15A56` | `0x298F` | `0x4000` |
| `0x183ED` | `0x2D59` | `0x4000` |
| `0x1B14E` | `0x2EFF` | `0x4000` |
| `0x1E055` | `0x2C3E` | `0x4000` |
| `0x20C9B` | `0x2978` | `0x4000` |
| `0x2361B` | `0x1B51` | `0x4000` |
| `0x25174` | `0x0271` | `0x056C` |

L'assemblage produit `0x2C56C` octets, soit `0x400` octets d'en-tête d'image puis les `0x2C16C` octets de payload annoncés par cet en-tête. L'identifiant interne est de nouveau `0x2793`. SHA-256 de cette vue décompressée : `95edba0d2d4a46405bfbb1a433b7ad4c1c72fc1787bc76eefe99a727c711bbae`.

Depuis la racine du dossier, la commande suivante extrait la vue destinée à l'analyse statique dans un nouveau fichier local.

```powershell
python analyse-ble/extraire_apppatch.py xiaomi.scooter.5pro-ble-2.7.0_0015.bin apppatch-analyse.bin
```

## Périmètre du format

Le RomPatch contient lui aussi une zone à haute entropie. Les mots little-endian à `0x20`, `0x24` et `0x28` concordent avec la région de fichier `[0x2FC8, 0x5DC8)` (`0x01805FC8 - 0x01803000 = 0x2FC8`, longueur `0x2E00`). Les octets changent brusquement de structure aux deux extrémités. Lors d'une mesure limitée à cette région, REA relève 7,9464 à 7,9569 bits par octet selon le bloc (`ev_5935eeb8293bd48ed112010b1ff791388a1120f36a972d67023e2ce9c66900e3`). La signature LZMA et le découpage validés pour l'AppPatch n'ont pas été retrouvés dans cette zone. Sa nature reste indéterminée.

Le mot précédent à `0x1C` indique la destination d’exécution `0x00203800`, d’après la disposition de l’en-tête décrite par Realtek. Les petits relais Thumb à `0x2DC0`, `0x2DDE`, `0x2E06`, `0x2E88` et `0x2ED8` chargent une cible absolue avec `MOVW`/`MOVT` puis sautent via `BX`. Les cinq cibles pointent dans `[0x00203800, 0x00206600)`. Elles établissent que le code lisible s’attend à y trouver des routines exécutables. La représentation des octets dans le fichier et la transformation qui les rend exécutables restent à établir. [Preuve REA](preuves-validation.json) · [Realtek, RTL8762C SDK User Guide, format de l’en-tête](https://www.realmcu.com/img/ipb/zh_637439807230607275.pdf#page=43)

Sur la plateforme Realtek, l'organisation OTA dépend de la table de partitions et de la configuration du démarrage. Le manuel décrit une configuration à deux banques ainsi qu'une configuration à banque unique avec une zone temporaire. Ce fichier ne fournit aucun en-tête autonome de type `0x2790` ni d'image autonome SecureBoot de type `0x2791` dans son inventaire à deux entrées. Le scénario de retour arrière effectivement configuré reste à établir sur le matériel de cette variante. [Realtek, RTL8762C OTA User Manual, section 4](https://www.realmcu.com/img/ipd/en_638290111802009694.pdf#page=13)
