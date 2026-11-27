# Filtrage des mesures analogiques du BLE

Six entrées de l’AppPatch `2.7.0_0015` relient les valeurs produites par l’acquisition locale aux filtres et moyennes en RAM. Le littéral du firmware vaut `0x00208608`. Les offsets ci-dessous partent de `0x00208588`, soit 128 octets plus bas, afin de représenter toute la zone étudiée par des offsets positifs. [Pseudo-C](pseudo-source-ble-filtrage-analogique.c) · [Relevés REA](preuves-rea-filtrage-analogique-ble.json)

## Initialisation et seuils de publication

| Entrée | Effet en mémoire | Comparaisons |
| --- | --- | ---: |
| `0x00815370` | Efface les dix octets à partir de `+0x90`, soit deux mots suivis d’un demi-mot. | 384 |
| `0x0081537C` | Efface les quatre mots de `+0x28` à `+0x37`. | 384 |
| `0x0081538C` | Demande à la ROM d’effacer vingt octets à partir de `+0x38`, appelle `0x0081537C`, puis initialise les deux filtres à `+0x50` et `+0x70`. Les trente premiers octets de chaque filtre sont mis à zéro et le champ de décalage local `+0x1E` est fixé à 3. Les octets locaux `+0x1F` restent intacts. | 384 |
| `0x00815550` | Filtre un échantillon et écrit la préparation, l’accumulateur puis la valeur publiée dans le bloc de 32 octets. | 4 096 |
| `0x00815582` | Appelle l’acquisition, met à jour les deux filtres, puis gère la fenêtre cumulative distincte. | 5 760 |
| `0x00828B88` | Décale une représentation signée de 64 bits. Le code opère sur deux mots et reprend l’octet bas des distances de décalage côté Thumb. | 13 632 |

Le désassemblage établit l’offset `+0x38` du remplissage ROM dans `0x0081538C`. L’export C brut donne un décalage différent à cet appel. Les vingt octets sont reproduits en RAM et le banc vérifie l’adresse et la longueur transmises.

## Deux filtres et une fenêtre de huit échantillons

Le filtre `0x00815550` lit le décalage `d` dans le contexte. Il conserve les 32 bits de `échantillon << d` à l’offset local `+0x18`, puis étend ce résultat avec des zéros pour calculer la différence avec l’ancien accumulateur. La récurrence est `A_suivant = A + ASR64(préparation − A, d)` avec calcul modulo `2^64`. La sortie est le demi-mot bas de `ASR64(A_suivant, d)`, écrit à l’offset local `+0x1C`. Les essais de décalage incluent également les valeurs hors de la largeur nominale afin de reproduire le comportement du code Thumb sur l’octet bas.

Dans `0x00815582`, le demi-mot `+0x1E` alimente le filtre à `+0x50`, dont la sortie apparaît à `+0x38`. Celui de `+0x1C` alimente le filtre à `+0x70`, dont la sortie apparaît à `+0x3A`. Le rappel du temporisateur à `0x0081724E` appelle le traitement à `0x0081725C`, après avoir suspendu le temporisateur.

Tant que le compteur à `+8` est inférieur à huit, le demi-mot `+0x20` est ajouté à la somme `+0x18`. Le code incrémente aussi les trois octets `+0` à `+2`. Au passage suivant, il publie les sommes `+0x10` et `+0x18` divisées par huit dans les demi-mots `+0x3C` et `+0x3E`. Il efface les trois mots de somme, les trois compteurs sur un octet et le compteur de fenêtre. La fenêtre ne reçoit aucun nouvel échantillon à ce dernier passage. L’origine complète de la somme `+0x10` reste ouverte.

## Vérification hors matériel

Les **24 640 comparaisons** relisent la zone RAM entière, les deux arguments de filtrage et l’ordre dans lequel les filtres sont appelés. Elles incluent des séquences de 24 acquisitions consécutives, les deux branches du compteur et les 256 valeurs du champ de décalage de filtre. Le banc injecte les trois demi-mots déjà convertis et simule l’effacement ROM. L’acquisition physique, la calibration et le rôle électrique de chaque voie restent hors de ce lot. [Vérificateur](verifier_filtrage_analogique_ble.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-filtrage-analogique.c -o "$env:TEMP/pro5-filtrage-analogique.dll"
python analyse-ble/verifier_filtrage_analogique_ble.py "$env:TEMP/pro5-filtrage-analogique.dll"
```
