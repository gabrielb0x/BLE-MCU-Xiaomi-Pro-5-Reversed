# Estimation du BMS sur une grille à trois axes

Les interpolateurs sur un ou deux axes, les lecteurs directs et leurs calculs en virgule fixe sont documentés séparément avec les tables d’origine. [Grilles de mesure du BMS](grilles-mesures-bms.md)

Le calcul du coefficient par écart de progression couvre les divisions, les produits saturés et le traitement du minimum thermique. [Arithmétique entière du BMS](entiers-estimation-bms.md)

Le lot couvre la référence calculée à partir d’une grille interne et le lissage de l’estimation publiée dans l’image principale du MCU 0007. Il prolonge la revue des mesures de cellule, de l’intégrale du courant et de la correction thermique. [Mesures, intégration et correction thermique](revue-fonctions-principales.md)

L’application des premières estimations et le traitement de la contribution périodique sont décrits avec leurs transitions. [Amorce de l’estimation BMS](amorce-bms.md)

## Référence de cellule

Dans `0x080089E4`, deux passages préparent les arguments de `0x080102FC`. Ils lisent le minimum thermique, le courant puis une estimation via `0x08018570`. Ce dernier accès lit le demi-mot signé alimenté lors de la correction thermique. Les deux passages emploient le même interpolateur. [Désassemblage REA](preuves-rea-estimation-bms.json)

La grille contient **540 demi-mots** à partir de `0x0801A062`. L’indice d’estimation avance de 1, la magnitude de courant de 27 et la température de 108.

| Axe | Nœuds observés |
| --- | --- |
| Estimation | De 0 à 2 500 par pas de 100, puis 3 000 |
| Magnitude du courant | 750, 1 500, 2 250 et 3 000 |
| Température | −10, 0, 10, 25 et 40 |

Les routines `0x08019306` et `0x0801936A` choisissent un intervalle dans une liste croissante et produisent une fraction à 16 bits de précision. La fraction vaut 0 ou 65 536 aux bornes. Les aides `0x08018176` et `0x0801819E` produisent les fractions pour les deux largeurs d’axe. La variante à 32 bits utilise l’aide de division `0x080181EA`.

`0x08018588` lit les huit sommets de la cellule correspondante et interpole selon les axes dans l’ordre estimation, courant, température. Chaque étape multiplie l’écart des deux valeurs par la fraction, garde les 32 bits bas, décale de 16 puis ajoute ou soustrait selon le sens de l’écart. Les troncatures intermédiaires font partie du résultat. La grandeur physique renvoyée et les unités de courant de cette grille restent à confirmer.

## Lissage de l’estimation

Le traitement `0x08009A30` lit le courant et l’estimation corrigée, prépare la contribution et appelle `0x08010408`. Les aides `0x08010644`, `0x0801064A` et `0x08010650` chargent les bornes de saturation ou les représentations intermédiaires utilisées par la routine. La valeur de travail alimente ensuite l’instantané local et le cumul des écarts de charge. [Pseudo-C de la grille et du lissage](estimation_bms.c) · [Publication de la charge et cumul](publication-charge-bms.md)

- En montée, avec courant positif et cible au-dessus de la valeur courante, le coefficient discret progresse de 1 à 2 puis 5 selon le courant et l’écart. La correction est bornée par la cible et par le seuil interne de 9 940. Une valeur déjà supérieure à ce seuil est conservée par cette branche.
- En descente, avec courant négatif et cible plus basse, le facteur passe de 1 à 2, 3 puis 7. Il respecte également un minimum dérivé du coefficient d’entrée. La proposition est bornée par la cible et le chemin conserve le plancher de 100 quand l’estimation l’atteignait déjà.
- Dans les autres cas, un compteur reçoit un pas lorsque la magnitude de la contribution est positive après troncature au demi-mot. Une contribution est appliquée lorsque le compteur est divisible par trois. La sortie finale est toujours bornée à l’intervalle [0, 10 000].

## Comparaison au firmware

| Entrée et sortie contrôlées | Cas exacts |
| --- | ---: |
| Lissage et compteur `0x08010408` | 5 370 |
| Interpolation `0x08018588`, sommets synthétiques | 4 439 |
| Localisation sur axes signés `0x08019306` et `0x0801936A` | 2 775 par entrée |
| Référence `0x080102FC` avec les 540 mots d’origine | 5 327 |

Le total de **20 686 comparaisons** comprend des entrées aux nœuds et en dehors de la grille, les valeurs limites signées, les fractions d’interpolation et les changements d’état du compteur. Le fichier de vérification prend une bibliothèque partagée construite depuis le C et charge le binaire d’origine. [Vérificateur](verifier_estimation_bms.py) · [Relevés REA](preuves-rea-estimation-bms.json)
