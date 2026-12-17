# Calcul et transport de la santé batterie sur la 5 Pro

Sur la Xiaomi Electric Scooter 5 Pro, la propriété BLE **3/12 `batSOH`** renvoie le dernier octet du bloc batterie de 13 octets. L’image BMS `DEPRD5C` du paquet MCU `0007` calcule cet indice entre **30 et 100** à partir d’un coefficient interne de capacité, d’une décote liée aux cycles et d’un poids variable. [Relevés REA](preuves-rea-sante-batterie-bms.json) · [Pseudo-C](capacite_publiee_bms.c)

## Décote liée aux cycles

Le rappel `0x080148E4` parcourt dix phases à l’intervalle nominal de 100 ms. En phase 5, `0x080145C8` appelle le producteur `0x080090D8` si l’état BMS vaut 0, 1 ou 2 et si l’octet d’autorisation vaut exactement 1. Le calcul est donc admissible une fois par seconde.

Le producteur soustrait au compteur de cycles équivalents `0x200013B3` la référence conservée dans `0x2000128B`, en arithmétique non signée sur 32 bits. Le compteur de cycles avance tous les 20 000 centièmes de point de variation retenue du niveau de charge. La référence est chargée à l’initialisation. Sur les passages suivants, elle est ramenée au compte courant si celui-ci devient inférieur à la référence ou pendant la fenêtre de recalage. [Cumul des cycles et charge estimée](publication-charge-bms.md) · [Relevés du BMS](preuves-rea-sante-batterie-bms.json)

| Écart de cycles | 0 | 50 | 200 | 700 | 1 400 | 2 000 | 2 500 | 4 000 | 5 000 | 6 000 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Décote brute | 0 | 10 | 50 | 100 | 200 | 300 | 400 | 500 | 600 | 700 |

`0x08018B22` interpole les points de la grille avec une fraction tronquée en Q16. Les abscisses sont des mots à `0x08019F84` et les ordonnées des demi-mots à `0x0801A4D8`. Au-delà de 6 000 cycles d’écart, la décote reste à 700. L’auxiliaire est déjà modélisé dans le pseudo-C des grilles. [Interpolation du BMS](grilles-mesures-bms.md)

## Coefficients et pondération

Le coefficient de travail `k` est relu à `0x20001354`. Quand le marqueur `0x200012B7` vaut 1, le BMS prend le mot miroir de suivi de charge et décharge à `0x200013B8`, le multiplie par 1 000 avec saturation à 32 bits et divise par 9 772 avec troncature. Le candidat est adopté au passage suivant s’il est compris entre 300 et 1 300. Après adoption, le recalage réutilise le compte courant et fixe le poids à 10 pendant le passage d’adoption et les 19 suivants. En régime courant, une baisse du coefficient pénalisé fait descendre le poids d’un cran, jusqu’à zéro. Le poids utilisé dans le mélange est plafonné à 10. [Origine du mot miroir](cumuls-courant-bms.md) · [Relevés du BMS](preuves-rea-sante-batterie-bms.json)

La routine `0x0800AE9C` écrit 920 à `0x2000137E` puis le relit. Le terme complémentaire vaut donc 80. `borner` désigne la saturation à l’intervalle 300–1 000. Le calcul, après la mise à jour de l’état, s’écrit ainsi.

```text
pénalisé = (k - décote) modulo 65536
normalisé = borner(arrondi(borner(k) × 1000 / 920))
ajusté = borner(pénalisé + 80)
somme corrigée = poids × normalisé + (10 - poids) × ajusté
batSOH = somme corrigée div 100
```

La normalisation arrondit à l’entier le plus proche, la moitié vers le haut. La division finale tronque. Pour un coefficient de 920 et un écart de 700 cycles, les deux termes corrigés valent 1 000 et 900. Selon que le poids vaut 0, 5 ou 10, l’indice vaut respectivement **90, 95 ou 100**.

`0x080130B0` conserve le demi-mot de la somme corrigée à `0x200013C3` et son quotient sur un octet à `0x20000FD4`. La somme brute `poids × k + (10 - poids) × pénalisé` est conservée séparément sur 16 bits à `0x200013C1`. Le BLE reçoit le quotient de la somme corrigée.

## Trajet jusqu’à la propriété BLE

| Étape | Copie observée |
| --- | --- |
| BMS `0x08015744–0x08015748` | `0x20000FD4` vers `0x20001083`, octet d’offset 12 dans le groupe `0x45`. |
| MCU moteur `0x56D0–0x56D4`, `0x75EA–0x75EE` | Du bloc entrant vers `0x200002E7`, puis dans le bloc destiné au BLE, au même offset de charge utile. |
| BLE `0x00812172–0x00812174` | De `0x002086AE` à `0x0020835C`, dans le bloc batterie du BLE. |
| BLE `0x008274C8–0x008274CC`, `0x00826A16–0x00826A1A` | Du bloc batterie à l’instantané `0x0020ACAC+0x43`, puis à l’offset `+0x37` du cache applicatif. |
| BLE `0x0081BAC4`, branche 12 | Lit cet octet à `0x0081BF64` et le retourne en entier non signé `u8`, de type `0x80`. Le journal du lecteur le nomme `batSOH`. |

Le même bloc transporte aussi la capacité restante dans un demi-mot distinct. [Capacité restante](../analyse-ble/capacite-restante.md) · [Liste des données BLE](../analyse-ble/donnees-lecture-5pro.md)

## Vérification en émulation

Le vérificateur de capacité a exécuté le producteur Thumb avec les tables originales et comparé **9 087 cas synthétiques** au modèle. Ils couvrent les bornes de la grille, l’arrondi, le rebouclage sur 16 bits, les deux sommes, le quotient et la mise à jour du poids et du compte de référence. Un essai séparé a couvert **12 valeurs candidates** et les passages après adoption. Deux essais isolés ont contrôlé l’écriture du facteur fixe pour **65 536 valeurs initiales** et la publication pour **7 001 sommes**, avec préservation des octets voisins. [Vérificateur du calcul](verifier_capacite_publiee_bms.py)

Le vérificateur du transport a comparé **1 036 trajets en RAM** du bloc BMS jusqu’à l’objet de réponse BLE. L’essai couvre les **256 valeurs possibles** de l’octet injecté à la sortie du calcul. Sur un pack, la correspondance entre l’indice et le pourcentage de capacité mesuré reste à vérifier. [Vérificateur du transport](../analyse-ble/verifier_capacite_restante_ble.py) · [Relevés des trois firmwares](preuves-rea-sante-batterie-bms.json)
