# Comparaison des AppPatch BLE de la série 5

Les BLE de la **5 (`0005`), 5 Max et 5 Pro en `2.7.0_0015`** ont les mêmes formats de télémétrie sur les chemins comparés. Le **5 Plus en `2.7.0_0039`** expose des statistiques batterie à des propriétés distinctes et remanie l’historique, le rappel pneus et le calcul d’autonomie. La comparaison porte sur les quatre images fournies. Comme le 5 Plus est aussi sur une autre version, ces différences ne peuvent être attribuées au modèle seul. [Relevés REA 7.0.0 et comparaison des octets](preuves-comparaison-serie-5.json)

## 5, 5 Max et 5 Pro

Les adresses sont celles des AppPatch décompressés à la base `0x0080E000`. Les fenêtres d’octets ont la même longueur que sur le 5 Pro. Les nombres du tableau comptent les octets qui diffèrent après alignement de chaque fenêtre sur son entrée. Ils ne mesurent pas la similarité de l’image entière.

| Chemin | 5 (`0005`) | 5 Max | 5 Pro | Écarts 5 / Max, contre Pro |
| --- | --- | --- | --- | ---: |
| Réception série ordinaire | `0x00812476` | `0x00812476` | `0x00812476` | 3 / 0 sur 472 |
| Préparation commune et choix de vue | `0x008140F4` | `0x008140F4` | `0x008140F4` | 0 / 0 sur 136 |
| Trajet et estimation d’autonomie | `0x00817680` | `0x00817850` | `0x00817898` | 21 / 1 sur 748 |
| Cinq GET et formateur associé | `0x0081B5A8` | `0x0081B780` | `0x0081B7C8` | 8 / 5 sur 2 702 |
| Calculs de rendu du tableau de bord | `0x0081A496` | `0x0081A66A` | `0x0081A6B2` | 3 / 2 sur 358 |
| Rapports de propriété | `0x0081CAEC` | `0x0081CCC4` | `0x0081CD0C` | 2 / 0 sur 4 026 |
| Projection de l’instantané dans le cache | `0x0082668C` | `0x00826864` | `0x008268AC` | 18 / 10 sur 600 |
| Construction de l’instantané, début | `0x00827022` | `0x008271FA` | `0x00827242` | 20 / 14 sur 782 |
| Calcul des jours écoulés pour le rappel pneus | `0x00812988` | `0x00812988` | `0x00812988` | 2 / 1 sur 142 |

Les cinq lecteurs, leurs tables de cas et les formats d’historique s’alignent. Les écarts d’octets dans cette zone sont des déplacements d’appels, de littéraux ou de données. Le chemin des rapports du Max est identique à celui du Pro sur les 4 026 octets, même après déplacement de `0x48`. Les trois parcours de calcul conservent les constantes flottantes **60**, **100** et **0,5** de l’estimation d’autonomie. Les valeurs du cache peuvent varier avec le BMS ou le moteur qui les alimente, même lorsque le code BLE les transforme de la même façon. [Cartographie des propriétés du 5 Pro](telemetrie-sortante.md) · [Formats de lecture](lecture-cache.md)

## 5 Plus, propriétés supplémentaires de batterie

Le répartiteur GET de `0x0081AD8C` distribue les services 1 à 6. Le service batterie 3 arrive à `0x00822532`, dont la table `0x00822550` contient 17 branches valides. Les sept compteurs ci-dessous proviennent du groupe série `0x23`. À `0x0081D69A`, le BLE copie 30 octets vers un tampon. Le code à partir de `0x0081D93A` assemble les octets en ordre big-endian et compare chaque valeur à celle du cache. Sur différence, il remplace la valeur et appelle le rapport correspondant. Les GET lisent ces mêmes champs. La colonne position compte depuis le premier octet utile du groupe.

| Propriété | Nom dans le journal | Type exact | Position | Entrée GET | Rapport |
| --- | --- | --- | --- | --- | --- |
| 3/10 | `Bat_Rest_Capacity`, capacité restante par pas de 10 unités du calcul BMS | u16 | 4–5 | `0x008225CC` | `0x00822A28` |
| 3/11 | `Bat_Dis_Capacity`, capacité de décharge | u16 | 7–8 | `0x008226E8` | `0x00822A5C` |
| 3/12 | `Bat_Dis_Power` | u32 | 9–12 | `0x008226F2` | `0x00822A90` |
| 3/13 | `Bat_Cycle_Times`, compteur de cycles | u16 | 13–14 | `0x008226F8` | `0x00822AC4` |
| 3/14 | `Bat_Over_Dis_Times`, compteur de décharges excessives | u16 | 23–24 | `0x008226FE` | `0x00822CDC` |
| 3/15 | `Bat_Charge_Seconds`, durée de charge | u32 | 15–18 | `0x00822704` | `0x00822D10` |
| 3/16 | `Bat_Store_Seconds`, durée de stockage | u32 | 19–22 | `0x0082270E` | `0x00822D44` |

Le BLE conserve les valeurs brutes du groupe. La comparaison du BMS Plus retrouve la division entière par 10 du calcul de capacité restante. Avec l’échelle en mAh établie sur le chemin correspondant du 5 Pro, un pas brut de `3/10` représente 10 mAh. Le BMS borne `3/15` à 65 000 pour le producteur analysé. Les deux noms en `Seconds` donnent l’unité prévue par leurs journaux. L’unité physique des accumulateurs de décharge reste ouverte. Les constructeurs `0x0082D58C` et `0x0082D554` écrivent les types MiOT `0x82` et `0x84` pour u16 et u32. Les rapports passent ensuite par le contrôle de disponibilité du canal applicatif. [Échelle de capacité du 5 Pro](../analyse-mcu/capacite-publiee-bms.md) · [Conversions et plafonnement dans le BMS 5 Plus](../analyse-mcu/comparaison-serie-5.md#batterie-et-format-des-mesures)

Le même service sépare le niveau de charge `3/1` (u8) de la capacité restante `3/10`. Les lectures `3/3` et `3/4` convertissent la tension (u16) et le courant (i16) du cache en flottants divisés par 1 000. `3/7` convertit directement le demi-mot signé de puissance en flottant. `3/8` rend 24 caractères provenant du champ nommé `BMS_SN` et remplace les octets nuls par `0`. `3/9` construit un texte de dix caractères en forme de date.

`3/17` rend trois caractères issus des octets 1 à 3 du groupe BMS `0x22`, auxquels le BLE ajoute `0x30`. Le GET emploie la valeur de repli `000` si l’un des caractères est inférieur au chiffre ASCII `0`. Le BMS du fichier fourni compose `00 01 02` à ces trois positions et le moteur les recopie dans sa file. Le GET rend donc `012` une fois cette réponse entrée dans le cache. La disposition est compatible avec un identifiant de version du BMS. Le rythme du premier remplissage du cache reste à établir.

La température batterie `3/6` est une différence de représentation. Dans le 5 Plus, `0x0081D7AA` lit l’octet 3 du groupe `0x23` et le GET construit un **u8**. Pour une entrée de 50 à 177, il renvoie l’entrée moins 50. Pour 0 à 49, il renvoie 177 moins l’entrée. Pour 178 à 254, il renvoie 127. L’entrée 255 donne 255. Les 5, 5 Max et 5 Pro construisent un **i8** pour leur propriété de température batterie. Ces deux conventions se vérifient en séparant le type d’objet MiOT de l’interprétation du relevé physique.

## 5 Plus, autonomie, historique et entretien

| Fonction | 5, 5 Max et 5 Pro `0015` | 5 Plus `0039` |
| --- | --- | --- |
| Autonomie | `niveau × 60 / 100 + 0,5`, avant la condition d’activité du trajet. | `0x0081D8E0` multiplie les deux quotients entiers calculés séparément `floor(niveau × 600 / 100)` et `floor(octet_29 / 100)`. Le facteur entier 90/100 s’applique si la température codée est hors de 1 à 126 et si l’octet à `+0x229` est nul. Le résultat est limité à 600, puis la lecture `2/5` divise par 10 en flottant. |
| Historique | Cinq pages GET, deux entrées par page, quatre champs décimaux par entrée. Le code de publication ordinaire ne contient pas ces cinq pages. | Une propriété `2/8` lit et peut rapporter jusqu’à dix entrées, à huit caractères hexadécimaux majuscules par entrée. `0x00823B2A` et `0x008229AE` produisent le même ordre de représentation. |
| Rappel pneus | Propriété texte `tyreKeepDate`, période en jours sur trois chiffres. | `5/5` donne un booléen d’échéance et `5/6` les jours restants (u8). `0x00820742` divise l’écart d’horodatage par 86 400 et applique une période de 14, 30, 60, 90 ou 180 jours. |

Une entrée d’historique du 5 Plus est un mot big-endian de quatre octets. `0x00820494` place le compteur de durée dans le demi-mot haut et la distance interne multipliée par 100, tronquée à 16 bits, dans le demi-mot bas. Le compteur de durée avance au rappel de 1 000 ms quand l’état surveillé est actif. Le format observé emploie huit caractères par entrée, avec les zéros en tête. Pour le rappel pneus, la propriété `5/3` sélectionne la période avec un indice de 0 à 4 et `5/4` conserve l’horodatage de départ sur 32 bits. [Pages de trajet du 5 Pro](telemetrie-sortante.md#historique-des-trajets) · [Réglage pneus du 5 Pro](preferences-locales.md)

Les instructions `0x0081D8F2` et `0x0081D8F6` tronquent les quotients avant la multiplication à `0x0081D8FA`. L’octet 29 vient de l’indice de santé que le BMS 5 Plus calcule sur l’intervalle 30 à 100. Sur cette plage, seule la valeur 100 passe la division entière avec un quotient de 1. Par exemple, avec un niveau de 50 et sans correction thermique, 99 produit 0 et 100 produit 30 après conversion en flottant. Ce calcul concerne le chemin qui reçoit le groupe batterie `0x23`. L’émulation du 5 Plus a confirmé les 256 entrées de la conversion de température et 310 272 combinaisons du calcul d’autonomie. La comparaison varie le niveau de 0 à 100, les 256 valeurs de l’octet 29, six points limites du code de température et les deux états du second indicateur. [Origine de l’indice dans le BMS](../analyse-mcu/comparaison-serie-5.md#batterie-et-format-des-mesures)

Le module Xiaomi Home et les interfaces régionales restent hors des quatre AppPatch. Les résultats décrivent les lectures, représentations et rapports implémentés par ces versions du firmware. La comparaison est établie sur les images et en émulation, sans mesure radio ou matérielle.
