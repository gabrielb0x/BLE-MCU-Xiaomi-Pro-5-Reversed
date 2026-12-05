# BLE 2.7.0_0015 — régulateur et fonctions de service

Le régulateur existe dans les deux firmwares étudiés. Le BLE expose, mémorise et transmet le réglage. L’image secondaire du paquet MCU contient une branche de maintien de consigne qui utilise le réglage reçu. La fiche française du 5 Pro et la FAQ britannique du même modèle consultées ne documentent pas le régulateur. [Xiaomi France, Electric Scooter 5 Pro](https://www.mi.com/fr/product/xiaomi-electric-scooter-5-pro/) · [Xiaomi UK, FAQ Electric Scooter 5 Pro](https://www.mi.com/uk/support/faq/details/KA-504123/)

## Trajet du réglage de régulateur

Les adresses ci-dessous sont celles de l’AppPatch décompressé. Le terme « cache » désigne la copie de la propriété utilisée par le BLE pour les échanges avec l’application.

| Adresse | Comportement observé |
| --- | --- |
| `0x0081A938` | La branche journalisée `APP Set Cruise value` copie la valeur dans le cache et dans la structure des changements demandés, puis marque le changement comme en attente. |
| `0x00826BA4` | Le rappel enregistré par `0x0081A016` consomme ce changement. La branche `Cruise change` met à jour le réglage BLE et une structure partagée, retire l’indicateur d’attente et appelle la sauvegarde. |
| `0x008181AC`, `0x008181DE` | Écriture et lecture persistantes du même réglage. Les diagnostics mentionnent `cruise state info`. |
| `0x0081B8C8`, `0x0081CD0C` | Lecture et publication de la valeur du cache Mi. Elles renseignent sur la propriété côté BLE. |
| `0x00811940 → 0x00817300` | Sur la branche inspectée, le générateur de trame de conduite lit le réglage BLE et le place dans les données de la trame. L’émetteur écrit ses octets dans le registre TX du même UART que la liaison MCU identifiée dans ce firmware. |

Les pointeurs littéraux à `0x008117D8`, `0x00817658`, `0x008184CC`, `0x00826F40` et `0x00811DD4` désignent le même objet de réglages. Ils lient la lecture à l’initialisation, la remise à zéro régionale, la persistance, le rappel de changement et le générateur de trame. Un retour positif de la propriété Mi indique l’état connu du BLE. Le maintien de consigne possède son propre état dans le MCU.

## Réception et maintien de consigne dans le MCU

Dans l’exécutable secondaire, le récepteur à `0x00005E9C` reconnaît l’en-tête et la longueur utilisés par le générateur BLE, puis vérifie la somme et le complément du marqueur initial. La validation et la lecture des champs partagent le même tampon, d’après les littéraux à `0x000062AC` et `0x00006BF8`. Le récepteur extrait le bit qui correspond au régulateur et l’enregistre en RAM.

`0x00002ACC` lit ce même octet d’état. La table de rappels référencée par `0x00001DFC`, qui s’exécute depuis SysTick, contient un pointeur vers cette fonction. Le code suit la stabilité de deux valeurs avant d’établir un état de maintien. Lorsque celui-ci est engagé, le chemin à `0x00002EA4` conserve une consigne précédente au lieu de la remplacer par la dernière demande. La désactivation du réglage efface les états de maintien. L’analyse statique établit ce chemin logiciel. L’unité physique de chaque valeur et le comportement selon la variante montée restent à confirmer sur banc. [Analyse de l’image MCU secondaire](../analyse-mcu/image-secondaire.md)

## Initialisation et variantes

- `0x0081154E` relit le réglage persistant lors de l’initialisation des préférences. La branche de valeurs par défaut le fixe à zéro et le sauvegarde.
- Au démarrage, `0x0081191E` appelle l’initialisation des préférences, puis `0x0081751C` pour la classification de variante. Cette dernière appelle `0x0081737C`, qui efface et sauvegarde le réglage de régulateur s’il vaut 1. Cette remise à zéro précède les comparaisons des identifiants de variante. Le diagnostic `germany_flag` appartient au même ensemble de routines. Les branches examinées laissent ouverte la liste des marchés où Xiaomi Home affiche le réglage.
- Un autre rappel applicatif, `0x00817E18`, appelle `0x0081752A`. Cette routine peut revenir à la même classification sous conditions. La fréquence de ce parcours et l’effet sur une trottinette appairée restent à mesurer.

## `germany_flag` et profils de vitesse

Le journal `germany_flag` désigne une **catégorie de variante**. Au démarrage, `0x0081751C` relit l’identité du véhicule et `0x0081737C` recalcule la catégorie. Le getter `0x00817626` lit cette catégorie en RAM. Lors d’une actualisation de l’identité, le code peut refaire la classification. Aucun réglage utilisateur correspondant n’a été retrouvé dans les parcours examinés. [Relevés REA du BLE](preuves-rea-region-vitesse.json)

La catégorie allemande agit notamment sur l’éclairage au changement de mode dans `0x008160AA`. Dans le trajet de conduite à `0x00811940`, elle annule la préférence de **feu arrière allumé en permanence** dans le message sortant. Le classificateur établit aussi un seuil de télémétrie dans une variable distincte. À `0x00812468`, le BLE lit ce seuil et ajoute 5 unités à certaines mesures reçues. Le seuil de 325 appartient à cette correction d’affichage, avec une échelle au dixième corroborée par la conversion à `0x00817954`. [Relevés REA du BLE](preuves-rea-region-vitesse.json)

Le **MCU secondaire** possède sa propre table de profils d’origine, choisie via l’identité du véhicule. Les paires distinctes observées correspondent à **15/20**, **20/25** et **20/32,1 km/h** sur l’échelle de télémétrie. La consigne brute haute, 668, devient 321 après la conversion entière utilisée pour la mesure sortante (`668 × 100 / 208`, tronquée). Le choix de la consigne, son bornage et son utilisation dans la régulation sont visibles dans le chemin `0x37F8 → 0x3962`. L’identité associée à la paire haute est reconnue dans les deux binaires. Cette correspondance relie les variantes logicielles. Le rattachement précis de cette identité interne à la référence commerciale US reste une inférence. [Chemin de mesure et de consigne du MCU relevé avec REA](../analyse-mcu/preuves-image-secondaire/rea-consigne-vitesse.json)

Xiaomi documente **Sport à 19,9 mph, environ 32 km/h**, pour le **5 Pro US**. Sur cette variante d’origine, à l’arrêt, deux pressions sur le bouton d’alimentation font défiler les modes jusqu’à Sport (S). Pour le modèle documenté en France, Sport et Sport Plus sont annoncés à 25 km/h. La fiche commerciale allemande indique 20 km/h en Sport. L’analyse statique n’établit aucun réglage constructeur qui sélectionne le profil US sur une variante européenne. [Xiaomi 5 Pro US](https://www.mi.com/mx/product/xiaomi-electric-scooter-5-pro/) · [Modes du 5 Pro en France](https://www.mi.com/fr/support/faq/details/KA-731053/) · [Fiche allemande du 5 Pro](https://www.mi.com/de/product/xiaomi-electric-scooter-5-pro/specs/)

## Mode Sport Plus (S+)

La FAQ de Xiaomi France mentionne S et S+ à 25 km/h et indique deux pressions sur le bouton d’alimentation, à l’arrêt, pour parcourir les modes. La fiche produit française décrit trois modes, piéton, standard et sport. Ces deux pages ne précisent aucune différence de couple ou d’accélération entre S et S+. [FAQ sur les modes](https://www.mi.com/fr/support/faq/details/KA-731053/) · [Fiche produit française](https://www.mi.com/fr/product/xiaomi-electric-scooter-5-pro/)

Dans l’AppPatch du BLE `2.7.0_0015`, le gestionnaire de bouton à `0x008162D4` appelle le cycle à `0x008160AA`, qui passe par trois états de conduite. Les branches régionales de cette routine agissent sur l’éclairage. Aucune sélection S+ par le bouton ou par une commande BLE documentée n’est établie pour cette version. [Relevé REA du cycle du bouton](preuves-rea-cycle-modes.json) · [Pseudo-C du BLE](decompilation/apppatch-source-05.c)

Dans le MCU moteur du paquet `0007`, les sélections de consigne de vitesse (`0x37F8`) et d’enveloppe de demande moteur (`0x4018`) utilisent les trois classes de conduite ordinaires. Une quatrième courbe propre à S+ reste à démontrer. La référence à environ 32 km/h appartient à un profil régional du mode Sport. [Relevé REA des sélecteurs moteur](../analyse-mcu/preuves-image-secondaire/rea-sport-plus-consigne.json)

### Vérification locale des deux binaires

Le BLE peut mémoriser et relayer `DriveMode` sans reconnaître un profil moteur propre à chaque valeur. La lecture à `0x0081B7C8` et la notification à `0x0081CD0C` renvoient la valeur du cache. L’afficheur utilise un champ distinct lu par `0x008140F4`, et le cycle au bouton n’alimente que trois indicateurs. Les chemins examinés ne montrent aucun rendu distinct pour S+. [Relevé REA du réglage et de l’afficheur](preuves-rea-mode-affichage.json)

Dans le MCU moteur, le récepteur de conduite transmet le champ de mode au régulateur. Dans la branche normale de `0x37F8`, seules trois valeurs ont une consigne dédiée. Un essai isolé du Thumb a couvert les 16 valeurs représentables sur les sept profils de la table, soit 112 cas. Sur chaque profil, les 13 autres valeurs aboutissent à la même référence interne d’environ 10 km/h. Cette valeur décrit le cas par défaut de la sélection. Le comportement d’un véhicule complet n’a pas été mesuré.

La fonction `0x4624`, appelée lors de l’initialisation du profil, a été exécutée isolément avec chacune des sept entrées d’origine. Trois donnent la paire 15/20 km/h, trois donnent 20/25 km/h et une donne 20/32,1 km/h. Le double appui change le mode dans le profil déjà choisi. Le chemin ordinaire ne sélectionne pas une autre ligne. L’analyse locale des deux binaires établit la consigne haute et son lien à une identité, sans identifier la référence commerciale exacte qui porte cette identité. [Relevé REA de la sélection moteur](../analyse-mcu/preuves-image-secondaire/rea-selecteur-modes-local.json)

La demande moteur (`0x4018`) comporte aussi une limitation temporelle au sein de Sport pour une variante. Elle peut réduire la demande maximale au fil du temps. La branche dépend d’un état de variante, et aucun quatrième mode à courbe d’accélération dédiée n’a été mis en évidence.

### Télémétrie de vitesse et réglages de conduite

Le gestionnaire qui journalise `app set maxSpeed com` (`0x0081AD08`) modifie le masque d’abonnement aux rapports. La valeur publiée sous `maxSpeed` provient des échantillons de vitesse du trajet dans `0x00817898`, puis transite par le cache des propriétés. Le message de conduite ordinaire construit à `0x00811940` transmet le mode et des options comme l’antipatinage. Aucun champ de consigne `maxSpeed` n’y a été retrouvé. [Calcul de la statistique relevé avec REA](preuves-rea-statistique-vitesse.json) · [Abonnements dans le pseudo-C du BLE](decompilation/apppatch-source-08.c)

La propriété `isTcs` déclenche un traitement mécanique identifié dans le MCU. Le rappel BLE `0x00826BA4` actualise le réglage que `0x00811940` transmet. Le MCU l’utilise pour choisir un chemin de correction de la consigne instantanée. Le plafond de la variante est établi dans une phase distincte du cycle moteur. [Sélection du profil et bornage de la correction](../analyse-mcu/image-secondaire.md#profil-de-vitesse-et-antipatinage)

## Autres propriétés et tests de production

- `energyRecovery` est un octet classé par le MCU dans trois paliers. Le niveau de batterie peut ramener le palier haut à la référence du palier moyen. [Seuils et comparaison Thumb](../analyse-mcu/classes-recuperation.md)
- `0x00826BA4` traite également des changements nommés `isDownhill`, `isParking` et `lightMode`. Le stockage et l’aiguillage sont visibles dans ce rappel. Le lien entre ces autres propriétés et un comportement mécanique ou un menu régional reste à établir. Le phare automatique est explicitement documenté pour le 5 Pro. [Xiaomi France, Electric Scooter 5 Pro](https://www.mi.com/fr/product/xiaomi-electric-scooter-5-pro/)
- L’AppPatch contient un traitement de **tests de production**, avec dispatch et diagnostics pour des organes tels que l’éclairage, l’avertisseur et les capteurs de frein. La recherche dans les chaînes imprimables de l’AppPatch et des deux plages lisibles du RomPatch ne retrouve pas de libellé explicite de mode développeur, d’ingénierie ou de débogage. Cette recherche borne les indices textuels disponibles. Le contexte d’accès sur le matériel reste à établir.
- Les mentions **developer certificate** appartiennent à la validation d’authenticité des paquets OTA. Elles décrivent le signataire et s’inscrivent dans la chaîne de vérification avant installation. [Architecture BLE et vérification OTA](architecture-ble.md)

AppPatch analysé, SHA-256 `95edba0d2d4a46405bfbb1a433b7ad4c1c72fc1787bc76eefe99a727c711bbae`. Les observations portent sur le code statique et ses références de données. [Relevé REA/Rizin des chaînes de réglage](preuves-chaines-options.json)
