# Lecture et étalonnage des mesures analogiques du BLE

L’AppPatch `2.7.0_0015` applique un polynôme d’étalonnage aux échantillons analogiques avant de transmettre les demi-mots convertis au filtrage en RAM. Ce lot établit les formats de coefficients, les calculs et les chemins de retour de huit entrées. Il relie aussi la lecture aux trois échantillons préparés par la routine d’acquisition. [Pseudo-C](pseudo-source-ble-etalon-analogique.c) · [Observations REA](preuves-rea-etalon-analogique-ble.json) · [Filtrage des mesures](filtrage-analogique.md)

## Origine et préparation des mesures

| Adresse | Effet observé | Cas concordants |
| --- | --- | ---: |
| `0x0080FA5C` | Lit un mot à l’index `indice >> 1` dans le tableau de résultats. L’index pair retourne le demi-mot bas et l’index impair le demi-mot haut. | 2 048 |
| `0x0080FB10` | Appelle le convertisseur flottant avec les arguments dans l’ordre inverse, tronque le résultat vers zéro puis étend le signe du demi-mot bas. Si le convertisseur fournit un diagnostic, retourne cet octet étendu avec son signe. | 9 424 |
| `0x0081597E` | Pour un indicateur égal à 1, multiplie un demi-mot par 653, divise par 33 et garde le demi-mot bas. Pour les autres indicateurs, retourne zéro. La nature physique de cette échelle reste à confirmer. | 67 584 |

`0x008154AC` lit les indices 0, 1 et 2, range les trois valeurs brutes dans des demi-mots contigus à partir de `0x002085AA` et appelle `0x00828004` avec le sélecteur 1 pour chaque valeur. Elle convertit les résultats vers un entier non signé avec troncature et range leurs demi-mots bas à partir de `0x002085A4`. Ces trois demi-mots alimentent la reconstruction du filtrage. Cette attribution provient du désassemblage de l’appelant et la routine d’acquisition complète reste à comparer. [Filtrage analogique](filtrage-analogique.md#deux-filtres-et-une-fenêtre-de-huit-échantillons)

## Coefficients et calcul

| Adresse | Effet observé | Cas concordants |
| --- | --- | ---: |
| `0x00827DA4` | Décode une entrée compacte de sept octets en trois coefficients signés sur 16, 24 et 16 bits. Le coefficient de 24 bits est étendu sur 32 bits. Son signe est également écrit séparément. | 3 072 |
| `0x00827DE2` | Calcule un polynôme de degré deux dont les facteurs d’échelle sont `10⁸`, `10⁵` et `10`. | 11 517 |
| `0x00828004` | Choisit l’un des quatre jeux et calcule le résultat. Les voies 3 et 4 soustraient 2 048 à l’entrée. Les voies 1 et 2 conservent l’entrée mais remplacent une sortie négative par zéro. | 9 424 |

Les trois coefficients sont rangés à `+0`, `+4` et `+8` dans le bloc décodé. Le premier et le dernier occupent deux octets. L’octet `+0xA` copie le bit de signe du coefficient linéaire et les octets de remplissage sont conservés.

Le calcul commence par le carré de l’entrée et le produit `entrée × coefficient linéaire`, tous deux sur les 32 bits bas. Les produits sont interprétés comme signés avant la conversion en binary32. Le calcul divise le carré par `10⁸`, multiplie le quotient par le coefficient quadratique, ajoute le produit linéaire divisé par `10⁵`, puis ajoute le coefficient constant divisé par `10`. Chaque opération flottante est arrondie séparément. Le banc fixe le FPSCR à zéro et compare les 32 bits du résultat.

Le convertisseur valide d’abord un sélecteur de 1 à 4 et une acquisition comprise entre 0 et 4 095. Il vérifie ensuite deux marqueurs du contexte, dont un seul suffit, puis l’état d’étalonnage égal à 1. Les refus successifs rendent zéro et écrivent les diagnostics `0xFF`, `0xFE` et `0xFC`. Le résultat est retourné dans `s0`. L’association de ces sélecteurs aux broches physiques reste ouverte.

## Mise en mémoire des coefficients

La routine `0x00827E38` copie 31 octets de sa source vers une zone RAM et sélectionne un format à partir des octets de fin et des marqueurs de présence. Le format partiel `0xFE` décode le jeu 2 avec des octets de poids fort en premier. Le format partiel `0xFF` décode seulement le jeu 2 avec la disposition compacte de `0x00827DA4`. Les formats 0 et 1 déplient les quatre jeux et conservent le demi-mot formé par les deux octets précédant le format. Si les trois champs du jeu 2 correspondent tous au motif d’absence et que le jeu 1 contient au moins un champ renseigné, le code remplace ces trois champs par ceux du jeu 1 divisés individuellement par le flottant `0x40733333`, proche de 3,8, puis tronqués vers zéro. Il conserve l’octet de signe issu du décodage du jeu 2.

Les **1 386 comparaisons** de préparation vérifient la copie, l’octet d’état, les quatre jeux de coefficients, le demi-mot associé et le retour. Elles incluent les formats partiels, la source effacée, les marqueurs inconnus et le remplacement du jeu 2. La source est injectée dans une page de RAM émulée. Sa nature sur la carte reste à caractériser.

L’entrée autonome `0x0082809A` lit le demi-mot associé quand l’état est égal à 1, sinon elle rend zéro. Son prologue par chargement littéral suit la bifurcation finale de `0x00828004` et chacun de ses deux chemins se termine par son propre retour. Elle est absente de l’index automatique. Les **67 584 comparaisons** couvrent tous les demi-mots et tous les états sur des valeurs repères. Aucun appelant direct n’a été identifié dans l’AppPatch décompressé.

## Vérification hors matériel

Les huit entrées totalisent **172 039 cas concordants** avec le Thumb. Le banc utilise des mesures, zones de coefficients et mots de périphérique simulés. Il compare le contenu complet des tampons travaillés et les sorties numériques. [Vérificateur](verifier_etalon_analogique_ble.py)

```powershell
zig cc -std=c11 -O2 -ffp-contract=off -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-etalon-analogique.c -o "$env:TEMP/pro5-etalon-analogique.dll"
python analyse-ble/verifier_etalon_analogique_ble.py "$env:TEMP/pro5-etalon-analogique.dll"
```
