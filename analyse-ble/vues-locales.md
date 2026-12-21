# Chiffres, jauge et changements d’unité sur l’afficheur

L’AppPatch `2.7.0_0015` de la Xiaomi Electric Scooter 5 Pro prépare séparément les chiffres, les emplacements allumés et les phases de clignotement de l’afficheur. Les routines examinées décrivent la vue ordinaire, la vue 7 de charge et la vue temporaire 6. Elles lisent les mesures et mettent à jour le tableau de rendu en RAM. [Pseudo-C](pseudo-source-ble-vues-locales.c) · [Désassemblage REA](preuves-rea-vues-locales.json)

## Structure commune

L’octet `0x00207E06` mémorise la dernière vue préparée. À l’entrée dans une autre vue, `0x00813846` sélectionne un groupe d’emplacements. Le tableau à `0x002088B0` contient 21 fiches de huit octets. L’octet de segments précède l’état de l’emplacement, le nombre de cycles demandé, le nombre de cycles écoulé, les durées visible et masquée, puis le compteur sur 16 bits. Le rendu peut remplacer les segments à chaque passage et garder les durées antérieures.

Les nouveaux glyphes sont lus dans la table RAM à `0x00207E09`. Le code commun prépare les masques de segments et appelle le pilote lors d’un passage distinct. [Sélection des vues](selection-afficheur.md) · [Regroupement des segments](telemetrie-sortante.md#pilote-gpio-motifs-fixes-et-animation-de-charge)

## Vue ordinaire

`0x00813984` prépare la vue 2. À son premier passage, elle sélectionne le groupe 0 et désactive les emplacements 7, 11, 15, 16, 17 et 20. Si le drapeau à `0x00208549` est non nul, elle arme l’emplacement 6 avec une durée visible de 15 passages et une durée masquée de 20 passages. La limite de cycles nulle permet la répétition jusqu’à une nouvelle configuration d’état.

À chaque passage, le rendu bascule l’état de l’emplacement 12 selon que le lecteur local `0x00812BC0` renvoie zéro ou non. Il rejoint ensuite `0x008138BE`, qui prépare les deux chiffres et les deux indicateurs d’unité. L’origine exacte des deux drapeaux associés aux emplacements 6 et 12 reste à déterminer. [Calcul des glyphes](utilitaires-instantane.md#deux-glyphes-dans-la-vue-locale)

## Vue de charge

`0x00813E3E` lit le niveau batterie dans l’octet `0x00208309` et le borne à 100 pour le rendu. Le groupe de départ est 3, avec la désactivation de l’emplacement 7 et l’activation des emplacements 13, 14, 15 et 20.

| Emplacement | Valeur de segments |
| --- | --- |
| 13 | Glyphe des unités décimales du niveau borné. |
| 14 | Glyphe des dizaines, avec la dizaine zéro à 100 %. |
| 15 | Zéro sous 100 %, glyphe supplémentaire lu à `0x00207E02` à partir de 100 %. |
| 4 | Motif de la jauge issu de l’animation `0x0081A858`, appelée avec la classe entière `niveau div 20`, pour un niveau borné à 100. |
| 18 et 19 | Masque `0x80` associé aux deux unités possibles. |

Par exemple, 99 choisit les glyphes 9 et 9, classe 4. À 100, les deux derniers glyphes passent à 0, l’emplacement de centaine est alimenté et la classe 5 produit le masque fixe `0x3D`. Un niveau brut supérieur à 100 suit également cette branche. Le résultat de la jauge et les cinq compteurs restent ceux déjà modélisés dans `0x0081A858`. [Animation de la jauge](telemetrie-sortante.md#pilote-gpio-motifs-fixes-et-animation-de-charge)

Le marqueur `0x00208624` provoque, lorsqu’il est non nul, une programmation de l’emplacement 12 avec un seul cycle de 100 passages visibles et zéro passage masqué, puis est effacé.

## Vues et changements d’unité

À l’entrée dans la vue 7, le rendu mémorise les deux octets d’unité du contexte applicatif `0x00208299–0x0020829A` dans `0x0020855E–0x0020855F`. La vue 6 (`0x00813F72`) fait de même dans `0x00208560–0x00208561`. Elle sélectionne le groupe 3, désactive l’emplacement 7 et affiche dans l’emplacement 14 un glyphe fixe lu à `0x00207E03` au moment de l’entrée. Le sens de ce glyphe reste à attribuer au motif physique.

Lors des passages suivants, les deux vues rejoignent `0x0081394E`. Elles utilisent le premier octet d’unité lorsque le champ de variante courant diffère de 4 et le second lorsqu’il vaut 4. La routine compare l’octet sélectionné à celui mémorisé.

```text
si nouvelle_unite != unite_memorisee:
    unite_memorisee = nouvelle_unite
    si nouvelle_unite == 0:
        desactiver(18)
        programmer(19, etat=2, cycles=1, visible=100, masque=0)
    sinon:
        desactiver(19)
        programmer(18, etat=2, cycles=1, visible=100, masque=0)
```

Cette présentation temporaire est réarmée lors d’un changement effectif. La première entrée dans la vue initialise les deux références et ne déclenche donc pas ce cycle dans la routine partagée. Avec la cadence nominale de rafraîchissement de 20 ms, les 100 passages correspondent à environ deux secondes lorsque chaque rappel traite le rendu. Les masques et les indices proviennent du firmware, et la disposition physique des pictogrammes reste à confirmer.

## Comparaisons hors matériel

| Entrée | Cas en accord |
| --- | ---: |
| `0x0081394E`, transition | 2 048 |
| `0x00813984`, vue ordinaire | 1 632 |
| `0x00813E3E`, vue de charge | 8 192 |
| `0x00813F72`, vue temporaire | 2 048 |
| **Total** | **13 920** |

Les cas couvrent toutes les valeurs de l’octet batterie, les deux branches de variante, les transitions et les références conservées, les états d’entrée dans chaque vue et les seuils de l’animation de la jauge. Pour la vue ordinaire, ils couvrent 51 valeurs de mesure, dont les seuils décimaux et les bornes du demi-mot. La comparaison de la plage de RAM synthétique entière contrôle aussi la préservation des fiches voisines. Les appels aux auxiliaires de rendu s’exécutent dans le Thumb original, à partir de tables de glyphes synthétiques. [Vérificateur](verifier_vues_locales_ble.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -ffp-contract=off -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-vues-locales.c analyse-ble/pseudo-source-ble-telemetrie.c analyse-ble/pseudo-source-ble-utilitaires-instantane.c -o "$env:TEMP/pro5-vues-locales.dll"
python analyse-ble/verifier_vues_locales_ble.py "$env:TEMP/pro5-vues-locales.dll"
```
