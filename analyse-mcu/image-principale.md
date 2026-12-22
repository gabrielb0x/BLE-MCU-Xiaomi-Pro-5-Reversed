# MCU 0007 · Image principale DEPRD5C

Le fichier `xiaomi.scooter.5pro-mcu-0007.bin` contient deux images exécutables. L’image principale DEPRD5C présente les fonctions d’un système de gestion de batterie (BMS). Elle acquiert les tensions de cellule, le courant et la température, puis suit la charge. Son service de mise à jour sur UART reçoit des données, les contrôle, les dépose en flash SPI externe et consigne la fin de réception en flash interne avant un redémarrage. L’installation au démarrage, le traitement d’une coupure pendant l’installation et l’acceptation d’une image modifiée restent indéterminés.

Voir [le format du conteneur](format-conteneur.md), [l’image secondaire](image-secondaire.md), [le pseudo-code C](image_principale_pseudo.c), [le référentiel par adresse](decompilation-principale/README.md), [l’inventaire des fonctions](inventaire-principal.txt), [les premières preuves REA](preuves-rea-principal.json) et [les preuves REA de relecture](preuves-rea-principal-relecture.json).

La revue par fonction documente l’acquisition DMA, la conversion, la publication des mesures, les diagnostics sélectionnés et l’interpolation avec leurs appelants, entrées et effets. Les comparaisons bornées sur routines natives confirment notamment que les permutations de la fenêtre ADC peuvent laisser des valeurs dans le désordre. [Revue des mesures et diagnostics](revue-fonctions-principales.md)

## Chargement et architecture

- **Fichier** — 149 504 octets, SHA‑256 `ddcd65400c4fbdb45cb4cdbec2e812026d7bc6cb755fd9dd0180800caed5f9b8`.
- **Adresses de l’image principale** — ajouter `0x08002000` à un offset fichier du premier sous-conteneur. Le vecteur à l’offset `0x1000` se place donc à `0x08003000`. Le premier mot donne le MSP initial `0x20004E40`, le second l’entrée Thumb `0x0800315D`. Une des branches du démarrage écrit effectivement `0x08003000` dans `SCB.VTOR` à `0xE000ED08`. La même translation mène du vecteur partagé `0x08003177` à la boucle d’attente à l’offset `0x1176`.
- **Cible probable** — ARM Cortex‑M4F, Thumb/Thumb‑2 little endian. `0x08013CB4` active CP10 et CP11 dans `SCB.CPACR`. Les bus RCC/flash, l’ADC à `0x40020800` avec disponibilité testée à `+0x58` bit 5, le UART5 à `0x40015400` et 66 vecteurs externes correspondent au profil NSING **N32G43x**. La référence exacte et la révision du composant restent à établir sur la carte. [Manuel NSING N32G43x](https://nsing.com.sg/uploads/Microcontrollers/N32G435xx_V2.5.0/3-User_Manual/EN_UM_N32G43x_Series_User_Manual_V2.5.0.pdf) · [Guide ADC NSING](https://nsing.com.sg/uploads/MCUProducts/N32G432/Chip_Documentation/User_Guide/EN_UG_N32G4x_N32L4x_Series_ADC_User_Guide.pdf)
- **Langage probable** — C embarqué, avec des amorces assembleur. La table des régions, les boucles d’expansion et de mise à zéro de RAM, le passage de paramètres et les pilotes à registres sont compatibles avec la bibliothèque C d’Arm et un lien par *scatter loading*. Le compilateur et sa version restent inconnus. [Placement des sections avec le linker Arm](https://developer.arm.com/documentation/dui0474/f/image-structure-and-generation/section-placement-with-the-linker?lang=en)

Les adresses de code ci-dessous sont données avec le bit Thumb effacé. Le mapping sert à lire cette image. Les limites des partitions de l’appareil et le contenu de la flash avant `0x08002000` restent inconnus.

## Démarrage et tâches

| Adresse | Fonction observée ou rôle déduit |
| --- | --- |
| `0x0800315C` | Vecteur de reset. Appelle le code d’initialisation matérielle, puis branche vers l’amorce d’exécution. |
| `0x08013CB4` | Accès FPU, initialisation de l’horloge et de la flash, puis installation du vecteur d’interruptions. |
| `0x08003148`, `0x080034C4` | Rétablit le MSP et applique une table de deux entrées à `0x0801AD28`. La première décompresse les données initialisées vers `0x20000000` sur `0xF10` octets. La seconde met à zéro `0x3F30` octets à partir de `0x20000F10`. |
| `0x0801907A` | Initialise le planificateur, les données, les périphériques et les états de l’application. Enchaîne dans une boucle de traitement des tâches. |
| `0x0800BA44`, `0x08006BC0`, `0x08006C84` | Prépare six emplacements de 16 octets, enregistre quatre callbacks et planifie leur première exécution à quatre ticks. |
| `0x08005600` → `0x0800E708` | Calcule le rechargement SysTick à partir de la fréquence AHB divisée par 1 000, moins un. Si la valeur tient sur 24 bits, la routine charge le registre, fixe la priorité, efface le compteur courant et active SysTick avec l’horloge du cœur et l’interruption. La période visée est 1 ms. Pour le chemin nominal de démarrage, le lecteur calcule 16 MHz et le rechargement vaut 15 999. [Fréquences calculées](horloges-bms.md) |
| `0x08013CAC` → `0x08006C14` | Avance le compteur et marque les tâches échues. À partir du seuil `0xFFC91170`, la routine retranche ce seuil au compteur et aux échéances distinctes de `UINT32_MAX`, avec des opérations modulo 2³². Le recalage conserve les indicateurs déjà prêts. |
| `0x08006CBC` | Compte chaque parcours, y compris un parcours sans tâche prête. Extrait la première tâche prête par ordre d’emplacement, mesure son retard, retire son échéance et appelle son callback hors section critique. |
| `0x08014A64`, `0x080149B4`, `0x080148E4`, `0x08014A78` | Quatre callbacks qui se reprogramment respectivement après 1, 10, 100 et 500 ticks. Les trois derniers distribuent aussi des traitements par rotation. |

Les sections critiques comptent les imbrications dans un mot partagé (`0x08004D1C`, `0x08004D34`). L’entrée désactive les interruptions au passage de zéro à un. La sortie les réactive quand le compteur vaut un ou zéro. Les quatre callbacks sont chargés sous forme de pointeurs Thumb par `0x0800BA44`. La première programmation intervient avant l’activation de SysTick par `0x08005034`.

| Callback | Travail établi |
| --- | --- |
| 1 tick, `0x08014A64` | `0x080144C0` entretient et dépile les deux voies série en modes 0, 2 et 4. Un autre traitement rapide via `0x080062B8` passe en modes 0 et 1. |
| 10 ticks, `0x080149B4` | Appelle la supervision `0x08014470`, puis avance une phase sur dix. La garde matérielle apparaît dans le traitement de phase 1, avec des conditions supplémentaires liées au mode. |
| 100 ticks, `0x080148E4` | Deux compteurs de phase indépendants tournent sur cinq et dix passages. La première rotation regroupe notamment le service I²C et l’ADC. |
| 500 ticks, `0x08014A78` | Quatre phases. Les phases 1 et 3 appellent `0x0801469C`, qui traite l’inactivité du transfert et compte les passages avant redémarrage quand le mode le permet. |

Le byte de mode qui conditionne ces tâches est lu à `0x20000035`. Le sélecteur de la machine d’états de `0x08013DE8` est à `0x2000002E`. Les numéros de mode dans le C gardent leur valeur observée. Leur sens physique complet reste à établir.

## Périphériques et supervision

`0x080049E8` parcourt 24 pointeurs Thumb dans la RAM initialisée. Les callbacks de lecture autour de `0x080041F0` remplissent treize champs de tension de cellule en RAM. Les champs de courant, de température et d’état sont regroupés avec ces tensions par `0x0800ABEC`. Les registres de lecture correspondent aux tensions des canaux 1–12 et 16, au courant CC2 et à la température TS1 du protocole BQ76952. Le rapprochement identifie le protocole du moniteur. La référence physique de la puce reste à confirmer. [Relevé REA/Rizin](preuves-rea-role-batterie.json) · [Manuel technique Texas Instruments](https://www.ti.com/lit/ug/sluuby2b/sluuby2b.pdf)

Les mesures et l’intégration du courant à `0x08008618` et `0x080103EC` étayent le rôle BMS de DEPRD5C. Le balayage ASCII et UTF‑16 des mots-clés liés au régulateur et au mode développeur n’a donné aucun résultat dans cette image. La variable appelée « mode » dans `0x0801469C` suit notamment l’état de réception d’une mise à jour. Aucun lien avec le réglage de régulateur du BLE n’a été établi dans DEPRD5C.

| Sous-système | Points vérifiés dans l’image |
| --- | --- |
| USART1 et USART3 | Les IRQ 37 (`0x08014FD0`) et 39 (`0x08014FD8`) entrent dans deux routines de réception DMA, `0x08014B50` et `0x08014D90`. Chacune suspend le DMA, calcule une longueur depuis le décompte restant et cherche un emplacement libre parmi trois trames de capacité 150 octets. Producteur et consommateur commencent leur recherche après le même index du dernier emplacement consommé. Le DMA est réarmé même quand la file est pleine. Les adresses USART sont `0x40013800` et `0x40004800`. |
| Analyse des messages | `0x08006B04` retire au plus une trame USART1 par appel. `0x08006A4C` réserve la branche de transfert aux trames reconnues par `0x08017A60`. Les autres passent par la sélection d’une famille, puis les callbacks de décodage, traitement et encodage (`0x0800C6B0`). Le second USART suit son propre analyseur d’état avec contrôle d’intégrité (`0x08006A30` → `0x0800FF10`). La destination physique des deux bus reste à confirmer. |
| ADC et DMA | `0x0800375C` initialise une séquence de deux voies et `0x08003670` configure le transfert depuis le registre de résultat ADC `0x4002084C`. `0x0800378C` attend la disponibilité puis la fin de calibration en réutilisant le même compteur. Les seuils de boucles sont 5 000 et 1 000, avec échec au dépassement. L’initialisation de carte continue après cet appel sans consulter son retour. |
| I²C | `0x0800D978` et `0x0800DB14` réalisent des séquences lecture/écriture par le bus associé à `0x40005800`. Le firmware suit le résultat des échanges et met à jour un état après plusieurs erreurs consécutives. Les IRQ 33 et 34 pointent sur des wrappers de pilote. |
| Supervision de l’état | `0x080066EC` lit sept octets répartis dans quatre blocs de RAM et calcule six sorties booléennes, dont trois groupes et leur agrégat. Le C reconstruit les masques et la dépendance entre sorties. Les familles appelées par `0x08013978`, `0x08013998` et `0x080139C4` appliquent des seuils et temporisations. `0x08013DE8` orchestre les états d’alimentation et traite le cas d’une réception de mise à jour. Le lien entre chaque bit et un capteur, une alerte d’écran ou une action de traction reste à établir. |
| Watchdog | `0x08005034` et `0x080143D4` rechargent la garde à l’adresse `0x40003000`. Des accès GPIO/EXTI, RTC et registres d’alimentation sont aussi visibles dans les fonctions périphériques. |
| Données persistantes | `0x0801530C` restaure un enregistrement de l’horloge RTC. `0x0800F878` sauvegarde cet enregistrement sur deux emplacements SPI. L’ordre des octets et la logique de secours sont détaillés ci-dessous. |

Le rapport de l’image secondaire documente les observations spécifiques à celle-ci. Pour l’image principale, les preuves couvrent la supervision, les échanges, les mesures et les états. Elles ne permettent pas d’attribuer à une routine précise la commande des trois phases moteur.

### Initialisation des mesures

`0x08013894` initialise le contexte, puis interroge `0x080064C0` après 51 passages de l’étape d’attente. Un contrôle réussi ouvre une seconde attente de 101 passages. Dix contrôles infructueux positionnent un drapeau et avancent directement à l’étape d’application. L’étape d’application appelle `0x08008FC0` une fois. Le passage suivant marque l’initialisation terminée. L’appel a lieu depuis le callback de supervision, seulement pour certains modes. Les compteurs décrivent donc des nombres de passages et peuvent être suspendus. L’identité physique des mesures testées et leurs unités restent à établir.

### Enregistrement de l’horloge

`0x0800AA90` lit la date puis l’heure à partir des registres RTC `0x40002804` et `0x40002800`. Les aides de conversion `0x0800E9A8` et `0x0800E9BE` transforment les valeurs entre décimal compacté (BCD) et entier. Les sept octets utiles sont seconde, minute, heure, jour, mois, année et jour de semaine. Le huitième octet est le CRC-8 calculé par `0x0800A7F8` avec polynôme `0x2F` et initialisation à zéro.

Au démarrage, `0x08003DF4` appelle `0x0801530C` après le contrôle du composant SPI. Après erreur de lecture ou de CRC sur la première copie, la routine attend puis lit la seconde. Si une copie est valide, `0x08012A5C` applique la date en premier et règle l’heure après succès. La sauvegarde `0x0800F878` efface les deux emplacements avant de commencer l’écriture et tente au plus trois fois l’écriture de chaque copie. Une coupure pendant cette sauvegarde peut donc toucher les deux copies de l’heure.

### Les deux réceptions série du BMS

L’IRQ 37 (`0x08014FD0 → 0x08014B50`) traite les réceptions du périphérique `0x40013800`. L’IRQ 39 (`0x08014FD8 → 0x08014D90`) fait de même pour `0x40004800`. Les deux chemins utilisent des tampons DMA distincts. Dans les états applicatifs 0, 2 et 4, `0x080144C0` appelle successivement les deux services d’émission puis les deux services de réception. Les deux interfaces sont donc prises en charge dans les mêmes états ordinaires du BMS. [Relevé REA des IRQ et de l’ordonnanceur](preuves-rea-topologie-uart.json)

Le trajet de réception de l’image établit les contrôles de séquence et de CRC des données stockées. L’autorisation au démarrage dépend aussi de code en amont des vecteurs applicatifs fournis à `0x08003000`. Le routage entre ces USART et la prise du câble officiel reste indéterminé. [Structure du paquet](format-conteneur.md) · [Réception et transfert](#réception-et-transfert-de-limage-principale)

## Exposition des mesures par la liaison série

`0x08005994` parcourt 58 descripteurs initialisés en RAM. La branche de lecture à `0x08007DD8` accepte le type de 42 d’entre eux. Cinq descripteurs de ce groupe appellent un rappel de préparation avant copie. Le chemin borne la longueur via `0x08005700`, prépare la réponse à `0x080058EC` et transmet par la file et le DMA (`0x080151FC → 0x08014C24`). Le comportement des descriptions repose sur la table chargée dans ce firmware.

Les sources recoupées comprennent les **13 tensions de cellule** et les deux températures signées calculées par `0x0800ABEC` et `0x0800AB10`, des statistiques thermiques et historiques utilisées par `0x0801293C`, ainsi que des mesures de courant et des blocs de diagnostic. Ces données appartiennent à la voie de lecture série du BMS. Le raccord avec les champs mis en file par le MCU moteur reste ouvert au niveau de la carte et des versions. [Relevé REA des descripteurs et de la lecture](preuves-rea-telemetrie-bms.json) · [Télémétrie du moteur et groupes relayés](telemetrie-moteur.md)

## Réception et transfert de l’image principale

Le chemin le mieux établi va de l’IRQ USART1 au stockage de transit. Il se distingue du contrôle cryptographique éventuel fait côté BLE ou par le chargeur d’amorçage.

1. **Entrée et dispatch.** `0x08014B50` dépose une trame reçue dans la file. `0x08006B04` la retire, `0x08006A4C` infléchit le chemin vers `0x08017A60` et `0x08017B84`. Le premier accepte des requêtes courtes de la table textuelle ou décode un bloc binaire. Le binaire vérifie un indice et son complément, la longueur de charge utile et un CRC‑16 de polynôme `0x1021` avec initialisation zéro (`0x08005B82`).
2. **En-têtes et état de réception.** `0x08017F00` distingue paquet déjà vu, paquet attendu et erreur de séquence, puis sélectionne l’étape de réception. `0x08017D14` lit taille et CRC attendus. `0x08017918` confronte l’identifiant **DEPRD5C**, également présent dans le sous-conteneur du fichier, et impose un alignement de la longueur qu’il lit. `0x08017FFC` remet à zéro l’état transitoire à l’expiration du délai.
3. **Stockage de transit.** `0x080139E4` regroupe les blocs en pages de 2 048 octets. La branche de programmation s’exécute si la page est remplie ou si l’appelant indique un bloc final. Elle prépare l’emplacement, calcule le CRC source puis compare la relecture. Une programmation ou une comparaison en échec entraîne un second essai. Le tampon est réinitialisé à la réussite de la page. La pile SPI recourt au registre `0x40013000` (`0x08012870`), avec lecture d’identifiant du composant à `0x0800A3E4`.
4. **Fin de réception.** Après acceptation du bloc par le stockage, `0x08017DF4` avance le CRC continu. La branche du dernier bloc calcule les CRC des deux listes de pages, puis compare ces résultats et le CRC du transfert. Elle marque l’échec si les contrôles ou l’écriture des métadonnées échouent. Le drapeau de fin est posé après l’écriture réussie de l’enregistrement interne de 20 octets.
5. **Redémarrage.** Les phases 1 et 3 du callback lent appellent `0x0801469C`. Les modes 0 et 4 permettent à cette routine de faire avancer `0x08017CE0`. Après trois passages avec le drapeau de fin actif, le code sauvegarde l’heure via `0x0800F878`, puis `0x0800FD80` demande un reset système via `SCB.AIRCR`. La reprise de l’installation dépend du chargeur au redémarrage.

### Effet des commandes textuelles

Les libellés sont présents dans la table en flash à partir de `0x0801A93C`. `0x08017A60` classe le message, `0x08017B84` sélectionne la réponse et `0x08017C94` la recopie avant émission. Dans cette branche textuelle, `down dfu_verify` et `down dfu_active` sélectionnent tous deux le premier texte de la table de réponse, `ok\r`. La pose du drapeau de fin, la comparaison des données reçues et l’écriture d’un enregistrement sont démontrées sur la branche **binaire** de fin de transfert. Un `ok` à la commande textuelle seul ne prouve donc ni l’intégrité d’une image ni son installation. Les effets de ces requêtes sur le firmware BLE sont détaillés dans son propre rapport.

### Ce que cela implique pour le risque de briquage

| Situation | Ce que démontre l’image principale |
| --- | --- |
| Bloc illisible, séquence inattendue, intégrité invalide | Il existe des branches de refus et des contrôles de transfert. |
| Page SPI divergente | Relecture avec CRC, deuxième essai puis échec si la divergence persiste. |
| Transfert interrompu avant la fin | L’état de réception comporte un délai et une procédure de réinitialisation. Le traitement des données déjà écrites après une coupure électrique reste inconnu. |
| Coupure durant l’enregistrement ou après la demande de reset | La routine interne efface puis programme la page de métadonnées. Un journal transactionnel ou une image de secours ne sont pas établis par ce chemin. |
| Démarrage avec un binaire modifié | Les CRC démontrent l’intégrité de transport. Signature, politique de version, version de carte et récupération au démarrage restent à confirmer. |

## Couverture et reproductibilité

1. **REA 6.9.0 avec Rizin 0.9.1**, entrée brute au mapping ci-dessus avec mode ARM 16 bits (Thumb). Les acquisitions confirment les vecteurs, les amorces, les chaînes, l’initialisation, l’ordonnanceur, l’ADC, le SPI et le chemin vers le reset. L’inventaire REA identifie 202 entrées de fonctions à partir de points d’entrée sélectionnés. Les 202 adresses figurent aussi dans l’inventaire Ghidra. Le désassemblage ciblé ajoute la mise à zéro RAM en `0x08018168`, appelée indirectement au démarrage. REA a vérifié le SHA‑256 avant et après les commandes.
2. **Ghidra 12.1.3 headless**, moteur utilisé directement en complément. Le provider natif REA Windows ne prend pas en charge l’image Cortex‑M brute. Import de la tranche fichier `[0x00000, 0x19800)`, base `0x08002000`, langage `ARM:LE:32:Cortex`, mode Thumb et vecteurs d’amorce. 777 fonctions détectées et 777 rendus de décompilateur obtenus, 33 899 instructions reconnues par Ghidra et 82 180 adresses dans les corps de fonctions récupérés. Les routines d’exception, les cibles indirectes, la frontière entre données et code et les prototypes peuvent rester incomplets.
3. **Lecture manuelle** des points d’entrée du démarrage, des interruptions, des tâches, du flux de mise à jour et des sous-systèmes identifiés. Le C distingue les fonctions reconstruites des appels externes à des pilotes ou à des sous-systèmes encore partiellement compris. Les noms descriptifs sont des annotations. L’inventaire donne la provenance des entrées restantes.
4. **Vérifications bornées hors matériel.** La routine native `0x080066EC` et le modèle des six sorties coïncident sur 358 entrées, dont chaque bit des sept octets testé isolément. Le CRC-8 natif et le modèle coïncident sur 131 vecteurs. Le lecteur `0x0800AA90` produit les sept octets attendus sur 130 dates et heures avec registres RTC simulés. Le CRC-16, le recalage des échéances et l’initialisation de la RAM sont aussi comparés à des modèles indépendants en émulant des routines isolées. [Vérificateur des routines partagées](../verifier_routines.py)

Preuves REA principales dans le fichier JSON joint.

- Vecteurs et démarrage — `ev_1df225d2796b6379829e997657555b2054253950a5a91157694fc23eacc0c1f1`.
- Initialisation RAM, ordonnanceur et reset — `ev_3c28d14402db96520203835a666ef7dff49cd56ddcd53115e61463210ee503eb`.
- Inventaire à partir des entrées choisies — `ev_baa0952558b25348733d7339853ed313290542911830cbdaf367ad260e0a9975`.
- Mise à zéro RAM, routine CRC‑16 et octets des libellés — `ev_9690e22d71ef8e201440a6999c63a205cf1c072f9ef18f2848c71ed99608f5ea`.

Preuves de la relecture dans le second fichier JSON.

- Seuil d’horloge, initialisation des tâches, lecture de file UART et CRC-8 — `ev_a1b1e6056380854e23572c0bf5d4e77e88a9ea89fa38a4457f84c4e3bc6d2a92`.
- Registres RTC, conversions BCD et phases lentes — `ev_1903d1bd3a49032f6719600153db920e560eb9546f2dee2d4159d1229b36fefd`.
- Agrégation des défauts et réception DMA — `ev_bd9b99386e0f7153797e791df3cdb8e65df66eb63020c45240c945fc66ddc23b`.
- Configuration SysTick, init de la carte et registres d’état distincts — `ev_8ed1ad9a3be227fbf69d42ba1d0a2dc28ff7fff2d8541fc223fb82eccfe1d074`.
