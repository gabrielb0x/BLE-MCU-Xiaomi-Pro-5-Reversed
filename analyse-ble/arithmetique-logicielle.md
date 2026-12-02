# Arithmétique logicielle de l’AppPatch BLE

Les calculs du trajet et les conversions de l’instantané utilisent une famille d’auxiliaires binary64. L’AppPatch transmet un flottant de 64 bits sous forme de deux mots, mot bas dans `r0` et mot haut dans `r1`. Une opération binaire utilise `r2:r3` pour le second argument, dans le même ordre bas puis haut. Les conversions retournent le résultat dans `r0` lorsqu’il tient dans un mot. [Relevés REA](preuves-rea-arithmetique-ble.json) · [Pseudo-C](pseudo-source-ble-arithmetique.c)

## Routines et résultats vérifiés

| Adresse | Opération | Comportement | Comparaisons exactes |
| --- | --- | --- | ---: |
| `0x008353E4` | Entier signé vers binary64 | Conversion exacte sur toute la largeur d’un entier signé de 32 bits. | 8 374 |
| `0x0083542C` | Entier non signé vers binary64 | Conversion exacte. Un mot dont le bit 31 est haut représente une valeur positive. | 8 374 |
| `0x00835308` | Binary64 vers entier non signé | Troncature vers zéro entre 0 et `2^32`. Les valeurs négatives et les NaN donnent zéro. À partir de `2^32`, le résultat sature à `0xFFFFFFFF`. | 36 937 |
| `0x00834DF8` | Binary64 vers binary32 | L’arrondi choisit la valeur la plus proche. Au milieu exact, il choisit le dernier bit pair. Les NaN deviennent silencieux et conservent leur signe et les bits hauts de leur charge utile. | 36 937 |
| `0x00835D98` | Binary32 vers binary64 | Conversion exacte des valeurs finies, y compris des subnormaux. Les NaN deviennent silencieux et conservent leur signe et leur charge utile dans les bits hauts. | 24 592 |
| `0x008350BC` | Addition binary64 | L’addition de deux infinis de signes opposés donne le NaN silencieux positif canonique `0x7FF8000000000000`. | 33 393 |
| `0x00835794` | Soustraction binary64 | La soustraction de deux infinis de même signe donne le NaN canonique. Le signe d’un NaN venant du second argument est préservé. | 33 393 |
| `0x00835454` | Multiplication binary64 | Le produit d’un infini et de zéro donne le même NaN canonique. | 33 393 |

Pour les trois opérations binaires, la routine choisit le premier NaN signalant dans l’ordre des arguments, sinon le premier NaN silencieux. Elle pose le bit silencieux sur la valeur retenue et conserve le reste de sa représentation. Les deux largeurs conservent le signe de zéro lors d’une conversion flottante. Le pseudo-C modélise les opérations binaires par des calculs entiers sur les représentations.

L’entrée de soustraction à `0x00835794` débute par un prologue après le retour du bloc précédent et un demi-mot d’alignement. Elle est absente de l’inventaire automatique et son usage applicatif reste à établir. Son contrat a été comparé au Thumb en appelant directement ce prologue.

La première campagne utilise `FPSCR=0` et compare les mots de résultat bit à bit. Elle comprend des motifs pseudo-aléatoires déterministes, les transitions de puissance de deux pour les entiers, les subnormaux, les infinis, les zéros signés, les deux catégories de NaN et des voisins immédiats des milieux d’arrondi. Les opérations binaires sont aussi comparées sur des paires de signes opposés de même exposant. Ce premier total est de **215 393 comparaisons**. [Vérificateur](verifier_arithmetique_ble.py)

## Assemblage du significande binary64

Dans la conversion binary32 → binary64, les subnormaux non nuls empruntent un saut direct de `0x00835DDE` à `0x00835412`. L’appel fournit la fraction dans `r1` et le biais `0x36B00000` avec le signe dans `r3`. L’auxiliaire compte les zéros de tête avec `CLZ`, décale la fraction jusqu’au premier bit haut, puis la répartit entre les deux mots de retour. L’addition dans le mot haut combine le signe, le biais, l’ajustement d’exposant et le premier bit du significande. Le saut établit l’usage de cette entrée, absente de l’inventaire automatique. [Relevé REA](preuves-rea-significande-ble.json)

Les conversions d’entiers à `0x008353E4` et `0x0083542C` assemblent les mots de la même façon avec un biais de `0x40000000`. Elles traitent zéro avant la normalisation et la variante signée prend la magnitude en arithmétique non signée, y compris pour `−2³¹`. Le pseudo-C partage cette opération et représente désormais les trois conversions entièrement par des manipulations de bits.

Le banc appelle l’auxiliaire sur **16 948 couples** de significande et de biais, avec zéro, les voisins des puissances de deux et des motifs sur les 32 bits. Il compare les deux mots de retour et vérifie que le FPSCR conserve sa valeur initiale. Les campagnes sur les entrées de conversion vérifient également leurs chemins publics et leurs cas particuliers. [Vérificateur](verifier_arithmetique_ble.py)

## Décomposition, arrondi et registre FPSCR

Les entrées `0x00835780` et `0x00835716` séparent respectivement un ou deux opérandes en significandes, exposants et signes. Le significande fini non nul est ramené à 53 bits utiles, y compris pour un subnormal. Pour ce dernier, l’exposant interne peut devenir négatif. Le motif nul donne un significande nul et l’exposant interne −72 dans l’appel isolé. La variante à deux opérandes renvoie les deux signes dans les bits hauts de `r6`, l’exposant du premier dans `r4` et celui du second dans `r5`. Les deux entrées conservent le FPSCR dans les essais.

Deux entrées supplémentaires ont été retrouvées hors de l’inventaire automatique. `0x00835786` construit un infini binary64 en reprenant le signe de `r1`. `0x00835F0E` construit un infini binary32 avec le signe de `r0`. Chacune aboutit à son propre retour Thumb et les conversions relues s’y branchent. [Relevés REA sur les conversions et le FPSCR](preuves-rea-fpscr-ble.json)

`0x00835F04` remet le registre de contrôle flottant FPSCR à zéro. `0x00836054` retourne la valeur précédente. Il applique d’abord l’effacement des bits demandés, puis l’inversion des bits demandés, dans les deux cas hors du masque préservé `0xF63F6060`. La relecture du registre dépend des bits implémentés par le cœur émulé. Le pseudo-C représente la valeur remise à l’instruction `VMSR`.

| Conversion | Résultat et indicateurs observés |
| --- | --- |
| Binary64 → binary32 | Le code applique l’un des quatre arrondis indiqués par le FPSCR. Un résultat exact conserve les indicateurs antérieurs. Une fraction perdue ajoute l’indicateur d’inexactitude. Un dépassement peut donner le dernier flottant fini ou l’infini selon le signe et l’arrondi. Au voisinage du plus petit normal, la perte de précision peut signaler un sous-dépassement même si l’arrondi livre la valeur normale. |
| Binary64 → u32 | La troncature ignore le mode d’arrondi. Une valeur entre −1 et 1, hors zéro signé, donne zéro avec l’indicateur d’inexactitude. Une valeur au plus égale à −1 ou un NaN donnent zéro avec l’indicateur d’opération invalide. À partir de `2^32`, le résultat positif sature et l’opération est signalée invalide. |
| Binary32 → binary64 | Les valeurs finies et subnormales sont élargies exactement. Un NaN signalant devient silencieux et pose l’indicateur d’opération invalide. |

Pour la réduction binary64 → binary32, le mode qui force les subnormaux à zéro renvoie le zéro du signe d’origine quand l’entrée finie non nulle est sous le seuil normal. Ce chemin conserve les indicateurs antérieurs. Le bit de NaN par défaut ne supprime pas les bits hauts de la charge utile dans les deux conversions flottantes étudiées. Les essais couvrent toutes les combinaisons de ces bits et des quatre arrondis.

| Entrées comparées avec observation du FPSCR | Cas exacts |
| --- | ---: |
| Réduction `0x00834DF8` et conversion u32 `0x00835308` | 83 104 par entrée |
| Élargissement `0x00835D98` | 32 960 |
| Gestion du registre `0x00835F04`, `0x00836054` | 2 048 par entrée |
| Infinis signés `0x00835786`, `0x00835F0E` | 2 060 par entrée |
| Décomposition `0x00835716`, `0x00835780` | 5 506 par entrée |

Les **218 396 comparaisons** de cette campagne ajoutent la vérification du FPSCR et des registres de sortie internes. [Résultats et relevés REA](preuves-rea-fpscr-ble.json)

## Opérations binary64 dans les quatre modes d’arrondi

L’addition et la soustraction alignent les significandes en gardant la trace des bits perdus. Elles additionnent ou retranchent ces significandes selon le signe, puis renormalisent le résultat. Le produit tient sur 106 bits avant l’arrondi. Le pseudo-C le calcule sur deux mots de 64 bits à partir de quatre produits de moitiés. Les trois opérations partagent l’étape qui forme les bits finaux et choisit l’arrondi à partir du FPSCR.

| Cas | Résultat et indicateurs observés |
| --- | --- |
| Annulation exacte des opérandes de signes opposés | Zéro négatif en arrondi vers moins l’infini et zéro positif dans les trois autres modes. |
| NaN signalant ou opération invalide | Indicateur d’opération invalide ajouté. Le NaN d’un opérande garde son signe et sa charge utile. Les combinaisons invalides telles que zéro multiplié par l’infini produisent le NaN positif canonique. |
| Dépassement | Infini ou plus grand flottant fini selon le signe et l’arrondi. Les indicateurs de dépassement et d’inexactitude accompagnent ce chemin. Si l’arrondi laisse le dernier flottant fini sans dépasser l’exposant, l’essai relève l’inexactitude seule. |
| Résultat subnormal | Quand FZ vaut 0, un résultat subnormal exact garde les indicateurs existants. Une perte de précision peut ajouter sous-dépassement et inexactitude. Quand FZ vaut 1, ce chemin rend un zéro signé et conserve les indicateurs existants. |

Les **413 376 comparaisons supplémentaires** vérifient les bits du résultat et du FPSCR pour l’addition `0x008350BC`, la soustraction `0x00835794` et le produit `0x00835454`. Chaque entrée couvre 137 792 cas, avec les seize combinaisons des quatre arrondis, de FZ et de DN. Les indicateurs initiaux varient. Les chemins comparés conservent le contenu des NaN même avec DN actif. Les branches de piège d’exception restent hors de ce banc. [Relevés REA](preuves-rea-operations-fpscr-ble.json) · [Vérificateur](verifier_arithmetique_ble.py)

## Où les calculs sont utilisés

- Dans le calcul du trajet, `0x00817A0E` convertit le résidu en binary64, `0x00817A1A` le multiplie, `0x00817A42` et `0x00817A4A` additionnent les contributions et `0x00817A5A` ramène le résultat en binary32. [Cadence et calcul du trajet](trajet.md#publication-et-demande-de-sauvegarde)
- Dans l’instantané, `0x00827516 → 0x00827522 → 0x00827526` élargit la distance en binary64, applique son facteur d’échelle et enregistre le résultat binary32. Le calcul de durée qui suit réutilise le même triplet de conversions. [Origine et conversion des mesures](telemetrie-sortante.md#origine-et-conversion-des-mesures)

Sous Windows, les comparaisons se relancent depuis la racine avec Zig et le module Python Unicorn disponibles localement.

```powershell
zig cc -std=c11 -O2 -ffp-contract=off -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-arithmetique.c -o "$env:TEMP/pro5-arithmetique.dll"
python analyse-ble/verifier_arithmetique_ble.py "$env:TEMP/pro5-arithmetique.dll"
```

## Répartition des cas spéciaux et sous-dépassement

Les réductions, élargissements et opérations binary64 passent dans certains cas par un répartiteur. L’adresse de retour du `BL` permet au répartiteur de lire deux mots placés par l’appelant dans le flot d’instructions. Le premier contient dix champs de trois bits et un bit haut pour le chemin unaire. Le code calcule une classe d’après les motifs des opérandes et lit le champ à ce rang. Un NaN signalant a priorité sur un NaN silencieux et les infinis tombent dans des classes qui tiennent compte des signes. Pour les actions 0 à 3, le répartiteur saute à un bloc placé après les deux mots. Les actions 4 à 7 continuent dans le répartiteur. Le banc compare le choix de l’action, avec deux tables synthétiques qui permettent de distinguer les dix rangs même quand des actions coïncident. [Relevés REA](preuves-rea-cas-speciaux-ble.json)

| Classe du chemin à deux opérandes | Rang dans le mot |
| --- | ---: |
| Premier opérande fini, second positif ou négatif | 0 ou 1 |
| Premier opérande `+∞`, second fini, `+∞` ou `−∞` | 2, 3 ou 4 |
| Premier opérande `−∞`, second fini, `+∞` ou `−∞` | 5, 6 ou 7 |
| Au moins un NaN silencieux, aucun NaN signalant | 8 |
| Au moins un NaN signalant | 9 |

L’élargissement binary32 appelle le répartiteur avec le premier mot `0xBA000000`. Pour un NaN silencieux, l’action observée mène à `0x00835E04`, qui place les bits de la fraction dans deux mots et complète le mot haut. Le banc observe ce saut dans la conversion réelle et compare aussi l’auxiliaire isolé sur des motifs de 32 bits.

Dans la réduction binary64 vers binary32, `0x00834FFC` et `0x00835020` sautent à `0x00835F18`. Ce bloc reçoit un exposant de travail et les indicateurs de l’étape précédente. Si le résultat provisoire tombe exactement au milieu de deux valeurs, il tient compte de l’arrondi déjà effectué. Cela évite de traiter un milieu apparent comme une égalité exacte. Lorsque le mode FZ est actif, il rend le zéro du signe d’origine en conservant le FPSCR. `0x00836016` reçoit un motif déjà subnormal. Il le conserve dans le chemin ordinaire ou le réduit à son signe avec FZ. Les essais désactivent les pièges d’exception et comparent les bits rendus ainsi que les indicateurs du FPSCR.

| Adresse | Portion comparée | Cas concordants |
| --- | --- | ---: |
| `0x00835614` | Choix de l’action pour les opérandes binary64. | 6 688 |
| `0x00835E12` | Choix de l’action pour les opérandes binary32. | 6 688 |
| `0x00835E04` | Élargissement d’une fraction spéciale, y compris les appels depuis la conversion réelle. | 8 262 |
| `0x00835F18` | Arrondi du sous-dépassement avec les quatre modes et les indicateurs en amont. | 29 408 |
| `0x00836016` | Retour du motif subnormal en fonction de FZ, hors piège. | 8 288 |
| **Total** | | **59 334** |

[Vérificateur](verifier_cas_speciaux_ble.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-arithmetique.c -o "$env:TEMP/pro5-arithmetique.dll"
python analyse-ble/verifier_cas_speciaux_ble.py "$env:TEMP/pro5-arithmetique.dll"
```
