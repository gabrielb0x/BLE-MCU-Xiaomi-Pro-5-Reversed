# Vues internes et intensité de l’afficheur BLE

L’AppPatch `2.7.0_0015` change automatiquement la commande d’intensité du tableau de bord avec l’état du phare. Le choix est fait dans le BLE et transmis au pilote local des segments. Le code de rendu examiné offre deux commandes et ne contient aucun paramètre d’intensité indépendant. Le modèle du pilote et le niveau lumineux réel restent à confirmer sur la carte. [Relevés REA 7.0.0](preuves-rea-selection-afficheur.json) · [Pseudo-C](pseudo-source-ble-telemetrie.c)

## Du phare au pilote de l’écran

| Étape | Observation |
| --- | --- |
| `0x00816008`, `0x00816078`, `0x00816092` | La bascule et les deux chemins explicites d’éclairage tiennent à jour l’état dans `0x00208278` (0 ou 1) et le champ associé dans `0x00208662` (0 ou 8). |
| `0x00814128`–`0x0081412A` | L’actualisation copie le champ associé vers `0x002088F0`, où il sert de masque de segments. |
| `0x0081A78A`–`0x0081A810` | Après sept groupes de segments, le pilote relit cet octet. Zéro choisit `0x8F`, toute valeur non nulle choisit `0x89`. La commande part par le même pilote GPIO que les groupes. |

Cette chaîne établit le changement automatique avec le phare. Les valeurs `0x8F` et `0x89` sont des commandes internes de l’afficheur. Les motifs fixes de démarrage et d’effacement suivent leurs propres séquences. [Pilote GPIO et motifs fixes](telemetrie-sortante.md#pilote-gpio-motifs-fixes-et-animation-de-charge)

## Sélection des vues locales

Le temporisateur lancé avec une période de 20 ms dans `0x00827778` appelle `0x00817E80`. Ce dernier poste l’événement interne `0x20`, rattaché à `0x00817E52` dans `0x0081A016`. Le rappel actualise les diagnostics puis appelle `0x00814184`. La branche de rendu ordinaire exige les deux octets d’état lus dans cette fonction à 1. Elle sélectionne une vue via `0x0081404E`, puis `0x0081413C` prépare les indicateurs communs, choisit la préparation propre à la vue et rejoint le pilote.

La table d’octets à `0x00814150` contient des décalages Thumb calculés depuis cette même adresse, en demi-mots. L’index est l’octet RAM `0x00207E05`. [Rendu et sélection dans les relevés REA](preuves-rea-selection-afficheur.json)

| Index interne | Préparation appelée | Rôle observé |
| --- | --- | --- |
| 0, 1, 3 ou ≥ 9 | Aucune | Présente les indicateurs déjà préparés par le code commun. |
| 2 | `0x00813984` | Vue par défaut sélectionnée par `0x0081404E`. |
| 4 | `0x00813B14` | Copie deux glyphes préparés lors de l’entrée dans la vue. L’un des deux octets lus par `0x0081264E` doit être non nul sur le chemin qui la sélectionne. |
| 5 | `0x00813B48` | Deux glyphes de diagnostic. Certains codes passent par la branche de pictogramme avant cette sélection. |
| 6 | `0x00813F72` | Prépare un motif distinct et suit les transitions de l’octet d’unité. `0x00812662` exige deux octets non nuls pour cette vue dans la branche hors charge. Leur rôle exact reste à attribuer. |
| 7 | `0x00813E3E` | Affichage du niveau et animation de charge. |
| 8 | `0x00813C18` | Autre rendu du niveau avec animation. Cette branche est prioritaire lorsque l’octet de contexte lu à `0x0020827C` vaut 1. |

Dans la vue 6, le premier passage mémorise les deux octets d’unité. Les passages suivants comparent la valeur de la variante courante à l’octet mémorisé et appellent `0x0081394E` pour programmer un cycle de présentation sur le changement. Les identifiants de vue appartiennent à cette machine d’état locale. Une possibilité de les sélectionner directement depuis l’application reste à établir. [Deux glyphes dans la vue 4](utilitaires-instantane.md#deux-glyphes-dans-la-vue-locale) · [Diagnostics](diagnostics.md)

## Comparaison hors matériel

Le pseudo-C fournit la sélection de la préparation de vue et la séquence de commandes du rendu courant. Le banc compare les **256 valeurs de l’index de vue** dans `0x0081413C` en interceptant les fonctions appelées. Il compare séparément **256 séquences de rendu** avec des segments synthétiques et chaque valeur possible du masque de phare. Le pilote GPIO est simulé pour observer l’ordre des appels et les octets transmis. [Vérificateur](verifier_afficheur.py)
