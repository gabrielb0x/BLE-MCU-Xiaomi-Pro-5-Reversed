# Xiaomi Electric Scooter 5 Pro — MCU 0007 et BLE 2.7.0_0015

[Progression du reverse et références par image](../README.md#progression-du-reverse)

**Le firmware BLE contient un chemin de mise à jour du MCU.** L'AppPatch Realtek reçoit les données via GATT et possède un relais UART/XMODEM avec le contrôleur. Avant d'envoyer au MCU sa demande de vérification, la branche étudiée vérifie localement le paquet, dont le modèle, la version et la signature. Les deux binaires permettent d'expliquer ce trajet. L'acceptation d'un firmware modifié et la récupération après un échec de démarrage restent à établir. Xiaomi documente la mise à jour du modèle depuis Xiaomi Home. [Xiaomi Electric Scooter 5 Pro](https://www.mi.com/global/product/xiaomi-electric-scooter-5-pro/)

## Recherches par fichier

| Entrée | Images retrouvées | Pseudo-source |
| --- | --- | --- |
| `xiaomi.scooter.5pro-mcu-0007.bin` | Application principale liée à `0x08003000` et deuxième application liée à `0x00000000`. Chacune possède ses vecteurs, son démarrage et son espace d'adressage. | C embarqué. [Conteneur](../analyse-mcu/format-conteneur.md) · [Image principale](../analyse-mcu/image-principale.md) · [C principal](../analyse-mcu/image_principale_pseudo.c) · [Image secondaire](../analyse-mcu/image-secondaire.md) · [C secondaire](../analyse-mcu/image_secondaire_pseudo.c) |
| `xiaomi.scooter.5pro-ble-2.7.0_0015.bin` | RomPatch Realtek et AppPatch RTL8762C. L'AppPatch a été décompressé à partir des douze blocs LZMA du fichier. | C embarqué. Plusieurs chemins de fichiers d'origine en `.c` subsistent dans l'AppPatch. [Conteneur](../analyse-ble/format-conteneur.md) · [Architecture](../analyse-ble/architecture-ble.md) · [C BLE](../analyse-ble/pseudo-source-ble.c) |

REA 6.9.0 a servi aux empreintes, aux mesures d'entropie et aux observations avec Rizin. Ghidra 12.1.3 a été utilisé directement pour la décompilation ARM, avec les cartographies vérifiées pour chaque image. Un rendu a été obtenu pour les 777 fonctions détectées dans le MCU principal, les 147 du MCU secondaire, les 941 de l'AppPatch et les 302 des plages lisibles du RomPatch. Les fichiers C annotés reconstruisent les chemins étudiés manuellement. Les inventaires conservent aussi les adresses dont le rôle reste à établir. [Inventaire MCU principal](../analyse-mcu/inventaire-principal.txt) · [Inventaire MCU secondaire](../analyse-mcu/inventaire-secondaire.tsv) · [Inventaire BLE](../analyse-ble/inventaire-fonctions.tsv)

## Référentiels C par adresse

Les référentiels donnent une entrée à chaque fonction reconnue, avec un fichier et un numéro de ligne. Ils complètent le C annoté par les rendus de décompilation et par des contrats pour certaines opérations de transfert, d’authentification et de flash. Les noms d’origine et les types que l’outil n’a pas pu déduire restent inconnus.

| Image | Entrées | Accès |
| --- | ---: | --- |
| MCU principal DEPRD5C | 778, dont une routine auxiliaire confirmée via REA | [Référentiel MCU principal](../analyse-mcu/decompilation-principale/README.md) |
| MCU secondaire SZMC-ES-ZM-0283M | 147 | [Référentiel MCU secondaire](../analyse-mcu/decompilation-secondaire/README.md) |
| BLE AppPatch et plages lisibles du RomPatch | 1 243 | [Référentiel BLE](../analyse-ble/decompilation/README.md) |

### Routines reconstruites et vérifiées

- **MCU principal.** La revue documente 32 adresses liées à l’ADC, à la télémétrie, aux diagnostics et aux calculs. Le C explicite le parcours des échantillons DMA, les comparaisons partielles entre voisins et la conversion par la table de mesure. [C annoté](../analyse-mcu/image_principale_pseudo.c) · [Revue fonction par fonction](../analyse-mcu/revue-fonctions-principales.md)
- **MCU secondaire.** Le C du runtime couvre 35 entrées. Les divisions renvoient le quotient et le reste. Le désassemblage a retrouvé trois entrées courtes de soustraction absentes de l’inventaire Ghidra initial. Les tests comparent notamment les conversions, l’arithmétique binary32 et binary64 et le calcul de la destination de branchements indirects. [C du runtime](../analyse-mcu/image_secondaire_runtime.c) · [Index et résultats](../analyse-mcu/runtime-secondaire.md) · [Script de comparaison](../verifier_runtime_secondaire.py)
- **BLE.** Le C des services décrit les temporisateurs, les demandes radio, la file GAP, les événements de liaison et les valeurs Mi. Les deux fonctions de recherche concordent avec le binaire sur 543 essais et la conversion des intervalles a été vérifiée sur les 65 536 entrées de 16 bits. [C des services BLE](../analyse-ble/pseudo-source-ble-services.c) · [Relevés REA](../analyse-ble/preuves-services-ble.json)

## Télémétrie reçue par le téléphone

- **BLE 2.7.0_0015.** Inventaire des 50 branches de lecture et des 34 branches de rapport, du cache de trajet, des caractéristiques de sortie et de l’afficheur. Le code explique les conversions et le déclenchement des rapports. [Cartographie des sorties BLE](../analyse-ble/telemetrie-sortante.md) · [Pseudo-C des calculs BLE](../analyse-ble/pseudo-source-ble-telemetrie.c)
- **MCU 0007.** Deux blocs série côté moteur, filtre de vitesse, voies thermiques et estimation locale du niveau de batterie. Le BMS principal possède son propre service de lecture de mesures. [Télémétrie moteur](../analyse-mcu/telemetrie-moteur.md) · [Pseudo-C du MCU moteur](../analyse-mcu/image_secondaire_telemetrie.c) · [Groupes de lecture du BMS](../analyse-mcu/image-principale.md#exposition-des-mesures-par-la-liaison-série)

## Chaîne observée et limites

La relecture des registres I²C et de leurs destinations RAM attribue à l’image **DEPRD5C** un rôle de gestion de batterie (BMS). L’image **SZMC-ES-ZM-0283M** contient des routines d’acquisition et de commande moteur. Le chemin de mise à jour détaillé pour DEPRD5C concerne la première image. La sélection de la cible et l’amorçage de la seconde restent à suivre sur cette variante. [Rôle de DEPRD5C](../analyse-mcu/image-principale.md#périphériques-et-supervision) · [Image secondaire](../analyse-mcu/image-secondaire.md)

Le réglage de régulateur a été retrouvé dans le code BLE. Il est stocké, relu et inclus dans une trame de conduite que l’image secondaire décode. Sa boucle périodique contient une logique de stabilité et de maintien d’une commande. Dans le chemin d’initialisation BLE étudié, la remise à zéro d’un état actif précède la comparaison des variantes. La disponibilité de l’option dans Xiaomi Home et son comportement physique restent à vérifier pour chaque révision. [Régulateur et fonctions de service](../analyse-ble/options-regionales.md) · [Traitement MCU secondaire](../analyse-mcu/image-secondaire.md#maintien-de-la-commande-de-conduite)

| Étape | Preuve statique | Portée |
| --- | --- | --- |
| Entrée BLE | AppPatch `0x0082C2AC` contrôle l'état de session et dirige les écritures GATT vers le traitement OTA de contrôle et de données. | Cette branche exige un état de session précis avant de transmettre les écritures. |
| Relais et reprise | AppPatch `0x0082144E` et `0x0082169C` forment le couple commande/réponse du relais UART. `0x0082130C` envoie directement les octets au registre d'émission. Les fonctions `0x008237FC` et `0x0082388E` traitent la reprise et le suivi du CRC des fragments. | Les retransmissions et l'enregistrement de progression concernent le transfert. |
| Vérification avant demande au MCU | AppPatch `0x008208D6` appelle `0x0082492C` avant la demande de vérification au contrôleur. Le lecteur `0x0082438A` interprète les métadonnées, compare le modèle et la version. Le vérificateur valide successivement le certificat serveur, le certificat développeur et la signature du paquet. | Un CRC de conteneur correct répond à un contrôle d'intégrité. Le chemin d'authentification impose aussi ses propres conditions. |
| Réception et stockage MCU | Dans l'image principale, `0x08006A4C` traite la réception, `0x08017B84` distribue les commandes et `0x08017DF4` traite les données stockées. `0x08017918` attend l'identifiant `DEPRD5C`, présent dans le descripteur principal du fichier. | Correspondance directe entre le conteneur principal et le parseur embarqué. |
| Activation et redémarrage | L'AppPatch sépare les requêtes de vérification et d'activation (`0x00823996`, `0x00823A34`). Le MCU principal acquitte ces deux requêtes textuelles dans la branche étudiée. Sa branche binaire de fin de réception enregistre des métadonnées en flash interne et pose un drapeau avant le redémarrage logiciel (`0x08017CE0` → `0x0800FD80`). | L'acquittement et le redémarrage sont des observations distinctes. Le comportement du chargeur après la réinitialisation reste inconnu. |

Les chaînes UART de lecture de version, de lecture des métadonnées, de vérification et d'activation sont présentes à l'identique dans l'AppPatch décompressé et dans l'image MCU principale. L'AppPatch contient aussi le nom de modèle `xiaomi.scooter.5pro`. Ces correspondances lient les deux fichiers au niveau du protocole étudié. Elles laissent ouverte la compatibilité entre révisions et le choix de la cible secondaire.

## Vérification des pseudo-sources

Les adresses ci-dessous ont été contrôlées avec REA/Rizin. Le script exécute les instructions Thumb originales dans Unicorn 2.1.4 et compare leurs résultats à des modèles indépendants. Il ne charge que les images dont les empreintes sont vérifiées, avec des plages d’exécution bornées et sans périphérique ni connexion à la trottinette. [Script de vérification](../verifier_routines.py) · [Preuves REA MCU](../analyse-mcu/preuves-validation.json) · [Preuves REA BLE](../analyse-ble/preuves-validation.json)

| Image | Routine | Résultat |
| --- | --- | --- |
| MCU principal | CRC-16 `0x08005B82` et `0x08005BC4` | 48 comparaisons exactes avec `binascii.crc_hqx`, dont l’entrée vide et plusieurs états initiaux. |
| MCU principal | Horloge des tâches `0x08006C14` | 7 états de la table entière, dont le passage du seuil `0xFFC91170`, des échéances dépassées et le bouclage de l’entier 32 bits. |
| MCU principal | Initialisation RAM `0x0800352A` et `0x08018168` | `0xF10` octets initialisés et `0x3F30` octets mis à zéro, comparaison octet par octet. Le modèle consomme `0x4D9` octets du fichier. |
| MCU secondaire | Initialisation RAM `0x09CC` et `0x83D4` | `0x838` octets initialisés et `0x1370` octets mis à zéro, comparaison octet par octet. Le modèle consomme `0x35A` octets du fichier. |
| BLE AppPatch | CRC-32 `0x00831FD0` | 36 comparaisons exactes avec `zlib.crc32`, dont le calcul incrémental avec un état initial non nul. |

Le test se relance avec `python -B verifier_routines.py` depuis un environnement Python ayant `unicorn==2.1.4`. La vérification dynamique porte sur ces routines isolées. Les appels ROM, interruptions matérielles, communications et opérations de flash sont étudiés par traçage statique dans les rapports correspondants.

Les trois pseudo-sources ont aussi été compilées en fichiers objets C11. Les fonctions C des CRC, de l’horloge et de l’expansion des données RAM ont été compilées séparément, puis comparées aux instructions Thumb sur les mêmes entrées. Les résultats ont concordé. Les opérations externes annotées dans le C restent des dépendances à ce stade.

Les vérifications ciblées dans les rapports MCU couvrent aussi les agrégats de défauts, la lecture de l’horloge matérielle et son CRC-8 pour l’image principale, ainsi que 900 scénarios du calendrier logiciel de l’image secondaire. [Vérifications MCU principal](../analyse-mcu/image-principale.md#couverture-et-reproductibilité) · [Vérifications MCU secondaire](../analyse-mcu/image-secondaire.md#traçabilité-et-couverture)

## Risque de briquage

- **Interruption pendant le transfert.** Le BLE conserve un état de progression et le MCU principal vérifie les pages relues avant d'enregistrer ses métadonnées de fin. La tenue de ces états à une coupure de courant reste à vérifier.
- **Échec après activation.** La décision finale au démarrage, l'état retenu après coupure et le retour à l'ancienne image dépendent du chargeur et du matériel. Les artefacts fournis ne suffisent pas à les caractériser.
- **Révision du contrôleur.** Le paquet MCU contient deux images. L'identifiant `DEPRD5C` relie directement l'image principale à un chemin applicatif. La topologie matérielle et la règle de sélection de l'image secondaire restent à vérifier.
- **Retour arrière BLE.** Realtek décrit une configuration à deux banques et une configuration à banque unique avec zone temporaire. La configuration embarquée sur la carte étudiée reste à établir et la documentation Realtek ne décrit que la partie BLE. [Realtek, RTL8762C OTA User Manual, section 4](https://www.realmcu.com/img/ipd/en_638290111802009694.pdf#page=13)

Pour qualifier le risque d'un remplacement, les éléments déterminants sont le chargeur de démarrage correspondant à la révision réelle, la disposition des mémoires et un retour à l'image constructeur vérifié sur cette révision. Ces conclusions proviennent d'une analyse statique des fichiers fournis. Les essais de coupure d'alimentation et de récupération restent à faire sur banc.

## Options documentées par les constructeurs

Xiaomi documente la mise à jour de cette trottinette dans Xiaomi Home. Sa FAQ décrit aussi une remise à zéro des données de la trottinette. La documentation publique consultée ne décrit ni option d’installation Bluetooth d’une image MCU non signée, ni procédure publique de restauration du firmware après un échec d’amorçage. [Xiaomi France, fiche de la 5 Pro](https://www.mi.com/fr/product/xiaomi-electric-scooter-5-pro/) · [Xiaomi, FAQ de la 5 Pro](https://www.mi.com/my/support/faq/details/KA-504123/)

Pour une trottinette qui ne démarre plus, Xiaomi France indique que ses centres agréés peuvent effectuer des diagnostics et des interventions de récupération logicielle. La procédure et la disponibilité pour une révision précise dépendent du diagnostic du centre. [Xiaomi France, service après-vente](https://www.mi.com/fr/universal/aftersales-repair-content/)

Realtek distribue un SDK et des kits pour développer sur un RTL8762C de test. Ce périmètre est celui du SoC BLE et de sa carte de développement. La prise en charge de la cible MCU Xiaomi et de sa chaîne d’authentification reste à établir. [SDK RTL8762C](https://www.realmcu.com/en/Resources/SDK/RTL8762C-Series) · [Kits matériels RTL8762C](https://www.realmcu.com/en/Resources/Hardware/RTL8762C-Series)
