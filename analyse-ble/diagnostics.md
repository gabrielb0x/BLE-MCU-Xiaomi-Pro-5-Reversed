# Du statut moteur au défaut affiché et publié

Les gardes du bouton, la perte de commande de conduite et la surveillance locale du frein sont détaillées dans [Arrêt et surveillance des commandes](arret-et-defauts.md).

Dans le BLE `2.7.0_0015`, `fault` désigne le défaut retenu par `0x00814FE8`. Cette routine combine les diagnostics locaux du BLE, l’octet de statut moteur et des indicateurs reçus avec les mesures batterie. Le rappel `0x00817E52` exécute le calcul avant l’actualisation du tableau de bord. [Relevés REA de la chaîne de défaut](preuves-rea-diagnostics.json)

## Trajet de la valeur

| Étape | Adresse | Effet |
| --- | --- | --- |
| Réception moteur | `0x0081244A` dans le traitement lié à `0x00812476` | Stocke le statut brut en RAM dans la zone des mesures ordinaires. |
| Synthèse | `0x00814FE8` | Pose l’octet sélectionné, mémorise le dernier code et met à jour des indicateurs auxiliaires. |
| Instantané | `0x00827558` dans `0x00827242` | Copie l’octet synthétisé sans le convertir. |
| Cache | `0x00826A66` dans `0x008268AC` | Copie le même octet dans le champ `fault`. |
| Lecture et publication | `0x0081B7C8`, `0x0081CD0C` | Construit une valeur non signée de 8 bits. La publication suit son propre drapeau de renvoi, en plus de la condition de changement. |
| Tableau de bord | `0x0081404E`, `0x00813B48` | Sélectionne un mode d’affichage, puis les glyphes des deux nibbles dans la branche des chiffres. |

## Sélection ordinaire

| Entrée | Effet établi |
| --- | --- |
| Trottinette hors de l’état de marche | Remet notamment le défaut courant, son mémorisé et le statut moteur reçu à zéro. |
| État interne de maintenance actif | Reprend le défaut mémorisé avec un cas particulier pour `0x10`. À la sortie de cet état, un maintien est calculé sur 750 appels. |
| Diagnostic local 3 ou 4 | `0x14`. Le canal analogique correspondant reste à nommer. |
| Diagnostic local 5 ou 6 | `0x15`. Le canal lu dans `0x00815922` et `0x00815812` correspond à la mesure de frein utilisée par le diagnostic d’usine. |
| Diagnostic local `0x10` | Vient du délai de réception série suivi par `0x00816A46`. Le statut est retenu après la fenêtre initiale de 201 appels. |
| Statut moteur supérieur à 2, avec diagnostic local nul | Repris directement, avec attente jusqu’à la fin de la fenêtre initiale pour `0x10` et `0x21`. |
| Statut moteur 0, 1 ou 2, avec diagnostic local nul | Les indicateurs batterie sont examinés. Priorité `0x39`, `0x52`, `0x54`, `0x55`, `0x56`, `0x57`. La réception contient un indicateur supplémentaire de qualification pour `0x54` et `0x55`. |

Pour certaines combinaisons d’indicateurs batterie sans cause qualifiée, l’ancien code peut rester dans le cache. L’indicateur auxiliaire produit par la routine confirme uniquement l’absence des six conditions batterie qualifiées. Il peut être actif alors qu’un défaut moteur ou local est publié. Les seuils de 201 et 750 s’expriment en appels du rappel. [C de la synthèse](pseudo-source-ble-defauts.c) · [Origine des statuts moteur](../analyse-mcu/telemetrie-moteur.md#origine-des-statuts-bruts)

## Écart entre la valeur BLE et le texte de l’écran

L’afficheur indexe séparément le nibble haut et le nibble bas. Le code `0x14` produit les glyphes `1` et `4`, tandis que le GET renvoie l’octet `0x14`, dont la valeur entière est 20. Cinq codes, `0x45` et `0x54` à `0x57`, prennent la branche de pictogramme dans le chemin d’affichage examiné. Le rendu éventuel de l’application mobile dépend de son propre traitement de cet octet.

Le C compilé a concordé avec le Thumb sur **25 088 combinaisons de diagnostic**, **1 944 états de transition** et **512 sélections d’affichage**. La projection des glyphes a été recoupée séparément sur les 256 valeurs du code. Ces essais utilisent des états synthétiques et les dépendances d’affichage sont simulées. [Relevés REA](preuves-rea-diagnostics.json)
