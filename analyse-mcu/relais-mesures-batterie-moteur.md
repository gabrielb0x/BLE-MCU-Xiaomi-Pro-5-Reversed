# Relais des mesures batterie dans le MCU moteur

L’image moteur du paquet MCU `0007` met en cache six valeurs de batterie dans `0x5160`, puis les relit pendant la publication de télémétrie `0x7978`. Les comparaisons isolent ces calculs sur des tampons locaux. [Pseudo-C](relais_mesures_batterie_moteur.c) · [Relevés REA](preuves-rea-relais-mesures-batterie-moteur.json)

## Du cache batterie à la publication

| Valeur | Adresse moteur | Traitement observé |
| --- | --- | --- |
| État | `0x200002E6` | L’octet est conservé dans le cache, y compris à 0 et à 255. |
| Niveau | `0x20000306` | La lecture borne à 100. La publication reprend la valeur en cache même si un autre producteur l’a remplacée. |
| Tension | `0x20000308` | Deux octets donnent un demi-mot. Le poids fort vient d’abord dans le bloc. |
| Courant | `0x2000030A` | Même ordre des octets. Le motif reste intact dans le cache moteur. |
| Température batterie | `0x2000030C` | Octet conservé tel quel. |
| Valeur annexe | `0x2000030E` | Demi-mot publié avec le poids fort d’abord. L’octet bas est aussi lu par un diagnostic local. |

Les trois demi-mots s’écrivent en little-endian dans la RAM ARM. La publication remet le poids fort en premier. Les essais comparent les neuf octets de données et les voisins du cache. Les échelles côté BLE sont décrites dans le rapport de télémétrie. [Bloc batterie relayé](telemetrie-moteur.md#bloc-batterie-relayé)

## Copies de métadonnées et troisième sonde

Les deux boucles de `0x5160` recopient les métadonnées dans leur ordre d’origine. Elles préservent les dix et huit octets déjà suivis dans le BLE. Le bloc distinct qui inclut la troisième sonde relit uniquement l’octet bas du demi-mot lissé en `0x200002A8`. Les 65 536 motifs du demi-mot produisent la même troncature dans les instructions Thumb et dans le modèle C. Le lien entre cet octet et une propriété de l’application reste à établir. [Raccord BLE des métadonnées](../analyse-ble/telemetrie-sortante.md#les-deux-blocs-de-métadonnées-batterie)

## Diagnostic horodaté

Dans le dernier bloc de `0x4018`, le test porte sur le bit 5 de l’octet bas de la valeur annexe. Si la mesure signée en `0x20001770` est inférieure à 104, le témoin en `0x20000311` reprend ce bit immédiatement et laisse l’horodatage intact. À partir de 104, un bit absent remet le témoin à zéro et enregistre l’instant courant. Un bit présent pose le témoin uniquement si l’écart non signé sur 64 bits dépasse strictement 16 000 unités. Les essais couvrent la valeur exacte du seuil et les rebouclages du compteur. La signification physique du bit et la durée de l’unité restent à établir.

## Vérification

| Sous-bloc | Cas concordants |
| --- | ---: |
| `0x5634–0x5686`, cache de six valeurs | 4 096 |
| `0x7C56–0x7C88`, lecture des valeurs publiées | 4 096 |
| `0x5862–0x5870`, première copie | 2 048 |
| `0x58AA–0x58B8`, seconde copie | 2 048 |
| `0x57F2–0x57FA`, octet de température | 65 536 |
| `0x44B8–0x44FE`, témoin et horodatage | 378 |
| **Total** | **78 202** |

Le relevé `0x5160` correspond aux sous-blocs de lecture des mesures, de copies et de présentation de la sonde. Les sous-blocs de publication et de diagnostic approfondissent deux entrées déjà comparées. Le banc s’arrête aux bornes indiquées et n’utilise aucun appareil connecté. [Vérificateur](verifier_relais_mesures_batterie_moteur.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/relais_mesures_batterie_moteur.c analyse-mcu/image_secondaire_telemetrie.c -o "$env:TEMP/pro5-relais-mesures-batterie-moteur.dll"
python analyse-mcu/verifier_relais_mesures_batterie_moteur.py "$env:TEMP/pro5-relais-mesures-batterie-moteur.dll"
```
