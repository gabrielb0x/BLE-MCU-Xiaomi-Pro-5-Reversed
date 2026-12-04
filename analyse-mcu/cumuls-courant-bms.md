# Cumuls de courant et suivi de leur coefficient dans le BMS

L’image principale du MCU `0007` traite séparément les cumuls de charge et de décharge issus de l’intégrateur. Elle publie leurs totaux dans deux mots de RAM que le suivi du coefficient utilise à son tour. [Pseudo-C](cumuls_courant_bms.c) · [Désassemblage REA](preuves-rea-cumuls-courant-bms.json)

## Agrégation des deux cumuls

La phase 0 de `0x08010658` appelle `0x08008E50` après l’intégration. Pour chaque sens, le firmware démarre avec un mot initial déjà en RAM. Il marque ensuite le passage de la phase interne 1 à la phase 2 et traite les écarts entre deux instantanés. Il accepte les écarts de 0 à 19 et laisse le total inchangé pour un écart d’au moins 20. Si la somme déborde, le total sature à `0xFFFFFFFF`. En fin de passage, les deux derniers instantanés deviennent les références suivantes. [Service de courant](revue-fonctions-principales.md#intégration-du-courant-et-publication)

La voie de charge écarte explicitement une soustraction dont le résultat non signé dépasse l’instantané courant. La voie de décharge soustrait les deux mots modulo 2³² avant de tester le seuil. Au rebouclage, elle peut donc retenir un petit écart. Le marqueur de publication passe à 1 avant les calculs et revient à 0 après la mise à jour des références.

| État | Charge | Décharge |
| --- | --- | --- |
| Instantané fourni par l’intégrateur | `0x2000138E` via `0x08018534` | `0x20001392` via `0x08018540` |
| Total de travail | `0x2000134C` via `0x0800ADC0` et `0x08012F3C` | `0x20001350` via `0x0800ADCC` et `0x08012F48` |
| Miroir utilisé pour le coefficient | `0x2000139B` via `0x08012E74` et `0x080184D4` | `0x2000139F` via `0x08012E80` et `0x080184E0` |

## Suivi du coefficient

La garde `0x08014598` appelle `0x08008CCC` si le mode vaut 0, 1 ou 2 et si le témoin d’activation vaut 1. Le suivi dispose de sa propre phase et de deux compteurs. Le petit compteur plafonne à 31. Le compteur d’attente peut atteindre 43 200. Ces seuils comptent des appels. Leur durée sur la carte reste à mesurer.

| Phase interne | Comportement |
| --- | --- |
| Initialisation ou expiration | La phase 2 démarre avec une validité nulle, un compteur d’attente remis à zéro et le motif `0xFFFFFFFE`. |
| Phase 2 | Une condition haute égale à 1 mémorise les deux totaux publiés, place le motif `0xFFFFFFE0` et sélectionne la phase 3. |
| Phase 3 et autres phases de suivi | Une condition basse égale à 1 lance le calcul `0x08010200` avec les anciens et nouveaux totaux, puis sélectionne la phase 1. À défaut, l’expiration renvoie en phase 2. Une condition haute égale à 1 renouvelle les totaux de référence. |
| Phase 1 | Le passage suivant en phase 2 devient possible quand le petit compteur atteint 20. |

Le suivi copie le coefficient de travail vers `0x200013B8` après effacement du marqueur de publication. Les valeurs sentinelles représentent des étapes du calcul. Les unités des deux cumuls et l’interprétation physique du coefficient restent à confirmer. [Calcul du coefficient avec la table thermique](entiers-estimation-bms.md#coefficient-des-écarts-de-progression)

## Comparaison au Thumb

| Entrées | Cas concordants |
| --- | ---: |
| Agrégation `0x08008E50` | 3 218 |
| Suivi `0x08008CCC` | 9 040 |
| Garde `0x08014598` | 1 024 |
| Treize auxiliaires de lecture, d’écriture ou de marquage | 525 chacun |
| **Total** | **20 107** |

Le banc utilise des mesures synthétiques et la table thermique originale. Il compare les retours des lecteurs, la RAM et l’ordre des écritures de marqueur. Les essais incluent les rebouclages, la saturation des totaux, les deux bornes du coefficient et 1 024 enchaînements de l’agrégation au suivi. Les instantanés restent stables pendant chaque appel. [Vérificateur](verifier_cumuls_courant_bms.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/cumuls_courant_bms.c analyse-mcu/entiers_estimation_bms.c analyse-mcu/grilles_mesures_bms.c -o "$env:TEMP/pro5-bms-cumuls-courant.dll"
python analyse-mcu/verifier_cumuls_courant_bms.py "$env:TEMP/pro5-bms-cumuls-courant.dll"
```
