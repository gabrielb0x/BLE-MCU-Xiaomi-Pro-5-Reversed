# Calendrier et durée publiée par le BMS

Dans l’image BMS `0007`, le calcul d’heures combine la date lue dans le RTC, une date de référence déjà en RAM et deux conversions de calendrier. Le modèle prend les deux mots RTC comme entrées et écrit les sept octets de l’instantané comme le Thumb. [Pseudo-C](calendrier_bms.c) · [Relevés REA](preuves-rea-calendrier-bms.json)

## Date courante et calcul des heures

| Entrée | Comportement |
| --- | --- |
| `0x0800E9A8` | Calcule dix fois la partie haute du mot décalé de quatre bits, ajoute le quartet bas et conserve l’octet bas. Les appelants RTC passent un octet et l’auxiliaire ne valide pas les quartets BCD. |
| `0x0800AA90` | Lit la date via `0x0800EC1C`, puis l’heure via `0x0800ECBC`. Décode les champs BCD et recopie dans l’ordre seconde, minute, heure, jour, mois, année, jour de semaine. Le jour de semaine est extrait sur trois bits. Le bit de période horaire lu par l’auxiliaire reste absent du bloc de sortie. |
| `0x08018410` | Additionne le jour du mois et la longueur des mois précédents. La table des 12 octets commence à `0x08018470`. Après février, ajoute un jour pour les années divisibles par 4, à l’exception des années divisibles par 100 qui ne sont pas divisibles par 400. |
| `0x0801847C` | Rend `24 × (jour dans l’année − 1) + heure`. Vérifie les mois de 1 à 12, les jours de 1 à 31 et la borne haute de 23 pour l’heure. La limite du jour est commune à tous les mois. Une heure négative passe le test, puis est additionnée sur 32 bits. Le rejet de l’année combine deux conditions incompatibles, `année < 2000` et `année >= 3000`. |
| `0x0800A938` | Met d’abord à jour les sept octets à `0x20000098`. Ajoute 2000 à l’année du RTC et lit un millésime sur 16 bits dans le bloc de référence à `0x20000F64`. Pour chaque date, cumule 8 760 ou 8 784 heures par année entière depuis 2000, puis ajoute le résultat de `0x0801847C`. Renvoie la différence des deux totaux quand le total courant est supérieur d’après la comparaison non signée. Les autres cas donnent zéro. |

`0x0801537C` utilise les 16 bits bas du nombre d’heures pour les données périodiques. Le chemin `0x0800F670` compare aussi le mot complet avec une valeur précédente avant de préparer un enregistrement. La fonction de calcul conserve le huitième octet de l’instantané existant. Les chemins de sauvegarde de l’horloge sont documentés séparément. [Horloge dans l’image principale](image-principale.md#enregistrement-de-lhorloge)

## Vérification

| Entrée | Cas concordants |
| --- | ---: |
| Jour dans l’année `0x08018410` | 1 624 |
| Heure dans l’année `0x0801847C` | 5 586 |
| Convertisseur BCD `0x0800E9A8` | 512 |
| Instantané RTC `0x0800AA90` | 352 |
| Durée depuis la référence `0x0800A938` | 2 864 |
| **Total** | **10 938** |

Le banc simule deux registres RTC. Dans chaque essai de lecture, il compare les sept octets, la conservation du huitième et l’ordre exact des deux accès de 32 bits. La campagne de durée vérifie aussi que la date de référence en RAM est conservée et exécute tous les sous-appels Thumb. Les cas incluent les années 2000, 2100 et 2400, les dates hors plage, les deux ordres chronologiques et des registres encodés avec des quartets BCD irréguliers. L’ordre des lectures est confirmé en émulation, avec deux mots injectés et une horloge fixe pendant l’appel. [Vérificateur](verifier_calendrier_bms.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/calendrier_bms.c -o "$env:TEMP/pro5-calendrier-bms.dll"
python analyse-mcu/verifier_calendrier_bms.py "$env:TEMP/pro5-calendrier-bms.dll"
```
