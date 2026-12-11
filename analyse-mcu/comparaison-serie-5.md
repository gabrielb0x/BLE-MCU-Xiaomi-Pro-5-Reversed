# Comparaison des MCU de la série 5

Le **5**, le **5 Pro** et le **5 Max** embarquent exactement le même BMS dans les paquets examinés. Le **5 Plus** conserve le calcul de capacité mais change le format de télémétrie entre les cartes. Le moteur du 5 Plus utilise aussi une courbe d’étalonnage différente pour une des trois voies thermiques, et le 5 Max ajoute un état de diagnostic lié à un capteur externe. [Relevés REA 7.0.0 et résultats d’émulation](preuves-rea-comparaison-serie-5.json)

| Fichier MCU | Image BMS | Image moteur |
| --- | --- | --- |
| 5 `0015` (nom de paquet `0005`) | `DEPRD5C` commune | `LKS32MC071CBT8FF`, télémétrie réassemblée |
| 5 Pro `0007` | `DEPRD5C` commune | `SZMC-ES-ZM-0283M`, télémétrie réassemblée |
| 5 Max `0016` | `DEPRD5C` commune | `LKS32MC071CBT8FF`, télémétrie réassemblée et diagnostic de capteur supplémentaire |
| 5 Plus `0035` | BMS distinct, vecteurs à `0x8D00` dans le fichier | `SZMC-ES-02664-LQ`, mise en file des réponses BMS reçues |

Les adresses du BMS utilisent la base `0x08003000`. Les adresses de code moteur sont relatives au début de leur image respective. Le BMS des trois paquets communs concorde octet par octet sur la plage de fichier `[0x1000, 0x19800)`, soit 100 352 octets et le SHA-256 `20e93739448e9db26db04a0141239de9b81a686538a470d067b659ec21659371`. Le BMS du 5 Plus mesure 87 936 octets dans le paquet, plage `[0x8D00, 0x1E480)`, SHA-256 `68a2bdbecf9806b6cb90aedec1aa2894b9ebd27938db6e6e304639ba5b182cb5`.

## Batterie et format des mesures

| Élément comparé | 5, 5 Pro et 5 Max | 5 Plus |
| --- | --- | --- |
| Référence fixe | 10 000 à `0x08007238`–`0x0800723E`. | 10 000 à `0x080066D0`–`0x080066D6`. |
| Référence corrigée | `0x080090D8` puis `0x08013034`. | `0x080080E0` puis `0x08012280`. |
| Capacité estimée restante | Groupe `0x45`, 13 octets. Cycles à `+0`, restant divisé par dix à `+2` et référence corrigée divisée par dix à `+4`. | Groupe `0x23`, 30 octets. Température sélectionnée à `+3` avec un biais de 50, restant divisé par dix à `+4`, cycles à `+13`. |
| Indice lié à la capacité et à la santé | `0x080130B0` produit le champ transmis en dernier octet de `0x45` (`+12`). | `0x080122FC` produit le champ transmis en dernier octet de `0x23` (`+29`). |
| Tensions des cellules | Groupe `0x49`, 26 octets à `0x2000109E`. `0x0801574A`–`0x0801576C` écrit 13 demi-mots en ordre poids fort d’abord. | Groupe `0x26`, 26 octets à `0x20000E9F`. `0x080145D0`–`0x080145F4` écrit les mêmes 13 demi-mots dans le même ordre. |
| Deux sondes BMS | Groupe `0x4A`, deux octets issus de `0x20000044` et `0x20000045`. | Le groupe de diagnostic `0x81` de la table en RAM expose deux octets à la même adresse source. Les entrées principales de télémétrie `0x20` à `0x26` ont leur propre format. |

Dans les deux BMS, la référence corrigée vaut `arrondi(9772 × coefficient / 1000)`. Le restant vaut `niveau entier × (référence corrigée / 100)`, avec troncature de la division. Les fonctions de préparation tronquent ensuite la capacité restante à un nombre de dizaines et sérialisent le demi-mot en ordre poids fort d’abord. Le BMS du 5 Plus conserve, à `0x20000DD3+4`, la référence fixe 10 000 au même emplacement relatif que le BMS commun dans son bloc `0x20000FD3`.

Le BMS du 5 Plus applique aussi des conversions propres aux compteurs exportés. Le BLE relit leurs valeurs déjà converties, sans appliquer un second facteur.

| Propriété BLE du 5 Plus | Règle de préparation dans le BMS |
| --- | --- |
| `3/11` · Capacité de décharge | `0x0801442C` divise le compteur source par 1 000, ajoute 1 si le reste atteint 500, puis conserve les 16 bits bas. Écriture aux octets 7–8 du groupe `0x23`. |
| `3/12` · `Bat_Dis_Power` | `0x0801446E` divise son compteur par deux et arrondit les valeurs impaires vers le haut. Écriture sur 32 bits aux octets 9–12. |
| `3/15` · Temps de charge | `0x08014504` borne le compteur source à 650 000 et enregistre la borne en RAM si nécessaire. Le quotient entier par dix est écrit sur 32 bits aux octets 15–18, ce qui borne la lecture à 65 000 pour ce producteur. |
| `3/16` · Temps de stockage | `0x08014558` copie le compteur source sur 32 bits aux octets 19–22. |
| `3/14` · Décharges excessives | `0x08014584` copie le demi-mot déjà calculé aux octets 23–24. |

Les cinq champs partent en ordre poids fort d’abord. Les essais de projection ciblés couvrent **1 220 cas** pour les deux premiers compteurs et **1 038 cas** pour le compteur de charge, dont les seuils d’arrondi et de plafonnement. Le rôle physique des accumulateurs de décharge reste à confirmer par leurs producteurs. [Relevé de sérialisation des compteurs](preuves-rea-comparaison-serie-5.json) · [Types et propriétés BLE du 5 Plus](../analyse-ble/comparaison-serie-5.md#5-plus-propriétés-supplémentaires-de-batterie)

Le dernier octet de capacité vient d’un calcul distinct. Pour le 5 Plus, `0x0800846A`–`0x08008476` combine deux coefficients bornés chacun entre 300 et 1 000. L’appel à `0x080122FC` divise le mot interpolé par 100, avec troncature, avant de le stocker. Le BMS commun fait le même calcul à `0x08009462`–`0x0800946E` et `0x080130B0`. Sur le 5 Plus, l’AppPatch relit ce champ pour l’autonomie. [Calcul commun de capacité](capacite-publiee-bms.md) · [Comparaison de l’AppPatch](../analyse-ble/comparaison-serie-5.md)

Le bloc `0x22` du BMS 5 Plus expose 14 octets à `0x20000E5B`. À `0x08014170`–`0x0801419C`, le producteur compose les huit premiers octets `00 00 01 02 00 00 00 01` à partir de zéros et des constantes ROM en `0x08016E74`. Trois octets supplémentaires proviennent de `0x200000DB`. Le GET BLE de version utilise les octets 1 à 3 pour produire le texte `012` à partir de cette image. [Comparaison de l’AppPatch](../analyse-ble/comparaison-serie-5.md)

## Relais dans le MCU moteur

Dans le moteur du **5 Plus**, `0x4E4C` relit puis valide la trame BMS. Le groupe `0x23` met en cache des états et la température après retrait du biais de 50 à `0x4F24`–`0x4F2A`. Le groupe `0x26` reconstruit les demi-mots de tension à `0x4F2E`–`0x4F50`. Ces deux traitements rejoignent la copie générique à `0x4F52`. Une réponse valide d’un autre groupe, comme `0x22`, rejoint aussi cette copie. La boucle `0x4F72`–`0x4F82` préserve les octets. Le consommateur les relit à `0x5F04` et appelle `0x5E80` pour chaque octet envoyé sur le périphérique série à `0x40004C00`. L’AppPatch du 5 Plus décode notamment les réponses de groupe `0x23`. [Réception des mesures dans le BLE](../analyse-ble/comparaison-serie-5.md)

Les moteurs du **5** et du **5 Max** conservent les groupes BMS communs. Les fragments homologues préparent les groupes `0x45`, `0x49` et `0x4A` à `0x198C`, `0x1A08`, `0x1A12` dans le 5 et `0x1BF8`, `0x1C74`, `0x1C7E` dans le 5 Max. Pour les cellules, les branches de réponse à `0x1680` (5) et `0x18EC` (5 Max) réassemblent un groupe `0x2E` de 26 octets, comme le moteur du 5 Pro à `0x5748`. [Raccord détaillé du 5 Pro](diagnostic-cellules-sondes.md)

## Étalonnage thermique du moteur

Trois conversions homologues ont été retrouvées dans le 5 Plus et le 5 Pro. Leurs données initiales ont été décompressées depuis les descripteurs du démarrage moteur. Pour les voies 1 et 3, chaque température et chaque résistance brute concordent entre les deux fichiers. Pour la voie 2, l’axe des températures reste le même et les 46 résistances brutes changent.

| Voie, selon l’ordre des appels | 5 Pro | 5 Plus | Écart des données de table |
| --- | --- | --- | --- |
| 1 | `0x4704` | `0x43D4` | 42 nœuds identiques, de −40 à 124 °C. |
| 2 | `0x458C` | `0x433C` | 46 nœuds de −40 à 140 °C, toutes les résistances diffèrent. |
| 3 | `0x0DB8` | `0x0DB0` | 54 nœuds identiques, de −28 à 78 °C. |

La seconde voie reçoit toujours `5100 × ADC / (4096 − ADC)` avant interpolation, dans `0x4018` sur le 5 Pro et `0x3DD4` sur le 5 Plus. Une même résistance brute de **10 000** donne **25,08 °C sur le 5 Pro** et **65,69 °C sur le 5 Plus** avant conversion en entier et filtrage. Ce sont deux évaluations en émulation de la même valeur d’entrée. L’emplacement physique de la seconde sonde et les valeurs sur carte restent à confirmer. [Chaîne thermique du 5 Pro](telemetrie-moteur.md#acquisition-et-conversion-des-trois-voies-thermiques-locales)

| Nœud thermique de la voie 2 | Résistance brute 5 Pro | Résistance brute 5 Plus |
| --- | ---: | ---: |
| −40 °C | 289 300 | 1 414 000 |
| 20 °C | 12 511 | 62 213 |
| 40 °C | 5 309 | 26 666 |
| 80 °C | 1 253 | 6 051 |
| 140 °C | 238 | 1 051 |

## Diagnostic supplémentaire du 5 Max

Dans l’assemblage du statut moteur du 5 Max, `0x3A16`–`0x3A20` choisit l’octet `0x43` lorsque le drapeau à `0x20000370` est posé et que les causes prioritaires précédentes n’ont pas été retenues. Entre les mêmes causes voisines, le 5 passe directement du chemin `0x40` au test suivant. Le bloc de sélection périodique du 5 Pro à `0x7B34`–`0x7B94` n’a pas cette branche.

Le producteur `0x31B0` du 5 Max teste l’identifiant du périphérique externe jusqu’à huit fois. Il pose le drapeau si la couche série signale une erreur, ou si l’identifiant final diffère à la fois de zéro et de `0x6A`. La routine `0x9534` efface le drapeau lorsqu’une relecture obtient l’identifiant attendu. Quand le drapeau est libre, elle interprète douze octets du capteur comme six mots signés de 16 bits. L’organisation est compatible avec un capteur inertiel à six composantes. La référence du composant et l’attribution des axes restent à confirmer. [Sélection et origine du statut dans les relevés](preuves-rea-comparaison-serie-5.json)

Le BLE du 5 Max range le statut moteur à `0x0081244C`. Si la synthèse passe par la branche de reprise du statut moteur à `0x0081512A`, `fault` conserve l’octet `0x43`, soit 67 en décimal. Si l’afficheur sélectionne la vue de défaut chiffrée, le code à `0x00813BBC` sépare les demi-octets et le tableau de bord présente **43**. Le libellé affiché par Xiaomi Home reste à vérifier côté application. [Chaîne de défaut de la 5 Pro](../analyse-ble/diagnostics.md) · [Relevé BLE du 5 Max](preuves-rea-comparaison-serie-5.json)

## Contrôles effectués hors matériel

Les relevés REA couvrent les producteurs, les tables restaurées et les branches série retenues. Le banc Thumb compare **65 536 coefficients** de capacité sur les deux BMS, **1 124 projections** de capacité restante du 5 Plus et **256 séries** de treize tensions sur les deux BMS. Le banc compare les nœuds, leurs milieux et les extrémités de chacune des trois courbes moteur. Résultats concordants sur 85 et 109 entrées pour les voies 1 et 3. La voie 2 produit des valeurs différentes sur 180 des 184 entrées comparées. Les mesures injectées sont synthétiques. [Adresses, empreintes et données comparées](preuves-rea-comparaison-serie-5.json)
