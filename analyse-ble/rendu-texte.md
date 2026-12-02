# Rendu des chaînes et des entiers dans l’AppPatch

Seize entrées du runtime de l’AppPatch BLE `2.7.0_0015` ont été reconstruites en C. Elles composent un champ de texte ou d’entier, puis remettent chaque octet à une fonction de sortie. Le banc observe cette destination en mémoire. [Pseudo-C](pseudo-source-ble-rendu-texte.c) · [Observations REA du premier lot](preuves-rea-rendu-texte-ble.json) · [Lecture d’entiers](conversions-texte.md#lecture-dentiers)

## Contexte de rendu

Le format utilise un mot d’options, une fonction de sortie et un argument transmis à chaque octet. Les champs à `+0x18`, `+0x1C` et `+0x20` représentent la largeur disponible, la précision et le compteur d’octets. Les chiffres temporaires commencent à `+0x24`. Le pseudo-C utilise une structure hôte qui représente ces champs. Le vérificateur les remet aux offsets Thumb et compare aussi les octets voisins.

| Adresse | Utilité observée | Cas concordants |
| --- | --- | ---: |
| `0x00828C00` | Ajoute le remplissage avant le champ lorsque l’option d’alignement à gauche est absente. Le bit 4 choisit des zéros à la place des espaces. | 1 344 |
| `0x00828C2C` | Ajoute le remplissage après le champ lorsqu’il est aligné à gauche. Ce chemin utilise toujours des espaces. | 1 344 |
| `0x00828C4E` | Étend le signe de l’argument réduit à 8 ou 16 bits selon les bits 10 et 8. Le premier est prioritaire. Garde le mot entier lorsque les deux bits sont à zéro. | 28 672 |
| `0x00828C60` | Sélectionne les mêmes largeurs avec extension par zéro. | 28 672 |

Le remplissage lit une fois la largeur restante et comptabilise chaque octet après l’appel de sortie. Les tests emploient des largeurs bornées, y compris des valeurs négatives, et vérifient le rebouclage du compteur d’octets sur 32 bits.

## Octets et caractères sur deux octets

`0x00828C72` interprète une limite égale à 1 comme la demande d’émettre un octet littéral, y compris un zéro. Pour les autres limites, il cherche le premier zéro dans la longueur donnée. Le bit 5 du mot d’options remplace alors la limite par la précision du contexte. La taille retenue est retranchée de la largeur et ajoutée au compteur avant le remplissage. Les **1 120 cas** comparent aussi le compteur observable pendant les appels de sortie.

`0x0082A090` lit le mode du contexte des caractères. Dans le chemin simple, il retourne un octet lorsque le code tient sur 8 bits et que la classe associée est non nulle. Il retourne `0xFFFFFFFF` en cas de rejet. Le mode 1 délègue à un convertisseur de ce même contexte et propage son résultat. Les **3 120 cas** couvrent les deux chemins. Le convertisseur délégué reçoit un état modifiable sur deux mots et reste simulé.

`0x00828D64` parcourt des codes de 16 bits et appelle l’encodeur en deux passes. La première compte la longueur encodée, en poursuivant au-delà des codes de rejet et en respectant la précision en octets quand elle est active. Un caractère qui ferait dépasser la précision est laissé hors du résultat. Le code nul arrête la lecture dès que le minimum de caractères demandé est atteint. La seconde passe repart d’un état initial de deux mots nuls et émet les octets des caractères retenus. Le compteur est alors augmenté de la longueur mesurée, après les appels de sortie du texte. Les **3 840 cas** couvrent des caractères de zéro à trois octets par code, des rejets, des zéros avant le minimum et la réinitialisation de l’état entre les passes. Les classes et les transitions injectées sont propres au banc.

## Composition décimale

Le répartiteur à `0x0080E410` dirige les caractères de conversion `d`, `i` et `u` vers `0x00828CC4`. Cette entrée réduit l’argument à la largeur sélectionnée, choisit le préfixe et produit les chiffres en ordre inverse par divisions successives par dix. Pour un entier signé, le signe moins est prioritaire. Pour un entier positif ou nul, l’option plus précède l’option espace. La conversion `u` utilise le chemin non signé et omet le préfixe. Cette entrée se termine par une bifurcation vers `0x008296BC`.

Le compositeur `0x008296BC` sépare les zéros de précision du remplissage de largeur. Une précision explicite efface le bit de remplissage par zéro. Les espaces de largeur passent avant le préfixe pour un champ aligné à droite. Les zéros de largeur, lorsqu’ils sont actifs, passent après le préfixe. Les zéros de précision précèdent les chiffres réordonnés. Pour la valeur zéro, une précision explicite égale à zéro permet un champ sans chiffre. Le retour vaut 1 ou 2 selon le bit 7, qui indique au répartiteur la taille d’argument à avancer.

Les deux entrées sont absentes de l’index automatique. Leurs prologues et les branches directes du répartiteur et du formateur établissent leurs frontières. Le banc confirme le comportement de la première sur **4 056 cas** et celui de la seconde sur **2 160 cas**.

## Octal, hexadécimal et décimal à deux mots

| Adresse | Chemin vérifié | Cas concordants |
| --- | --- | ---: |
| `0x00828E20` | Compose les chiffres octaux en prenant trois bits à la fois sur les deux mots de l’entier. | 3 570 |
| `0x00828E62` | Réduit l’argument à un mot selon les options de largeur, puis le rend en octal. | 3 570 |
| `0x00828E7A` | Aligne le pointeur d’argument à huit octets et lit les deux mots de l’entier octal. | 3 570 |
| `0x00828E90` | Compose les chiffres hexadécimaux en prenant quatre bits à la fois sur les deux mots. | 3 570 |
| `0x00828EE6` | Réduit l’argument à un mot selon les options de largeur, puis le rend en hexadécimal. | 3 570 |
| `0x00828F02` | Aligne le pointeur d’argument à huit octets et lit les deux mots de l’entier hexadécimal. | 3 570 |
| `0x00829F1C` | Lit les deux mots décimaux après alignement, puis choisit signe et magnitude pour les conversions signées ou non signées. | 10 710 |

Le répartiteur appelle les enveloppes d’argument. Elles rejoignent les routines communes avant la composition déjà comparée. Ces sept entrées sont absentes de l’index automatique. Les relevés montrent les bifurcations qui y aboutissent et les chemins de retour. [Observations REA des entiers sur un et deux mots](preuves-rea-rendu-bases-ble.json)

Le préfixe octal se compose d’un zéro. Quand ce préfixe est choisi, la routine décrémente le champ de précision, y compris si cette précision est inactive dans le composeur. En hexadécimal, le préfixe vaut `0x` ou `0X` selon le même bit que les lettres des chiffres. Pour les entiers nuls, ce préfixe est omis. Les essais hexadécimaux couvrent le rendu des entiers. Le cas spécifique d’affichage d’un pointeur reste hors du banc.

Le lecteur décimal à deux mots calcule d’abord la magnitude. Il transmet à chaque division par dix le quotient précédent et convertit le reste en chiffre. Le C utilise les opérateurs de division et de reste non signés de 64 bits. Les essais couvrent les bornes signées et non signées, les changements de longueur en octal et en hexadécimal, les signes et les préfixes, ainsi que l’alignement depuis un pointeur décalé de quatre octets.

## Vérification hors matériel

Le trajet du format vers le tampon est suivi séparément, depuis les deux enveloppes jusqu’aux curseurs de lecture et d’écriture. [Curseurs et enveloppes](flux-texte.md)

Les **106 458 comparaisons** confrontent les retours, la RAM et les séquences d’appel au Thumb. Les arguments, les chaînes et le tampon de sortie sont synthétiques. Les essais distinguent notamment les valeurs minimales à largeur signée, la précision nulle, les tables de classe à plusieurs valeurs et le comptage des octets avant ou après leur soumission. [Vérificateur](verifier_rendu_texte_ble.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-rendu-texte.c -o "$env:TEMP/pro5-rendu-texte.dll"
python analyse-ble/verifier_rendu_texte_ble.py "$env:TEMP/pro5-rendu-texte.dll"
```
