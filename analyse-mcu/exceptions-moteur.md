# Exceptions simples et lecteur d’horloge du MCU moteur

La table des vecteurs de l’image moteur désigne quatre gestionnaires du cœur et un gestionnaire partagé par 27 entrées de périphériques. Les destinations sont confirmées dans l’image et comparées à leur trajectoire d’exécution en mémoire privée. [Pseudo-C](exceptions_moteur.c) · [Relevés REA](preuves-image-secondaire/rea-exceptions-moteur.json)

| Entrée | Effet observé | Cas concordants |
| --- | --- | ---: |
| NMI `0x45DC` | Retour immédiat via `lr`. | 256 |
| SVC `0x4754` | Retour immédiat via `lr`. | 256 |
| HardFault `0x00DA` | Branche permanente sur sa propre instruction. | 256 |
| PendSV `0x00DE` | Branche permanente sur sa propre instruction. | 256 |
| Gestionnaire par défaut `0x00E2` | Branche permanente sur sa propre instruction. | 256 |
| Lecteur `0x838C` | Renvoie dans `r0` le mot à `0x2000002C`, deuxième mot du bloc commençant à `0x20000028`. | 516 |
| **Total** | | **1 796** |

Le pseudo-C expose le prochain compteur ordinal des gestionnaires. Le banc vérifie ce compteur en Thumb sur des retours variés et jusqu’à huit pas dans les boucles. Il vérifie l’absence d’accès aux données sur ces cinq trajets. Le scénario appelle chaque adresse comme une routine isolée. L’empilement et le dépilement automatiques d’une exception matérielle restent en dehors de la comparaison.

Le lecteur `0x838C` charge un mot sans le convertir ni l’écrire. Les essais comparent le résultat et les mots voisins autour de la lecture. Le rôle exact de cette valeur dans les calculs de fréquence reste à établir. [Vérificateur](verifier_exceptions_moteur.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/exceptions_moteur.c -o "$env:TEMP/pro5-exceptions-moteur.dll"
python analyse-mcu/verifier_exceptions_moteur.py "$env:TEMP/pro5-exceptions-moteur.dll"
```
