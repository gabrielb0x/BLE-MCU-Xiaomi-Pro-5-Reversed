# Files d’émission de la télémétrie moteur

L’interruption d’acquisition appelle `0x5D80` et `0x7E64` pour faire avancer les deux files sortantes. Ces routines consultent l’état de la file, choisissent le prochain octet et mettent à jour les compteurs. Le pseudo-C représente ces effets sur des tampons locaux et une sortie simulée. [Pseudo-C](files_telemetrie_moteur.c) · [Relevés REA](preuves-image-secondaire/rea-files-telemetrie-moteur.json)

## Avancement de la file

| État | Voie IRQ 29 à `0x5D80` | Voie IRQ 30 à `0x7E64` |
| --- | --- | --- |
| Indices égaux | Retour immédiat. | Retour immédiat. |
| Temporisation de bloc | Attend un âge strictement supérieur à 432. | Pour l’état 0, attend le même âge. Pour l’état 1, attend un autre compteur strictement supérieur à 80. Les autres états quittent la routine. |
| Octet restant | Incrémente l’espacement tant qu’il vaut au plus 8. Au-delà, dépose un octet si la sortie est disponible, avance la position et remet l’espacement à zéro. | Même règle. |
| Fin du bloc | Replace la position à 1, fixe l’espacement à 11 et actualise l’horodatage. L’index consommateur avance et revient à zéro après 3 emplacements. | Replace la position à 1, actualise l’horodatage ou efface le compteur alternatif, puis avance l’index consommateur modulo 8. L’espacement final vaut zéro. |

Chaque emplacement couvre 150 octets. L’octet zéro porte la longueur lue, les positions de 1 à cette longueur désignent les données. Lorsque la position atteint exactement la longueur, il reste encore un octet. La fin est constatée à l’appel suivant si la temporisation de bloc est satisfaite. Une sortie occupée conserve la position et l’espacement, avec la longueur déjà recopiée dans l’état.

La soustraction entre l’instant et l’horodatage du dernier bloc s’effectue modulo 2⁶⁴. Les deux compteurs d’espacement sont aussi lus sur 64 bits. Sur la voie IRQ 30, la fin de bloc écrit brièvement 11 dans le mot bas avant de rejoindre l’écriture commune qui efface les deux mots. Le pseudo-C rend l’état final de ce champ. L’ordre de ces deux écritures est déduit des instructions Thumb.

`0x5940` et `0x796C` déposent le mot transmis par l’appelant dans leur sortie respective, sans troncature locale. Les appels provenant des files lisent d’abord un octet et le passent avec extension à zéro. L’accès aux sorties est reproduit dans des pages de mémoire simulées. Les essais utilisent exclusivement des données fictives.

## Comparaison au Thumb

| Entrée | Cas concordants |
| --- | ---: |
| `0x5D80` | 1 619 |
| `0x7E64` | 6 475 |
| `0x5940` | 518 |
| `0x796C` | 518 |
| **Total** | **9 130** |

Les comparaisons portent sur les états de file, les sorties de 32 bits, la conservation des voisins et les écritures dans le registre simulé. Le banc couvre les contrôles d’âge autour des seuils, le débordement du compteur, la file vide, la saturation d’une sortie, les positions de fin et le rebouclage des deux files. [Vérificateur](verifier_files_telemetrie_moteur.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/files_telemetrie_moteur.c -o "$env:TEMP/pro5-files-telemetrie-moteur.dll"
python analyse-mcu/verifier_files_telemetrie_moteur.py "$env:TEMP/pro5-files-telemetrie-moteur.dll"
```
