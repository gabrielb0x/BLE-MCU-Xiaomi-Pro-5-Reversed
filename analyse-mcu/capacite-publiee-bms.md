# Capacité restante calculée et exposée par le BMS

L’image BMS `DEPRD5C` du paquet `0007` calcule un mot de capacité restante à partir de la capacité de référence et du niveau de charge arrondi. Le second demi-mot de son bloc de mesures de 13 octets porte une version divisée par dix. Ce mot est relayé au BLE, qui multiplie par dix et l’expose sous le nom `batSoc`. L’usage de la même valeur dans le calcul d’un ratio en mAh par distance établit l’unité utilisée côté BLE. [Pseudo-C](capacite_publiee_bms.c) · [Désassemblage REA](preuves-rea-capacite-publiee-bms.json) · [Propriété et unité côté BLE](../analyse-ble/capacite-restante.md#pourquoi-lunité-correspond-aux-mah)

## Référence, état de charge et capacité restante

Dans `0x080090D8`, l’instruction à `0x080090E2` fixe la constante 9 772. Le fragment `0x080093C2–0x080093D8` multiplie cette constante par le coefficient non signé lu à `0x200012A9`. L’auxiliaire `0x08018266` divise par 1 000 et arrondit à l’entier le plus proche, vers le haut en cas d’égalité. `0x08013034` conserve le résultat aux adresses `0x20000FDB` et `0x200013BD`. Il recalcule également le restant en divisant d’abord la référence par 100, puis en multipliant le quotient entier par l’octet de niveau courant.

Ce coefficient est relu à `0x20001354` via `0x0800ADA8` dans plusieurs états de `0x080090D8`. Sur le chemin d’initialisation qui choisit la valeur de repli, le code à `0x080090A8` utilise 1 000. L’initialisation `0x080071D8` écrit par ailleurs une référence fixe de 10 000 à `0x20000FD7`. Ces deux références sont des champs distincts. La valeur de 9 772 peut être corrigée par le coefficient, alors que le chemin de métadonnées relevé divise la référence fixe par dix.

La même constante 9 772 normalise aussi le total net produit par l’intégrateur `0x08008618`. Le code ajoute dix fois l’échantillon à son reste puis en extrait les unités par division par 3 600 000. Avec un pas de 10 ms et un courant exprimé en mA, ce diviseur donne des mAh, puisqu’une heure vaut 3 600 000 ms. La programmation de la cadence et la normalisation renforcent cette lecture. L’étalonnage du courant reste à confirmer sur une carte. [Intégration du courant et cadence](revue-fonctions-principales.md#intégration-du-courant-et-publication)

| Adresse RAM | Valeur observée |
| --- | --- |
| `0x200013AB` | Estimation du niveau de charge en centièmes, gardée en interne. |
| `0x20000FD3` | Niveau de charge entier. `0x08012ED0` arrondit vers le haut lorsque le reste de la division par 100 dépasse strictement 50. |
| `0x20000FD7` | Référence fixe initialisée à 10 000. |
| `0x20000FDB` | Référence dépendant du coefficient, `arrondi(9 772 × coefficient / 1 000)`. |
| `0x20000FDF` | Estimation restante, `niveau entier × plancher(référence / 100)`. |

Par exemple, une référence de 9 772 et un niveau de 53 donnent 5 141 en RAM. Après transport du quotient 514 et remise à l’échelle par le BLE, `batSoc` vaut **5 140**. La quantification a lieu d’abord au niveau de charge entier, puis dans le passage du restant à un demi-mot transmis. [Publication de l’estimation de charge](publication-charge-bms.md)

## Les représentations série et leur rapport avec le BLE

La décompression Thumb à `0x0800352A` restaure deux tables de descripteurs de mesures en RAM. Les entrées ci-dessous ont été relues dans ces tables en exécutant les fonctions de recherche de l’image dans Unicorn. Les identifiants servent ici à relier producteurs et consommateurs observés.

| Groupe interne | Descripteur RAM | Source et taille | Rapport avec la capacité |
| --- | --- | --- | --- |
| `0x94` | `0x200003C4` | `0x20000FD3`, 20 octets | Contient la référence et le restant à `+8` et `+12`, sur 32 bits little-endian. |
| `0x45` | `0x2000083C` | `0x20001077`, 13 octets | Contient les cycles à `+0`, le restant divisé par dix à `+2` et la référence corrigée divisée par dix à `+4`. Trois demi-mots en ordre poids fort d’abord. |
| `0x60` | `0x200008C8` | `0x20001084`, 10 octets | Le dernier demi-mot contient `plancher(u32[0x20000FD7] / 10)`, soit 1 000 pour la référence fixe observée. |
| `0x61` | `0x200008DC` | `0x200000F0`, 8 octets | Le dernier demi-mot contient la valeur de `0x20000F85`, plafonnée à 650 000, puis divisée par dix. Son unité reste à attribuer. |

`0x0801537C` compose les trois derniers groupes. Le moteur lit le second demi-mot de `0x45` et le transmet au BLE. La multiplication par dix du BLE reconstitue la valeur dans la limite de la troncature du BMS. Le premier octet de niveau du bloc périodique reste la source de `electricity`, tandis que `batCurrent` mesure un courant instantané et `remainMileage` une distance estimée. Les deux derniers groupes appartiennent au chemin des métadonnées hexadécimales. [Télémétrie du MCU moteur](telemetrie-moteur.md) · [Télémétrie sortante du BLE](../analyse-ble/telemetrie-sortante.md)

## Comparaisons

Le banc confirme quatre descripteurs d’origine et compare 69 732 cas C/Thumb. Les 65 536 coefficients 16 bits couvrent la multiplication, l’arrondi, la mise à jour des deux capacités et le miroir de la référence. Les 4 196 projections de la plage `0x080156DA–0x08015726` vérifient les six octets produits et la préservation des sept octets suivants. Les entrées sont synthétiques. [Vérificateur](verifier_capacite_publiee_bms.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/capacite_publiee_bms.c -o "$env:TEMP/pro5-bms-capacite-publiee.dll"
python analyse-mcu/verifier_capacite_publiee_bms.py "$env:TEMP/pro5-bms-capacite-publiee.dll"
```
