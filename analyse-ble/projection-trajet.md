# Autonomie, consommation et durée publiées par le BLE

L'AppPatch `2.7.0_0015` de la Xiaomi Electric Scooter 5 Pro calcule séparément l'autonomie restante, un ratio de consommation du trajet et le temps de conduite publié. Les trois grandeurs utilisent des échelles différentes. Les essais suivants prolongent les comparaisons du calcul de trajet jusqu'aux objets BLE. [Pseudo-C](pseudo-source-ble-telemetrie.c) · [Relevés REA](preuves-rea-projection-trajet.json)

## Estimation de l'autonomie

Le rappel `0x00817E18` appelle le calcul du trajet `0x00817898`. Les instructions `0x008178A4–0x008178D0` lisent l'octet `0x00208309` du niveau de batterie et calculent en binary32.

```text
autonomie_km = binary32(niveau × 60 / 100 + 0,5)
```

Le produit, le quotient et la somme sont évalués séparément en binary32. Le résultat est conservé à `0x00208754`. La condition qui détermine ensuite le traitement du trajet intervient après cette écriture. Le niveau de batterie est donc la seule mesure relue dans ce calcul d'autonomie.

| Niveau de charge | Autonomie numérique publiée |
| ---: | ---: |
| 0 % | 0,50 km |
| 25 % | 15,50 km |
| 50 % | 30,50 km |
| 75 % | 45,50 km |
| 100 % | 60,50 km |

Le fragment `0x00827570–0x00827574` recopie le flottant dans l'instantané, à l'offset `+0x10`. Le constructeur du cache à `0x00826A80` le multiplie par 100 en binary32 et tronque le résultat en entier signé. La lecture **1/7 `remainMileage`** reconvertit cet entier en flottant. L'objet de réponse contient donc une valeur en centièmes de km.

Une deuxième entrée, `0x0081778A`, calcule `floor(floor(niveau × 5000 / 3750) × 15 / 100)` et écrit son résultat au même emplacement. Avec un niveau de 100 elle donne 19 km. La recherche d'instructions `BL`, de sauts courts, de sauts longs inconditionnels et de mots littéraux vers cette entrée dans l'AppPatch décompressé n'a identifié aucun appelant. Le rappel périodique confirmé utilise la formule à 60 km exposée ci-dessus. Les appels indirects éventuels de la variante entière restent à identifier. [Calcul entier préalablement isolé](utilitaires-instantane.md#variante-de-lestimation)

## Ratio de consommation mémorisé

Le chemin `0x00817824` exploite la capacité restante en mAh de `0x00208354` et la distance du trajet en centièmes de km de `0x0020877C`. Pour une progression nominale avec une distance positive et une baisse de capacité, le ratio prend la forme suivante.

```text
ratio_recent = delta_capacite_mAh × 100 div delta_distance_centiemes_km
ratio_lisse = (ratio_recent + ratio_precedent) div 2
```

Quand le ratio précédent vaut zéro, la dernière ligne est remplacée par la copie directe du ratio récent. Le rapport s'exprime en **mAh/km**, avec les troncatures et les différences sur demi-mots déjà décrites dans le calcul de trajet. Par exemple, une perte de 160 mAh sur 1 km donne 160 mAh/km. La valeur récente de 160 combinée à un ratio précédent de 320 donne un ratio lissé de 240.

Au chargement des archives, `0x008177B8` produit un ratio initial à partir des dix entrées mémorisées. Il trie les valeurs, écarte les deux extrêmes, ignore les zéros dans la tranche restante et utilise 160 si le quotient calculé vaut zéro. Les comparaisons d'autonomie emploient cinq historiques, dont ceux donnant 80, 160 et 320 mAh/km. À niveau de charge égal, leur estimation périodique est identique. [Capacité restante en mAh](capacite-restante.md) · [Archives et moyenne initiale](archives-trajets.md#reprise-des-données-de-trajet-et-rotation)

## Durée de conduite et distance courante

`0x00827512–0x0082754C` lit la distance interne à `0x0020877C` et la durée en secondes à `0x00208780`. La première valeur est convertie en km par multiplication par 0,01 en binary64. La deuxième utilise deux fois le facteur **0,0167** en binary64, soit une conversion approximative de secondes en heures. Tous deux sont ensuite convertis en binary32 et copiés dans l'instantané.

```text
distance_km = binary32(distance_interne × 0,01)
duree_h = binary32(secondes × 0,0167 × 0,0167)
cache = tronquer(binary32(valeur × 100))
```

Les littéraux binary64 se trouvent à `0x00827694` et `0x0082769C`. Les lectures VFP les emploient avant conversion. La construction du cache à `0x00826A36–0x00826A56` prépare les deux entiers. Le lecteur **1/9 `currentMileage`** donne les centièmes de km et le lecteur **2/8 `driveTime`** les centièmes d'heure.

Avant l'arrondi final, le facteur de durée donne un écart relatif de +0,4004 % par rapport à une conversion exacte par 3 600. Cet écart est distinct de la cadence nominale du service de trajet.

| Secondes internes | Valeur publiée en centièmes d'heure | Valeur idéale après troncature |
| ---: | ---: | ---: |
| 3 600 | 100 | 100 |
| 36 000 | 1 004 | 1 000 |
| 86 400 | 2 409 | 2 400 |

## Comparaisons Thumb

Le banc exécute les instructions originales de calcul, de copie d'instantané et de construction du cache, puis les getters. Il compare le résultat du pseudo-C et les objets de réponse en mémoire.

| Comparaison | Cas concordants |
| --- | ---: |
| Autonomie périodique, sur les 101 niveaux, cinq historiques, trois capacités et deux états du service | 3 030 |
| Variante entière | 101 |
| Ratio de consommation sur des progressions synthétiques | 48 |
| Distance et durée projetées, avec les deux getters | 1 448 |

Sur les 1 448 durées testées, 559 projections diffèrent de la troncature d'une conversion exacte par 3 600. Le test utilise des secondes internes synthétiques et la cadence effective et la précision d'une mesure de trajet restent à mesurer sur matériel. [Vérificateur](verifier_projection_trajet_ble.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -ffp-contract=off -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-telemetrie.c analyse-ble/pseudo-source-ble-utilitaires-instantane.c -o "$env:TEMP/pro5-projection-trajet.dll"
python analyse-ble/verifier_projection_trajet_ble.py "$env:TEMP/pro5-projection-trajet.dll"
```
