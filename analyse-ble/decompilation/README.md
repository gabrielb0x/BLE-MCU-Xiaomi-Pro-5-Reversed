# BLE 2.7.0_0015 — export de décompilation par adresse

Les 1 243 entrées Ghidra sont reprises dans l’[index TSV](index-routines.tsv). Chaque ligne donne l’adresse, l’offset, le fichier C de destination, la ligne de début et le niveau de restitution. Les pages suivent l’ordre des adresses à l’intérieur de chaque bloc.

| Bloc | Entrées | Adressage | Première page |
| --- | ---: | --- | --- |
| AppPatch | 941 | Offset dans l’image décompressée, base `0x0080E000` | [AppPatch](apppatch-source-01.c) |
| RomPatch 1 | 168 | Offset dans le fichier BLE d’origine | [RomPatch 1](rompatch-1-source-01.c) |
| RomPatch 2 | 134 | Adresse RAM reconstituée et offset correspondant dans le fichier BLE d’origine | [RomPatch 2](rompatch-2-source-01.c) |

## Niveau de restitution

| Entrées | Contenu |
| ---: | --- |
| 287 | Corps C de décompilation, dont des routines de démarrage, de gestion d’événements, de publicité radio, de télémétrie, de temporisation et de traitement des valeurs. |
| 33 | Corps C dont les appels protégés sont remplacés par une interface abstraite. |
| 31 | Renvoi à une fonction C relue et nommée dans le pseudo-source annoté. Plusieurs entrées réelles peuvent être regroupées dans une fonction de lecture. |
| 23 | Contrat fonctionnel décrivant les entrées, les effets ou la place de la routine dans le programme. |
| 92 | Relais vers une routine hors du bloc courant. |
| 477 | Entrées d’interfaces dont les détails de protection, de transport ou d’écriture persistante sont abstraits. |
| 300 | Entrées à lecture partielle. Les repères de contrôle proviennent du rendu Ghidra et le rôle exact reste à établir. |

Le C de lecture dérive des rendus Ghidra 12.1.3. Les types de largeur connue et les noms d’arguments ont été harmonisés. Les noms provisoires `FUN_...`, les globales `DAT_...`, les appels ROM et les avertissements du décompilateur restent des repères d’analyse. Les pages demandent l’image et ses preuves pour résoudre ces références.

Les routines aux interfaces reconstruites, avec leurs limites de fidélité, sont décrites dans le [pseudo-source C annoté](../pseudo-source-ble.c) et le [rapport BLE](../architecture-ble.md). Le [registre d’origine](../inventaire-fonctions.tsv) conserve les bornes et tailles de corps détectés.

La [cartographie des sorties BLE](../telemetrie-sortante.md) détaille les lectures, les rapports et le tableau de bord. Le [pseudo-C de télémétrie](../pseudo-source-ble-telemetrie.c) reprend des calculs isolés et le rappel `0x00817F28`, retrouvé dans la table d’événements en dehors de l’inventaire automatique.

La routine `0x00814FE8` est reprise dans le [pseudo-C de synthèse des défauts](../pseudo-source-ble-defauts.c). Le [rapport des diagnostics](../diagnostics.md) rattache son résultat aux statuts moteur, à la propriété `fault` et au rendu du tableau de bord.

Les rappels d’entrée, de sortie et de traitement de `FactoryTest` à `0x00819ECE`, `0x00819EF4` et `0x00819F60` ont été retrouvés par leurs pointeurs et ajoutés au suivi. [Rappels et remise à zéro](../factory-test.md) · [Pseudo-C des rappels](../pseudo-source-ble-factory.c)

La progression du trajet et la projection de son historique sont reconstruites dans un module C distinct. Les utilitaires RomPatch couvrent les calculs de phase, les files internes et des opérations sur tableaux. [Trajet AppPatch](../trajet.md) · [Utilitaires RomPatch](../rompatch-utilitaires.md)

Le SHA-256 du fichier BLE d’origine est `061d34cac06fb31d93ff8f47650cd09d61fa46e7a883b35c23f35cabff1e6df7`. Celui de l’AppPatch décompressé est `95edba0d2d4a46405bfbb1a433b7ad4c1c72fc1787bc76eefe99a727c711bbae`. L’export couvre les entrées répertoriées dans les trois plages lisibles. Le bloc opaque du RomPatch, le code ROM absent du fichier et les destinations indirectes non résolues limitent la couverture.
