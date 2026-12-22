# Calcul du trajet et historique BLE

Le calcul de trajet associe la vitesse reçue du MCU, la durée des échantillons retenus et un cumul de départ. Le téléphone reçoit une vue calculée à partir de cette progression. L’afficheur peut continuer à lire la mesure instantanée. Ce lot couvre huit points d’entrée de l’AppPatch `2.7.0_0015`. [Cartographie des sorties](telemetrie-sortante.md) · [Pseudo-C du trajet](pseudo-source-ble-trajet.c)

Le calcul des flottants en logiciel est décrit séparément, avec des comparaisons bit à bit des conversions et des opérateurs. [Arithmétique logicielle de l’AppPatch](arithmetique-logicielle.md)

## Cadence et acceptation des mesures

Le démarrage `0x00827778` arme à **10 ms** le temporisateur dont le rappel `0x00817E34` poste l’événement interne `0x1F`. L’initialisation `0x0081A016` associe cet événement à `0x00817E18`, qui appelle le calcul `0x00817898`. Le code calcule l’autonomie à chaque passage. La suite du traitement exige l’état de marche égal à 1 et l’indicateur lu par `0x00812BC0` égal à zéro. Cet indicateur est un octet du contexte applicatif. Son origine complète reste ouverte.

Sur la branche active, le compteur de cadence repart à zéro au **101ᵉ passage**. Le délai nominal est donc de 1,01 s entre essais d’échantillonnage, sous réserve de traitement de chaque événement. À ce passage, seules les vitesses brutes d’au moins **3 dixièmes de km/h** entrent dans le lot et avancent le compteur de secondes de trajet. Cinq échantillons acceptés déclenchent l’intégration. La somme est convertie en entier non signé, réduite à son demi-mot bas, puis divisée par 36 avec troncature. Le résultat s’ajoute au compteur résiduel. Le test de `maxSpeed` compare toujours le nouveau nombre brut à la dernière valeur flottante avant de diviser par dix en cas de mise à jour.

Hors branche active, `0x00817898` efface les neuf champs de référence également effacés par l’entrée autonome `0x00817C84`. Cela comprend les deux références de delta, leurs instantanés, les différences et deux indicateurs de suivi. Les échantillons, le compteur de cadence principal, le ratio lissé et le cumul gardent leurs valeurs dans cette branche.

## Publication et demande de sauvegarde

Lorsque le compteur résiduel atteint 100, le code porte chaque groupe de 100 vers le compteur de dixièmes de km. Il construit ensuite l’instantané **avant** les retenues de fin de routine.

| Champ | Calcul observé |
| --- | --- |
| Distance courante interne | `(km_entiers + dixiemes × 0,1 + residu × 0,001) × 100` en double, puis conversion en flottant. L’instantané vers l’application applique le facteur `0,01`. |
| Temps interne | `((jours × 24 + heures) × 60 + minutes)` réduit à 16 bits, puis multiplié par 60 et additionné au compteur de secondes. |
| Vitesse dérivée | `distance_interne × 36 / secondes` en binary32. Après multiplication par dix, la conversion tronque puis garde le demi-mot bas, utilisé pour `speed`. La conversion VFP sature sur zéro ou au maximum non signé lorsque le quotient sort de la plage numérique. |
| Distance cumulée | Ajoute les parties entières et fractionnaires du départ et de l’instantané. La distance résiduelle du trajet reste dans la mesure courante. |
| Variation de capacité par distance | `0x00817824` prélève les deux valeurs une fois tous les trois appels. Les différences sont sur 16 bits. Lorsque la différence de capacité est non nulle, la routine calcule `delta_capacite × 100 / delta_distance` en mAh/km dans le domaine nominal, garde le demi-mot bas et, si un ratio précédent est présent, publie leur moyenne entière. En émulation, une division entière par zéro renvoie zéro avec le réglage de piège désactivé. [Ratio et autonomie](projection-trajet.md#ratio-de-consommation-mémorisé) |

`0x00818F54` reconstruit la vue d’historique à partir de l’instantané. `0x00817824` met ensuite à jour le suivi du ratio. Le premier passage sur le chemin de publication arme une demande différée et le suivant la traite lorsque l’état de sauvegarde est libre. Ce traitement appelle, dans l’ordre, la préparation de rotation si elle reste à faire, la sauvegarde du résumé, celle du cumul puis celle du ratio. `0x00817C9C` demande la même suite en fin de trajet si le résultat de `0x00817D10` atteint 200. Ce résultat représente les mètres entiers **sur 16 bits**, sans la distance résiduelle. La reprise `0x00817D2E` inclut le trajet courant à partir de 300 unités de ce même résultat. Elle tronque le cumul au km entier avant de le renvoyer en dixièmes.

La préparation `0x0081906C` agit lorsque le compteur d’historique atteint dix. Elle sélectionne le dernier emplacement pour le trajet courant et transmet neuf lignes précédentes et leurs ratios aux routines de sauvegarde. La sauvegarde du cumul `0x00818994` additionne les distances puis applique les retenues en dixièmes et en kilomètres. Le compteur d’historique transmis est borné à dix. La sauvegarde `0x00818A94` élargit le ratio sur 16 bits à une valeur de 32 bits avant l’appel ROM. Les effets physiques de l’API de stockage restent hors de la comparaison.

La relecture, la rotation et le traitement en charge sont détaillés avec les comparaisons d’octets et d’appels au stockage simulé. [Archives de trajet](archives-trajets.md)

En fin de passage, la routine traite les retenues en distance puis en temps. Le compteur de secondes avance le compteur de minutes à 60. Lorsque le calcul heures/minutes franchit 24 heures, le code remplace le champ de jours par le quotient observé. La publication de ce passage a déjà utilisé les compteurs avant ces retenues. Les limites et les reprises sont celles du firmware de cette version.

## Projection des dix trajets

`0x0081887A` lit un enregistrement de 12 octets et produit quatre flottants successifs. Il convertit directement la durée en minutes et le maximum entier. Il transforme la distance par `km + dixièmes × 0,1` et la vitesse dérivée par `valeur × 0,1`. `0x00818F54` active cette reconstruction quand le champ de dixièmes de l’instantané atteint 2 ou lorsque son indicateur interne vaut déjà 1.

Si le nombre de trajets enregistrés est inférieur à dix, le code reproduit les anciennes lignes à partir de la première et ajoute le trajet courant. Les lignes suivantes restent intactes. Lorsque le compteur atteint dix, le code recopie les entrées précédentes 1 à 9 dans les lignes 0 à 8 et met le trajet courant en ligne 9. Cette opération modifie la vue RAM. Les cinq pages envoyées à l’application sont construites plus tard à partir de cette vue. [Pages de lecture](telemetrie-sortante.md#inventaire-des-lectures-et-publications-applicatives)

## Comparaisons

| Entrées comparées au C compilé | Cas concordants |
| --- | ---: |
| Calcul principal `0x00817898` | 24 450 |
| Références, ratio, fin, distance en mètres et reprise `0x00817824`, `0x00817C84`, `0x00817C9C`, `0x00817D10`, `0x00817D2E` | 512 par entrée |
| Conversion d’une ligne `0x0081887A` | 2 000 |
| Vue complète `0x00818F54` | 1 248 |

Les essais couvrent les seuils de vitesse et de distance, la prise en compte de cinq échantillons, les variations de capacité, les retenues, deux séquences de 12 000 passages avec pauses et arrêts et les états de vue historique de zéro à dix lignes. Les comparaisons du calcul principal contrôlent deux blocs RAM, l’ordre des appels externes et les arguments des demandes de sauvegarde. Le calcul natif de la vue historique a été exécuté séparément avec ses appels natifs de conversion. [Relevés REA](preuves-rea-trajet.json) · [Vérificateur Thumb](verifier_trajet.py)

Sous Windows, les comparaisons se relancent depuis la racine avec Zig et le module Python Unicorn disponibles localement.

```powershell
zig cc -std=c11 -O2 -ffp-contract=off -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-trajet.c analyse-ble/pseudo-source-ble-telemetrie.c -o "$env:TEMP/pro5-trajet.dll"
python analyse-ble/verifier_trajet.py "$env:TEMP/pro5-trajet.dll"
```
