# Sommes et filtres d’acquisition du MCU moteur

Quatre sous-blocs de l’IRQ 12 à `0x0A9C` cumulent des mesures brutes, calculent des valeurs de référence et filtrent deux mesures distinctes. Le pseudo-C partage son intégrateur numérique avec les filtres thermiques déjà décrits. [Pseudo-C](image_secondaire_telemetrie.c) · [Instructions REA](preuves-rea-filtres-acquisition-moteur.json)

## Sommes et réduction des valeurs

La période de mesure à `0x0AF0` ajoute une valeur brute à la somme `0x20000250` modulo 2³². Elle copie aussi le deuxième demi-mot du tampon à `0x2000024A`. Le nombre de mesures est mémorisé sur 16 bits. Lorsqu’il atteint exactement 1 024 après l’incrément, le code ramène le nombre à zéro et prend les bits 10 à 25 de la somme pour former la référence écrite à `0x2000014C`. La somme reste disponible en RAM.

Le bloc à `0x0B1C` incrémente séparément trois sommes aux adresses `0x20000254`, `0x20000258` et `0x2000025C`. Le nombre de mesures est commun aux trois voies et ne s’incrémente qu’une fois. Sur le trajet d’écriture des résultats, le bloc à `0x0B56` dépose les bits 10 à 25 des trois sommes dans trois demi-mots consécutifs à partir de `0x20000128`.

## Deux filtres signés

| Bloc | Mesure brute | Accumulateur | Sortie |
| --- | --- | --- | --- |
| `0x0BA0–0x0BC2` | Soustrait la référence puis conserve le demi-mot bas de l’écart à `0x2000026C`. | `0x2000003C` | `0x2000026E`, décalage de 3 bits. |
| `0x0BC2–0x0BE0` | Lit le troisième demi-mot du tampon d’acquisition et le recopie à `0x20000270`. | `0x20000274` | `0x20000272`, décalage de 8 bits. |

Chaque mise à jour fait `accumulateur += mesure brute signée − sortie précédente signée` modulo 2³². Le Thumb effectue ensuite un décalage arithmétique et écrit le demi-mot bas du résultat. La première sortie est consommée par un diagnostic de différences successives. La grandeur physique mesurée et son unité restent à établir. [Comparaison de deux mesures](mesures-periodiques-moteur.md#comparaison-de-deux-mesures)

## Vérification

| Sous-bloc | Cas concordants |
| --- | ---: |
| `0x0AF0`, somme et référence | 2 391 |
| `0x0B1C`, trois sommes | 2 391 |
| `0x0B56`, trois demi-mots | 2 391 |
| `0x0BA0`, les deux filtres | 4 236 |
| **Total** | **11 409** |

Le banc fournit tous les échantillons par la RAM et compare 640 octets autour des états. Il arrête l’exécution aux limites des calculs et reprend directement à la réduction des trois sommes après la partie qui traite le périphérique. Les sous-blocs appartiennent à l’entrée `0x0A9C`, déjà comptée. [Vérificateur](verifier_filtres_acquisition_moteur.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/image_secondaire_telemetrie.c -o "$env:TEMP/pro5-filtres-acquisition-moteur.dll"
python analyse-mcu/verifier_filtres_acquisition_moteur.py "$env:TEMP/pro5-filtres-acquisition-moteur.dll"
```
