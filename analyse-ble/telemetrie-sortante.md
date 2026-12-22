# Sorties du BLE 2.7.0_0015

L’AppPatch contient **50 branches de lecture de propriétés et 34 branches de publication spontanée**. Le téléphone reçoit aussi la publicité MiBeacon et des réponses de service. Le tableau de bord possède son propre pilote GPIO. Les mesures moteur et batterie arrivent par liaison série et sont converties en plusieurs étapes avant d’être exposées au téléphone. Les adresses de cette page appartiennent à l’AppPatch décompressé. Son SHA-256 est `95edba0d2d4a46405bfbb1a433b7ad4c1c72fc1787bc76eefe99a727c711bbae`.

## De la mesure au téléphone

| Étape | Routine | Effet observé |
| --- | --- | --- |
| Réception du MCU | `0x00812476` | Traite plusieurs familles série. Les deux familles de télémétrie ordinaires renseignent des zones distinctes pour les mesures moteur et batterie. |
| Correction locale | `0x00812458` | Ajoute 5 dixièmes de km/h à la mesure lorsque celle-ci atteint 50 unités et reste sous le seuil de la variante. |
| Statistiques de trajet | `0x00817898` | Estime l’autonomie, échantillonne la vitesse, intègre la distance, cumule la durée et calcule une vitesse à partir de la distance et du temps. |
| Instantané | `0x00827242` | Copie et convertit les mesures, les états, les valeurs de trajet et les données descriptives. Renvoie une erreur d’occupation quand l’indicateur de verrou de la copie est déjà posé. |
| Cache applicatif | `0x008268AC` | Suffit à alimenter les lectures et les rapports sans nouveau dialogue série pour chaque propriété. Les valeurs numériques sont mises à l’échelle et certains réglages en attente gardent leur valeur locale jusqu’à mise à jour. |
| Lecture | `0x0081C256` | Aiguille vers cinq familles. Chaque getter lit le cache et construit un objet typé. |
| Publication | `0x0081CD0C` | Consulte le masque d’abonnement et compare le cache courant au dernier état soumis. Soumet les valeurs retenues une par une. |
| Envoi radio | `0x0081DCD0`, `0x0082BEE4`, `0x00831878`, `0x0082DCD0` | Construit une valeur de rapport, prépare sa protection de session, la met en file puis la transmet entière ou par fragments. |

Le descripteur courant chargé par les getters pointe vers `0x0020AAA8`. Le constructeur du cache part de `0x0020AA88` et avance de `0x20`. Cette différence explique les offsets différents entre le pseudo-C du constructeur et les lecteurs. Par exemple, `cache+0x10` correspond bien à `speed` et `cache+0x30` à `maxSpeed`. [Relevés REA des lectures, du cache et des trajets](preuves-rea-telemetrie-app.json) · [Émission du MCU moteur](../analyse-mcu/telemetrie-moteur.md)

Le calcul de trajet dispose de sa propre cadence d’échantillonnage. Il intègre les mesures par lots, évalue le ratio de capacité consommée par distance et construit la vue des dix trajets. Le comportement du calcul principal et des sept autres fonctions a été comparé au Thumb. [Cadence, intégration et historique des trajets](trajet.md)

## Inventaire des lectures et publications applicatives

Le décompte part des tables Thumb `TBB` des getters. Les 50 branches comprennent les cinq pages de trajet et les réponses de métadonnées. Une branche de lecture seule peut être disponible uniquement dans le contexte qui la produit. Les libellés proviennent des journaux et du rapprochement entre les tables de lecture, de publication et d’abonnement.

| Getters | Branches | Propriétés lues et publiables |
| --- | ---: | --- |
| `0x0081B7C8` | 9 | `driveMode`, `electricity`, `batSoc`, `batVoltage`, `batCurrent`, `batPower`, `remainMileage`, `fault`, `currentMileage` |
| `0x0081B8C8` | 18 | `speed`, `isBodyLock`, `isCruise`, `isTailLight`, `energyRecovery`, `sumMileage`, `driveState`, `driveTime`, `maxSpeed`, `isAsr`, `isSwitchMile`, `isOpenLux`, `isTcs`, `isDownhill`, `isParking`, `LightMode`, `isFindCar`, `isSysOn` |
| `0x0081BAC4` | 11 | `batState`, `batTemp`, `bodyTemp`, `lockMove`, `chargeState`, `chargeTimes`, `batSOH`. Les quatre lectures supplémentaires figurent ci-dessous. |
| `0x0081BF86` | 7 | Groupe de lecture seule. |
| `0x0081C084` | 5 | Pages de trajet en lecture seule. |

| Getters | Branches de lecture seule | Contenu |
| --- | ---: | --- |
| `0x0081BAC4` | 4 | `mileageUint`, `tyreKeepDate`, `curCompTime` et une branche liée à l’appariage. |
| `0x0081BF86` | 7 | `batProConStorage`, texte d’identité de la batterie journalisé `batSerNumberList`, texte de version `bmsFirmVerList`, second texte d’identification du véhicule, version BLE composée, deux vues hexadécimales de métadonnées de 10 et 8 octets. Le nom de journal `batSerNumberList` est réutilisé. |
| `0x0081C084` | 5 | `driveRecordList1` à `driveRecordList5`, deux entrées par page. |

| Type construit | Champs applicatifs |
| --- | --- |
| Flottant 32 bits | `batVoltage`, `batCurrent`, `batPower`, `remainMileage`, `currentMileage`, `speed`, `sumMileage`, `driveTime`, `maxSpeed` |
| Entier non signé 16 bits | `batSoc` |
| Entier non signé 8 bits | `driveMode`, `electricity`, `fault`, `energyRecovery`, `driveState`, `LightMode`, `batState`, `mileageUint`, `chargeState`, `chargeTimes`, `batSOH` |
| Entier signé 8 bits | `batTemp`, `bodyTemp` |
| Booléen | `isBodyLock`, `isCruise`, `isTailLight`, `isAsr`, `isSwitchMile`, `isOpenLux`, `isTcs`, `isDownhill`, `isParking`, `isFindCar`, `isSysOn`, `lockMove` |
| Texte | `tyreKeepDate`, `curCompTime`, une réponse liée à l’appariage, sept réponses de métadonnées et cinq pages d’historique |

Les cinq lecteurs du cache et huit constructeurs d’objets ont été comparés au Thumb sur les branches de télémétrie. Les essais suivent le type, les octets de représentation et les effets en RAM. Ils couvrent les valeurs scalaires, les pages de trajet, deux dates et les représentations textuelles des métadonnées. [Lecture et structure des objets du cache](lecture-cache.md)

### Conditions de publication

- `0x00817F08` poste l’événement consommé par `0x00817F28`, retrouvé dans la table du répartiteur. Ce rappel lance la vérification si l’identifiant de connexion applicative lu vaut zéro. Sinon il efface le drapeau d’armement et arrête le temporisateur. Le premier SET du chemin examiné, lorsque le drapeau est libre, arme cette vérification à 600 ms. Le journal de création qui mentionne 300 ms et le rappel de transport GATT à 20 ms appartiennent à des étapes distinctes.
- Pour 33 propriétés, la publication exige un abonnement actif et soit un changement de valeur, soit l’absence de première soumission. La valeur de comparaison est mise à jour après l’appel d’émission. Le code vérifié ne conditionne pas cette mise à jour à un acquittement du téléphone.
- Le défaut `fault` possède son propre drapeau de renvoi. Il part si la valeur change ou si le drapeau est posé, sous réserve de l’abonnement. Le premier GET après remise à zéro de l’état auxiliaire peut poser le drapeau. La branche de publication l’efface.
- `0x0081AD08` définit les abonnements. Les messages `app set speed com` et `app set maxSpeed com` désignent ces abonnements. Ils modifient le masque de rapports.
- La construction des valeurs distingue notamment booléens, entiers non signés de 8 et 16 bits, entiers signés de 8 bits, flottants 32 bits et textes. Un type sur le fil ne suffit pas à nommer l’unité physique. Les champs d’état peuvent être renvoyés depuis le cache pendant qu’un réglage attend sa propagation.

[Relevés REA du dispatcher, des conditions et de l’exception `fault`](preuves-rea-telemetrie-app.json)

Le champ `fault` combine dans `0x00814FE8` les états locaux du BLE et les états reçus du moteur et de la batterie. Le même octet sert à l’afficheur, avec un rendu qui dépend du code. [Origine et rendu des défauts](diagnostics.md)

### Les deux blocs de métadonnées batterie

Le MCU moteur relaie les deux blocs reçus côté batterie dans `0x5160`. Les copies observées préservent les octets. Côté BLE, les branches à `0x00811EA4` et `0x00811E6C` mettent à jour les blocs de 10 et 8 octets. `0x00827242` en recopie les 18 octets contigus dans l’instantané. Les deux lectures de `0x0081BF86` fournissent des chaînes de 20 et 16 caractères hexadécimaux minuscules, terminées par un NUL. Le formateur est partagé à `0x0081BA80`. Il laisse la destination intacte pour une longueur nulle. Le dernier demi-mot du bloc de 10 octets vient d’une référence fixe du BMS divisée par dix. Le bloc de 8 octets contient deux compteurs thermiques, dont la durée de charge sous condition thermique dans son dernier demi-mot. [Relevés REA du relais et du formateur](preuves-rea-metadonnees-batterie.json) · [Détail du décodage de 4/8](donnees-lecture-5pro.md#décoder-les-compteurs-thermiques-de-48)

## Origine et conversion des mesures

| Donnée | Provenance vérifiée dans ces binaires |
| --- | --- |
| Vitesse utilisée par le BLE | Le moteur filtre et convertit la vitesse en dixièmes. Le BLE reçoit cette mesure, peut lui appliquer la correction régionale de 0,5 km/h, puis l’utilise pour le trajet et le tableau de bord. |
| `speed` | Vitesse calculée à partir d’une distance et d’un temps sur le trajet. Le demi-mot calculé à partir du rapport distance/temps est repris dans l’instantané, puis multiplié par 10 dans le cache. La propriété peut donc différer de la mesure instantanée de la roue. |
| `maxSpeed` | Statistique tirée des échantillons de vitesse du trajet. La routine compare le nouvel échantillon brut au champ mémorisé et le divise par 10 avant l’écriture. Cette comparaison mélange deux représentations dans le chemin relevé. La valeur est multipliée par 100 au passage dans le cache. |
| `remainMileage` | Estimation locale `(niveau × 60 / 100) + 0,5` en km. Ce calcul est fait avant le contrôle d’activité du trajet. Le cache applique ensuite son facteur 100. [Vérification jusqu’à la propriété BLE](projection-trajet.md#estimation-de-lautonomie) |
| `currentMileage`, `sumMileage` | Distance du trajet et valeur cumulée. Le cache applique un facteur 100. Le calcul réintègre la valeur de départ conservée avant le trajet pour le cumul. |
| `driveTime` | Durée publiée en centièmes d’heure. Le calcul intermédiaire multiplie les secondes deux fois par `0,0167` en binary64, soit un écart de +0,4004 % avant la conversion en binary32 et la projection du cache. [Calcul de la durée](projection-trajet.md#durée-de-conduite-et-distance-courante) |
| `electricity`, `batSoc` | `electricity` est le niveau de charge en pourcentage. `batSoc` est l’estimation de capacité restante en mAh, publiée par pas de 10 à partir d’un demi-mot distinct. [Raccord BMS → moteur → BLE](capacite-restante.md) |
| `batVoltage` | Tension brute du groupe batterie multipliée par `0,001`, puis conversion en centièmes dans le cache. |
| `batCurrent` | Magnitude issue du groupe batterie multipliée par `0,01`. La convention BLE donne un signe positif en décharge et négatif en charge. Le cache conserve des centièmes. Le BMS calcule la mesure à partir d’une [moyenne glissante sur dix échantillons](../analyse-mcu/courant-publie-bms.md). |
| `batPower` | Produit calculé par le BLE à partir de la tension et de la magnitude du courant. La puissance reste positive dans les deux sens. [Calcul, signe et quantification](mesures-electriques.md) |
| `batTemp`, `bodyTemp` | Deux températures signées reconstruites séparément. La première vient du groupe batterie et la seconde du premier octet thermique du groupe moteur. Certains journaux GET affichent le même libellé pour les deux. Le second octet thermique du moteur reste brut dans le chemin étudié. |
| `chargeTimes` | Le chemin applicatif retient un octet à partir d’une source plus large. L’étiquette de propriété ne donne donc pas la largeur de transport du BMS. |
| États et témoins | Le récepteur série décompose des groupes de bits moteur et batterie. Plusieurs sont repris dans l’instantané. Les propriétés applicatives éclairage, mode, freinage régénératif, application de verrou, recherche, unités et antipatinage mélangent état de commande local et données republiées. |

Les facteurs ci-dessus décrivent les écritures firmware et les valeurs construites par le getter. L’interprétation de l’interface mobile reste hors des deux binaires. [Relevés REA des conversions et du cache](preuves-rea-telemetrie-app.json) · [Calculs en C](pseudo-source-ble-telemetrie.c)

### Historique des trajets

`0x008188F4` sauvegarde le trajet. `0x00818936` recharge les entrées, `0x00818F54` fournit le trajet courant et `0x0081887A` alimente les entrées depuis la relecture. Les branches convergent vers le même tableau de dix éléments. `0x00827242` recopie la sélection dans l’instantané. `0x008268AC` multiplie chaque scalaire par 10 et conserve le demi-mot de la conversion entière. Le getter formate ensuite deux entrées par page et quatre champs décimaux par entrée, avec une largeur **minimale** de quatre caractères par champ.

| Ordre | Champ |
| ---: | --- |
| 1 | Durée en minutes entières au niveau de la source du tableau. |
| 2 | Distance accumulée, reconstruite depuis la partie entière et les dixièmes. |
| 3 | Vitesse moyenne, calculée à partir de la distance et du temps. |
| 4 | Statistique de vitesse tirée des échantillons, quantifiée en entier par le chemin de sauvegarde. |

Ces quatre champs ne contiennent ni horodatage ni coordonnées GPS dans le format retrouvé. Les pages de trajet ne figurent pas dans les 34 branches de rapport. [Chemin de relecture et de projection REA](preuves-rea-telemetrie-app.json)

## Publicité, caractéristiques et file de notifications

| Sortie | Données et conditions statiques |
| --- | --- |
| Publicité radio et réponse au scan | `0x0082B1B4` construit le nom local, limité à 29 octets. `0x0082CED4` construit notamment les flags AD et les données de service MiBeacon `FE95`, avec l’identité radio en entrée. Le nom est placé dans l’annonce ou dans la réponse au scan selon l’espace disponible. Les deux buffers sont bornés à 31 octets. Les valeurs initiales de configuration désignent `xiaomi.scooter.5pro` et le PID `0x50D3`. |
| Objets MiBeacon | La bibliothèque contient deux files de huit objets, un constructeur et une cadence de rafraîchissement. Aucun producteur direct de mesure de trottinette n’a été rattaché à ces files dans l’AppPatch examiné. Le chemin d’annonce normale trouvé ne contient pas de vitesse ni niveau batterie. |
| Version GATT | Le service principal `FE95` contient neuf enregistrements de caractéristiques. La caractéristique de lecture `0004` reçoit le préfixe `2.7.0_` suivi du premier texte de configuration, `0015` dans cette image. Ce texte est distinct du nom publicitaire. |
| Informations système GATT | Le chemin `sysinfo` peut produire une donnée constante courte, le type de puce `RTL8762C` ou un bloc d’identification préparé en RAM. Les états de liaison et de maintenance ont leurs propres réponses de service. |
| Notifications de propriétés | Le rapport est conditionné par l’état de session et mis en file. La connexion installe la destination `spec wr` (UUID `001B` du service `FE95`) dans le contexte d’émission. L’ordonnanceur installé à 20 ms traite les files par priorité. `0x00831648`, `0x00831524` et `0x0081EB6A` choisissent l’envoi entier ou fragmenté, résolvent le handle runtime vers le service et l’attribut, puis délèguent à la ROM. |
| Abonnement GATT | La construction du service installe un descripteur CCCD pour les caractéristiques concernées. Le masque de propriétés appartient à la couche applicative. Il contrôle les valeurs que le firmware choisit de soumettre à la file. |
| Réponses de mise à jour officielle | La chaîne séparée publie des états de transfert, de progression, de fin ou d’erreur. Les confirmations internes de la carte et la fin effective d’une mise à jour restent des observations distinctes. |
| Liaison série vers le MCU | Le chemin normal `0x00811940 → 0x00817300` relaie le mode et plusieurs états de conduite. Le régulateur, le feu arrière, la récupération et l’antipatinage figurent dans les options étudiées. Cette liaison sert également aux échanges de mesure et d’état. |

[Relevés REA des sorties radio et de l’afficheur](preuves-rea-surfaces-telemetrie.json) · [Architecture des services et des états de mise à jour](architecture-ble.md)

## Afficheur et possibilités confirmées

`0x008140F4` actualise les champs d’indicateurs. Le sous-chemin `0x0081A6B2` fait avancer le clignotement de 21 emplacements, puis sert sept groupes de segments. `0x0081A44A` décale les octets sur GPIO. Le mode dispose de son propre champ d’icônes. La jauge batterie présente des classes autour de 20, 40, 60 et 80 %, avec un clignotement à 10 % ou moins et un état transitoire au démarrage. [Relevé REA du tableau de bord](preuves-rea-tableau-bord.json) · [C des calculs de la jauge et des segments](pseudo-source-ble-telemetrie.c)

### Pilote GPIO, motifs fixes et animation de charge

Le pilote `0x0081A44A` transmet les huit bits de poids faible en premier par le registre GPIO `0x40001000`. Chaque bit produit trois écritures, avec descente de l’horloge, pose de la donnée et montée de l’horloge. Les deux dernières écritures ramènent les signaux à zéro. Les aides `0x0080ED9E` et `0x0081A926` calculent le masque des broches et effacent les bits du registre. Le chemin de commande `0x0081A4A6` demande en plus deux niveaux successifs d’une troisième ligne à l’API ROM, puis appelle le transmetteur. Les **2 048 essais** couvrent chaque octet, quatre états initiaux du registre et les deux entrées. Ils comparent les 26 écritures de chaque transmission. Les appels ROM sont simulés.

`0x0081A514` envoie quatorze octets de segments à zéro et sert de préambule à trois motifs fixes. Les routines `0x0081A552`, `0x0081A5C8`, `0x0081A62A` et `0x0081A668` écrivent chacune un masque distinct sur des emplacements de l’écran. L’ordre des commandes et des octets a été comparé au C pour les cinq séquences. Ces sorties pilotent l’afficheur local.

La charge utilise une animation distincte de la jauge de conduite. Les deux fonctions de rendu `0x00813C18` et `0x00813E3E` construisent six classes à partir du niveau de charge avec les bornes 20, 40, 60, 80 et 100. La routine `0x0081A858` maintient cinq compteurs en RAM. Pour chacune des cinq classes animées, elle sélectionne un motif selon que le compteur après mise à jour est inférieur à 60, puis revient au début quand le compteur précédent atteint 150. En classe maximale, le motif est fixe et le dernier compteur est conservé. Les classes hors plage renvoient zéro et gardent les compteurs. Les **4 277 comparaisons** couvrent les seuils, les valeurs hors plage et des suites de changements de classe. [Instructions REA](preuves-rea-pilote-afficheur.json) · [Pseudo-C](pseudo-source-ble-telemetrie.c) · [Vérificateur Thumb](verifier_afficheur.py)

Les chemins applicatifs établis permettent de lire les états et les mesures, de recevoir des rapports sur changement, de lire les trajets et de soumettre les réglages de conduite pris en charge. Le reverse a déjà rattaché le mode, le régulateur et l’antipatinage à leurs effets moteur dans ces versions. Pour `isDownhill` et `isParking`, le stockage et la publication du réglage sont retrouvés. La réponse mécanique complète reste ouverte. [Réglages, variantes et conséquences moteur](options-regionales.md)

### Validation du C

| Comparaison avec les instructions d’origine | Cas concordants |
| --- | ---: |
| Correction régionale de la mesure de vitesse | 327 680, toutes les mesures de 16 bits pour cinq seuils |
| Calcul de `maxSpeed` | 63 |
| Estimation d’autonomie | 256 |
| Tension, courant, puissance et copie dans le cache | 60 |
| Projection de l’historique | 90 tableaux de dix trajets |
| Formateur des métadonnées | 1 824 cas, avec six longueurs et des contenus synthétiques |
| Jauge batterie | 7 680 états |
| Clignotement des 21 emplacements et regroupement des segments | 180 tableaux pour chaque calcul |

Les comptes de propriétés sont vérifiés dans l’AppPatch. L’image ROM du SoC, le bloc opaque du RomPatch, les callbacks indirects, le firmware du téléphone et une capture radio d’une trottinette réelle restent hors de ces observations. Les tests comparent les sorties et les mises à jour d’état du C à celles de fragments ou fonctions isolés du Thumb.
