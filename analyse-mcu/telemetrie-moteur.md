# Télémétrie du MCU moteur 0007

L’image `SZMC-ES-ZM-0283M` publie deux blocs série ordinaires vers la carte BLE. Le premier contient ses propres résultats moteur. Le second reprend des mesures de batterie reçues sur l’autre voie série. Le MCU peut substituer une estimation locale au niveau de batterie. Cette image est extraite de `xiaomi.scooter.5pro-mcu-0007.bin` à partir de l’offset `0x19880`. Son SHA-256 est `e655f3d61d4995b34294b87ca54d0b2b03ec523018d41e9be80e6bdc8527f4b6`.

## Quand les données sont publiées

La routine `0x7978` produit un bloc dans une file de huit emplacements. La voie série le transmet ensuite depuis le chemin `0x7E64 → 0x796C`. Deux états internes peuvent suspendre la production. Le seuil de chaque publication est comparé à l’âge de sa dernière émission sur un compteur de 64 bits.

Les deux consommateurs de files ont été comparés sur leurs propres temporisations de bloc, les écritures simulées et la progression des index. [Déroulement des files d’émission](files-telemetrie-moteur.md)

Le calcul des âges de télémétrie, les tests de fraîcheur et les sommes additives réalisées avant l’envoi sont vérifiés dans le banc de cadence. [Cadence et calculs](cadence-telemetrie-moteur.md)

| Phase | Effet dans `0x7978` | Phase suivante |
| --- | --- | --- |
| 0 | Met immédiatement en file un premier bloc moteur. Initialise les deux horodatages à la valeur du compteur. | 1 |
| 1 | Met le bloc batterie en file si son âge dépasse 3 200 unités. Actualise son horodatage en cas d’émission. | 2 |
| 2 | Met le bloc moteur en file si son âge dépasse 1 600 unités. Actualise son horodatage en cas d’émission. | 1 |
| Autre | Sort sans émission ni transition. | Phase inchangée. |

Les transitions des phases 1 et 2 ont aussi lieu lorsque le seuil d’âge n’est pas atteint. Les seuils sont dans l’unité du compteur et la mise en file est distincte de la transmission de l’octet sur la voie série. [Relevés REA du producteur](preuves-image-secondaire/rea-telemetrie-moteur.json) · [C de l’ordonnancement](image_secondaire_telemetrie.c)

## Bloc moteur

| Champ reconstitué | Origine | Réception dans le BLE |
| --- | --- | --- |
| Mode et état associé | `0x7978` combine un autre état local et le mode ordinaire déjà mémorisé par le MCU. Le mode brut peut ainsi revenir en télémétrie. | Le récepteur extrait les deux nibbles séparément. L’existence d’un champ mode n’établit pas une courbe moteur distincte par valeur. |
| Indicateurs | États de commande et de supervision. Le bloc comporte le réglage de régulateur reçu par le moteur et l’état de maintien calculé dans `0x2ACC`. | Les groupes de bits sont étalés en octets dans le cache de réception. Plusieurs significations restent à résoudre. |
| Première température moteur | ADC lissé, conversion résistive et interpolation `0x4704` appelée depuis `0x4018`. Table de 42 points de −40 à 124 par pas de 4. | L’octet signé est reconstitué pour `bodyTemp`. |
| Seconde température moteur | Seconde voie ADC et interpolation `0x458C` dans `0x4018`, suivie d’un filtre accumulatif. Table de 46 points de −40 à 140 par pas de 4. | Octet présent dans le cache série. Aucun nom de propriété mobile ne lui a été rattaché dans le trajet examiné. Au-dessus de 127, la représentation en octet demande une interprétation distincte du simple signe/magnitude. |
| Statut brut | Valeur de base ou cause prioritaire retenue par `0x7978`. Une nouvelle cause est mémorisée et deux publications portent la valeur de base avant de publier la cause si elle reste stable. | Le BLE retient ou remplace ce statut selon la priorité des diagnostics locaux et batterie, la marche et les temporisations. [Sélection du code `fault`](../analyse-ble/diagnostics.md) |
| Vitesse | `0x37F8` filtre la mesure. À `0x3830`–`0x384A`, le résultat négatif est ramené à zéro, multiplié par 100 et divisé par 208 avec troncature. | Demi-mot en dixièmes de km/h. AppPatch peut lui ajouter cinq dixièmes avant les calculs de trajet et d’affichage. |
| Correction antipatinage | État levé dans le chemin de correction `0x38F2` et remis à zéro dans d’autres branches du même régulateur. Il s’agit d’un retour du correcteur. | Renseigné par le récepteur ordinaire, avec un réglage utilisateur `isTcs` géré séparément. |

Les deux températures sont produites par deux chaînes distinctes. Les données ne suffisent pas à situer physiquement les sondes. Les codes numériques de diagnostic suivent l’ordre de priorité `16`, `17`, `24`, `36`, `40`, `41`, `69`, `33`, puis la valeur de base `1` ou `2`. Les valeurs correspondent à l’ordre des branches de ce binaire. Le code `69` couvre la première température hors de la plage −39 à 110. Le code `33` correspond à l’état d’estimation locale consécutif à un vieillissement de réception. Les libellés publics pour les autres causes ne sont pas établis. [Relevés REA des mesures et températures](preuves-image-secondaire/rea-telemetrie-moteur.json) · [Calculs et sélecteurs en C](image_secondaire_telemetrie.c)

### Origine des statuts bruts

| Statut décimal | Origine vérifiée |
| ---: | --- |
| 16 | Bit mis à jour dans `0x4758` après le seuil de compteur de 1 000. La branche dépend de deux indicateurs internes. Au moins l’un intervient aussi dans la décision d’émission de `0x7978`. Le sens matériel du bit reste ouvert. |
| 17 | Loquet général de l’IRQ 13. Le même événement du temporisateur coupe les sorties PWM et remet l’état d’acquisition à zéro. |
| 24 | `0x0E08` détecte avec persistance des états tout haut ou tout bas dans les trois entrées lues par `0x26A4`. Les six autres états forment un cycle Gray exploité par le suivi des durées de secteurs dans `0x229C`. Cela étaye l’attribution à la position rotor. |
| 36 | Bit haut de la supervision `0x3AB0`, appliqué à la même mesure analogique interne que l’estimation de niveau batterie. La comparaison du demi-mot est non signée et valide le dépassement à partir de 581. La mesure physique exacte reste ouverte. |
| 40 et 41 | Deux bits supplémentaires de l’IRQ 13, associés à des phases d’acquisition distinctes. Le loquet du statut 17 reste prioritaire. |
| 69 | Première température hors de l’intervalle −39 à 110. |
| 33 | Indicateur d’estimation locale du niveau de batterie posé après vieillissement de la réception. |

### Acquisition et conversion des trois voies thermiques locales

La configuration du convertisseur, des quatre rangs et des mots du transfert en RAM est détaillée séparément. [Pilote d’acquisition du moteur](pilote-acquisition-moteur.md)

L’initialisation `0x292C` configure un transfert du registre ADC `0x40012450` vers `0x20001692`, dernier des cinq demi-mots de la séquence régulière dans le tampon DMA. En phase 5, l’IRQ 12 relit les trois demi-mots associés aux voies thermiques. La séquence et le brochage de l’ES32F0283 relient ces mesures à trois entrées du MCU. L’emplacement des sondes sur la carte et la fréquence effective d’acquisition restent à établir. [Relevés REA de l’acquisition et du transfert](preuves-image-secondaire/rea-capteurs-analogiques.json) · [Séquence ADC](pilote-acquisition-moteur.md#chemin-exécuté-au-démarrage) · [Brochage Eastsoft, p. 28–30](https://www.essemi.com/uploads/20240723/2a9d31cfaee27b435b1f2adb51e04fd6.pdf#page=28)

Dans `0x4758`, chaque voie thermique utilise un accumulateur de 32 bits. Le calcul fait `accumulateur += échantillon signé − sortie signée`, effectue un décalage arithmétique de cinq bits, puis conserve le demi-mot bas. L’appel de supervision `0x1DFC` intervient avant ces trois mises à jour. Lorsqu’il appelle `0x4018`, la conversion utilise donc les sorties qu’a laissées le passage précédent dans les filtres.

| Voie locale | Demi-mot source dans le tampon `0x2000168A` et entrée du MCU | Conversion effectuée par `0x4018` | Table et température conservée |
| --- | --- | --- | --- |
| Première | `+6` · canal 14, **PC4** | Soit `n` le mot bas de 32 bits de `ADC signé × 8000`, décalé logiquement de 16 bits. La résistance vaut le quotient signé de `10000 × n` par `500 − n`. | `0x4704`, 42 nœuds de −40 à 124 °C par pas de 4. Entier tronqué publié par `0x7978`. |
| Seconde | `+8` · canal 9, **PB1** | Quotient signé de `5100 × ADC` par `4096 − ADC`. L’ADC filtré est relu comme demi-mot non signé. | `0x458C`, 46 nœuds de −40 à 140 °C par pas de 4. Entier tronqué puis lissé par un décalage de 6 avant `0x7978`. |
| Troisième | `+0` · canal 4, **PA4** | Quotient signé de `10000 × ADC` par `4096 − ADC`, avec la même lecture non signée du demi-mot filtré. | `0x0DB8`, 54 nœuds de −28 à 78 °C par pas de 2. Entier tronqué puis lissé par un décalage de 6. |

Les trois tables sont décroissantes et appellent `0x45DE` entre deux nœuds. La pente de résistance par degré est d’abord tronquée en entier. Les calculs intermédiaires s’effectuent ensuite en binary32 et la température résultante est tronquée vers zéro avant stockage dans le demi-mot. Les comparaisons incluent le dénominateur nul des voies 2 et 3. `0x4018` lisse séparément une mesure centrée issue de l’IRQ avec un décalage de 10. Cette mesure suit son propre trajet en RAM. [C des conversions et filtres](image_secondaire_telemetrie.c) · [Relevés des deux premières tables](preuves-image-secondaire/rea-statuts-et-temperatures.json)

Le bloc périodique du moteur relit les deux premières températures. La troisième est ajoutée comme octet final d’un bloc distinct dans `0x5160`, après copie de données de la voie batterie. `0x57F6` ne lit que l’octet bas de la température lissée. Le rapprochement entre cet octet supplémentaire et une propriété de l’application reste ouvert. Le champ `batTemp` décrit ci-dessous provient d’un autre trajet.

La comparaison C/Thumb donne **768 jeux concordants** pour la copie du tampon et le filtrage de SysTick, **5 593 jeux** pour la conversion des trois voies et les lissages de `0x4018`, ainsi que **1 582, 1 635 et 1 751 comparaisons bit à bit** pour les trois tables. La campagne de conversion couvre toutes les valeurs de 0 à 4 095 pour chaque entrée filtrée, les états signés aux bornes et les dénominateurs nuls. Les registres ADC sont simulés et les appels étrangers aux copies de l’IRQ sont substitués. [Résultats et instructions d’origine](preuves-image-secondaire/rea-capteurs-analogiques.json)

## Bloc batterie relayé

`0x5160` lit les mesures et états de l’autre liaison série. `0x7978` met en file trois octets scalaires et trois demi-mots provenant de cette zone. Le récepteur BLE `0x00812476`, l’instantané `0x00827242` et le cache applicatif `0x008268AC` donnent les rapprochements suivants.

Le parcours des six valeurs dans le cache du moteur et les tests de copie des métadonnées sont détaillés avec leurs comparaisons Thumb. [Relais des mesures batterie](relais-mesures-batterie-moteur.md)

| Mesure ou état | Traitement moteur et BLE |
| --- | --- |
| Niveau batterie | `0x5160` borne la valeur reçue à 100. `0x7978` reprend ce niveau. Côté BLE, le chemin alimente `electricity` et la jauge. |
| Tension | Demi-mot repris puis converti côté BLE avec un facteur 0,001. |
| Courant | Demi-mot dont un bit indique le sens. Le BMS publie une [moyenne des dix dernières mesures](courant-publie-bms.md). Côté BLE, la magnitude est mise à l’échelle avec un facteur 0,01 et le signe est rétabli pour `batCurrent`. |
| Puissance | Produit de la tension et de la magnitude du courant calculé côté BLE. |
| Température batterie | Octet à indicateur de signe, repris dans `batTemp`. |
| Autres états et mesures | Un octet d’état et un demi-mot auxiliaire complètent les champs précédents. Le BLE décompose aussi des groupes d’indicateurs, dont le sens exact de certains bits reste ouvert. |

### Estimation locale sans mesure récente

Avant la phase de traitement de la réception série, `0x4758` met à jour l’âge du dernier paquet. Dans `0x47BC`, l’âge mémorisé augmente jusqu’à 30 000 unités. Le chemin teste l’ancienne valeur avant cette augmentation. Si elle a atteint le seuil, le code pose l’indicateur d’estimation. Si l’indicateur est posé ou que le compteur court est inférieur à 1 600, le MCU peut remplacer le niveau par une mesure ADC locale déjà filtrée et convertie.

| Mesure convertie | Niveau calculé |
| ---: | ---: |
| ≤ 415 | 0 |
| Entre 415 et 535 | `(mesure − 415) × 100 / 120`, avec troncature |
| ≥ 535 | 100 |

La réception valide remet à zéro l’âge et l’indicateur. La valeur reçue peut alors écraser l’estimation qui a été calculée dans le même cycle. L’échelle de la mesure est interne. Le code seul ne donne pas une conversion physique vérifiée du signal ADC avant cet calcul. [Relevés REA de l’estimation locale et de la remise à zéro](preuves-image-secondaire/rea-telemetrie-moteur.json)

## Raccord avec l’image BMS principale

L’autre image du paquet, `DEPRD5C`, expose des groupes de mesures sur son propre chemin série. Le bloc batterie étendu a été recoupé depuis le descripteur du BMS jusqu’au consommateur BLE. `0x5688` met ses six demi-mots en cache et `0x75AE–0x75EE` réassemble le bloc d’origine. Le second demi-mot devient `batSoc`. [Inventaire des groupes de lecture du BMS](image-principale.md#exposition-des-mesures-par-la-liaison-série) · [Capacité restante et vérification de bout en bout](../analyse-ble/capacite-restante.md)

`0x5160` relaie aussi deux blocs de métadonnées reçus sur la voie batterie. Les copies dans `0x5862–0x586E` et `0x58AA–0x58B6` préservent 10 et 8 octets, exposés plus tard sous forme hexadécimale côté BLE. Les sources des blocs ont été retrouvées dans deux descripteurs du BMS. [Relevé REA des blocs relayés](../analyse-ble/preuves-rea-metadonnees-batterie.json) · [Production côté BMS](capacite-publiee-bms.md#les-représentations-série-et-leur-rapport-avec-le-ble)

Le C compilé a été comparé aux instructions d’origine sur 240 transitions d’émission, 320 états de l’estimation du niveau et 65 536 valeurs filtrées pour la conversion de vitesse. Pour les températures et le diagnostic, 512 jeux de causes sur quatre publications chacun ont donné 2 048 comparaisons concordantes. Les unités du compteur et l’effet de l’arbitrage des interruptions restent à observer sur le matériel.
