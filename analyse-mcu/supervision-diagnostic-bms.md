# Supervision des mesures du BMS

Neuf routines de l’image principale comparent des mesures à des profils qui contiennent deux seuils et deux durées. Le pseudo-C regroupe les transitions communes et conserve une routine distincte pour la magnitude du courant. [Pseudo-C](supervision_diagnostic_bms.c) · [Relevés REA](preuves-rea-supervision-diagnostic-bms.json)

## Deux seuils pour un même état

Quand la mesure franchit le seuil d’entrée dans le sens attendu, le compteur d’entrée avance. Un retour de l’autre côté du seuil le remet à zéro. Lorsque la durée d’entrée est atteinte, le firmware pose le bit de diagnostic et remet le compteur d’entrée à zéro. Le chemin relit aussitôt ce bit et peut donc passer au calcul de retour pendant le même appel. Un état actif utilise l’autre seuil et le compteur de retour. Le franchissement dans le sens opposé doit persister assez longtemps pour effacer le bit. Les comparaisons aux seuils incluent l’égalité.

Les combinaisons admises en entrée dépendent de l’état courant du BMS. Certaines variantes relisent aussi la magnitude du courant. Le compteur de retour est réinitialisé à l’activation dans deux variantes de tension. Pour la magnitude du courant, le compteur de retour avance à chaque appel où le bit est actif. L’effacement exige à la fois que ce compteur atteigne sa durée et que la mesure satisfasse le seuil de retour. Ces différences sont explicites dans le modèle.

| Entrée | Mesure observée | Sens du seuil d’entrée | Cas concordants |
| --- | --- | --- | ---: |
| `0x08011BF8` | Tension maximale | Haut | 8 256 |
| `0x08011CD0` | Tension minimale | Bas | 8 256 |
| `0x08012468` | Voie thermique principale | Bas | 8 256 |
| `0x080125C4` | Tension moyenne | Bas | 8 256 |
| `0x08016A54` | Tension minimale, second profil | Bas | 8 256 |
| `0x08016B2C` | Seconde voie thermique sous courant | Haut | 9 256 |
| `0x08016BEC` | Voie thermique principale sous courant | Bas | 8 256 |
| `0x08016CAC` | Magnitude du courant | Haut | 2 256 |
| `0x08016DF8` | Tension moyenne, second profil | Bas | 8 256 |

Ces neuf entrées sont appelées dans la même séquence de supervision, entre d’autres contrôles déjà repérés dans l’image principale. La position physique exacte des sondes thermiques reste ouverte. [Revue des mesures du BMS](revue-fonctions-principales.md) · [Lectures en amont](lecture-mesures-bms.md)

## Comparaison au Thumb

Le vérificateur charge le profil d’origine de chaque entrée. Il compare **69 304 cas** couvrant l’état courant, les deux valeurs initiales du bit, les voisins immédiats des seuils et durées, ainsi que les extrêmes du compteur 16 bits. Il compare toute la zone de travail en RAM, avec des octets voisins initialisés à chaque essai. L’unité physique d’un pas de compteur reste à confirmer par la cadence de l’appelant. [Vérificateur](verifier_supervision_diagnostic_bms.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/supervision_diagnostic_bms.c -o "$env:TEMP/pro5-supervision-bms.dll"
python analyse-mcu/verifier_supervision_diagnostic_bms.py "$env:TEMP/pro5-supervision-bms.dll"
```
