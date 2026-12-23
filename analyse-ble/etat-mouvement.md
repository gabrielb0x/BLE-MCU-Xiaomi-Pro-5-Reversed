# État de mouvement lu par BLE

Dans l'AppPatch `2.7.0_0015` de la Xiaomi Electric Scooter 5 Pro, la propriété `driveState` fournit un indicateur simple dérivé de la mesure instantanée du moteur. Elle complète les statistiques de trajet, dont la propriété `speed` peut rester à la dernière moyenne calculée pendant un arrêt. [Rythme d'actualisation des statistiques](rythme-statistiques.md)

## Signification de la valeur

Le calcul dans `0x00827242` lit la mesure de vitesse instantanée, en dixièmes de km/h, stockée dans la zone des mesures du moteur. `0x00827590–0x008275A8` classe cette mesure et recopie le résultat dans l'instantané. Les deux valeurs sont initialisées dans cette routine à `0x00827342` et `0x0082749A`.

| Vitesse instantanée | `driveState` |
| --- | ---: |
| 0 à 0,3 km/h | 0 |
| À partir de 0,4 km/h | 2 |

Le classement décrit le mouvement mesuré. Il permet d'annoter une série de télémétrie avec les arrêts, même lorsque la moyenne publiée du trajet reste non nulle. Il peut aussi signaler un mouvement alors que la première moyenne du trajet est encore nulle.

Le fragment `0x00826A2E–0x00826A36` recopie le classement dans le cache. Le lecteur du service 2, propriété 7, construit un objet entier non signé de 8 bits depuis cet octet. La copie a les mêmes valeurs 0 et 2 que l'instantané.

## Vérification

Le [pseudo-source C](pseudo-source-ble-telemetrie.c) et le [vérificateur](verifier_etat_mouvement_ble.py) ont été comparés sur 401 valeurs de vitesse instantanée, de 0 à 40 km/h par pas de 0,1. Les 802 objets de lecture synthétiques obtenus concordent, y compris les paires dans lesquelles la mesure instantanée indique un mouvement alors que la vitesse du trajet est nulle, et inversement. Le classificateur et les projections ont été exécutés par tranches Thumb, avec allocation et journal simulés pour les objets de réponse. Les essais ne font appel ni à une liaison radio ni au moteur physique.

[Relevé des instructions REA](preuves-rea-etat-mouvement.json)
