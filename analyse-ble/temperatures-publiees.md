# Température batterie publiée sur le BLE

La lecture `batTemp` (`3/2`) de la Xiaomi Electric Scooter 5 Pro restitue **une statistique de deux mesures thermiques dans le BMS**. La valeur peut représenter leur moyenne, leur minimum ou leur maximum selon l’état interne du BMS. Le BLE conserve le résultat choisi par le BMS et le retourne comme entier signé, avec une résolution d’un degré Celsius.

## Des deux mesures à un résumé

Le BMS combine une mesure thermique reçue de son circuit de mesure et une mesure thermique acquise par sa première voie ADC. Les deux valeurs sont déjà quantifiées en degrés entiers. `0x080070B0` calcule leur moyenne entière, les extrêmes, puis l’indice de la première occurrence de chacun des extrêmes. `0x0801293C` publie ces cinq octets. L'emplacement physique des sondes reste à établir. [Production des mesures](../analyse-mcu/revue-fonctions-principales.md#télémétrie-et-publication-des-mesures)

La branche de télémétrie dans `0x0801537C` lit un des trois premiers champs de ce résumé. Les trois chemins rejoignent la même conversion de la valeur signée vers un octet en signe et magnitude. Le MCU moteur reprend cet octet dans le bloc périodique batterie et le BLE restitue la valeur signée. Le choix de la statistique a donc déjà eu lieu avant l'arrivée des données au BLE.

Exemples pour une paire de températures synthétiques, en °C.

| Première mesure | Seconde mesure | Moyenne (`(a+b)/2` tronqué vers zéro) | Minimum | Maximum |
| ---: | ---: | ---: | ---: | ---: |
| 23 | 28 | 25 | 23 | 28 |
| −2 | −1 | −1 | −2 | −1 |
| −3 | 2 | 0 | −3 | 2 |
| 30 | 30 | 30 | 30 | 30 |

Une lecture de `batTemp` indique la statistique thermique publiée à cet instant. À elle seule, elle ne permet pas de retrouver les températures individuelles ni de connaître l’écart entre les deux sondes.

## Projection vers le BLE

| Image et fonction | Opération de télémétrie observée |
| --- | --- |
| BMS `0x080070B0` | Calcule les cinq champs thermiques à partir de la paire signée. |
| BMS `0x0801293C` | Copie le résumé calculé vers le bloc de mesures publié. |
| BMS `0x0801537C` | Sélectionne la statistique et l’encode en signe et magnitude sur un octet. |
| MCU moteur `0x5160`, `0x7978` | Copie sans conversion l'octet thermique entre les deux liaisons intercartes. |
| AppPatch `0x00812320`, `0x00827242` | Sépare d'abord le signe et la magnitude, puis reconstitue un entier signé dans l'instantané. |
| AppPatch `0x008268AC`, `0x0081BAC4` | Copie l’octet signé dans le cache de télémétrie et construit l’objet de lecture signé de type `0x81`. |

La lecture `bodyTemp` (`3/3`) suit, quant à elle, la première chaîne thermistance du moteur. Elle conserve une mesure distincte de `batTemp`. [Télémétrie du MCU moteur](../analyse-mcu/telemetrie-moteur.md#bloc-moteur)

## Comparaison au Thumb

Le [banc de comparaison](verifier_temperatures_publiees_ble.py) produit 256 paires de mesures synthétiques entre −20 et 60 °C, calcule le modèle du résumé en Python puis exécute les instructions Thumb du BMS. Pour chaque paire, les trois branches isolées de lecture de la statistique alimentent successivement le relais moteur, la réception du BLE, l'instantané, le cache et son lecteur typé. Les **768 projections** concordent, y compris les résultats négatifs et la troncature de la moyenne vers zéro. Le banc fonctionne en RAM simulée. La précision des sondes et la dynamique de la sélection en fonctionnement restent à mesurer sur la carte.

[Relevés REA des calculs et projections](preuves-rea-temperatures-publiees.json) · [Inventaire des lectures BLE](donnees-lecture-5pro.md)
