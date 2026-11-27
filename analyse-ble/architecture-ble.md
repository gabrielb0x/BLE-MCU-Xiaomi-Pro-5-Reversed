# BLE de la Xiaomi Electric Scooter 5 Pro

Le **BLE contient le pilote de mise à jour du MCU**. Son application reçoit la mise à jour par GATT, traite les fragments, dialogue avec le MCU par UART et vérifie localement l’authenticité du paquet avant de lui demander sa propre vérification. Les deux contiennent des commandes de vérification et d’activation concordantes. La réponse UART à une commande et le démarrage effectif du MCU sur une nouvelle image sont deux observations différentes.

L’image applicative, initialement opaque à l’analyse d’entropie, est récupérée entièrement par décompression LZMA. Elle contient des chemins source en `.c`, dont `mi_service_server.c`, `mible_secure_auth.c`, `mible_dfu_flash.c` et `gatt_spec.c`. Ces noms, l’ABI ARM et la structure des tables de callbacks établissent le choix du **C embarqué** pour le pseudo-code. La chaîne de compilation exacte reste indéterminée. Le modèle `xiaomi.scooter.5pro` et le nom `RTL8762C` sont présents dans l’application. Les identifiants d’images Realtek et les instructions Thumb-2 concordent avec cette identification. [Documentation Realtek RTL8762C](https://www.realmcu.com/en/Products/RTL8762C-Series)

## Images et adresses

Fichier source `xiaomi.scooter.5pro-ble-2.7.0_0015.bin`, 152 552 octets, SHA-256 `061d34cac06fb31d93ff8f47650cd09d61fa46e7a883b35c23f35cabff1e6df7`.

| Plage ou image | Lecture statique | Repère |
| --- | --- | --- |
| Fichier `[0x0, 0xA000)` | Image Realtek `RomPatch` `0x2792` | Offsets du fichier original |
| RomPatch `[0x400, 0x2FC8)` | Premier bloc lisible, code Thumb-2, littéraux et tables. Le début à `0x400` installe des entrées dans une table en RAM. | Offsets de fichier pour cette vue. Les références PC-relatives restent valides. |
| RomPatch `[0x2FC8, 0x5DC8)` | Bloc de chargement de taille `0x2E00` d’après l’en-tête. Cette position correspond à la différence entre l’adresse de chargement déclarée `0x01805FC8` et le repère flash `0x01803000`. La rupture de structure des octets concorde aux deux extrémités. Le format interne reste opaque. | Source flash non cachée. L’en-tête donne la destination d’exécution `0x00203800`, dont les appels sont présents dans le code lisible. |
| RomPatch `[0x5DC8, 0x9FF4)` | Tables et second bloc Thumb-2. Les références convergent vers `VA = offset + 0x00212004`. Par exemple, l’adresse absolue `0x002186BA` appelée depuis le premier bloc correspond à un prologue à `0x66B6`. Deux appels relatifs du second bloc pointent alors vers le même journaliseur ROM `0x000079B0` que dans le premier bloc. | VA RAM pour le second bloc |
| Fichier `[0xA000, 0x253E8)` | Enveloppe compressée de l’image `AppPatch` `0x2793`. Les douze flux LZMA se décodent en 181 612 octets. | [Format et extraction](format-conteneur.md) |
| AppPatch décodé | SHA-256 `95edba0d2d4a46405bfbb1a433b7ad4c1c72fc1787bc76eefe99a727c711bbae` | `VA = 0x0080E000 + offset décodé`. Entrée Thumb `0x0080E400`, qui lit le pointeur `0x0080E63B` et bifurque vers `0x0080E63A`. |

Les noms `RomPatch` et `AppPatch`, les identifiants et les plages flash cachée/non cachée viennent de la documentation Realtek. Les offsets, appels, tailles et entropies viennent des fichiers analysés. [Manuel OTA, § 3](https://www.realmcu.com/img/ipd/en_638290111802009694.pdf#page=7) · [Manuel du contrôleur flash, § 3.2](https://www.realmcu.com/img/ipd/en_638115661586609232.pdf#page=6)

## RomPatch Realtek

| Ancre | Comportement reconstruit |
| --- | --- |
| `+0x0400` | Installe deux pointeurs dans une structure RAM. Le premier vise `+0x27D6`. Le second est dérivé de la base de l’image Realtek de type `0x2795`, avec conversion d’alias flash et sélection Thumb. |
| `+0x27D6` | Initialise le contexte du correctif et enregistre les routines associées à la ROM. Si aucun type temporaire n’est déjà sélectionné, appelle la routine de recherche pour `0x2791` (SecureBoot), puis `0x2793` (AppPatch). Le double échec aboutit au journal `temp have no valid image`. Une continuation indirecte termine la routine. |
| `+0x2388` | Remet à zéro des champs du contexte DFU et deux variables. Une branche conditionnelle réalise les opérations de fin de DFU avant un redémarrage prévu, dont un appel avec journal de défaillance lié à la protection de blocs flash. |
| `+0x2372`, `+0x24C2` | Référencent respectivement le diagnostic de contrôle d’en-tête et le nom du temporisateur d’attente de paquet. Ces références corroborent le DFU Realtek local. |
| `+0x66EE` / `0x002186F2` | Extrait trois octets d’un identifiant matériel, parcourt une table de descriptions flash, et journalise `RDID` lorsqu’une entrée correspond. |
| `+0x98D4` / `0x0021B8D8` | Traite des variantes d’effacement avec alignement selon la granularité, contrôle l’issue et journalise les échecs répétés. L’interaction exacte avec les appels ROM et les bits d’état demeure partielle. |

Cette logique opère sur les images et la flash du RTL8762C. Les mentions DFU de ce bloc ne suffisent donc pas pour décrire la flash ou le chargeur du MCU moteur.

Les deux plages lisibles contiennent aussi un calcul de phase sur compteur circulaire, des files internes et des aides de traitement de tableaux. Dix entrées ont été comparées au C compilé. [Utilitaires de RomPatch 1 et 2](rompatch-utilitaires.md)

Le second bloc lit deux compteurs, prépare les lignes de phase et initialise la file fixe. Dix entrées du second bloc ont été comparées dans ce lot, y compris le constructeur de lignes déjà identifié statiquement. [Compteurs et ordonnancement du RomPatch 2](rompatch-ordonnancement.md)

Quatre entrées du premier bloc ont été relues pour les recopies d’octets, l’assemblage de champs et les effets de leurs rappels. [Rappels et états du RomPatch 1](rompatch-rappels.md)

Le premier bloc renseigne en RAM les pointeurs vers ces rappels. Six relais du second bloc conservent les arguments, sauvegardent le contexte et appellent leur pointeur en RAM lorsqu’il est renseigné. [Tables du premier bloc](rompatch-tables-rappels.md) · [Relais du second bloc](rompatch-relais-contextes.md)

## UART interne et câble officiel

Dans l’AppPatch `2.7.0_0015`, la télémétrie et la mise à jour du MCU partagent **le même périphérique UART dans les deux sens**. L’image permet de suivre les octets jusqu’au registre du SoC. L’affectation des broches de la prise du câble officiel reste inconnue. [Relevés REA du routage et des journaux](preuves-rea-topologie-uart.json)

| Chemin | Condition observée | Ce que le code établit |
| --- | --- | --- |
| Émission de télémétrie | Le constructeur ordinaire appelle `0x00817300` avec la base `0x40011000`. | Le pilote interroge l’état TX via `0x0080EBFA`, puis écrit dans le registre de données `0x40011024`. L’émetteur de mise à jour `0x0082130C` utilise la même base, le même test et le même registre. |
| Réception série | L’interruption `0x00820D70` appelle `0x0080EB84` pour lire un octet de ce registre. | Dans la branche relue, l’octet rejoint le tampon de télémétrie et, si l’écriture est admise, un tampon circulaire. Le lecteur de mise à jour `0x0082139C` consomme ce dernier. |
| Traitement de la télémétrie | Un événement interne en RAM est distribué par `0x008106F2 → 0x00817372 → 0x0081734A`. | Le récepteur `0x00812476` contrôle la longueur, le délimiteur et une somme additive modulo 256. Les 269 entrées synthétiques soumises à `0x008135AC` en émulation donnent la somme attendue. Cette vérification porte sur une trame de télémétrie. |
| Vérification du paquet de mise à jour | La phase de vérification officielle appelle `0x0082492C` avant d’émettre la demande de vérification au MCU. | Le code BLE compare le build, contrôle le modèle dans le champ OU du certificat développeur, puis vérifie le certificat serveur, le certificat développeur et la signature du paquet. Le CRC de progression intervient pendant le transfert. |

Le build et le champ OU sont examinés dans l’analyseur `0x0082438A`. L’appelant `0x008208D6` tient compte du résultat cryptographique avant d’émettre sa demande. Une capture qui retrouve le format de la télémétrie pourrait rattacher ce trafic au protocole ordinaire. Même un échange identique sur le câble laisserait ouverte la question du composant qui autorise l’installation d’une image. [Chronologie de la mise à jour](#chemin-observé-de-mise-à-jour-du-mcu-via-ble) · [Somme en pseudo-C](pseudo-source-ble-telemetrie.c) · [Comparaison au Thumb](../verifier_routines.py)

### Ce que désigne « factory »

Quatre occurrences ASCII figurent dans l’AppPatch. Trois chaînes sont utilisées par les rappels d’entrée, de sortie et de traitement de l’état `FactoryTest`. La quatrième accompagne une restauration de paramètres applicatifs qui présente 17 demandes de sauvegarde à l’API ROM. L’accès depuis le câble et les garanties du stockage ROM restent indéterminés. [Rappels de la tâche système et effets vérifiés](factory-test.md) · [Relevés REA du premier repérage](preuves-rea-topologie-uart.json)

La recherche a couvert l’AppPatch décompressé, les deux plages lisibles du RomPatch, le bloc principal MCU et l’image moteur. Elle inclut aussi les données initiales de RAM après décompression, soit 3 856 octets pour le BMS et 2 104 pour le moteur. Les termes anglais `cable`, `connector`, `dongle`, `service port`, `factory port`, `external uart`, `service uart`, `factory uart` et `service tool` donnent zéro occurrence dans ces plages, en ASCII et UTF‑16LE, sans distinction de casse et avec séparateur espace, tiret, souligné ou absent. Un connecteur peut exister sans avoir de nom dans le logiciel. Le RomPatch documente un DFU local à la radio. Son bloc opaque et la ROM du SoC limitent toute conclusion sur un chargeur matériel. [Cartographie du RomPatch](#rompatch-realtek) · [Voies série du moteur](../analyse-mcu/image-secondaire.md#attribution-des-deux-voies-série)

## AppPatch Xiaomi

L’application combine le démarrage Realtek, la pile GATT Mijia, la communication série vers le contrôleur, des propriétés de la trottinette et deux familles de mise à jour. Les adresses ci-dessous sont celles de l’image décompressée.

| Sous-système | Routines et traces |
| --- | --- |
| Initialisation | `0x0080E400 → 0x0080E63A` initialise des zones de configuration et des callbacks après un appel ROM et un test d’état. `0x00810D4A` installe la table DFU MCU et initialise temporisateurs et callbacks. |
| Publicité radio | `0x0082B1B4` construit le champ du nom avec au plus 29 octets de texte. `0x0082B224` accepte un intervalle de 100 à 1 000 ms. La multiplication de `0x0082B16C` donne, sur cette plage, le nombre entier d’unités de 625 µs. La routine transmet la même valeur pour les bornes min et max. |
| Services GATT | `0x0081ECE0` compte un attribut de service, puis deux attributs de base par caractéristique et les attributs supplémentaires conditionnels. `0x0081E656` vérifie d’abord le nombre d’emplacements libres parmi quatre, alloue les tables, inscrit chaque service et publie la fin du lot. `0x0082C2AC` distingue les événements OTA des écritures de service Mi à l’entrée du dispatcher. |
| Session et authentification | Les chemins `mible_secure_auth.c` et `mi_crypto_backend_msc.c`, ainsi que les journaux de connexion administrateur et de jeton partagé, situent la couche Mijia. Le test exact commun au contrôle et aux données OTA dans `0x0082C2AC` exige la classe `1` lue à `0x0082C4E0`. Les écrans et événements mobiles associés ne sont pas observés. |
| Propriétés de trottinette | `0x0081AD08` modifie le masque des remontées applicatives. `0x0081B8C8` lit une propriété en mémoire et construit une valeur typée. Dans l’exemple de vitesse à `0x0081CD0C`, la publication exige l’activation de la remontée et une valeur modifiée ou jamais publiée auparavant. Le cache est mis à jour après l’appel de notification. `0x008182A4` et `0x008182D6` retournent vrai en cas d’erreur de stockage ou de relecture du verrou. |
| UART Mijia et UART DFU | `0x0082665C` poste d’abord le message, puis un événement dans une deuxième file. Chaque dépôt produit son propre diagnostic d’erreur. Le chemin de mise à jour utilise aussi un émetteur direct `0x0082130C` et un lecteur à échéance `0x0082139C`. L’émetteur copie les octets sans transformation vers le registre TX. La dernière attente intervient aussi quand la taille est un multiple de 16. |
| Mise à jour de la carte BLE | Les branches RTK NVM autour de `0x0081FBD6` traitent les images locales et le redémarrage du BLE. Le vérificateur distinct `0x00822E28` appelle `0x0082D738` pour analyser le paquet et possède ses propres branches de vérification des certificats et de la signature. L’analyseur émet les diagnostics de paquet non destiné au modèle et de signature absente. |

### Services, événements et temporisateurs

Le [pseudo-source des services BLE](pseudo-source-ble-services.c) retrace la construction des demandes radio, leur passage dans la file GAP et la livraison des événements. Chaque fonction indique l’entrée du binaire qui a servi à la reconstruction.

| Entrées | Comportement vérifié |
| --- | --- |
| `0x0082003A`, `0x00820094` | Même registre de vingt temporisateurs. La recherche d’une entrée libre commence à l’index 0 dans la première variante et à l’index 10 dans la seconde. Une fois la création ROM réussie, l’entrée mémorise l’identifiant et le rappel. |
| `0x00820130`, `0x0082016A`, `0x008200EE`, `0x0082000E` | Programmer mémorise l’argument de rappel. Arrêter laisse l’entrée allouée. Libérer réinitialise les trois champs avant l’appel ROM. L’expiration retrouve l’entrée et transmet l’argument mémorisé au rappel. |
| `0x0081E098`, `0x0081E138`, `0x0081FFFC`, `0x0081E0F8` | Le littéral à `0x00820274` référence le relais ROM de l’expiration. Celui-ci publie un message de type 0 puis réveille la tâche Mi. La réception attend le canal inscrit et le type 0 avant d’appeler `0x0082000E`. La file de messages native comporte vingt entrées de huit octets. |
| `0x0081C6B8`, `0x00827A6E` | Une demande GAP active à la fois. Les autres entrent en fin de file. Le retrait enlève le premier élément et efface le pointeur de fin lors du retrait du dernier. |
| `0x0081C570`, `0x0081C6CA`, `0x0081C6E8` | Expiration de la demande, confirmation de données publicitaires ou confirmation d’un changement d’état du contrôleur. La continuation commune arrête le temporisateur, libère la demande active et traite le prochain élément. Une requête acceptée reçoit un délai de 500 dans l’API de temporisation. L’unité de ce délai reste à rattacher à la configuration RTOS. |
| `0x0081C750`, `0x0081C7BA`, `0x0081C7F2`, `0x0081C85C` | Construction des demandes de démarrage du balayage, de démarrage de la publicité, d’actualisation de ses données et d’arrêt. La taille de la publicité et celle de la réponse au balayage sont plafonnées séparément à 31 octets. |
| `0x0082B838` | À la connexion, mémorise l’identifiant, traite les intervalles puis transmet l’événement aux services. À la déconnexion, établit l’identifiant sentinelle, termine les états de liaison et transmet l’événement au DFU avant le rappel final. Les appels du contrôleur et les interfaces de sécurité sont représentés comme des effets externes. |
| `0x0082FC00`–`0x0082FEBC` | Construit les valeurs Mi en RAM avec huit octets de stockage et un type dans le format natif. L’objet texte possède un bloc séparé, borné à 1 024 octets ou à une limite explicite plus petite. Son contenu est accompagné d’une longueur. La libération traite d’abord le bloc de texte puis l’objet. |
| `0x0082936C`, `0x008293D8` | Recherchent la première occurrence d’une sous-chaîne ou d’un octet. Le parcours d’octets renvoie immédiatement une absence pour une plage vide. Le parcours de sous-chaîne renvoie l’adresse initiale pour un motif vide. |

Les structures du C représentent les champs par leur rôle. Le registre des temporisateurs, les tailles de copie, les codes de retour et les conditions de progression proviennent des instructions relues. L’agencement mémoire des objets de lecture repose sur les types du C hôte. [Relevés REA des services](preuves-services-ble.json)

Le module comporte 42 définitions C, y compris les auxiliaires qui regroupent des blocs répétés. Le littéral de conversion des intervalles à `0x0082B9A4` donne le même résultat entier que le C pour les 65 536 entrées non signées de 16 bits. En émulation Thumb isolée, 282 cas de recherche d’octet et 261 cas de recherche de sous-chaîne concordent avec les deux fonctions C compilées et une référence Python. Ces essais visent notamment la première occurrence, l’absence, les plages et motifs vides, les octets supérieurs à 127 et l’arrêt au premier octet nul. [Relevés REA et résultats de vérification](preuves-services-ble.json)

Pour le détail des sorties ordinaires et des calculs associés, consulter [la cartographie de la télémétrie, des annonces et de l’afficheur](telemetrie-sortante.md) et [le pseudo-C des calculs BLE](pseudo-source-ble-telemetrie.c).

## Chemin observé de mise à jour du MCU via BLE

1. **Entrée GATT.** Pour le contrôle, `0x0082C2AC` notifie l’acceptation ou le rejet selon la classe de session. En cas d’acceptation, la notification précède l’appel à `0x00823372`. Celui-ci vérifie la présence du tampon, la taille minimale et l’égalité entre la taille annoncée et reçue. Cette acceptation GATT indique le passage de la condition de session. Les données OTA sont transmises sous la même condition au récepteur à états `0x00823762 → 0x00830E54`. Leur rejet dans cette branche arrive sans réponse émise par le dispatcher.
2. **Dialogue et transfert.** `0x00823E80` inscrit les callbacks de reprise, fragment, vérification et activation. `0x00820A0A` mémorise séparément l’attente de l’acquittement de préparation et l’attente de la fin du transfert XMODEM. Chaque attente peut se poursuivre au prochain appel sans réémettre l’opération en cours. Une réponse finale remet le dialogue à son début. `0x0082144E` et `0x0082169C` forment la paire d’émission et de lecture utilisée par les dialogues.
3. **Progression et reprise.** `0x008237FC` interroge le MCU sur le dernier index, le CRC32 et le total reçu. Après confirmation d’un fragment, `0x0082388E` calcule le CRC32 et met à jour le dernier index. Un premier fragment réinitialise le CRC et le compteur d’octets. Pour les autres, le compteur n’augmente que quand l’index est supérieur au précédent. Le CRC est recalculé pour tout fragment qui atteint cette branche de confirmation. L’enregistrement du relevé de progression dans `0x00820850` ouvre un second dialogue. Si cet enregistrement échoue, l’erreur est journalisée et le traitement du fragment se termine quand même. Le CRC32 de transport est compatible avec le CRC32 réfléchi standard, comme confirmé par l’exécution isolée de la routine `0x00831FD0` sur des entrées synthétiques. [Vérificateur de routines](../verifier_routines.py)
4. **Vérification locale.** `0x00823996 → 0x008208D6 → 0x0082492C` vérifie le paquet avant de demander au MCU de vérifier. `0x0082438A` analyse le bloc d’authentification et compare le numéro de build candidat au build BLDC. Le code compare le sujet du certificat développeur à des libellés autorisés, dont `xiaomi.scooter.5pro`. L’extraction réussie de la signature est suivie de la finalisation du condensat, dans `0x00824264`, avant le retour de l’analyseur. `0x0082492C` vérifie ensuite le certificat serveur, le certificat développeur, puis la signature du paquet. Un échec interrompt cette tentative avant la requête de vérification au MCU. Le PID `0x50D3` est journalisé. Le contrôle de modèle confirmé dans cette branche porte sur le sujet du certificat.
5. **Acquittement et activation.** La vérification locale réussie permet d’envoyer la demande de vérification au MCU. `0x00823996` distingue une attente, un succès et l’épuisement des tentatives. `0x00823A34` lance une phase d’activation distincte et publie un événement de début de tentative avant d’interroger le MCU via `0x00820892`. Après un acquittement, le callback publie le résultat positif. Si les tentatives s’épuisent, l’état devient un échec et le callback envoie une notification d’erreur. Les deux cas finaux renvoient le même code interne de **traitement terminé**. L’acquittement de l’UART ne renseigne pas sur le prochain démarrage du MCU.
6. **Déconnexion et fermeture.** `0x0082B838` appelle `0x00823774` au moment de la déconnexion. L’état 4 préservé ici provient du succès de la vérification du paquet **radio** dans `0x00822E28`. La déconnexion y efface l’indicateur de connexion. Les autres états DFU actifs examinés passent en échec. Le callback de fermeture `0x00823F30` attend la fin du traitement interne, puis attend que la file d’événements soit vide si la connexion reste active. Il signale ensuite la fin et arrête, libère puis efface le temporisateur.

Cette mise à jour officielle constitue un chemin documentable vers le MCU, avec reprise partielle et contrôles de version et de signature. Un firmware modifié accepté par cette voie devrait satisfaire ces contrôles avant que le comportement du chargeur puisse être vérifié. Ces fichiers ne démontrent pas qu’une image modifiée serait acceptée ni qu’il existe une récupération fiable après une interruption durant l’activation.

## Couverture de la reconstruction

L’[export C indexé par adresse](decompilation/README.md) détaille la restitution des 1 243 entrées de l’AppPatch et des deux blocs lisibles du RomPatch.

REA 6.9.0 a fourni l’entropie des deux représentations et des preuves de désassemblage Thumb via son adaptateur Rizin. L’intégration Binwalk de REA a refusé la demande sous Windows. Son intégration Ghidra sous Windows a aussi refusé l’ELF ARM d’analyse. Ghidra 12.1.3 a donc été utilisé directement en mode headless avec le processeur `ARM:LE:32:Cortex`, sur les blocs reconstruits localement. L’ELF intermédiaire ne modifie pas les octets de l’AppPatch. Il ajoute une carte d’adresses et le mode de désassemblage. Des points d’entrée candidats ont été ajoutés à partir des appels Thumb et pointeurs de fonction observés.

- **AppPatch** — 941 routines candidates inventoriées et 941 sorties textuelles de décompilation obtenues. Parmi elles, 159 ont été décompilées dans une passe ciblée sur les références et l’entrée. Les avertissements incluent des adresses ROM hors de l’image, des données non résolues et des blocs de contrôle incomplets. Les corps de fonctions retrouvés ne constituent pas une couverture d’exécution et certaines frontières sont estimées.
- **RomPatch** — 168 candidats dans la première plage, référencés avec des offsets de fichier, et 134 candidats dans la deuxième avec leur adresse RAM corroborée. Les 302 candidats ont produit une sortie textuelle. Le bloc intermédiaire opaque, les branches indirectes et la ROM du SoC laissent des transitions non résolues.
- **Livrables** — le [pseudo-code C](pseudo-source-ble.c) comporte 31 définitions de fonctions. Il reconstruit les chemins retenus pour le démarrage, la publicité radio, les services GATT, le transport, la reprise, la validation, la déconnexion et la persistance. L’[inventaire](inventaire-fonctions.tsv) localise les candidats de l’analyse automatique et consigne les résultats de décompilation. Le [registre de preuves](preuves-rea.tsv) rattache les premiers points de désassemblage à leur identité REA.

La chaîne OTA et les chemins matériels ont été étudiés statiquement. Une capture GATT ou UART, la ROM du circuit et des observations sur la trottinette seraient nécessaires pour confirmer les parcours après activation. Le format interne du bloc opaque du RomPatch reste à établir.

### Validation de la reconstruction C

La révision a confronté le C à neuf nouveaux relevés Thumb de REA/Rizin et aux corps décompilés dans Ghidra. Tous les relevés partent de l’AppPatch dont le SHA-256 commence par `95edba0d`. Ils donnent les instructions, les adresses et les identifiants de preuve nécessaires pour refaire la comparaison. [Relevés de révision REA](preuves-revue-ble.json)

| Points relus | Rôle des vérifications |
| --- | --- |
| `0x0082C2AC`, `0x0081ECE0` | Famille d’événement contrôlée avant le routage d’attribut. Taille de la table GATT dérivée des caractéristiques et de leurs descripteurs. |
| `0x0082B16C` | Conversion de l’intervalle de publicité. La division dans le C a été comparée à la multiplication du binaire pour les 901 valeurs admises. |
| `0x008237FC`, `0x0082388E` | Attente, erreur transitoire, fin de lecture, calcul du CRC de progression et acquittement distinct de la persistance. |
| `0x00823A34`, `0x00823774`, `0x00823F30` | Résultat d’activation distinct de la fin du callback. État DFU à la déconnexion puis conditions et ordre de fermeture. |
| `0x0081CD0C` | Conditions de publication des valeurs et cache du dernier état transmis. |

La syntaxe C a été vérifiée avec pycparser. Pour la routine pure CRC32, 36 essais en émulation Thumb ont comparé le résultat du binaire avec `zlib.crc32`, en faisant varier les données et la valeur de départ. Les résultats concordent pour ces essais. Les dépendances externes et les structures RAM dans le C servent à la lecture des fonctions. Les callbacks indirects, les appels ROM et le déroulement complet d’une mise à jour sur carte restent partiellement couverts. [Vérificateur de routines](../verifier_routines.py)
