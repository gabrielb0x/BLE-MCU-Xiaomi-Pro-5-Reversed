# Référence d’horloge et sélection d’un intervalle dans les RomPatch BLE

Sur l'image BLE `2.7.0_0015` de la Xiaomi Electric Scooter 5 Pro, les deux plages lisibles du RomPatch partagent un mot numérique servant de référence à un calcul de durée. Une seconde routine sélectionne une grandeur d'intervalle à partir de plusieurs classes de contexte. Les deux contrats arithmétiques sont établis par désassemblage et comparaison au Thumb original. [Relevé REA](preuves-rea-intervalles-rompatch.json) · [Calculs de phase déjà identifiés](rompatch-utilitaires.md#phase-dun-événement-périodique)

## Valeur de référence commune

L’appel à `0x00002860` rejoint l’initialiseur du premier RomPatch `0x000004CA`. Celui-ci écrit exactement **40 000 000** dans le mot RAM `0x002000FC`. Le second RomPatch lit cette même adresse dans la tranche de calcul `0x002184B8–0x002184CE`.

Avec `f` le mot relu et `n` un demi-mot de contexte, la tranche calcule le quotient entier suivant lorsque le dénominateur est non nul.

```text
denominateur = (f div 2) × (2 × n)   // produit sur 32 bits
duree = 1000000000 div denominateur
```

Le calcul est cohérent avec une conversion de fréquence en période si `f` est en hertz et si le résultat est en nanosecondes. À la valeur nominale initialisée dans le firmware, le fragment donne 25 pour `n = 1` et 12 pour `n = 2`. La grandeur est utilisée dans un chemin de sélection de durée interne du second RomPatch. La source physique de l’horloge, l'interprétation exacte du demi-mot et les unités du consommateur restent à confirmer.

## Lecture de l’intervalle par classe de contexte

`0x00218980` lit un index et renvoie un mot de 32 bits. Les classes 0 à 10 utilisent une table de descripteurs de contexte ou un lecteur ROM. Deux tests de masque déjà comparés à `0x0021B338` et `0x0021B34C` distinguent les trois dernières entrées de cette table. Les classes supérieures ouvrent d’autres chemins de lecture. Dans tous les cas, la routine ajoute un à la valeur sélectionnée.

| Classe | Grandeur sélectionnée avant ajout de un |
| --- | --- |
| 0 à 7 | Demi-mot d’intervalle du descripteur correspondant. |
| 8 à 10, deux tests de masque vrais | Même demi-mot. |
| 8 à 10, premier test vrai, second faux | Double d’un deuxième demi-mot du descripteur. |
| 8 à 10, premier test faux | Double de l’octet bas du résultat du lecteur ROM. |
| 11 | Résultat d’un lecteur ROM quand le contexte est présent, 10 sinon. |
| 12 ou 13 | Valeur d’un des deux champs du contexte commun plafonnée à 160, ou valeur du descripteur auxiliaire plafonnée à 320 lorsque celui-ci est sélectionné. Une référence auxiliaire absente donne zéro dans cette seconde branche. |
| Au-delà de 13 | Zéro. |

Le doublement est effectué sur 32 bits. Il en va de même pour l’ajout final, qui conserve le mot bas du résultat. L'appel situé à `0x00218A6A`, dans la routine `0x00218A16`, compare directement ce résultat à une grandeur calculée au préalable par un auxiliaire ROM. La lecture sert donc à établir une borne de comparaison dépendant du contexte. La correspondance avec les types d’événements et les intervalles physiques exposés reste ouverte. [Masques et tableaux de phase](rompatch-ordonnancement.md#masques-et-initialisation-des-tables)

## Poids des relais dans l’inventaire du premier RomPatch

L'inventaire automatique du premier RomPatch recense 168 entrées, dont **115 relais de dix octets**. Le vérificateur a décodé leurs trois instructions (`MOVW`, `MOVT`, `BX`) pour confirmer la cible de chaque relais figurant dans l’inventaire.

| Plage des destinations | Relais |
| --- | ---: |
| Adresses basses, compatibles avec la ROM embarquée | 93 |
| Seconde plage lisible du RomPatch | 14 |
| Autres zones RAM | 8 |

Au total, 53 entrées de cet inventaire correspondent à d'autres formes de code. Les destinations de 101 relais se trouvent hors des deux plages lisibles du RomPatch. La confirmation des relais clarifie donc la couverture mesurée. Le suivi des fonctions reste fondé sur les contrats réellement étudiés. [Inventaire](inventaire-fonctions.tsv) · [Cartographie du RomPatch](architecture-ble.md#rompatch-realtek)

## Vérification en mémoire isolée

Le [vérificateur](verifier_intervalles_rompatch.py) reproduit les observations en exécutant les instructions Thumb du binaire local, avec des structures de mesures synthétiques et des lecteurs ROM simulés. Il compare le résultat et les appels aux deux lecteurs, ainsi que l'absence d’écriture de la routine de lecture en dehors de sa pile. Les **2 448 cas** couvrent les différentes classes, les combinaisons de masques, la présence du descripteur et les bornes numériques des branches de sélection. Les **5 essais d’initialisation** comparent aussi les mots voisins du champ de référence. Deux essais supplémentaires exécutent uniquement le fragment arithmétique qui relit ce champ. Les périphériques matériels restent hors de l’espace d’émulation.

```powershell
python analyse-ble/verifier_intervalles_rompatch.py
```
