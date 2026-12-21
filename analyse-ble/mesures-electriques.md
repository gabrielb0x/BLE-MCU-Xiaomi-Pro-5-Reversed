# Tension, courant et puissance de la batterie dans les trois images

Sur la Xiaomi Electric Scooter 5 Pro, les propriétés BLE `batVoltage`, `batCurrent` et `batPower` proviennent du groupe périodique BMS. Le calcul inclut une inversion de convention pour le courant et deux étapes de conversion flottante. [Relevé REA](preuves-rea-mesures-electriques.json) · [Pseudo-C](pseudo-source-ble-telemetrie.c)

## Origine de la tension et du courant

Le calcul `0x08007134` forme la somme des treize tensions de cellule dans un mot à `0x20000F2C`. `0x080129C4` la recopie à `0x20000F95`. Les instructions `0x0801553C–0x08015548` déposent le demi-mot bas de cette somme dans les octets 2–3 du bloc périodique de neuf octets. Le courant filtré occupe les deux octets suivants. Les deux valeurs sont écrites poids fort d’abord. [Résumé des cellules](../analyse-mcu/revue-fonctions-principales.md#des-lectures-individuelles-au-contrôle-de-démarrage) · [Moyenne glissante du courant](../analyse-mcu/courant-publie-bms.md)

| Étape | Traitement observé |
| --- | --- |
| MCU moteur `0x5634–0x5686` | Met les mesures en cache, la tension à `0x20000308` et le courant à `0x2000030A`. |
| MCU moteur `0x7C56–0x7C88` | Restitue les neuf octets du bloc, avec les deux demi-mots en ordre poids fort d’abord. |
| BLE `0x00812320` | Conserve la tension comme mot non signé à `0x0020830C`. Extrait les 15 bits de magnitude du courant, les multiplie par dix et conserve le résultat à `0x00208310`. Le bit 15 devient un demi-mot distinct à `0x00208320`. |

Ce chemin établit la convention de mesure logicielle en millivolts et en milliampères après la mise à l’échelle du courant. L'étalonnage du capteur et la précision physique restent à mesurer. [Relais des mesures batterie](../analyse-mcu/relais-mesures-batterie-moteur.md)

## Convention de signe

Le BMS pose le bit 15 du courant codé lorsque la moyenne signée est négative. Cette convention interne correspond à la classe de décharge utilisée par ses accumulateurs. Dans le BLE, le fragment `0x008275DC–0x008275EE` prend la magnitude avec un signe négatif quand le demi-mot de signe vaut zéro. Si le demi-mot vaut un, il conserve la magnitude positive.

Ainsi, pour les courants de magnitude non nulle, **le BLE publie un courant positif en décharge et négatif en charge** selon les conventions de ces firmwares. Le calcul de puissance à `0x00827600–0x0082762E` relit directement la magnitude et donne une puissance positive dans les deux sens.

## Conversions et quantification

Le fragment `0x008275B8–0x00827630` travaille en binary64 avec la constante 0,001, puis convertit chaque mesure en binary32. Le constructeur du cache multiplie chaque flottant par 100 en binary32, convertit avec troncature vers zéro et conserve l’entier signé sur 32 bits. Le facteur 100 est chargé à `0x00826A3A`. Les getters reconvertissent les entiers en binary32 pour les trois propriétés du service 1. Les valeurs transmises sont donc exprimées en centièmes de V, d’A et de W.

En notant `U` la somme brute en mV, `I` la magnitude en mA et `signe` la convention BLE, les calculs de l’instantané sont les suivants.

```text
V = binary32(U × 0,001)
A = binary32(signe × I × 0,001)
W = binary32(((U × 0,001) × I) × 0,001)

cache(V, A, W) = tronquer(binary32(mesure × 100))
```

Le produit par 0,001 du premier calcul et les deux produits de la puissance sont évalués en binary64. Le cache arrondit le produit flottant avant de le tronquer. Cela peut faire perdre un centième par rapport au calcul entier idéal. Dans les relevés Rizin, l’adresse affichée pour deux littéraux VFP est décalée de quatre octets. Les valeurs originales sont 0,001 à `0x008276A8` et 100 à `0x00826BA0`.

| Mesures stables synthétiques | `batVoltage` (V) | `batCurrent` (A) | `batPower` (W) |
| --- | ---: | ---: | ---: |
| 52 V, décharge à 10 A | 52,00 | +10,00 | 520,00 |
| 52 V, charge à 10 A | 52,00 | −10,00 | 520,00 |
| 39,01 V, décharge à 0,53 A | 39,00 | +0,52 | 20,67 |
| 39 V, décharge à 3,37 A | 39,00 | +3,37 | 131,42 |

Le tableau présente les valeurs après division par cent des objets BLE observés. Dans le dernier cas, le produit idéal donne 131,43 W. Le calcul décrit le comportement numérique du firmware, dont la précision réelle dépend aussi des mesures, du filtre et de la cadence.

## Vérification hors matériel

Le vérificateur a comparé **2 108 chaînes complètes** à partir de treize tensions de cellules et d’une séquence de courant synthétiques. Il exécute les routines de résumé, la moyenne de courant, la projection BMS, les fragments de relais moteur, le calcul flottant BLE, le constructeur du cache et les trois getters. Tous les cas concordent avec les conversions du pseudo-C. Parmi les 2 108 jeux d’entrées, 12 écarts de tension, 111 écarts de courant et 15 écarts de puissance apparaissent entre la projection réelle et le calcul entier idéal. Le banc utilise uniquement de la mémoire et des rappels de construction d’objets simulés. [Vérificateur](verifier_mesures_electriques_ble.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -ffp-contract=off -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-telemetrie.c -o "$env:TEMP/pro5-mesures-electriques.dll"
python analyse-ble/verifier_mesures_electriques_ble.py "$env:TEMP/pro5-mesures-electriques.dll"
```
