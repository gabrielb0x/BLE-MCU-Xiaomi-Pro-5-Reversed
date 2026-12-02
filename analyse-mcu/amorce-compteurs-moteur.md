# Amorce, compteurs et classement de mesures du MCU moteur

L’image secondaire du paquet `0007` sépare l’amorce du cœur, la mise à jour des compteurs d’acquisition et une classification alimentée par les observations en RAM. La comparaison porte sur les trois points d’entrée de l’amorce, la classification et un bloc interne à l’IRQ 12. [Pseudo-C](amorce_compteurs_moteur.c) · [Relevés REA](preuves-image-secondaire/rea-amorce-compteurs-moteur.json)

## Parcours d’amorce

| Adresse | Effet observé |
| --- | --- |
| `0x00D4` | Le vecteur de réinitialisation contient `0x00D5`. À cette entrée, la routine prend la destination `0x00C1` dans le littéral à `0x00E4`. |
| `0x00C0` | Charge `0x20001BA8` dans `sp` depuis le littéral à `0x00D0`, puis appelle la préparation RAM à `0x09A8`. La valeur de pile correspond au premier mot de la table des vecteurs. |
| `0x00C8` | Charge la destination Thumb `0x00009C01` et y branche. À cette entrée, les tests observent la pile et la RAM conservées. |

Le parcours complet atteint successivement la préparation RAM, `0x00C8` puis le début de l’application. Le banc arrête le processeur avant la première instruction applicative et compare les adresses traversées, la pile, les 7 080 octets initialisés et 16 octets adjacents. La préparation des données emploie le modèle C du lot précédent. [Préparation de la RAM](initialisation-moteur.md)

## Compteurs de l’interruption d’acquisition

Le bloc `0x0C22–0x0C94` est une partie de l’IRQ 12 à `0x0A9C`. Il traite neuf champs.

| Type | Adresses RAM | Opération |
| --- | --- | --- |
| Demi-mot d’acquisition | `0x20000222` | Incrément modulo 2¹⁶. |
| Trois compteurs 64 bits | `0x200001E0`, `0x20000378`, `0x20000360` | Incrément indépendant, avec retenue d’un mot à l’autre et rebouclage complet à zéro. |
| Trois âges 16 bits | `0x200002BC`, `0x200002C4`, `0x20000370` | Incrément pour une valeur strictement inférieure à 16 000. |
| Deux autres âges 16 bits | `0x2000027E`, `0x2000023E` | Incrément pour une valeur strictement inférieure à 64 000. |

Une valeur d’âge injectée au-dessus de son seuil reste telle quelle. Le banc vérifie les cas juste en dessous, au seuil et au-dessus, ainsi que les retenues sur les compteurs longs. Il s’arrête avant l’appel suivant à `0x0C94`.

## Classement des observations

`0x9AF4` choisit son groupe avec le demi-mot à l’offset `+0x0C` de la structure commençant à `0x200000AC`. Quand il vaut zéro, elle lit une classe à `+0x08` et traite les classes 1, 2 et 4. Sinon, elle lit une classe à `+0x0A` et traite 3, 5 et 6. Les classes 0 et 7, respectivement, reprennent les 16 bits bas de l’argument. Une classe hors de ces groupes conserve le résultat antérieur.

Pour les classes traitées, la combinaison avec l’observation à `+0x0E` donne une classe fixe, sélectionne l’une de deux classes par seuil ou reprend l’observation. Les choix sont regroupés dans deux tables du pseudo-C. Le chemin avec seuil additionne les mots à `+0x38` et `+0x3C` modulo 2³² puis divise le résultat par deux. Il enregistre cette moyenne entière à `+0x38`. Il choisit la seconde classe quand la moyenne atteint ou dépasse le seuil à `+0x40`. Le résultat est enregistré à `+0x30` et relu dans `r0`. La signification physique des groupes, des durées et du seuil reste à confirmer.

## Vérification

| Zone comparée | Cas concordants |
| --- | ---: |
| `0x00D4`, `0x00C0`, `0x00C8` | 64 par entrée |
| `0x0C22–0x0C94`, bloc interne de l’IRQ 12 | 2 264 |
| `0x9AF4` | 16 024 |
| **Total** | **18 480** |

Les essais de classement vérifient le demi-mot de retour et les 80 octets autour de l’état. Le banc couvre les combinaisons de groupes et d’observations, les égalités au seuil, les valeurs autour du seuil et les débordements de la somme des deux durées. Le code Thumb s’exécute dans le banc de RAM privée. [Vérificateur](verifier_amorce_compteurs_moteur.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/amorce_compteurs_moteur.c analyse-mcu/initialisation_moteur.c -o "$env:TEMP/pro5-amorce-compteurs-moteur.dll"
python analyse-mcu/verifier_amorce_compteurs_moteur.py "$env:TEMP/pro5-amorce-compteurs-moteur.dll"
```
