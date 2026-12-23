# Fraîcheur des statistiques de trajet accessibles par BLE

Sur la Xiaomi Electric Scooter 5 Pro (AppPatch `2.7.0_0015`), la vitesse moyenne `speed`, la distance `currentMileage` et la durée `driveTime` sont des statistiques rafraîchies au même événement, quand le compteur résiduel franchit 100 mètres, avec report du reste. La mesure nommée `maxSpeed` peut évoluer entre deux de ces actualisations, y compris à la baisse. Une application qui enregistre les quatre valeurs peut donc constater des changements de vitesse avant que les autres mesures de trajet ne changent. [Relevé REA](preuves-rea-rythme-statistiques.json) · [Calcul du trajet](trajet.md)

## Origine et cadence des résultats

| Lecture de la session ordinaire | Origine et mise à jour |
| --- | --- |
| `1/9 currentMileage` | Distance intégrée par groupes de cinq échantillons, projetée quand le compteur résiduel atteint 100 m. La valeur BLE est en centièmes de km. |
| `2/8 driveTime` | Durée accumulée en secondes, copiée lors de la même projection et quantifiée en centièmes d'heure. Les échantillons de vitesse nulle ne font pas avancer ce compteur. |
| `2/1 speed` | Distance intégrée divisée par le temps compté, calculée lors de la même projection et ramenée aux dixièmes de km/h. Le getter retourne un nombre exprimé en centièmes de km/h. |
| `2/9 maxSpeed` | Statistique modifiée directement lors de l'acquisition d'un échantillon de vitesse retenu. Le getter retourne un nombre en centièmes de km/h. |

À `0x00817944–0x00817958`, la comparaison de `maxSpeed` porte sur le flottant courant en km/h et le nouvel échantillon en dixièmes de km/h. Par exemple, avec une valeur mémorisée de 20 km/h et un nouvel échantillon de 5 km/h, le code compare 20 à 50 puis remplace 20 par 5. À `0x00827568`, l'instantané recopie directement cette statistique flottante. Le passage par `0x00826A70` applique le facteur 100 avant le getter.

La moyenne provient d'un autre champ, calculé à `0x00817AB4–0x00817ACE` en utilisant la distance accumulée et les secondes comptées. L'instantané la convertit depuis un demi-mot à `0x00827578`. Le cache applique le facteur 10. Les modèles C existants reconstituent ces calculs. [Pseudo-C du trajet](pseudo-source-ble-trajet.c) · [Pseudo-C des conversions](pseudo-source-ble-telemetrie.c)

## Parcours fictif et valeurs effectivement lues

Le banc part d'une RAM simulée vide et fournit 20 échantillons à 20 km/h, suivis de 80 échantillons à 5 km/h. Lors du premier passage à 5 km/h, il insère 30 occasions d'échantillonnage à vitesse nulle. Chaque occasion correspond à 101 appels du traitement périodique. Les colonnes ci-dessous représentent les valeurs des objets BLE reconverties en unités usuelles.

| Étape du parcours | Distance (km) | Durée (h) | `speed` (km/h) | `maxSpeed` (km/h) |
| --- | ---: | ---: | ---: | ---: |
| État initial | 0,00 | 0,00 | 0,0 | 0,0 |
| Premier échantillon à 20 km/h | 0,00 | 0,00 | 0,0 | 20,0 |
| 19 échantillons à 20 km/h | 0,00 | 0,00 | 0,0 | 20,0 |
| 20 échantillons à 20 km/h | 0,10 | 0,00 | 19,4 | 20,0 |
| Premier échantillon à 5 km/h | 0,10 | 0,00 | 19,4 | 5,0 |
| Après 30 occasions à vitesse nulle | 0,10 | 0,00 | 19,4 | 5,0 |
| Après 79 échantillons à 5 km/h | 0,10 | 0,00 | 19,4 | 5,0 |
| Après 80 échantillons à 5 km/h | 0,20 | 0,02 | 7,3 | 5,0 |

La comparaison avec le même parcours fictif sans les 30 occasions à vitesse nulle donne exactement les mêmes objets aux huit points de lecture. La durée publiée est une mesure quantifiée du temps comptabilisé en déplacement. Pour une moyenne sur le temps écoulé, une application doit disposer de ses propres horodatages. L'interprétation de `maxSpeed` comme record historique est également contredite par le premier ralentissement de ce parcours.

## Comparaison hors matériel

Le banc exécute les routines Thumb d'origine du calcul de trajet, les fragments de projection et les getters. Les deux parcours incluent **16 instantanés** et **64 objets de lecture BLE** concordants. Les stockages et journaux sont simulés. Les valeurs d'entrée constituent des mesures fictives de vitesse après réception, et la cadence effective ainsi que le comportement d'un téléphone connecté restent à mesurer sur carte. [Vérificateur](verifier_rythme_statistiques_ble.py)

```powershell
python analyse-ble/verifier_rythme_statistiques_ble.py
```
