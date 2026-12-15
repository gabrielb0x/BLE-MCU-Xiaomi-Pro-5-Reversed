# Pilote d’acquisition du MCU moteur

L’image secondaire `SZMC-ES-ZM-0283M` prépare le convertisseur analogique et la copie de son résultat avant que l’IRQ 12 ne consomme les demi-mots en RAM. Le lot relie la construction des rangs à la description utilisée au démarrage. Le modèle C recalcule les états observables dans des tableaux représentant les registres. [Pseudo-C](pilote_acquisition_moteur.c) · [Relevés REA](preuves-image-secondaire/rea-pilote-acquisition.json)

## Description générale du convertisseur

| Entrée | Effets vérifiés en mémoire |
| --- | --- |
| `0x8738` | Met douze mots du bloc à zéro. Écrit un mot avec douze bits consécutifs à 1 dans un autre champ. Remet à zéro les deux octets d’état du descripteur, puis retourne 0. |
| `0x8428` | Valide l’instance et six champs du descripteur, demande une remise à zéro interne, puis combine les champs dans les registres de configuration. Le mode 1 ou 2 sélectionne un bit distinct et la même position pour un groupe de trois bits. Ces deux modes remettent également un octet de configuration à zéro. La préparation validée termine avec l’état du descripteur à 1 et retourne 0. |
| `0x83F4` | Demande une écriture avec une sélection d’un seul bit. Le code accepte l’un des huit bits bas ou le bit 15. |

Dans `0x8428`, le premier octet auxiliaire à `+0x38` est remis à zéro seulement si l’état préalable vaut zéro. La préparation préserve aussi les bits hauts du mot à `+0x20`, qu’elle modifie sur ses trois bits bas. Dans l’image, des paramètres hors des limites vérifiées atteignent une branche d’assertion qui masque les interruptions et boucle. Les essais détectent ce point d’arrêt sans exécuter la boucle. Le C représente ce cas par un résultat explicite.

## Insertion d’un canal dans une suite

`0x8598` vérifie le canal, le rang, un seuil de 12 bits et la classe de la séquence. Il place le numéro de canal dans un champ de cinq bits, à la position `6 × rang + 2`, puis remplace les deux bits bas du mot de séquence par la classe. Pour les rangs 1 à 4, il écrit aussi un seuil dans l’un des quatre mots dédiés. Le rang 0 conserve ces quatre mots.

La routine positionne un bit d’option si la valeur associée vaut exactement 1. Avec le mode 2 du descripteur, une valeur d’option non nulle pose deux indicateurs RAM et produit le retour 1. Une option à zéro dans ce mode pose un autre bit du registre de commande et conserve le retour 0. Le modèle garde cette différence entre « exactement 1 » et « non nul ».

Le code sélectionne ensuite un mot selon le groupe de canal. Le décalage du champ vaut `8 × (canal + 1)` pour les canaux 0 à 2 et `8 × (canal − 3)` pour les suivants. Dès le canal 7, le décalage atteint 32 et le Thumb produit zéro pour le masque et la valeur insérée. Le mot choisi est donc réécrit avec la même valeur. Les deux opérations en RAM simulée éclairent pourquoi `0x2830` complète les mots avec des littéraux après les appels de préparation des rangs.

## Chemin exécuté au démarrage

`0x2830` prépare un descripteur local, remet le convertisseur à zéro, appelle `0x8428`, puis appelle `0x8598` quatre fois. Dans le plan de registres de l’ES32F0283, les quatre champs de séquence injectée contiennent les canaux **12, 11, 10 et 15**. Le bit `0x40` ajouté à `ADC_ICHS` choisit le front montant du déclencheur. Les constantes `0x0E1C6104` et `0x09` dans les registres de séquence régulière sélectionnent cinq canaux dans l’ordre **4, 6, 7, 14 et 9**. Le firmware configure ensuite l’IRQ 12 par `0x9CC4`. Son traitement consulte le tampon DMA des conversions régulières. [Plan des registres ADC](https://github.com/ChibiOS/ChibiOS-Contrib/blob/8543dc51196de306df32d7d166a98c7ed6c6d5c9/os/common/ext/CMSIS/ES32/FS026/FS026/reg_adc.h#L527-L662) · [Raccordement des voies thermiques](telemetrie-moteur.md#acquisition-et-conversion-des-trois-voies-thermiques-locales)

`0x292C` relit les mots de source et de destination du transfert et les réécrit si nécessaire. La source est le mot de résultat ADC et la destination appartient au tampon de demi-mots de l’IRQ 12 déjà identifié dans le rapport de télémétrie. L’aide `0x9D1C` choisit un mot à partir du groupe demandé, le compare à la valeur attendue puis l’écrit tant qu’une lecture ne la confirme pas. Avec les registres simulés, un mot déjà égal évite toute écriture et un autre mot déclenche une seule écriture. [Acquisition, filtrage et thermistances](telemetrie-moteur.md#acquisition-et-conversion-des-trois-voies-thermiques-locales)

## Vérification

| Entrée | Cas concordants |
| --- | ---: |
| `0x8738` | 384 |
| `0x8428` | 654 |
| `0x8598` | 3 044 |
| `0x83F4` | 260 |
| `0x2830` | 512 |
| `0x292C` | 512 |
| `0x9D1C` | 768 |
| **Total** | **6 134** |

Les essais comparent les instantanés complets des blocs simulés et les descripteurs lorsque la routine les modifie. Les deux fonctions de démarrage exécutent aussi leurs sous-appels natifs. Les contrôles couvrent tous les canaux et rangs admis, les modes et options significatifs, les décalages d’au moins 32 bits, les assertions de validation et les écritures conditionnelles du transfert. Le modèle porte sur les valeurs finales. Les effets électriques, le rythme d’acquisition, l’ordre des conversions réelles et la correspondance des canaux avec les broches physiques restent à mesurer. [Vérificateur Thumb](verifier_pilote_acquisition_moteur.py)

Sous Windows, la comparaison se relance depuis la racine avec Zig et Unicorn disponibles localement.

```powershell
zig cc -std=c11 -O2 -shared '-Wl,--export-all-symbols' analyse-mcu/pilote_acquisition_moteur.c -o "$env:TEMP/pro5-pilote-acquisition.dll"
python analyse-mcu/verifier_pilote_acquisition_moteur.py "$env:TEMP/pro5-pilote-acquisition.dll"
```
