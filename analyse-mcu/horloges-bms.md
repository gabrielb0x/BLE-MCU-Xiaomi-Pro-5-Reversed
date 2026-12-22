# Fréquences lues par le BMS et cadence du SysTick

L’image BMS `DEPRD5C` de la Xiaomi Electric Scooter 5 Pro contient un lecteur de l’arbre d’horloge, à l’entrée `0x0800E708`. Cette routine lit le bloc RCC de base `0x40021000` et produit six mots de fréquence. Les temporisations du firmware utilisent les fréquences ainsi calculées. [Relevé REA](preuves-rea-horloges-bms.json)

## Les six champs produits

Le calcul commence par la fréquence issue de la boucle de multiplication (PLL), construite à partir d'une référence de 8 ou 16 MHz, d'un multiplicateur et d'une éventuelle division par deux. Les combinaisons prévues par le calcul donnent un multiplicateur de 2 à 17 dans le mode ordinaire et de 17 à 32 dans le mode étendu. Ces intervalles décrivent les opérations sur les bits des registres, indépendamment des plages de fréquence admissibles sur la puce.

Le lecteur choisit ensuite la source de l'horloge système. Il lit soit une valeur de la table `0x0801A920`, soit la référence fixe de 16 MHz, soit la fréquence calculée de la PLL. Les sept constantes de fréquence identifiées dans la table sont 100 000, 200 000, 400 000, 800 000, 1 000 000, 2 000 000 et 4 000 000. Elles correspondent aux sept fréquences de l'oscillateur MSI du N32G43x. Les références de PLL et les offsets de registre corroborent l'attribution à cette famille de MCU déjà déduite des périphériques. [Manuel N32G43x, sections MSI et PLL](https://www.nationstech.com/uploadfile/file/20230814/1691999905858699.pdf)

| Offset dans le tableau de sortie | Grandeur produite |
| --- | --- |
| `+0x00` | Fréquence système selon la source sélectionnée. |
| `+0x04` | Fréquence du bus AHB, obtenue en décalant la fréquence système. |
| `+0x08` | Fréquence issue d’une première division de l’AHB, utilisée par le domaine APB1. |
| `+0x0C` | Fréquence issue d’une seconde division de l’AHB, utilisée par le domaine APB2. |
| `+0x10` | Fréquence dérivée de la PLL par un diviseur entier. |
| `+0x14` | Fréquence dérivée de l’AHB par un diviseur entier. |

Une même table de décalages de seize octets à `0x0801A8E0`, reproduite ci-dessous, est utilisée pour AHB et les deux domaines APB. L'index de l'AHB est sur quatre bits, les deux autres indices sur trois bits.

```text
0  0  0  0  1  2  3  4  1  2  3  4  6  7  8  9
```

Le diviseur du mot à l'offset `+0x10` est lu dans une table de seize demi-mots à `0x0801A900`. Le diviseur du mot à l'offset `+0x14` vient de seize octets à `0x0801A8F0`.

| Table | Valeurs croissantes distinctes |
| --- | --- |
| PLL | 1, 2, 4, 6, 8, 10, 12, 16, 32, 64, 128, 256 |
| AHB | 1, 2, 4, 6, 8, 10, 12, 16, 32 |

Le manuel de la famille N32G43x associe précisément les deux champs de division aux horloges ADC dérivées de PLL et de HCLK, respectivement `ADCPLLPRES` et `ADCHPRES`. Le premier possède aussi un bit de disponibilité que le lecteur de fréquence ne tient pas en compte. Il calcule donc une valeur numérique pour cette voie indépendamment de son activation matérielle. [Manuel N32G43x, registre RCC_CFG2, p. 83–84](https://www.nationstech.com/uploadfile/file/20230814/1691999905858699.pdf)

Le modèle utilise les tables du binaire. Les codes AHB 4 à 7 sont associés à des décalages de 1 à 4 par le lecteur, tandis que le manuel de la famille décrit une absence de division sur ces codes. Cette différence confirme l'intérêt de distinguer la fréquence estimée par le logiciel de celle réellement mesurée.

## Fréquence nominale au démarrage

La routine d'installation `0x08005034` appelle `0x080050E0`, puis `0x08005600`. Dans le firmware analysé, le premier appel rejoint `0x08012CDC`. Le chemin où l'oscillateur et la PLL sont prêts sélectionne la référence de 8 MHz avec un facteur 2, et des décalages nuls pour AHB et les deux domaines APB. Les quatre premières fréquences attendues sont donc toutes égales à **16 MHz** à ce point du démarrage.

`0x08005600` rappelle ensuite le lecteur `0x0800E708` et consulte le mot à `+0x04`. Le calcul du rechargement SysTick est la division entière de la fréquence AHB par 1 000, diminuée de un. La fréquence numérique précédente donne **15 999**, soit 16 000 cycles du cœur et une période nominale d'une milliseconde. Cette observation est cohérente avec les cadences utilisées dans les analyses de télémétrie du BMS. Le démarrage comporte une autre branche si l'oscillateur attendu n'est pas prêt.

Le manuel N32G43x indique une fréquence minimale de 32 MHz quand la PLL fournit l'horloge système. Le résultat de 16 MHz établi ici est la valeur calculée par le firmware sur la branche examinée. L’identification précise du composant et une mesure d’horloge de la carte restent nécessaires. [Arbre d’horloge N32G43x](https://www.nationstech.com/uploadfile/file/20230814/1691999905858699.pdf#page=75) · [Ordonnancement de l’image principale](image-principale.md#démarrage-et-tâches)

Les autres appels retrouvés à ce lecteur incluent `0x0800B8C8`, qui utilise le mot à l'offset `+0x08` pour son calcul de division, et `0x08015148`, qui choisit entre `+0x08` et `+0x0C` selon le périphérique série avant de calculer son diviseur. Cela établit que ces chemins prennent en compte le domaine d'horloge dans lequel le périphérique est placé.

## Reproduction du calcul

Le [vérificateur](verifier_horloges_bms.py) reconstruit les six valeurs et exécute en parallèle les instructions de `0x0800E708` sur des instantanés synthétiques et stables des quatre registres consultés. La page RCC n'est accessible qu'en lecture depuis le Thumb. Les **4 609 comparaisons** couvrent les différentes sources, des combinaisons des sélecteurs de la PLL, les diviseurs, les sept valeurs de fréquence propres à la table de l'oscillateur et l'état nominal précédent. Le banc vérifie aussi les six mots écrits et la préservation des quatre octets de chaque côté du tableau de résultat.

```powershell
python analyse-mcu/verifier_horloges_bms.py
```
