# Cadence et calculs de télémétrie du MCU moteur

Sept sous-blocs de l’image moteur du paquet MCU `0007` préparent une position dans la file, qualifient les données récentes, actualisent un bit d’état ou calculent une somme d’octets. Ils ont été comparés isolément dans une RAM d’émulation. [Pseudo-C](cadence_telemetrie_moteur.c) · [Instructions REA](preuves-rea-cadence-telemetrie-moteur.json)

## Préparation de la file

Le début de `0x594C` soustrait l’horodatage conservé dans l’état de la file de l’instant courant modulo 2⁶⁴. Il multiplie l’index producteur par 150 pour localiser l’emplacement en mémoire. Il calcule aussi l’index suivant et le garde sur huit bits. Cette valeur est encore celle de l’incrément brut, avant le traitement de la capacité effectué plus tard. Le banc observe les registres et les deux mots de pile avant le branchement vers la suite de la routine. Il couvre tous les index sur huit bits et les soustractions avec emprunt dans le mot haut.

## Vieillissement et état publié

Les deux sous-blocs de SysTick utilisent le même test. Si l’état d’une voie vaut zéro, son demi-mot d’âge est remis à zéro. Sinon, le code efface l’état uniquement quand l’âge est strictement supérieur à 1 600. Dans ce dernier cas, l’âge garde sa valeur jusqu’au passage suivant.

Le sous-bloc à `0x4854` incrémente un compteur sur 32 bits tant qu’il est inférieur à 120 010. Il utilise sa valeur après mise à jour pour tester le seuil de 1 000. À partir de ce seuil, les deux témoins doivent valoir exactement 1 pour effacer le bit 5 du demi-mot d’état. Les autres combinaisons le posent. Ce demi-mot est lu dans le choix du statut publié. Le sens physique des deux témoins reste à établir. [Origine du statut publié](telemetrie-moteur.md#origine-des-statuts-bruts)

## Somme des octets publiés

Trois boucles de `0x7978` additionnent des octets déjà disposés dans un tampon local. Les deux sorties moteur utilisent 13 octets et la sortie batterie en utilise 12. La somme repart de l’accumulateur courant et conserve les huit bits bas à chaque itération. Les comparaisons couvrent chaque valeur du premier octet ainsi que six valeurs initiales de l’accumulateur.

## Vérification

| Sous-bloc | Cas concordants |
| --- | ---: |
| `0x594C–0x597E`, position et âge | 6 400 |
| `0x4814–0x482E`, fraîcheur de la première voie | 1 536 |
| `0x4836–0x484C`, fraîcheur de la seconde voie | 1 536 |
| `0x4854–0x4884`, compteur et état | 5 632 |
| `0x7BEA`, `0x7C88` et `0x7E20`, sommes | 1 536 chacune |
| **Total** | **19 712** |

Le banc arrête l’exécution avant les appels suivants, le traitement de la file ou la copie de la somme vers l’emplacement d’émission. Les cas emploient des octets fictifs. [Vérificateur](verifier_cadence_telemetrie_moteur.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/cadence_telemetrie_moteur.c -o "$env:TEMP/pro5-cadence-telemetrie-moteur.dll"
python analyse-mcu/verifier_cadence_telemetrie_moteur.py "$env:TEMP/pro5-cadence-telemetrie-moteur.dll"
```
