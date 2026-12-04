# Publication de la charge et cumul des cycles du BMS

L’image principale DEPRD5C du MCU contient deux traitements périodiques qui partagent une estimation de charge. Le premier calcule l’instantané local, avec une valeur entière et une valeur en centièmes. Le second suit la quantité de charge accumulée en valeur absolue à partir de ces centièmes. Les deux traitements écrivent dans des blocs RAM. [Pseudo-C](publication_charge_bms.c) · [Désassemblage REA](preuves-rea-publication-charge-bms.json)

## Estimation de charge

Le service de courant `0x08010658` appelle `0x08009A30` à sa phase 3. La routine marque l’opération en cours via `0x0801301C`, puis calcule l’écart entre le cumul courant lu par `0x08018528` et le cumul mémorisé. Elle retient l’écart signé dans [−49, 49]. En dehors de cet intervalle, la contribution est nulle. Un indicateur de reprise non nul permet de prendre immédiatement le cumul courant comme référence. Le cumul mémorisé est rafraîchi en fin d’appel et l’indicateur de reprise est effacé. [Rotation du service de courant](revue-fonctions-principales.md)

| État interne de `0x08009A30` | Transition observée |
| --- | --- |
| Premier passage | Lit le demi-mot initial via `0x0801857C`, initialise la valeur courante et la valeur de travail, puis passe en phase 4. |
| Phase 1, estimation ordinaire | En l’absence de condition prioritaire, appelle le lissage `0x08010408` avec la valeur courante, la cible corrigée, la contribution, le courant et le coefficient. Écrit la sortie dans la valeur courante. |
| Phase 1, condition basse ou haute | La condition basse égale à 1 publie 0 et sélectionne la phase 3. La condition haute égale à 1 publie 10 000 et sélectionne la phase 2 si les deux branches prioritaires ont été écartées. |
| Phase 1, attente égale à 1 | La différence entre charge courante et référence de repli est acceptée dans [−1 000, −1] ou [1, 500]. Dans ces plages, le compteur avance, avec saturation à 255. En dessous de 120, la routine sélectionne la phase 6. Hors de ces plages ou lorsque le compteur atteint 120, elle publie la référence de repli, efface le compteur et sélectionne la phase 5. |
| Phases 2 et 3 | Conserve la phase tant que la condition haute ou basse correspondante est non nulle. À zéro, repasse en phase 1 et applique le lissage. |
| Phase 4 | Passe en phase 1 et applique le lissage. |
| Phase 5, phase 6 et autres valeurs | Partagent le même chemin. Une attente nulle réactive le lissage et la phase 1. Une attente non nulle conserve la phase et la valeur de travail. |

La condition basse, l’attente égale à 1 et la condition haute sont évaluées dans cet ordre en phase 1. Après lissage, `0x08010704` remet le compteur de confirmation à zéro quand la magnitude du courant dépasse 200. Ces conditions sont décrites par leurs effets sur l’estimation logicielle. La valeur de travail et la valeur courante ont des logements RAM distincts. [Calcul du lissage](estimation-bms.md) · [Effacement du compteur lié au courant](variations-estimation-bms.md)

| Adresse | Champ et accès en RAM |
| --- | --- |
| `0x0800AD9C`, `0x08012F18` | Lit et écrit l’estimation courante, un demi-mot à `0x20001357`. |
| `0x0800AE14`, `0x0800AE20` | Lisent les octets de condition haute et basse à `0x20001378` et `0x2000137D`. |
| `0x08018510` | Lit l’attente à `0x200013A6`. |
| `0x0801857C` | Lit le demi-mot initial à `0x20001387`. |
| `0x0801301C` | Écrit le marqueur de publication à `0x200013AA`. |

## Conversion de l’instantané

`0x08009A30` efface le marqueur de publication, puis appelle `0x08012ED0` avec la valeur de travail. À cette étape, le firmware publie trois valeurs.

| Destination RAM | Valeur |
| --- | --- |
| `0x20000FD3` | Quotient signé par 100, augmenté de 1 si le reste signé est strictement supérieur à 50, puis réduit à un octet. Par exemple, 5 450 donne 54 et 5 451 donne 55. |
| `0x20000FDF` | Produit de l’octet publié par le quotient entier non signé de la référence à `0x20000FDB` divisée par 100, avec conservation du mot bas. |
| `0x200013AB` | Demi-mot bas de l’estimation d’origine en centièmes. |

Une référence de 9 849 est donc divisée en 98 avant le produit. Pour une estimation de 5 451, le résultat de ce produit vaut 5 390. Le mot obtenu alimente le bloc batterie étendu et aboutit à `batSoc` côté BLE. Les tests isolent également le comportement signé de l’auxiliaire, tandis que son appelant élargit un demi-mot sans signe. [Calcul de la référence et empaquetage](capacite-publiee-bms.md) · [Propriété BLE](../analyse-ble/capacite-restante.md)

## Cumul des écarts de charge

La phase 5 du service de courant appelle `0x08008838`. La routine lit via `0x08018504` le demi-mot précédemment publié par `0x08012ED0`. Au premier passage, elle reprend un total et un cumul initiaux présents en RAM, puis sélectionne sa phase interne 2. Sur les passages suivants, elle passe en phase interne 1 et ajoute au cumul la magnitude de la différence avec le demi-mot précédent. Les variations d’au moins 500 centièmes sont filtrées. Pour le motif signé extrême `0x80000000`, la négation ARM conserve le signe, puis la saturation ramène le cumul à zéro.

À partir de 20 000 centièmes cumulés, la routine remet le cumul à zéro, excédent compris, puis incrémente le total sur 32 bits avec saturation. Dans la plage d’estimation de 0 à 10 000, ce seuil correspond à une charge complète suivie d’une décharge complète. Le calcul se base sur les changements de l’estimation publiée. Le marqueur est posé au début, puis effacé avant la publication du cumul résiduel.

| Adresse | Champ et accès en RAM |
| --- | --- |
| `0x0800ADB4`, `0x08012F30` | Lit et écrit le total sur 32 bits à `0x20001348`. |
| `0x08012E8C` | Publie le total sur 32 bits à `0x200013B3` et son demi-mot bas à `0x20000FD5`. |
| `0x08012EA0` | Publie le cumul résiduel à `0x200013B1`. |
| `0x08012FBC` | Écrit le marqueur de publication à `0x200013B0`. |

## Comparaisons C et Thumb

| Entrées | Cas concordants |
| --- | ---: |
| Automate de charge `0x08009A30` | 9 452 |
| Conversion de l’instantané `0x08012ED0` | 11 036 |
| Cumul des écarts `0x08008838` | 3 184 |
| Lecteurs sur 16 bits `0x0800AD9C`, `0x0801857C` | 65 536 chacun |
| Lecteurs sur 8 bits `0x0800AE14`, `0x0800AE20`, `0x08018510` | 256 chacun |
| Écritures `0x08012F18`, `0x0801301C` | 768 chacune |
| Auxiliaires du cumul `0x0800ADB4`, `0x08012E8C`, `0x08012EA0`, `0x08012F30`, `0x08012FBC` | 774 chacun |
| **Total** | **160 918** |

Unicorn exécute les sous-appels natifs et limite l’exécution aux plages de code sélectionnées. Les deux automates sont comparés sur 6 144 octets de RAM par cas, avec un contrôle séparé des deux écritures de leur marqueur. Les cas incluent toutes les valeurs de phase de l’automate de charge, les bornes des divisions et des compteurs et 1 024 enchaînements de la phase 3 à la phase 5. La RAM reste stable entre deux lectures consécutives dans un même appel. L’émulation couvre le calcul local sur des entrées synthétiques. Le comportement pendant une interruption concurrente et l’usage des instantanés par les consommateurs externes restent ouverts. [Vérificateur](verifier_publication_charge_bms.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/publication_charge_bms.c analyse-mcu/estimation_bms.c analyse-mcu/variations_estimation_bms.c analyse-mcu/grilles_mesures_bms.c analyse-mcu/entiers_estimation_bms.c -o "$env:TEMP/pro5-bms-charge-pub.dll"
python analyse-mcu/verifier_publication_charge_bms.py "$env:TEMP/pro5-bms-charge-pub.dll"
```
