# MCU secondaire · Bibliothèque d’exécution Thumb

Le C reconstruit **35 entrées** de la bibliothèque d’exécution de l’image `SZMC-ES-ZM-0283M`. Les adresses sont paires dans le tableau. Ajouter `0x19880` pour les retrouver dans le paquet MCU. L’index associe chaque entrée à son numéro de ligne dans le C. [Pseudo-C du runtime](image_secondaire_runtime.c) · [Index des 35 entrées](index-runtime-secondaire.tsv) · [Relevés REA/Rizin](preuves-image-secondaire/rea-runtime-secondaire.json)

| Adresses | Fonctionnement reconstitué |
| --- | --- |
| `0x00E8`, `0x0114` | Division entière 32 bits par décalage et soustraction. Le quotient revient en `r0` et le reste en `r1`. La variante signée remet le reste au signe du dividende. |
| `0x013C`, `0x019C` | Même principe sur 64 bits, avec le quotient en `r1:r0` et le reste en `r3:r2`. Les structures de retour C représentent ces résultats ensemble. |
| `0x01E8`, `0x020C`, `0x021A`, `0x021E`, `0x83D4` | Copie croissante avec parcours par mots de quatre octets lorsque les deux adresses sont alignées. Fonctions de remplissage d’octets, de mots à zéro et variante qui retourne l’adresse initiale. |
| `0x0800`, `0x0820`, `0x0842` | Décalages sur deux mots. Le décalage par registre tient compte des huit bits bas de la distance. La branche choisissant le traitement à partir de 32 compare la distance complète comme un entier signé. |
| `0x0868`, `0x08EA`, `0x82A4` | Arrondi avec bit retenu pair en cas d’égalité. Comptage des zéros de tête, avec résultat 32 pour une entrée nulle. |
| `0x0230`, `0x02D2`, `0x02DA`, `0x02E2`, `0x035C`, `0x0878` | Addition, deux ordres de soustraction, produit, division et normalisation en binary32. |
| `0x03D8`, `0x0520`, `0x052C`, `0x053C`, `0x060C`, `0x06FC`, `0x0904` | Les mêmes opérations en binary64, avec une entrée d’ajustement de l’exposant. La normalisation consomme aussi trois mots sur la pile de l’appelant. |
| `0x0728`, `0x073E`, `0x074C`, `0x0774`, `0x0790`, `0x07C4` | Conversions entre mots entiers et motifs flottants. `0x0790` tient compte du signe. `0x07C4` retourne le mot bas de la magnitude tronquée. |
| `0x82D2` | Calcule la destination Thumb d’une table de branchement. Les octets de la table commencent à l’adresse de retour paire. |

Le désassemblage trouve trois entrées courtes absentes de la table des fonctions Ghidra à `0x02D2`, `0x0520` et `0x052C`. Chacune inverse un bit de signe puis branche vers une addition. Avec l’entrée déjà connue à `0x02DA`, elles établissent les deux ordres de soustraction dans chaque format. Le C travaille sur les motifs de bits pour reproduire les choix de la bibliothèque. Par exemple, les divisions flottantes à `0x035C` et `0x060C` retournent un motif nul lorsque le diviseur a une magnitude nulle.

## Appels indirects

Le helper `0x82D2` lit le dernier indice dans le premier octet placé après le `BL`. Il borne `r3` à cet indice et multiplie l’octet sélectionné par deux, puis additionne le résultat à l’adresse de retour avec son bit Thumb. Les appels directs conservés par Ghidra comptent neuf sites dans sept routines. Cinq sites de la supervision et de l’acquisition ont été rejoués en interrompant l’émulation avant la première instruction de la cible.

| Appel | Entrée de table | Entrées | Destinations distinctes |
| --- | --- | ---: | ---: |
| `0x234E` | `0x2352` | 8 | 7 |
| `0x235E` | `0x2362` | 8 | 7 |
| `0x2494` | `0x2498` | 8 | 7 |
| `0x25AC` | `0x25B0` | 8 | 4 |
| `0x360E` | `0x3612` | 8 | 7 |

## Comparaison avec le binaire

Le C a été compilé en C11 avec Zig et les résultats ont été comparés aux instructions d’origine dans Unicorn. Le test fournit au processeur une image vérifiée, une pile et de la RAM synthétiques. Il borne les adresses exécutables aux fonctions comparées et à leurs auxiliaires.

| Famille | Comparaisons exactes |
| --- | ---: |
| Divisions entières, quotient et reste | 708 |
| Décalages | 3 696 |
| Arrondis | 336 |
| Arithmétique binary32 | 7 494 |
| Arithmétique binary64 | 4 856 |
| Conversions et zéros de tête | 1 841 |
| Copie et remplissage mémoire | 78 |
| Calcul de la destination des tables | 50 |
| **Total** | **19 059** |

Les cas couverts comprennent les distances de décalage hors plage C, les retenues, les cas d’arrondi à mi-distance et les motifs d’exposant spéciaux. Cette comparaison établit les résultats sur ces entrées. Les fonctions applicatives qui s’appuient sur ces primitives et les effets des périphériques relèvent du rapport de l’image secondaire. Le test se relance sous Windows avec Python, `unicorn==2.1.4` et `python -B verifier_runtime_secondaire.py --zig zig`. [Script de comparaison](../verifier_runtime_secondaire.py) · [Rapport de l’image secondaire](image-secondaire.md)
