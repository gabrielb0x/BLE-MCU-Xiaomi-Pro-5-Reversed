# Historique du reverse

[Retour au README](../README.md)

## Lot du 5 décembre 2026

Le MCU moteur classe l’octet de récupération d’énergie transmis par le BLE. Le banc couvre les seuils de sélection et la réduction du palier fort lorsque la batterie est à plus de 90 %. [Paliers de récupération](../analyse-mcu/classes-recuperation.md)

## Lot du 4 décembre 2026

La capacité restante a été suivie du calcul BMS à la propriété `batSoc` du BLE, en passant par le relais moteur. Le banc rejoue les morceaux de calcul et de copie des trois images. La jauge de pourcentage et le courant instantané gardent leurs propres champs. [Capacité restante](../analyse-ble/capacite-restante.md) · [Références et descripteurs du BMS](../analyse-mcu/capacite-publiee-bms.md)

Le reverse couvre aussi les cumuls de courant du BMS et leur coefficient, la cadence et le vieillissement des mesures côté moteur, ainsi que l’estimation d’autonomie et les aides de rendu de l’AppPatch. Le RomPatch 2 ajoute deux traitements de listes, une lecture de diagnostic et le calcul d’une durée sur compteur. [Cumuls du BMS](../analyse-mcu/cumuls-courant-bms.md) · [Cadence moteur](../analyse-mcu/cadence-telemetrie-moteur.md) · [Utilitaires de l’instantané BLE](../analyse-ble/utilitaires-instantane.md) · [Listes et compteurs](../analyse-ble/rompatch-listes-compteurs.md)

## Lectures de batterie, calcul de charge et filtres

Les essais couvrent les cinq lecteurs de télémétrie du cache AppPatch. Les deux derniers ajoutent les types signés, les dates et les représentations textuelles des métadonnées. Le reverse détaille aussi sept entrées de rendu d’entiers et les aides flottantes qui choisissent une action pour les valeurs spéciales ou traitent un sous-dépassement. [Lectures du cache](../analyse-ble/lecture-cache.md) · [Rendu du texte](../analyse-ble/rendu-texte.md) · [Cas spéciaux flottants](../analyse-ble/arithmetique-logicielle.md#répartition-des-cas-spéciaux-et-sous-dépassement)

L’image BMS relie la mise à jour de l’estimation de charge aux valeurs publiées en RAM et au cumul du nombre de cycles. L’image moteur précise le relais des champs batterie et deux filtres d’acquisition, ainsi que l’établissement de la référence sur 1 024 échantillons. [Charge et cycles du BMS](../analyse-mcu/publication-charge-bms.md) · [Relais batterie du MCU moteur](../analyse-mcu/relais-mesures-batterie-moteur.md) · [Filtres d’acquisition](../analyse-mcu/filtres-acquisition-moteur.md)

## Diagnostics et télémétrie

L’AppPatch couvre les réponses issues du cache pour 27 propriétés scalaires et cinq pages de trajet. Le pseudo-C suit les octets d’objet et assemble désormais par calculs entiers les résultats binary64 des conversions exactes. Le second RomPatch sélectionne un candidat à partir de quatre tables après avoir appliqué son facteur d’échelle. [Lecture du cache BLE](../analyse-ble/lecture-cache.md) · [Assemblage binary64](../analyse-ble/arithmetique-logicielle.md#assemblage-du-significande-binary64) · [Facteurs du RomPatch 2](../analyse-ble/rompatch-utilitaires.md#mise-à-léchelle-avant-la-sélection)

Neuf routines du BMS couvrent les transitions de diagnostic des tensions, des températures et de la magnitude du courant. Côté moteur, cinq blocs comparent les transitions de mesures, le suivi des secteurs, le filtre et les champs issus de la télémétrie. [Supervision du BMS](../analyse-mcu/supervision-diagnostic-bms.md) · [Blocs de mesure et de diagnostic du moteur](../analyse-mcu/mesures-diagnostic-moteur.md)

## Lot du 21 novembre 2026

Le reverse a relié le statut moteur au champ `fault` et à son rendu sur l’afficheur. Il a aussi retrouvé le chemin des deux blocs hexadécimaux côté batterie et reconstruit les interpolations des deux voies thermiques du moteur. [Défauts BLE](../analyse-ble/diagnostics.md) · [Métadonnées batterie](../analyse-ble/telemetrie-sortante.md#les-deux-blocs-de-métadonnées-batterie) · [Mesures et diagnostics MCU](../analyse-mcu/telemetrie-moteur.md)

L’étude du câble officiel établit que le BLE partage un UART entre télémétrie et mise à jour, tandis que le moteur initialise deux voies à 19 200 bauds. L’AppPatch comporte un état de test de production. Le rattachement de la prise à l’une de ces voies et les contrôles appliqués à une image reçue par le câble restent inconnus. [UART et état de test côté BLE](../analyse-ble/architecture-ble.md#uart-interne-et-câble-officiel) · [Voies côté moteur](../analyse-mcu/image-secondaire.md#attribution-des-deux-voies-série) · [Réceptions côté BMS](../analyse-mcu/image-principale.md#les-deux-réceptions-série-du-bms)

Les trois rappels `FactoryTest` ont été retrouvés et comparés au Thumb. Une routine distincte remet les paramètres applicatifs à zéro et demande leur sauvegarde. Le pseudo-C du tableau de bord couvre maintenant les écritures GPIO, les motifs fixes et l’animation de charge. La revue BMS relie les 13 mesures de cellule au résumé utilisé lors de la qualification de démarrage. [FactoryTest et restauration](../analyse-ble/factory-test.md) · [Pilote d’afficheur](../analyse-ble/telemetrie-sortante.md#pilote-gpio-motifs-fixes-et-animation-de-charge) · [Statistiques des cellules](../analyse-mcu/revue-fonctions-principales.md#des-lectures-individuelles-au-contrôle-de-démarrage)

Le trajet BLE est suivi du temporisateur à la vue historique de dix lignes. Les deux plages lisibles du RomPatch livrent un calcul de phase et plusieurs utilitaires de files et de tableaux. Côté BMS, le pseudo-C couvre l’intégration du courant et la correction thermique. Côté moteur, trois voies thermiques sont suivies du tampon ADC jusqu’aux blocs série. [Trajet BLE](../analyse-ble/trajet.md) · [Utilitaires RomPatch](../analyse-ble/rompatch-utilitaires.md) · [Intégration du courant BMS](../analyse-mcu/revue-fonctions-principales.md#intégration-du-courant-et-publication) · [Voies thermiques du moteur](../analyse-mcu/telemetrie-moteur.md#acquisition-et-conversion-des-trois-voies-thermiques-locales)

Huit routines arithmétiques de l’AppPatch ont été comparées bit à bit au Thumb, dont une entrée de soustraction retrouvée hors inventaire. Le BMS interpole une grille de 540 valeurs selon trois axes avant des calculs d’estimation. Son lissage différencie la montée, la descente et la correction périodique. [Arithmétique BLE](../analyse-ble/arithmetique-logicielle.md) · [Grille et lissage BMS](../analyse-mcu/estimation-bms.md)

## Lot du 22 novembre 2026

Le reverse BLE suit maintenant les dix archives de trajet, leur rotation, le ratio de départ et la relecture demandée en charge. Il couvre aussi le calendrier logiciel, l’horloge RTC et des opérations de chaînes. Côté BMS, l’amorce relie les extrêmes des cellules à une estimation brute puis corrigée. Côté moteur, six routines établissent la surveillance des différences, le compteur IRQ et les calculs de SysTick. [Archives BLE](../analyse-ble/archives-trajets.md) · [Calendrier et chaînes](../analyse-ble/calendrier-et-chaines.md) · [Amorce BMS](../analyse-mcu/amorce-bms.md) · [Surveillance moteur](../analyse-mcu/mesures-periodiques-moteur.md)

## Lot du 27 novembre 2026

L’AppPatch est couvert sur les quatre modes d’arrondi de trois conversions, la préparation des opérandes et le registre FPSCR. Le premier bloc du RomPatch livre quatre suites de rappels et leurs effets en RAM. Le second livre ses deux lectures de compteur, la préparation des lignes de phase et l’initialisation de la file fixe. Le BMS livre ses variantes de tables à un et deux axes. Le MCU moteur livre la préparation de l’ADC, l’enchaînement des rangs et les écritures simulées du transfert. [Conversion et FPSCR BLE](../analyse-ble/arithmetique-logicielle.md#décomposition-arrondi-et-registre-fpscr) · [Rappels du RomPatch 1](../analyse-ble/rompatch-rappels.md) · [Compteurs et ordonnancement RomPatch 2](../analyse-ble/rompatch-ordonnancement.md) · [Grilles du BMS](../analyse-mcu/grilles-mesures-bms.md) · [Pilote ADC moteur](../analyse-mcu/pilote-acquisition-moteur.md)

Les copies binaires BLE couvrent les deux sens de recouvrement et la construction du mot de remplissage. Les aides SysTick du moteur couvrent les deux préparations de coefficients et l’ordre des lectures et écritures pendant l’attente. [Blocs d’octets du BLE](../analyse-ble/calendrier-et-chaines.md#copies-et-remplissage-de-blocs-binaires) · [Délais du MCU moteur](../analyse-mcu/delais-moteur.md)

La revue de l’AppPatch couvre aussi l’analyse d’entiers, la division décimale et le classement flottant. Le RomPatch 1 relie les adresses RAM aux rappels qui recopient et assemblent des valeurs. Le BMS établit le calcul signé du coefficient thermique avec sa table d’origine. Le moteur donne les 256 coefficients trigonométriques et l’ordre des troncatures en virgule fixe. [Conversions BLE](../analyse-ble/conversions-texte.md) · [Tables de rappels BLE](../analyse-ble/rompatch-tables-rappels.md) · [Calculs signés BMS](../analyse-mcu/entiers-estimation-bms.md) · [Calculs Q15 moteur](../analyse-mcu/calculs-q15-moteur.md)

Les mesures analogiques BLE passent par deux filtres à accumulateur et une fenêtre de huit mesures. Six relais du RomPatch 2 montrent comment le contexte de chaque rappel est conservé en RAM. Le calendrier BMS suit le nombre d’heures publié depuis la date de référence. Le moteur couvre le décompactage au démarrage et les transitions du calendrier sur 400 ans. [Mesures analogiques BLE](../analyse-ble/filtrage-analogique.md) · [Relais du RomPatch 2](../analyse-ble/rompatch-relais-contextes.md) · [Calendrier BMS](../analyse-mcu/calendrier-bms.md) · [Initialisation moteur](../analyse-mcu/initialisation-moteur.md)

## Lot du 1ᵉʳ décembre 2026

L’AppPatch relie les coefficients d’étalonnage aux échantillons analogiques et reproduit les quatre arrondis des opérations binary64 sans calcul flottant de l’hôte. Le RomPatch 2 distingue le retrait en tête d’un retrait ciblé dans une file circulaire. Le BMS couvre les lectures thermiques et de tension, les recherches sur axes et le calcul sur la grille d’origine à douze par quatre nœuds. Pour le moteur, le pseudo-C couvre les transitions des deux files de télémétrie, le lecteur d’horloge et cinq gestionnaires d’exception. [Étalonnage BLE](../analyse-ble/etalon-analogique.md) · [Arrondis binary64](../analyse-ble/arithmetique-logicielle.md#opérations-binary64-dans-les-quatre-modes-darrondi) · [Retraits du RomPatch 2](../analyse-ble/rompatch-utilitaires.md#retrait-ciblé-et-notification-du-prochain-élément) · [Mesures BMS](../analyse-mcu/lecture-mesures-bms.md) · [Files moteur](../analyse-mcu/files-telemetrie-moteur.md) · [Exceptions moteur](../analyse-mcu/exceptions-moteur.md)

## Lot du 2 décembre 2026

L’AppPatch couvre le rendu décimal, le remplissage des champs, l’encodage des caractères et l’accès aux descripteurs de locale. Le premier RomPatch complète les tables de rappels et le suivi de deux octets de résultat. Le BMS distingue les deux seuils de variation et calcule le pas de correction avec les tables d’origine. Côté moteur, le banc couvre les sauts d’amorce, les compteurs d’acquisition et le classement de mesures en RAM. [Rendu du texte BLE](../analyse-ble/rendu-texte.md) · [Locale BLE](../analyse-ble/locale-app.md) · [Rappels du RomPatch 1](../analyse-ble/rompatch-rappels.md) · [Variation de l’estimation BMS](../analyse-mcu/variations-estimation-bms.md) · [Amorce et compteurs moteur](../analyse-mcu/amorce-compteurs-moteur.md)

Les cinq auxiliaires du formateur relient la liste d’arguments au contexte du moteur de rendu, puis les octets au tampon final. [Curseurs et enveloppes du formateur BLE](../analyse-ble/flux-texte.md)
