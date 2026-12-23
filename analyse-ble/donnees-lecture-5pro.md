# Données consultables par BLE sur la Xiaomi Scooter 5 Pro

L’AppPatch `2.7.0_0015` donne accès à la capacité restante en mAh, à l’état de santé estimé du pack, à un compteur de cycles tronqué et à dix résumés de trajet. Ces données se lisent avec les propriétés de la session Mi habituelle. Les identifiants ci-dessous sont les couples **service/propriété (SIID/PIID)** utilisés par le firmware. L’affichage dans Xiaomi Home reste à vérifier côté application. [Tables de sélection REA](preuves-rea-donnees-lecture-5pro.json) · [Chemin de transport des lectures et des rapports](telemetrie-sortante.md)

## Les 49 lectures de données

Le répartiteur à `0x0081C256` appelle cinq familles de lecteurs. Le décompte de 50 branches inclut une lecture liée à l’appairage en plus des 49 lectures de données ci-dessous. `u8` et `u16` désignent des entiers non signés, `i8` un entier signé et `f32` un flottant. Un `f32` peut transporter un nombre entier déjà multiplié par un facteur dans le cache.

| Service | PIID et valeur retournée |
| --- | --- |
| **1** | 1 `driveMode` (u8), 2 `electricity` (u8), 3 `batSoc` (u16), 4 `batVoltage` (f32), 5 `batCurrent` (f32), 6 `batPower` (f32), 7 `remainMileage` (f32), 8 `fault` (u8), 9 `currentMileage` (f32). |
| **2** | 1 `speed` (f32), 2 `isBodyLock` (bool), 3 `isCruise` (bool), 4 `isTailLight` (bool), 5 `energyRecovery` (u8), 6 `sumMileage` (f32), 7 `driveState` (u8), 8 `driveTime` (f32), 9 `maxSpeed` (f32), 10 `isAsr`, 11 `isSwitchMile`, 12 `isOpenLux`, 13 `isTcs`, 14 `isDownhill`, 15 `isParking` (bool), 16 `LightMode` (u8), 17 `isFindCar`, 18 `isSysOn` (bool). |
| **3** | 1 `batState` (u8), 2 `batTemp` (i8), 3 `bodyTemp` (i8), 4 `lockMove` (bool), 5 `mileageUint` (u8), 7 `tyreKeepDate` (texte), 8 `curCompTime` (texte), 10 `chargeState`, 11 `chargeTimes`, 12 `batSOH` (u8). |
| **4** | Texte pour chaque branche. 1 information de stockage de la batterie, 2 identifiant batterie, 3 version BMS, 4 second identifiant, 5 version BLE, 7 groupe batterie de 10 octets encodé en hexadécimal, 8 groupe de 8 octets encodé de la même façon. |
| **6** | PIID 1 à 5. Chaque lecture renvoie deux entrées de trajet sous forme de texte. |

Le rapport sur changement à `0x0081CD0C` couvre les services 1 et 2 en entier et les propriétés 1–4 et 10–12 du service 3, soit 34 branches. Une demande de lecture distincte est nécessaire pour les métadonnées et les archives dans ce chemin. Le firmware compare l’état courant au dernier état soumis et tient compte du masque d’abonnement. [Relevé des appels de publication](preuves-rea-donnees-lecture-5pro.json)

## Interpréter les mesures batterie

| Lecture | Interprétation et limite observée |
| --- | --- |
| **1/2 · Niveau** | Pourcentage de charge. |
| **1/3 · Capacité restante** | Estimation en mAh, par pas de 10. C’est une mesure distincte du pourcentage et du courant. Le code de trajet réutilise la même grandeur pour son calcul de consommation par distance. |
| **1/4 et 1/5 · Tension et courant** | Les valeurs construites à partir du cache correspondent à des centièmes de volt et d’ampère. Le signe BLE est positif en décharge, négatif en charge. Le courant provient d’une [moyenne glissante sur dix échantillons du BMS](../analyse-mcu/courant-publie-bms.md). |
| **1/6 · Puissance** | Produit de la tension et de la magnitude du courant, en centièmes de watt. Pour retrouver le sens du flux, consulter aussi `batCurrent`. [Calcul et quantification](mesures-electriques.md) |
| **3/2 et 3/3 · Températures** | Deux valeurs signées distinctes. `batTemp` représente la moyenne, le minimum ou le maximum des deux mesures thermiques du BMS, sélectionné en amont. `bodyTemp` provient du premier octet thermique du groupe moteur. [Origine et projection des températures](temperatures-publiees.md) |
| **3/11 · Cycles** | Le BMS cumule la variation absolue de l’estimation de charge. Un total de 200 points de pourcentage représente un cycle équivalent charge plus décharge. Son mot série est sur 16 bits. Le BLE n’en publie que l’octet bas, donc un retour de 255 à 0 est possible. |
| **3/12 · Santé estimée** | Indice entier entre 30 et 100. Le BMS combine un coefficient de capacité et une décote issue des cycles équivalents, selon un poids qui évolue au fil des calculs. [Formule et transport de `batSOH`](../analyse-mcu/sante-batterie-bms.md) |
| **4/7 et 4/8 · Métadonnées brutes** | Chaînes de 20 et 16 caractères hexadécimaux minuscules, dans l’ordre des octets reçus. Le dernier demi-mot de 4/7 (octets 8–9, poids fort d’abord) vaut la référence fixe de 10 000 mAh divisée par dix. La lecture 4/8 contient deux compteurs liés aux températures de la batterie. |

### Décoder les compteurs thermiques de 4/8

Demander **4/8** dans la session Mi ordinaire et décoder les 16 caractères hexadécimaux en huit octets.

| Octets | Interprétation |
| --- | --- |
| 0 à 5 | Années, mois, jours, heures, minutes et secondes, avec une valeur binaire par octet. Le BMS calcule sur des mois de 30 jours et des années de 360 jours. Le compteur dépend du courant et de la température. Certains passages l’incrémentent par blocs pondérés, donc il décrit une durée comptabilisée par le BMS. |
| 6 à 7 | Secondes nominales de charge sous condition thermique, dans l’ordre poids fort d’abord. Ce compteur progresse lorsque le BMS reconnaît la charge, un courant positif et l’un des critères thermiques. La valeur de lecture est plafonnée à 65 000 secondes. |

Par exemple, la réponse fictive `000100020304012c` représente un mois, deux heures, trois minutes et quatre secondes pour le premier compteur, puis **300 secondes** de charge sous condition thermique pour le second. [Compteur pondéré](../analyse-mcu/capacite-publiee-bms.md#durée-pondérée-et-six-premiers-octets) · [Compteur de charge](../analyse-mcu/capacite-publiee-bms.md#durée-de-charge-sous-condition-thermique)

### Décoder les dix octets de 4/7

La propriété **4/7** suit le même principe. Décoder les 20 caractères hexadécimaux en dix octets puis lire les champs suivants, poids fort d’abord.

| Octets | Valeur transmise |
| --- | --- |
| 0 à 2 | Les 24 bits bas de l’énergie cumulée en décharge, en Wh selon la cadence nominale. L’arrondi utilise le total interne en demi-Wh. |
| 3 à 4 | Les 16 bits bas de la quantité cumulée en décharge, en Ah selon la cadence nominale, arrondie à l’entier le plus proche, la moitié vers le haut. |
| 5 à 6 | Compteur historique sur 16 bits des épisodes de sous-tension de cellule détectés par le moniteur BMS, avec un chemin de conservation persistante. [Identification dans la 5 Pro](../analyse-mcu/compteur-evenements-bms.md) |
| 7 | L’octet bas d’un indice de baisse de tension des cellules, borné entre 120 et 10 000, puis divisé par 40. Le résultat peut redescendre quand l’octet bas reboucle. [Origine de l’indice](../analyse-mcu/variation-tension-bms.md) |
| 8 à 9 | La référence de capacité fixe divisée par dix. Ce firmware prépare 1 000 pour une référence de 10 000 mAh. |

La 5 Plus expose les deux premiers cumuls sous des noms distincts. Dans la 5 Pro, les diviseurs d’intégration et la cadence prévue établissent les unités Wh et Ah de leur projection. La précision sur carte et l’interprétation physique de l’indice de baisse de tension restent ouvertes. [Calcul des deux cumuls](../analyse-mcu/consommation-cumulee-bms.md) · [Production des métadonnées dans le BMS](../analyse-mcu/capacite-publiee-bms.md#cumuls-de-décharge-et-les-dix-octets-de-métadonnées) · [Propriétés de la 5 Plus](comparaison-serie-5.md#5-plus-propriétés-supplémentaires-de-batterie)

Le groupe **4/1 à 4/4** force un terminateur après respectivement 6, 18, 4 et 20 octets réservés. En **4/1**, le BMS décompose un demi-mot issu du bloc de paramètres persistants en trois champs de 7, 4 et 5 bits. Les 65 536 valeurs du demi-mot ont été vérifiées sur le rappel Thumb à `0x08007774`. Le BLE formate les trois champs avec `%02d%02d%02d`. Ce découpage est compatible avec une date empaquetée. L’événement auquel elle correspond et l’année de référence restent à identifier. Le code de version BLE en **4/5** vient d’une chaîne composée ailleurs dans l’AppPatch. Pour les mesures de détail comme la tension de chaque cellule, le moteur a un chemin intercartes. Le récepteur série ordinaire de ce BLE écarte les réponses de détail examinées. [Relevés batterie](preuves-rea-lectures-diagnostic-batterie.json) · [Raccord de la capacité](capacite-restante.md) · [Mesures intercartes](../analyse-mcu/diagnostic-cellules-sondes.md)

## Trajets et entretien

- **2/7 `driveState`** est l'indicateur de mouvement mesuré (0 au repos, 2 en mouvement). Il est dérivé de la mesure instantanée du moteur. [Classification et projection BLE](etat-mouvement.md)
- **2/1 `speed`, 2/8 `driveTime`, 1/9 `currentMileage` et 2/9 `maxSpeed`** ont deux rythmes d'actualisation. Les trois premières lectures sont rafraîchies par tranches de distance et excluent les échantillons immobiles dans le calcul du trajet. `maxSpeed` peut diminuer dès un ralentissement. [Comparaison des lectures sur un trajet fictif](rythme-statistiques.md)
- **6/1 à 6/5** donnent les emplacements 0–1, 2–3, 4–5, 6–7 et 8–9. Chaque entrée contient, dans l’ordre, la durée, la distance, la vitesse moyenne et une statistique de vitesse haute. Le cache multiplie chaque valeur par dix avant de l’écrire sur 16 bits. Pour une entrée qui tient dans 16 caractères, `0120002301860240` se lit comme 12 minutes, 2,3 km, 18,6 km/h de moyenne et 24,0 km/h pour la dernière statistique. La durée d’une archive est quantifiée à la minute et le maximum archivé à l’entier. Les fiches n’incluent ni date ni position GPS. [Production et rotation des archives](archives-trajets.md)
- **3/7** combine l’état du rappel pneus, la période configurée et les jours restants. C’est un suivi calendaire. [Format et états du rappel](preferences-locales.md#configurer-le-rappel-dentretien-des-pneus)
- **3/8** expose quatre octets de calendrier en huit caractères. Pour des demi-octets décimaux, on obtient `AAAAMMJJ`. Le firmware met à jour ces octets via le chemin du calendrier applicatif. Par exemple, la routine à `0x00812C1A` initialise les quatre octets à `20 21 08 31` en notation hexadécimale. Le getter ne calcule aucun âge du firmware. Quand le cache contient un demi-octet entre 10 et 15, l’ajout de `0x30` donne un caractère entre `:` et `?`. [Instructions du calendrier et du getter](preuves-rea-donnees-lecture-5pro.json)

Le formateur de trajet demande un **minimum** de quatre caractères par entier. Il écrit la seconde ligne à l’offset fixe 16, même si la première a dépassé 16 caractères. La lecture par blocs de quatre est adaptée aux réponses de 32 caractères dont toutes les valeurs tiennent à cette largeur. En présence d’une valeur hors plage, la première ligne peut être tronquée ou devenir ambiguë. [Comparaison du formateur au Thumb](lecture-cache.md#comparaison-au-thumb)
