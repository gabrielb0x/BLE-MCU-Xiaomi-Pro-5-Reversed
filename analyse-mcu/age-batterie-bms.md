# Durées en heures et référence de tension du bloc batterie

Sur la Xiaomi Electric Scooter 5 Pro, les octets 6 à 11 du bloc étendu BMS `0x45` du MCU `0007` contiennent trois demi-mots dont le rôle n’était pas détaillé. Deux proviennent du calcul de durée depuis une date de référence, tandis que le troisième reprend la constante 54 600. Le MCU moteur relaie ces six octets jusqu’au BLE. [Relevés REA](preuves-rea-age-batterie-bms.json) · [Bloc de capacité restante](capacite-publiee-bms.md)

## Deux durées distinctes

`0x0800A938` calcule le nombre d’heures écoulées entre la date de référence conservée par le BMS et l’heure du RTC. Les minutes et les secondes ne participent pas au calcul. Lorsque la date courante est antérieure à la référence, le résultat est zéro. Ce traitement sur 32 bits et les années bissextiles sont documentés dans le [calendrier du BMS](calendrier-bms.md).

La plage `0x080153C2–0x080153D8` du producteur des mesures prépare deux résultats indépendants.

- Un marqueur RAM à `0x20000031` commande le calcul courant. Quand il vaut exactement 1, le premier résultat vaut zéro et le RTC n’est pas lu. Quand le marqueur vaut zéro, les deux mots RTC sont lus par le calcul calendaire. Le rôle complet du marqueur reste à déterminer.
- L’entrée `0x0800AA44` lit toujours le mot historique à l’offset 6 du bloc de date `0x20000F64` et le renvoie intégralement. Dans `0x0800F680–0x0800F68E`, une comparaison non signée entre ce même mot et les heures recalculées sépare les cas où la durée courante dépasse la valeur précédente. Il s’agit donc d’une valeur historique du même calcul horaire. La périodicité de son actualisation et l’événement définissant la référence chronologique restent à établir.

Le calcul s’effectue lors de la production des mesures. Le rappel `0x080149B4` distribue `0x08014444` une fois tous les dix passages de 10 ms, soit une cadence nominale de 100 ms pour `0x0801537C` dans les états où celui-ci est exécuté. La résolution horaire vient du calcul calendaire. [Rappels programmés](image-principale.md#démarrage-et-tâches)

## Les trois demi-mots complémentaires

Le fragment `0x08015726–0x08015742` compose les six octets poids fort d’abord dans le bloc de 13 octets déjà utilisé pour les cycles, les capacités et la santé batterie.

| Octets du groupe `0x45` | Valeur |
| --- | --- |
| 6–7 | Les 16 bits bas du nombre courant d’heures depuis la référence, ou zéro lorsque le marqueur exclut le calcul. |
| 8–9 | Les 16 bits bas de la durée historique retournée par `0x0800AA44`. |
| 10–11 | Le demi-mot constant `0xD548`, soit 54 600 en décimal, lu dans l’image à `0x08019C42`. Cette valeur correspond à la somme de treize cellules de 4,2 V, dans la convention en millivolts établie pour la télémétrie de tension. |

```c
void projeter_age(uint8_t bloc[13], uint32_t duree,
                  uint32_t historique)
{
    uint16_t mots[] = { (uint16_t)duree, (uint16_t)historique, 54600 };
    for (unsigned i = 0; i < 3; i++) {
        bloc[6 + 2*i] = (uint8_t)(mots[i] >> 8);
        bloc[7 + 2*i] = (uint8_t)mots[i];
    }
}
```

Le transport des deux durées revient à zéro après 65 536 heures, soit environ 7,5 ans depuis la référence. Le calcul original reste sur 32 bits. Ce découpage ne permet pas de déduire à lui seul l'âge civil de la batterie. La constante de tension est relevée ici dans le chemin de mesure et de publication. [Convention des unités de tension](../analyse-ble/mesures-electriques.md)

## Le consommateur BLE

Le MCU moteur conserve les trois demi-mots à `0x200002E0`, `0x200002E2` et `0x200002E4`. Les plages `0x56AC–0x56CE` et `0x75CC–0x75E8` vérifient le raccord des copies entre le bloc BMS et celui destiné au BLE. Les deux durées et la référence arrivent donc dans les données reçues par l’AppPatch.

Dans le BLE `2.7.0_0015`, le décodeur `0x0081213C` lit les cycles, les deux capacités et la santé batterie. Les six octets étudiés restent hors de ses lectures. Les quatre accès observés dans la zone de mesure portent sur les offsets 0, 2, 4 et 12, avec les tailles 2, 2, 2 et 1. La suite de cette routine traite des états locaux en fonction des capacités lues. L’existence d’un autre consommateur des deux durées dans une autre version d’application ou de firmware n’a pas été établie.

## Comparaisons Thumb

Le banc exécute les lectures RTC et le calendrier d’origine dans Unicorn avec des registres synthétiques. Il compare le résultat courant au calendrier Python, le mot historique à la valeur de référence injectée en RAM, les six octets projetés et leur copie dans le relais moteur. Les deux chemins du marqueur sont vérifiés en comptant les lectures RTC. Les **1 164 cas** couvrent notamment les dates bissextiles, les deux ordres chronologiques, la limite de troncature du demi-mot horaire et des dates tirées de manière déterministe.

Le même banc exécute ensuite le décodeur BLE complet des mesures étendues sur deux blocs par cas. Les **2 328 exécutions** produisent les mêmes valeurs de sortie pour les deux variantes des six octets omis par le décodeur. Le relevé des lectures de la zone source confirme les quatre accès attendus. La vérification emploie trois espaces RAM isolés et les données de mesure synthétiques. [Vérificateur](verifier_age_batterie_bms.py)

```powershell
python analyse-mcu/verifier_age_batterie_bms.py
```
