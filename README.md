# Reverse de la Xiaomi Electric Scooter 5 Pro

Le projet analyse localement le BLE `2.7.0_0015` et le paquet MCU `0007`, qui contient une image BMS et une image moteur. La [synthèse](SYNTHESE.md) relie les rapports, le pseudo-C et les preuves REA conservées dans le dossier.

## Entrées locales

Pour rejouer les vérifications depuis un clone, placer les deux fichiers d’origine à la racine. Ils sont conservés localement. Les empreintes identifient les versions analysées.

| Fichier | SHA-256 |
| --- | --- |
| `xiaomi.scooter.5pro-ble-2.7.0_0015.bin` | `061d34cac06fb31d93ff8f47650cd09d61fa46e7a883b35c23f35cabff1e6df7` |
| `xiaomi.scooter.5pro-mcu-0007.bin` | `ddcd65400c4fbdb45cb4cdbec2e812026d7bc6cb755fd9dd0180800caed5f9b8` |

## Banc d’émulation

Depuis la racine, lancer `python -m dashboard.serveur` et ouvrir le banc local. Trois scénarios comparent les sorties du Thumb avec celles du pseudo-C compilé. Le graphique se lit point par point et le tableau de progression reprend les index du dépôt. [Ouvrir le banc local](http://127.0.0.1:8765/) · [Installation et scénarios](dashboard/README.md)

## Progression du reverse

L’estimation retenue est la part des **entrées connues relues individuellement avec une référence**. Le tableau donne aussi la disponibilité d’un rendu C et le nombre d’entrées dont au moins un comportement a été comparé au Thumb en émulation. Les pourcentages se calculent sur les entrées connues de chaque image.

<!-- progression-reverse:debut -->
| Image | Entrées connues | Avec C | Relues | Comparées en émulation |
| --- | ---: | ---: | ---: | ---: |
| AppPatch | 954 | 389 (40,8 %) | 224 (23,5 %) | 117 (12,3 %) |
| RomPatch 1 | 169 | 18 (10,7 %) | 18 (10,7 %) | 15 (8,9 %) |
| RomPatch 2 | 134 | 28 (20,9 %) | 28 (20,9 %) | 27 (20,1 %) |
| MCU BMS | 778 | 714 (91,8 %) | 148 (19,0 %) | 89 (11,4 %) |
| MCU moteur | 152 | 138 (90,8 %) | 94 (61,8 %) | 85 (55,9 %) |
| **Total** | 2187 | 1287 (58,8 %) | 512 (23,4 %) | 333 (15,2 %) |
<!-- progression-reverse:fin -->

- **Entrées connues** compte les adresses uniques des index publiés, les entrées supplémentaires du [runtime moteur](analyse-mcu/index-runtime-secondaire.tsv) et les points d’entrée établis dans le suivi. Les sous-branches internes restent rattachées à leur fonction.
- **Avec C** compte les corps disponibles dans les exports, les renvois au pseudo-C annoté et les reconstructions comparées. Un corps décompilé peut contenir des appels abstraits et des types encore incertains.
- **Relues** compte les entrées annotées de l’export BLE, les entrées recoupées du runtime moteur et les revues ciblées inscrites dans le [suivi](suivi-reverse.tsv). Le chiffre est une estimation minimale de la revue documentée.
- **Comparées en émulation** compte les entrées dont au moins un calcul ou une transition a été reproduit avec le Thumb d’origine. Les compteurs portent sur les fonctions, indépendamment du nombre de cas exécutés par fonction.

Le dénominateur peut augmenter lorsque de nouvelles fonctions sont identifiées. La ROM absente, la zone opaque du RomPatch et les destinations indirectes encore inconnues empêchent de chiffrer une part fiable du firmware complet. Le total cumule les adresses connues et pondère chaque image par son nombre d’entrées.

### Lot du 21 novembre 2026

Le reverse a relié le statut moteur au champ `fault` et à son rendu sur l’afficheur. Il a aussi retrouvé le chemin des deux blocs hexadécimaux côté batterie et reconstruit les interpolations des deux voies thermiques du moteur. [Défauts BLE](analyse-ble/diagnostics.md) · [Métadonnées batterie](analyse-ble/telemetrie-sortante.md#les-deux-blocs-de-métadonnées-batterie) · [Mesures et diagnostics MCU](analyse-mcu/telemetrie-moteur.md)

L’étude du câble officiel établit que le BLE partage un UART entre télémétrie et mise à jour, tandis que le moteur initialise deux voies à 19 200 bauds. L’AppPatch comporte un état de test de production. Le rattachement de la prise à l’une de ces voies et les contrôles appliqués à une image reçue par le câble restent inconnus. [UART et état de test côté BLE](analyse-ble/architecture-ble.md#uart-interne-et-câble-officiel) · [Voies côté moteur](analyse-mcu/image-secondaire.md#attribution-des-deux-voies-série) · [Réceptions côté BMS](analyse-mcu/image-principale.md#les-deux-réceptions-série-du-bms)

Les trois rappels `FactoryTest` ont été retrouvés et comparés au Thumb. Une routine distincte remet les paramètres applicatifs à zéro et demande leur sauvegarde. Le pseudo-C du tableau de bord couvre maintenant les écritures GPIO, les motifs fixes et l’animation de charge. La revue BMS relie les 13 mesures de cellule au résumé utilisé lors de la qualification de démarrage. [FactoryTest et restauration](analyse-ble/factory-test.md) · [Pilote d’afficheur](analyse-ble/telemetrie-sortante.md#pilote-gpio-motifs-fixes-et-animation-de-charge) · [Statistiques des cellules](analyse-mcu/revue-fonctions-principales.md#des-lectures-individuelles-au-contrôle-de-démarrage)

Le trajet BLE est suivi du temporisateur à la vue historique de dix lignes. Les deux plages lisibles du RomPatch livrent un calcul de phase et plusieurs utilitaires de files et de tableaux. Côté BMS, le pseudo-C couvre l’intégration du courant et la correction thermique. Côté moteur, trois voies thermiques sont suivies du tampon ADC jusqu’aux blocs série. [Trajet BLE](analyse-ble/trajet.md) · [Utilitaires RomPatch](analyse-ble/rompatch-utilitaires.md) · [Intégration du courant BMS](analyse-mcu/revue-fonctions-principales.md#intégration-du-courant-et-publication) · [Voies thermiques du moteur](analyse-mcu/telemetrie-moteur.md#acquisition-et-conversion-des-trois-voies-thermiques-locales)

Huit routines arithmétiques de l’AppPatch ont été comparées bit à bit au Thumb, dont une entrée de soustraction retrouvée hors inventaire. Le BMS interpole une grille de 540 valeurs selon trois axes avant des calculs d’estimation. Son lissage différencie la montée, la descente et la correction périodique. [Arithmétique BLE](analyse-ble/arithmetique-logicielle.md) · [Grille et lissage BMS](analyse-mcu/estimation-bms.md)

### Lot du 22 novembre 2026

Le reverse BLE suit maintenant les dix archives de trajet, leur rotation, le ratio de départ et la relecture demandée en charge. Il couvre aussi le calendrier logiciel, l’horloge RTC et des opérations de chaînes. Côté BMS, l’amorce relie les extrêmes des cellules à une estimation brute puis corrigée. Côté moteur, six routines établissent la surveillance des différences, le compteur IRQ et les calculs de SysTick. [Archives BLE](analyse-ble/archives-trajets.md) · [Calendrier et chaînes](analyse-ble/calendrier-et-chaines.md) · [Amorce BMS](analyse-mcu/amorce-bms.md) · [Surveillance moteur](analyse-mcu/mesures-periodiques-moteur.md)

### Lot du 27 novembre 2026

L’AppPatch est couvert sur les quatre modes d’arrondi de trois conversions, la préparation des opérandes et le registre FPSCR. Le premier bloc du RomPatch livre quatre suites de rappels et leurs effets en RAM. Le second livre ses deux lectures de compteur, la préparation des lignes de phase et l’initialisation de la file fixe. Le BMS livre ses variantes de tables à un et deux axes. Le MCU moteur livre la préparation de l’ADC, l’enchaînement des rangs et les écritures simulées du transfert. [Conversion et FPSCR BLE](analyse-ble/arithmetique-logicielle.md#décomposition-arrondi-et-registre-fpscr) · [Rappels du RomPatch 1](analyse-ble/rompatch-rappels.md) · [Compteurs et ordonnancement RomPatch 2](analyse-ble/rompatch-ordonnancement.md) · [Grilles du BMS](analyse-mcu/grilles-mesures-bms.md) · [Pilote ADC moteur](analyse-mcu/pilote-acquisition-moteur.md)

Les copies binaires BLE couvrent les deux sens de recouvrement et la construction du mot de remplissage. Les aides SysTick du moteur couvrent les deux préparations de coefficients et l’ordre des lectures et écritures pendant l’attente. [Blocs d’octets du BLE](analyse-ble/calendrier-et-chaines.md#copies-et-remplissage-de-blocs-binaires) · [Délais du MCU moteur](analyse-mcu/delais-moteur.md)

La revue de l’AppPatch couvre aussi l’analyse d’entiers, la division décimale et le classement flottant. Le RomPatch 1 relie les adresses RAM aux rappels qui recopient et assemblent des valeurs. Le BMS établit le calcul signé du coefficient thermique avec sa table d’origine. Le moteur donne les 256 coefficients trigonométriques et l’ordre des troncatures en virgule fixe. [Conversions BLE](analyse-ble/conversions-texte.md) · [Tables de rappels BLE](analyse-ble/rompatch-tables-rappels.md) · [Calculs signés BMS](analyse-mcu/entiers-estimation-bms.md) · [Calculs Q15 moteur](analyse-mcu/calculs-q15-moteur.md)

Les mesures analogiques BLE passent par deux filtres à accumulateur et une fenêtre de huit mesures. Six relais du RomPatch 2 montrent comment le contexte de chaque rappel est conservé en RAM. Le calendrier BMS suit le nombre d’heures publié depuis la date de référence. Le moteur couvre le décompactage au démarrage et les transitions du calendrier sur 400 ans. [Mesures analogiques BLE](analyse-ble/filtrage-analogique.md) · [Relais du RomPatch 2](analyse-ble/rompatch-relais-contextes.md) · [Calendrier BMS](analyse-mcu/calendrier-bms.md) · [Initialisation moteur](analyse-mcu/initialisation-moteur.md)

### Lot du 1ᵉʳ décembre 2026

L’AppPatch relie les coefficients d’étalonnage aux échantillons analogiques et reproduit les quatre arrondis des opérations binary64 sans calcul flottant de l’hôte. Le RomPatch 2 distingue le retrait en tête d’un retrait ciblé dans une file circulaire. Le BMS couvre les lectures thermiques et de tension, les recherches sur axes et le calcul sur la grille d’origine à douze par quatre nœuds. Pour le moteur, le pseudo-C couvre les transitions des deux files de télémétrie, le lecteur d’horloge et cinq gestionnaires d’exception. [Étalonnage BLE](analyse-ble/etalon-analogique.md) · [Arrondis binary64](analyse-ble/arithmetique-logicielle.md#opérations-binary64-dans-les-quatre-modes-darrondi) · [Retraits du RomPatch 2](analyse-ble/rompatch-utilitaires.md#retrait-ciblé-et-notification-du-prochain-élément) · [Mesures BMS](analyse-mcu/lecture-mesures-bms.md) · [Files moteur](analyse-mcu/files-telemetrie-moteur.md) · [Exceptions moteur](analyse-mcu/exceptions-moteur.md)

### Lot du 2 décembre 2026

L’AppPatch couvre le rendu décimal, le remplissage des champs, l’encodage des caractères et l’accès aux descripteurs de locale. Le premier RomPatch complète les tables de rappels et le suivi de deux octets de résultat. Le BMS distingue les deux seuils de variation et calcule le pas de correction avec les tables d’origine. Côté moteur, le banc couvre les sauts d’amorce, les compteurs d’acquisition et le classement de mesures en RAM. [Rendu du texte BLE](analyse-ble/rendu-texte.md) · [Locale BLE](analyse-ble/locale-app.md) · [Rappels du RomPatch 1](analyse-ble/rompatch-rappels.md) · [Variation de l’estimation BMS](analyse-mcu/variations-estimation-bms.md) · [Amorce et compteurs moteur](analyse-mcu/amorce-compteurs-moteur.md)

Les cinq auxiliaires du formateur relient la liste d’arguments au contexte du moteur de rendu, puis les octets au tampon final. [Curseurs et enveloppes du formateur BLE](analyse-ble/flux-texte.md)

## Références

| Image | Rapports et index |
| --- | --- |
| BLE | [Architecture](analyse-ble/architecture-ble.md) · [Cartographie des sorties](analyse-ble/telemetrie-sortante.md) · [Index des fonctions](analyse-ble/decompilation/README.md) |
| MCU BMS | [Image principale](analyse-mcu/image-principale.md) · [Revue des mesures et diagnostics](analyse-mcu/revue-fonctions-principales.md) · [Index des fonctions](analyse-mcu/decompilation-principale/README.md) |
| MCU moteur | [Image secondaire](analyse-mcu/image-secondaire.md) · [Télémétrie](analyse-mcu/telemetrie-moteur.md) · [Index des fonctions](analyse-mcu/decompilation-secondaire/README.md) |

## Mise à jour après chaque lot

Ajouter au [suivi des entrées](suivi-reverse.tsv) les adresses paires et le document qui établit le comportement. Utiliser `relue` pour une entrée indexée, `comparee` quand un comportement de cette entrée est comparé en émulation, et `entree` ou `entree_comparee` pour un point d’entrée natif confirmé en dehors des index. Plusieurs adresses séparées par des espaces peuvent partager la même référence.

Exécuter `python actualiser_progression.py` après chaque lot. `python actualiser_progression.py --check` vérifie que le tableau du README correspond aux données locales.
