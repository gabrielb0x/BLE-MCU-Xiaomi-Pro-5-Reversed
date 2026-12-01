# MCU 0007 — image secondaire SZMC-ES-ZM-0283M

Cette image est un exécutable ARM Thumb indépendant dans le fichier `xiaomi.scooter.5pro-mcu-0007.bin`. Elle possède une table de vecteurs, un démarrage, deux voies série et une chaîne de mesure qui pilote des sorties de temporisateur. Cet ensemble est cohérent avec une seconde implémentation du contrôleur moteur. Il faudrait identifier les composants de la carte pour déterminer si les deux cibles MCU coexistent ou correspondent à des variantes de contrôleur.

## Identité et adressage

| Emplacement dans le `.bin` | Observation |
|---|---|
| `0x19800–0x1987F` | En-tête. Entiers big-endian `7` et `0xAE90` en tête, texte `SZMC-ES-ZM-0283M` à `0x19810`. |
| `0x19880–0x2470F` | Image de `0xAE90` octets. SHA-256 `e655f3d61d4995b34294b87ca54d0b2b03ec523018d41e9be80e6bdc8527f4b6`. |
| `0x24710–0x247FF` | Remplissage `FF`. |

Pour les adresses de code ci-dessous, le déplacement dans le fichier d’origine vaut `0x19880 + adresse`. Cette correspondance est établie par les vecteurs et les branches. La mémoire physique du composant et ses alias restent à confirmer. Les adresses périphériques et RAM sont celles référencées par le code.

Les 48 mots de vecteurs comprennent un MSP initial à `0x20001BA8` et un vecteur Reset à `0x000000D5`, dont le bit de poids faible désigne le mode Thumb. Le code Reset à `0xD4` charge `0x000000C1` puis effectue un branchement indirect. L’absence de vecteurs MemManage, BusFault et UsageFault et l’organisation de 32 IRQ externes sont compatibles avec un Cortex-M de profil Armv6-M. La référence exacte du circuit reste inconnue. [Fiche Cortex-M0 d’Arm](https://developer.arm.com/-/media/Arm%20Developer%20Community/PDF/Processor%20Datasheets/Arm_Cortex-M0_Processor_Datasheet.pdf?hash=4AF1DD0929A9911BDC7FFC800BC74F7D&revision=9310a7ce-480c-4491-88e7-c4392d28fb80)

Le C est le langage source le plus probable. Les accès registres, les états numériques, les routines de copie au démarrage et le mécanisme de branchement à table d’octets reconnu par Ghidra sous `__ARM_common_switch8` à `0x82D2` vont dans ce sens. Ce dernier nom est une identification de bibliothèque, compatible avec la chaîne Arm/Keil. La version du compilateur et les noms source de l’application restent inconnus.

## Démarrage et traitement périodique

1. `0xD4 → 0xC0 → 0x9A8` fixe la pile et parcourt deux descripteurs de 16 octets entre `0xAB14` et `0xAB34`. Chaque descripteur contient une source, une destination, une taille et une adresse de routine. Le parcours pose le bit Thumb sur la cible avant chaque `BLX`, puis appelle `0xC8` pour entrer dans l’application.
2. Le premier descripteur applique `0x9CC` aux données à `0xAB34` pour initialiser `0x838` octets de RAM à partir de `0x20000000`. À chaque tour, les trois bits faibles de l’octet de contrôle décrivent le nombre de littéraux plus un, et les quatre bits hauts décrivent le nombre de répétitions. Un champ nul lit un octet de longueur supplémentaire. Le bit 3 choisit entre des zéros et une recopie octet par octet depuis la sortie déjà produite. L’émulation Thumb de cette routine CPU et le modèle indépendant donnent les mêmes `0x838` octets (SHA-256 `337bd3c85156c5858dd95ba211cb98118ae80c89e6f66592d598651e4958dd7c`). Le modèle consomme `0x35A` octets d’entrée, jusqu’à `0xAE8D` inclus. Le second descripteur appelle `0x83D4` pour mettre `0x1370` octets à zéro à partir de `0x20000838`. La fin exclusive correspond au MSP initial `0x20001BA8`. [Vérificateur local des routines Thumb](../verifier_routines.py)
3. La suite à `0x9C00` configure les périphériques, charge `71999` dans le registre de rechargement SysTick et active SysTick avec interruption et horloge du cœur. Cela fixe une période de `72000` cycles d’horloge du cœur. Les appels à `0x5E34` et `0x7F84` préparent chacun une voie série. Ils passent `0x4B00` (`19200`) à leur routine commune `0x9908`.
4. SysTick `0x4758` appelle d’abord la supervision `0x1DFC`, incrémente un compteur de 16 bits puis appelle `0x7FEC`. Cette routine gère un calendrier logiciel. Les retenues utilisent 1 000 ticks, puis des intervalles de 60 secondes et 60 minutes. Le passage au jour suivant utilise un cycle de 24 heures ou une alternance de deux demi-journées. Février utilise les restes de division par 4, 100 et 400. La durée physique d’un tick dépend de l’horloge du cœur.
5. SysTick filtre ensuite trois valeurs signées avec `acc += échantillon - valeur_filtrée`, décalage arithmétique de 5 et stockage sur 16 bits. Un autre bloc produit une valeur de 0 à 100 par seuils et interpolation entière. Il lance les traitements série de chaque voie, chacun après le contrôle de son délai, puis ajuste un bit d’état global et un bit GPIO. La boucle d’application traite en parallèle la persistance et les demandes différées de redémarrage.

### Attribution des deux voies série

Au démarrage, `0x9C00` appelle successivement `0x5E34` et `0x7F84`. Ces deux initialisations demandent **19 200 bauds** au même pilote pour des périphériques différents. Les mêmes bases réapparaissent dans les fonctions qui transmettent les octets. [Relevé REA de l’initialisation et de l’émission](preuves-rea-topologie-uart.json)

| Périphérique dans l’image moteur | Chaîne ordinaire identifiée | Attribution fonctionnelle |
| --- | --- | --- |
| `0x40004800` | Initialisation `0x5E34`, émission `0x5940`, traitement des mesures reçues dans `0x5160` | Côté batterie. Plusieurs champs reçus ici sont recopiés dans les données publiées sur l’autre voie. |
| `0x40004C00` | Initialisation `0x7F84`, publication `0x7978`, émission `0x7E64 → 0x796C` | Côté afficheur BLE. Cette voie publie successivement des données moteur et des données batterie qu’on retrouve dans l’AppPatch. |

Une mesure de débit à 19 200 bauds serait compatible avec les deux voies. Sur une capture passive, la présence des deux groupes périodiques et la concordance de leurs champs avec les données reçues par le BLE apporteraient un indice plus discriminant. Une capture simultanée des deux côtés permettrait de comparer sens et contenu des échanges. Un relevé du connecteur sur la carte établirait le raccord électrique. L’adresse `0x40004800` apparaît aussi dans le BMS, qui possède son propre espace d’adressage. [Groupes moteur et batterie](telemetrie-moteur.md) · [Réceptions série du BMS](image-principale.md#les-deux-réceptions-série-du-bms)

## Interruptions et rôle probable

Les retours immédiats de NMI et SVC et les boucles des trois gestionnaires de défaut ou d’attente ont été vérifiés en émulation. [Vecteurs et trajectoires](exceptions-moteur.md)

| Vecteur | Adresse | Comportement observé et interprétation |
|---|---|---|
| IRQ 9 | `0x0FDC` | Incrémente un compteur de deux demi-mots avec retenue lorsque le mot bas passe de `0xFFFF` à zéro. Positionne le drapeau `0x200003C0` et acquitte le statut. L’IRQ 12 efface ce même drapeau avant d’appeler `0x4A18`. |
| IRQ 12 | `0x0A9C` | Acquitte le bloc `0x40012400`. La condition d’initialisation appelle `0x1014` et rejoint directement le traitement commun. Sinon, les phases 0, 1, 3 et 5 préparent une mesure de référence, moyennent une puis trois voies, puis traitent les mesures normales. Les moyennes utilisent 1 024 échantillons. En phase 5, la référence est soustraite avant filtrage, avec un décalage de 3. Une autre mesure est filtrée avec un décalage de 8. |
| IRQ 13 | `0x0A24` | Sur le bit 7 du registre d’état du temporisateur `0x40012C00 + 0x1C`, efface le bit 15 à `+0x54`, acquitte l’événement et met à jour les états partagés. Deux phases ajoutent des bits de défaut différents. Compatible avec la désactivation des sorties PWM sur défaut. |
| IRQ 29 et 30 | `0x4C00` et `0x4DD8` | Deux gestionnaires de réception portant sur `0x40004800` et `0x40004C00`. Ils acquittent des drapeaux, extraient l’octet bas du registre de données et le traitent selon l’état du parseur. Les destinations de la carte et le sens précis des messages restent à confirmer. |

À la fin de l’IRQ 12, `0x0C22` incrémente trois compteurs de 64 bits et deux compteurs série qui saturent à 16 000. Cette partie inclut le compteur d’expiration lu par la boucle principale. Elle incrémente aussi le compteur 16 bits de redémarrage jusqu’à 16 000. Ensuite `0x5D80` et `0x7E64` déclenchent chacun, sous conditions de délai et d’état du périphérique, une émission sur leur voie série. `0x0D44` relance l’acquisition. Les périodes indiquées sont exprimées dans les unités des compteurs qui les portent.

### Réception et émission série

| Étape | Voie IRQ 29 | Voie IRQ 30 |
|---|---|---|
| Collecte d’octets | `0x4C00`, zone à `0x20000881`, index producteur à `0x200002BF` | `0x4DD8`, zone à `0x20000C05`, index producteur à `0x200002C7` |
| Traitement dans SysTick | `0x5160` traite la file RX, `0x594C` prépare des données sortantes | `0x5E9C` traite la file RX, `0x7978` prépare des données sortantes |
| Émission dans l’IRQ d’acquisition | `0x5D80 → 0x5940` écrit un octet à `0x40004804` | `0x7E64 → 0x796C` écrit un octet à `0x40004C04` |

Les deux interruptions relisent le statut avant chaque groupe de tests. La branche d’acquittement des bits 11 et 12 acquitte aussi le bit 10 puis quitte la routine. La branche de réception lit l’octet bas du registre de données, remet l’âge de réception à zéro et choisit un traitement selon l’état. Ce contrôle est distinct du seuil de 1 600 unités observé dans SysTick pour réinitialiser un état de réception.

Les références croisées établissent deux files RX de 3 et 8 emplacements, chacune avec un pas de 150 octets. Un même index producteur et une même adresse tampon relient l’interruption et son traitement périodique. Pour une famille de trames de la seconde voie, la routine périodique compare d’abord la somme modulo 256, puis son complément. Une incohérence avance l’index consommateur et remet l’état de validation à zéro. L’IRQ effectue la collecte et le traitement périodique utilise ensuite les trames assemblées.

Le saut indirect en `0x82D2` prend l’index dans `r3`, le borne à la valeur stockée en tête de table et calcule la destination Thumb depuis l’octet choisi. Ce calcul retrouve 14 destinations distinctes parmi 27 entrées pour IRQ 29, et 27 parmi 42 pour IRQ 30. La signification de plusieurs états et la correspondance des deux voies avec les équipements physiques restent ouvertes.

La chaîne d’acquisition, les phases de calibration, la mise à jour coordonnée de trois comparateurs et la coupure sur défaut appuient l’attribution au moteur. Les voies ADC physiques et la totalité des calculs en régime normal restent à identifier. [Pseudo-code annoté](image_secondaire_pseudo.c)

## Maintien de la commande de conduite

Le champ que le BLE associe à `isCruise` est extrait d’une trame de conduite acceptée dans la routine de réception secondaire `0x5E9C`. Au niveau de SysTick, `0x1DFC` consulte une table de callbacks qui contient le pointeur Thumb `0x2ACD`. La routine correspondante `0x2ACC` lit le champ, compare la stabilité de deux entrées à l’aide de valeurs mémorisées et de temporisations, puis gère les états de maintien. Lorsqu’un maintien est engagé et que le chemin de conduite le permet, le code conserve la commande précédente à la place de la demande instantanée. La désactivation du réglage remet les états associés à zéro. Les unités et les conditions physiques exactes restent à corroborer sur la carte. [Analyse du réglage côté BLE](../analyse-ble/options-regionales.md) · [Branche de maintien et table de callbacks relevées avec REA/Rizin](preuves-image-secondaire/rea-regulateur-lecture.json)

## Profil de vitesse et antipatinage

Le seul appel direct retrouvé vers `0x4624` se situe à `0x3140`, dans le rappel d’initialisation `0x2FB8`. À la fin de cette phase, `0x357C` passe le moteur en phase 1. Le cycle d’exploitation passe ensuite par les phases 1 à 4, dont la régulation de vitesse à `0x37F8`, et revient à la phase 1. Les deux autres rappels de la table reviennent aussi à la phase 1. Le changement normal de mode sélectionne une consigne parmi les valeurs déjà chargées, dont la paire 20/32,1 km/h pour l’une des sept variantes. Les chemins de conduite examinés ne réécrivent ni les plafonds chargés ni leur table et ne réentrent pas dans la phase d’initialisation. [Sélection en régulation](preuves-image-secondaire/rea-selecteur-modes-local.json)

Dans `0x37F8`, l’activation de l’antipatinage peut conserver une consigne intermédiaire et la faire évoluer. Le code repart de la consigne du mode lors d’un changement de mode. À `0x3952`, il compare la consigne intermédiaire au plafond sélectionné et applique le plus bas des deux. L’exécution isolée du Thumb a couvert 112 cas directs et 560 cas avec correction, sur les sept profils, les 16 valeurs du champ de mode et plusieurs états de la rampe. Aucun cas rejoué n’a dépassé le plafond du mode. Les réactions en conditions d’adhérence réelle restent à mesurer. [Cycle de phases et bornage de l’antipatinage relevés avec REA](preuves-image-secondaire/rea-profils-et-antipatinage.json)

L’ordonnancement des deux blocs série, les conversions de vitesse et de niveau de batterie, les températures et la priorité des diagnostics sont détaillés dans [le relevé de télémétrie moteur](telemetrie-moteur.md) et [le pseudo-C correspondant](image_secondaire_telemetrie.c).

## Lien avec le redémarrage et la récupération

La boucle à `0x9C46` commence par `0x8188`. Cette fonction peut enregistrer 61 octets de paramètres dans des mots de quatre octets, avec un mot réservé à un drapeau optionnel. Une seconde branche enregistre deux valeurs si l’une a changé et répète chaque opération jusqu’au succès rapporté. Les deux branches vérifient que le bit 15 du registre du temporisateur est à zéro.

Le traitement périodique `0x5E9C` accède à l’état et à la temporisation utilisés pour le redémarrage. À chaque tour, la boucle donne la priorité à l’expiration lorsque son drapeau vaut 1 et que le compteur dépasse `48 000`. Sinon, si l’état vaut `4` et que le compteur 16 bits dépasse `800`, elle appelle les deux routines de persistance du marqueur et ignore leur retour, puis demande le reset via `0x4B24`. Ce dernier écrit dans AIRCR et attend le redémarrage. Le traitement du marqueur au démarrage, la sélection matérielle de cette image par le BLE et la récupération après une écriture interrompue restent inconnus.

L’identité textuelle `SZMC-ES-ZM-0283M` est propre à cette image. Pour évaluer la récupération, il faut associer le matériel à l’image retenue et analyser la prochaine étape d’amorçage. C’est à cette étape qu’il reste à établir les conditions d’acceptation d’un firmware et l’existence d’un mécanisme de secours.

## Traçabilité et couverture

- REA `6.9.0` et Rizin en `arm`, `16` bits, image brute mappée à `0`. Les trois observations JSON conservent les commandes, l’empreinte de l’image et les résultats bruts. [Démarrage](preuves-image-secondaire/rea-demarrage.json) · [Boucle et interruptions](preuves-image-secondaire/rea-routines.json) · [Initialisation RAM](preuves-image-secondaire/rea-initialisation.json)
- L’audit reprend les branchements, les chargements signés ou non signés, les seuils stricts et les adresses des états partagés. Les nouvelles lectures REA couvrent la temporisation et les points de branchement, avec Ghidra pour les portions plus longues. [Acquisition et défaut](preuves-image-secondaire/rea-revue-mesures.json) · [Seuils et descripteurs](preuves-image-secondaire/rea-revue-bords.json)
- Ghidra `12.1.3`, import direct `ARM:LE:32:Cortex`, contexte Thumb et points d’entrée établis à partir des vecteurs et du saut de démarrage. Le premier passage a identifié 147 fonctions et 16 103 instructions, avec 146 fonctions décompilées. Un second passage ciblé à `0x5E9C`, avec un délai porté à 60 secondes, a produit le pseudo-code de la dernière fonction identifiée. Les dispatchs indirects des IRQ série sont partiellement résolus. Ces chiffres comptent les fonctions et instructions identifiées par l’analyseur et laissent ouvertes les frontières de certaines fonctions et données. [Inventaire des fonctions et des appels directs](inventaire-secondaire.tsv)
- Les noms fonctionnels et les structures C regroupent les comportements observés. Le modèle C appelle des abstractions pour les opérations matérielles et les portions de protocole dont la sémantique reste ouverte. Les tests portent sur des routines CPU isolées. Le démarrage complet, les IRQ concurrentes et le comportement sur matériel restent hors de ces comparaisons.
- Le calendrier C compilé et la routine Thumb `0x7FEC` concordent sur 16 573 essais, dont les fins de mois sur un cycle de 400 ans en modes 12 et 24 heures. Le décompacteur C à `0x09CC` reproduit les `0x838` octets de RAM observés à partir des `0x35A` octets du fichier, ainsi que 256 blocs synthétiques. Le parcours à `0x09A8` a également été vérifié jusqu’au transfert vers l’environnement d’exécution. [Préparation de la RAM et calendrier](initialisation-moteur.md)
- L’export par plages conserve une entrée pour chacune des 147 fonctions détectées. L’index distingue le texte du décompilateur des contrats observés. [Référentiel de décompilation](decompilation-secondaire/README.md)
- La relecture du runtime ajoute le C de 35 entrées, dont trois points d’entrée de soustraction retrouvés dans les instructions Thumb. Le quotient et le reste, les motifs flottants et les destinations des tables ont été comparés à l’exécution des routines d’origine. [Runtime secondaire et vérifications](runtime-secondaire.md)
