# Capacité restante remontée par le BLE

Sur le couple **BLE `2.7.0_0015` et MCU `0007`**, la propriété de télémétrie **`batSoc`** renvoie l’estimation de capacité restante du BMS. Le BLE l’expose comme un entier non signé de 16 bits, **service 1, propriété 3**. Le chemin de rapport sur abonnement reprend la même valeur. Le nom `batSoc` peut prêter à confusion, puisque le pourcentage de la jauge est publié séparément par `electricity`. [Relevés REA BLE et moteur](preuves-rea-capacite-restante-ble.json)

## Du BMS au cache applicatif

| Étape | Comportement vérifié |
| --- | --- |
| BMS `0x08012ED0` | Calcule une estimation à partir du pourcentage arrondi et de la capacité de référence. Le résultat est stocké à `0x20000FDF`. |
| BMS `0x080156EA–0x08015724` | Divise la capacité restante par 10 avec troncature et écrit le résultat dans le deuxième demi-mot du bloc batterie étendu, poids fort d’abord. Le troisième demi-mot contient la capacité de référence avec la même mise à l’échelle. |
| MCU moteur `0x5688`, puis `0x75AE–0x75EE` | Met les valeurs en cache, dont le deuxième demi-mot à `0x200002DC`. Il restitue les mêmes treize octets lors de la construction du bloc qui monte au BLE. |
| BLE `0x0081213C` | Décode le deuxième demi-mot big-endian, le multiplie par 10 et conserve les 16 bits bas à `0x00208354`. Il décode également le troisième demi-mot avec le même facteur. |
| BLE `0x00827630` et `0x00826AD0` | Copie la valeur dans l’instantané, puis à `cache+0x3A`. |
| BLE `0x0081C256` → `0x0081B7C8` → `0x0081B80C` | Sélectionne le service 1 et la propriété 3, puis construit l’objet `u16` de type `0x82`. |
| BLE `0x0081D694–0x0081D6EC` | Construit la même valeur pour la notification quand l’abonnement est actif et que la valeur a changé ou n’a encore jamais été soumise. |

La valeur du BLE vaut donc `10 × (capacité BMS / 10)`, avec division entière. Par exemple, une référence de 9 772 et un niveau de 53 % donnent 5 141 dans le BMS, puis **5 140** dans `batSoc`. L’estimation part d’un pourcentage déjà arrondi. Le pas de codage de 10 mAh ne représente donc pas la précision réelle. [Capacité et bloc interne du BMS](../analyse-mcu/capacite-publiee-bms.md)

## Pourquoi l’unité correspond aux mAh

Le calcul d’estimation utilise une capacité de référence et le code du trajet lève l’ambiguïté sur l’unité. `0x00817824` relit le même demi-mot en `0x00208354`, prend la différence entre deux relevés de capacité et la rapporte à la distance parcourue. Le code associé nomme ce résultat `perkm_mah` dans le journal. Ce rapprochement établit l’interprétation du champ en **milliampères-heures (mAh)** par le firmware. La justesse physique de l’estimation reste à mesurer sur batterie. [Calcul de la charge côté BMS](../analyse-mcu/publication-charge-bms.md#conversion-de-linstantané) · [Calcul du trajet BLE](trajet.md)

| Propriété | Grandeur |
| --- | --- |
| `batSoc` | Capacité restante estimée, en mAh, publiée par pas de 10. |
| `electricity` | Niveau affiché en pourcentage. |
| `batCurrent` | Courant signé, [moyenné sur dix échantillons dans le BMS](../analyse-mcu/courant-publie-bms.md). L’échelle du cache est le centième d’ampère. |
| `remainMileage` | Autonomie estimée, calculée depuis le niveau de batterie. |

## Vérification hors matériel

Le banc confronte les **65 536 demi-mots** de réception au pseudo-C, puis suit **2 059 cas** depuis le tampon BLE jusqu’à l’objet de propriété. Il rejoue aussi **1 036 chaînes BMS → moteur → AppPatch**, en transmettant les octets entre les émulateurs et en comparant l’objet final. Les routines travaillent sur des données synthétiques en RAM, avant le transport radio. [Pseudo-C du décodage](pseudo-source-ble-telemetrie.c) · [Vérificateur](verifier_capacite_restante_ble.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-telemetrie.c -o "$env:TEMP/pro5-capacite-restante.dll"
python analyse-ble/verifier_capacite_restante_ble.py "$env:TEMP/pro5-capacite-restante.dll"
```
