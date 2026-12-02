# Surveillance périodique et compteurs du MCU moteur

Ce lot couvre six entrées Thumb dans l’image secondaire `SZMC-ES-ZM-0283M`. Le modèle explicite les variables RAM observées et représente les registres comme des valeurs de test. [Image secondaire](image-secondaire.md) · [Reconstruction C](mesures_periodiques_moteur.c) · [Relevés REA](preuves-image-secondaire/rea-mesures-periodiques.json)

## Comparaison de deux mesures

La valeur A provient de l’un des deux filtres de l’IRQ 12. Les deux filtres, la préparation de leur référence et la réduction des trois sommes sont vérifiés dans le lot consacré à l’acquisition. [Sommes et filtres d’acquisition](filtres-acquisition-moteur.md)

La supervision `0x1DFC` appelle `0x4920` avant les conversions thermiques de `0x4018`. `0x4920` incrémente un compteur de 64 bits. Lors d’un rebouclage complet, elle lui donne la valeur 1. Elle incrémente aussi un âge sur 16 bits à chaque appel. La division 64 bits à `0x013C` sert à tester le reste modulo 10.

| Champ RAM | Comportement observé |
| --- | --- |
| A à `0x2000026E` | Demi-mot déjà issu du filtre de l’IRQ 12 à `0x0BC0`. Le calcul de différence compare la valeur courante avec la précédente. |
| B à `0x20001770` | Demi-mot partagé avec d’autres routines périodiques. Son origine physique et son échelle restent ouvertes. |
| Différences | La routine actualise les deux dernières valeurs et les deux différences seulement lorsque le nouveau compteur est divisible par 10. Chaque différence est tronquée et relue comme un entier signé sur 16 bits. |
| Qualification | La fenêtre de A est fermée, de `−3 × référence` à `2 × référence`. La différence de B doit dépasser 8. Un mot d’état nul ou un octet d’inhibition non nul efface le compteur de concordances. |
| Événement à `0x200001D0` | En cas de concordance, l’âge revient à zéro. À la première, la routine mémorise B dans un demi-mot distinct. Au-delà de trois concordances, elle pose l’indicateur d’événement à 1 et remet le compteur à zéro. |

Un échantillonnage hors fenêtre conserve les concordances déjà obtenues tant que l’âge n’a pas expiré. Après un âge strictement supérieur à 1 500, le code ramène l’âge à 1 500 et efface le compteur de concordances. La routine pose l’indicateur d’événement sans le remettre à zéro.

Dans le traitement `0x37F8`, `0x38E6` relit cet événement et, s’il est actif, la branche suivante pose l’indicateur de correction `0x20000244`. Elle reprend ensuite le demi-mot B mémorisé lors de la première concordance. D’autres branches de ce même traitement effacent l’événement. Ce lien identifie l’usage logiciel de la qualification dans le chemin associé au retour d’antipatinage. L’origine physique de B et la correspondance des deltas avec le comportement de la roue restent ouvertes. [États publiés par le moteur](telemetrie-moteur.md#bloc-moteur)

Le rapport de l’image secondaire établit un rechargement SysTick de 71 999 sur le chemin d’init principal. Le taux effectif d’horloge du cœur reste nécessaire pour exprimer ces intervalles en secondes. Deux autres couples de fonctions préparent leurs propres coefficients et attendent sur la valeur courante du compteur. [Démarrage et traitement périodique](image-secondaire.md#démarrage-et-traitement-périodique) · [Aides de délai SysTick](delais-moteur.md)

## Interruption et préparation du tick

| Adresse | Fonctionnement |
| --- | --- |
| `0x0FDC` | L’IRQ 9 additionne 1 au demi-mot bas du compteur, incrémente son demi-mot haut après `0xFFFF` et pose le drapeau d’attente. Dans le bloc périphérique, elle lit le mot à `+0x1C` et l’écrit à `+0x24` pour l’acquittement. |
| `0x8304` et `0x8348` | Les deux corps remplacent un octet d’un mot de priorité. Les deux bits bas du paramètre de priorité deviennent les deux bits hauts de l’octet. Les trois autres octets restent identiques. L’identifiant signé sélectionne le groupe des vecteurs externes ou celui des exceptions du cœur. |
| `0x4A48` | Valide un intervalle de 1 à 16 777 216 cycles. Dans cette plage, la recharge vaut l’intervalle moins un. Le code positionne la priorité SysTick à 3, efface le compteur courant et écrit 7 dans le registre de commande. En dehors de la plage, le retour vaut 1 et les registres simulés gardent leurs valeurs. |
| `0x8398` | Lit un mot de fréquence, le divise par 10 000 et appelle `0x4A48`. Si l’argument de priorité diffère de 3, le code exécute ensuite un second calcul de priorité, même si le premier appel a rejeté l’intervalle. |

Ces observations distinguent le chemin de démarrage qui charge 71 999 du chemin qui calcule un intervalle depuis le mot de fréquence. Les traces reproduisent les écritures CPU sur des pages émulées. Les effets électriques ou les interruptions concurrentes demandent une observation matérielle.

## Vérification

Le C11 compilé est comparé au Thumb d’origine avec Unicorn. Les tests de la qualification comparent les neuf champs RAM, les valeurs de bord et trois évolutions de 1 800 pas. Les autres tests couvrent les retenues du compteur d’interruption, les octets de priorité, les deux limites de recharge et le recalcul après division. Les appels de division et de préparation du registre sont exécutés dans l’image originale.

| Entrée | Cas concordants |
| --- | ---: |
| `0x4920` | 10 648 |
| `0x0FDC` | 120 |
| `0x8304` et `0x8348` | 432 par entrée |
| `0x4A48` | 521 |
| `0x8398` | 768 |
| **Total** | **12 921** |

Pour relancer la comparaison sous Windows, compiler le module et passer la bibliothèque au vérificateur. Zig et le module Python Unicorn doivent être disponibles localement.

```powershell
zig cc -std=c11 -O2 -shared '-Wl,--export-all-symbols' analyse-mcu/mesures_periodiques_moteur.c -o "$env:TEMP/pro5-mesures-moteur.dll"
python analyse-mcu/verifier_mesures_periodiques_moteur.py "$env:TEMP/pro5-mesures-moteur.dll"
```

[Vérificateur](verifier_mesures_periodiques_moteur.py)
