# Curseurs et enveloppes du formateur BLE

Cinq entrées de l’AppPatch `2.7.0_0015` relient un format et ses arguments à une destination en mémoire. Le cœur du formateur reçoit un contexte temporaire. Deux enveloppes y associent une fonction de sortie qui fait avancer le pointeur du tampon. [Pseudo-C](pseudo-source-ble-flux-texte.c) · [Relevé REA](preuves-rea-flux-texte-ble.json)

| Entrée | Comportement comparé | Cas concordants |
| --- | --- | ---: |
| `0x00829E88` | Lit le pointeur du format à l’offset `+0x10`, l’avance d’un octet et renvoie l’octet à l’ancienne position, y compris si cet octet vaut zéro. | 1 024 |
| `0x00829EB8` | Stocke l’octet bas du premier argument à l’adresse indiquée par le pointeur de sortie, puis avance ce pointeur d’un octet. | 1 024 |
| `0x00829E92` | Prépare sur la pile les deux rappels, l’argument de sortie, le pointeur du format et un compteur initial nul. Transmet ce contexte et la liste d’arguments au cœur du formateur, puis propage son résultat. | 2 048 |
| `0x00828BB0` | Utilise la liste d’arguments fournie en `r2`. Lance le formatage, ajoute un octet nul à la position finale et rend le résultat du formateur. | 2 048 |
| `0x00828BD4` | Rassemble les arguments variadiques en sauvegardant les registres d’entrée sur la pile. La liste commence par les valeurs de `r2` et `r3`, suivies des mots déjà empilés par l’appelant. Ajoute le même octet nul final. | 2 048 |

Le relevé montre que `0x00829E88` sert de lecteur au contexte formé par `0x00829E92`. La valeur `0x00829E89` utilisée dans ce contexte est le pointeur Thumb vers l’instruction à `0x00829E88`. Ce point d’entrée est absent de l’index automatique. Une production vide ajoute quand même un zéro final dans les deux enveloppes. Le cœur conserve la responsabilité du nombre qu’il renvoie.

Les **8 192 comparaisons** vérifient les pointeurs, le tampon entier, les mots transmis en arguments, le résultat et les écritures de fin de chaîne. Le banc injecte des productions déterministes de zéro à quinze octets, dont des octets nuls, à la place du cœur à `0x00828F24`. Le pseudo-C représente la liste variadique après sa mise en ordre. La taille du tampon est fournie par le scénario. [Vérificateur](verifier_flux_texte_ble.py) · [Rendu des chaînes et des champs décimaux](rendu-texte.md)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-flux-texte.c -o "$env:TEMP/pro5-flux-texte-ble.dll"
python analyse-ble/verifier_flux_texte_ble.py "$env:TEMP/pro5-flux-texte-ble.dll"
```
