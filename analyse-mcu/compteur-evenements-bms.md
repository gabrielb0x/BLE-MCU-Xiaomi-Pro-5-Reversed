# Compteur historique d'événements du BMS

Dans la Xiaomi Electric Scooter 5 Pro, l'image BMS `DEPRD5C` du paquet MCU `0007` produit un compteur historique sur 16 bits associé à la détection de sous-tension d'une cellule (CUV). Le BLE en publie la valeur dans la propriété de lecture **4/7**, aux octets 5 et 6 de ses dix octets de métadonnées. Le compteur dispose d'un chemin de mémorisation persistante. [Relevé REA](preuves-rea-compteur-evenements-bms.json)

## Production et historique

Le rappel d'acquisition à `0x0800431C` remplit un octet du bloc d'état du moniteur de cellules. En confrontant la lecture effectuée à cet endroit et le champ interprété par `0x0800B134`, on retrouve le diagnostic CUV de `Safety Status A` du protocole BQ76952 (table 5-2 du manuel technique). Ce résultat est cohérent avec le protocole déjà identifié dans l'image principale. La référence physique du composant reste à confirmer sur carte. [Raccord du moniteur](image-principale.md#périphériques-et-supervision) · [Manuel technique Texas Instruments](https://www.ti.com/lit/ug/sluuby2b/sluuby2b.pdf)

Le fragment `0x0800B16A–0x0800B178` lit le demi-mot de compteur à `0x20000FAA`, lui ajoute une unité et écrit le résultat sur 16 bits. Les branches englobantes distinguent un état actif et un événement déjà enregistré. La boucle de surveillance peut donc passer de nouveau dans cette fonction sans augmenter le compteur à chaque itération. Il s'agit d'une accumulation discrète, avec un tour arithmétique modulo 65 536.

Le stockage historique comporte plusieurs étapes.

- L'initialisation `0x08003DF4` appelle `0x0800F00C`. Ce dernier vérifie la réussite de la lecture et la somme de contrôle d'un enregistrement de sept octets utiles avant de transférer les valeurs validées dans leurs champs en RAM, dont le compteur étudié.
- `0x0800B134` marque le champ pour une prise en compte dans le chemin de sauvegarde. Dans `0x0800F46C`, la valeur RAM est reprise dans l'enregistrement commun aux compteurs et à leur contrôle d'intégrité. L'analyse de l'appelant confirme que la sauvegarde réussie permet d'en retirer la demande en attente.

Ces observations établissent une intention de conservation entre démarrages. La durée entre l'événement et la persistance effective reste à vérifier sur carte.

## Lecture des métadonnées

Le fragment de préparation `0x08015878–0x08015888` de `0x0801537C` copie intégralement le demi-mot en mémoire et place l'octet de poids fort en position 5, puis l'octet de poids faible en position 6. Le transport des dix octets vers la propriété 4/7 est déjà documenté dans [les données de lecture BLE](../analyse-ble/donnees-lecture-5pro.md#décoder-les-dix-octets-de-47).

Pour une valeur 4/7 reçue et décodée en dix octets, le compteur entier se lit ainsi.

```python
compteur = int.from_bytes(metadata[5:7], "big")
```

| Octets 5–6 | Valeur |
| --- | ---: |
| `00 00` | 0 |
| `00 01` | 1 |
| `12 34` | 4 660 |
| `FF FF` | 65 535 |

## Vérification

Le [vérificateur Thumb](verifier_compteur_evenements_bms.py) exécute en mémoire synthétique exclusivement le fragment de projection. Les 65 536 valeurs du demi-mot ont donné les deux octets attendus, sans modification de la source ni des huit autres octets de métadonnées. Le calcul du compteur et la persistance ont été établis par lecture statique.
