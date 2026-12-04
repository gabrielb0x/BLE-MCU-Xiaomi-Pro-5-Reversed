# Listes et mesure de durée du RomPatch 2

La seconde plage lisible du BLE `2.7.0_0015` contient deux routines qui détachent des listes et trois entrées qui observent des valeurs de compteur ou de diagnostic. Les comparaisons utilisent des zones synthétiques et des rappels ROM simulés. [Pseudo-C](pseudo-source-rompatch-listes-compteurs.c) · [Désassemblage REA](preuves-rea-rompatch-listes-compteurs.json)

## Détachement des listes

`0x0021B1A6` récupère le descripteur du contexte. S’il trouve une liste principale, il lit le lien suivant avant chaque appel de libération, puis détache la tête avant d’appeler le rappel suivant. Onze maillons au maximum sont remis au rappel. Si une liste associée existe, le descripteur principal est conservé et un rappel reçoit sa référence. Sinon, le code efface le champ local du descripteur, libère celui-ci, annule le pointeur du contexte et efface les quatre bits de compteur.

`0x0021B214` détache la liste associée. En présence du descripteur et de cette liste, le code libère jusqu’à onze maillons puis la structure de liste elle-même. Il annule le pointeur associé tout en conservant le descripteur principal.

Dans les deux chemins, chaque libération de maillon réduit de un le champ des bits 27 à 30 du mot de contexte, modulo 16. Le bit 31 et les 27 bits bas sont conservés par ce décrément. Les essais incluent des listes vides, des listes de longueur supérieure au plafond et des rappels qui effacent le lien du maillon libéré. Ils comparent le tampon, l’ordre des appels et les mots visibles par chaque rappel. Le contenu applicatif des maillons reste à identifier.

## Observation et durée

`0x00219062` charge une base fixe avant de rejoindre `0x00219064`, qui utilise la base fournie dans `r0`. Le code inspecte les trois demi-octets bas du demi-mot lu. Il retourne 1 et journalise une seule fois si l’un des trois vaut 8. `0x0021933E` appelle l’entrée à base fixe.

`0x002194E2` prend une lecture de compteur avant un appel, puis relit le bit d’observation. Si ce bit est encore actif, il reprend le compteur et calcule une durée à partir de la différence modulo `2²⁶`. Le produit par 1 000 000 est calculé sur 64 bits. Après la division entière par le facteur relu en mémoire, le mot bas du quotient est augmenté de un et stocké. Les essais couvrent un bit inactif, sa désactivation pendant l’appel et deux lectures actives, avec des rebouclages. Le banc simule la routine encadrée et le diviseur externe. L’activation pendant l’appel et l’unité du compteur matériel restent à établir.

| Entrée | Cas concordants |
| --- | ---: |
| `0x0021B1A6`, `0x0021B214` | 1 792 chacune |
| `0x00219062` | 65 536 |
| `0x00219064` | 4 096 |
| `0x002194E2` | 5 125 |
| **Total** | **78 341** |

[Vérificateur](verifier_rompatch_listes_compteurs.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-rompatch-listes-compteurs.c -o "$env:TEMP/pro5-listes-compteurs.dll"
python analyse-ble/verifier_rompatch_listes_compteurs.py "$env:TEMP/pro5-listes-compteurs.dll"
```
