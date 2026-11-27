# Utilitaires des deux plages lisibles du RomPatch

Le RomPatch contient un calcul de phase sur compteur circulaire, deux producteurs de files d’événements, un consommateur et des aides de traitement de mémoire et de tableaux. Les adresses du premier bloc sont des offsets du fichier BLE `2.7.0_0015`. Celles du second bloc utilisent la correspondance `VA = offset + 0x00212004` déjà établie pour le code relogé. [Cartographie des images BLE](architecture-ble.md#images-et-adresses)

## Phase d’un événement périodique

| Entrée | Contrat observé |
| --- | --- |
| RomPatch 1 `0x00002B04` | Construit l’adresse Thumb `0x0021ABB5`, puis branche vers cette adresse. Les trois arguments et l’adresse de retour sont conservés. |
| RomPatch 2 `0x0021ABB4` | Prend un instant, un intervalle et un instant de référence. Calcule le quotient non signé instant / intervalle, puis continue dans l’entrée suivante. |
| RomPatch 2 `0x0021ABBA` | Reçoit ce quotient ou un quotient fourni par l’appelant. Calcule la phase avec des troncatures sur 16 bits, le sens du rebouclage et le reste par rapport à l’intervalle. |
| RomPatch 2 `0x0021ABFE` | Parcourt une liste en sautant l’enregistrement fourni en argument. Pour chaque autre élément, double un demi-mot d’intervalle, ramène sa lecture d’horloge de référence à la moitié par décalage, puis met la phase et l’intervalle dans les deux premiers demi-mots du résultat intermédiaire. La suite calcule un champ auxiliaire et soumet le tableau à un appel ROM. |

Le calcul part du reste tronqué `(instant - intervalle × quotient) & 0xffff`. Si les deux instants diffèrent de moins de `0x04000000` unités, il renvoie ce reste directement. Au seuil inclus, l’algorithme tient compte d’un rebouclage sur **27 bits**. Si l’instant est inférieur à la référence, il soustrait l’intervalle et masque le résultat à 27 bits. Si l’instant est supérieur, il ajoute le complément, tronqué sur 16 bits, du reste de `2^27` par rapport à l’intervalle. Dans les deux cas, il reprend ensuite le reste, puis conserve son demi-mot bas.

Les trois entrées donnent chacune **4 825 résultats concordants** avec le C compilé. Les cas comprennent des valeurs à un pas du seuil de rebouclage, les troncatures à 16 bits, les valeurs extrêmes sur 32 bits et des quotients fournis indépendamment pour la seconde entrée. Les essais de division par zéro reproduisent le réglage de l’émulateur avec piège désactivé. L’unité physique du compteur et la fonction complète du tableau de `0x0021ABFE` restent à établir. [Relevés REA et résultats de comparaison](preuves-rea-rompatch-utilitaires.json)

## Files d’événements internes

Les octets de capacité, d’index de lecture, d’index d’écriture et de nombre d’éléments suivent le pointeur vers les mots de la file. Le producteur `0x002187AC` choisit le descripteur et le masque en fonction d’un index. Le producteur `0x00218EEA` utilise un descripteur fixe. Celui-ci est partagé avec le consommateur `0x002191EA` et les lecteurs `0x0021B360` et `0x0021B370`. Les noms du descripteur et du masque sont des annotations du C.

| Fonction | Effets observés | Comparaisons |
| --- | --- | ---: |
| `0x002187AC` | Producteur indexé. Prend l’octet bas du mot pour former le bit du masque, ignore un mot déjà signalé, puis le dépose si la file dispose d’une place. | 2 962 |
| `0x00218EEA` | Même opération sur la file fixe. | 2 962 |
| `0x002191EA` | Retire et renvoie le mot de tête ou utilise le mot de repli si la file est vide. Efface le bit correspondant lorsque l’octet bas du résultat est non négatif en lecture signée. | 1 478 |
| `0x0021B360` | Renvoie vrai si le compteur d’éléments est nul. | 4 440 |
| `0x0021B370` | Lit le mot de tête sans modifier les index. Le chemin examiné appelle d’abord le test de vacuité. | 3 141 |

Un producteur avance l’index d’écriture modulo la capacité uniquement après dépôt. Dans le cas d’une file pleine, il pose quand même le bit d’attente d’un événement jusque-là absent du masque. Un identifiant d’au moins 32 donne un bit nul sur ce décalage Thumb. Le retrait avance l’index de lecture modulo la capacité seulement quand la file contient un élément. Les essais comparent le contenu complet de la mémoire de file et le masque, avec rebouclages, doublons, saturation et capacité nulle. Le producteur indexé est comparé sur l’index 0 repéré chez l’appelant. L’inventaire des files et la signification des identifiants restent ouverts. [Relevés REA](preuves-rea-rompatch-utilitaires.json) · [Reconstruction C](pseudo-source-rompatch-utilitaires.c)

## Copie et sélection d’un candidat

- `0x0021874C` recopie un octet à la fois en ordre croissant avec une longueur signée. Avec un recouvrement où la destination commence après la source, les écritures peuvent alimenter les lectures suivantes. Une longueur nulle ou négative ne touche pas la mémoire. Les **35 cas de copie** comparent la mémoire entière, y compris ces recouvrements.
- `0x0021BBAE` parcourt un tableau de flottants et renvoie le premier indice d’écart absolu minimal strictement inférieur à **100**. Il renvoie zéro par défaut, y compris pour un tableau vide. Les comparaisons non ordonnées sont ignorées. Le compteur natif est signé sur huit bits et les tailles vues chez l’appelant sont 4, 8 et 16. Les **1 065 essais** couvrent aussi les listes jusqu’à 127 éléments, les égalités, l’écart de 100, les infinis et les NaN.

Les essais exécutent les routines du firmware d’origine dans Unicorn, en RAM synthétique, et les comparent à une bibliothèque compilée depuis le pseudo-C. Ils couvrent **30 558 comparaisons** sur dix entrées. [Vérificateur](verifier_rompatch_utilitaires.py) · [Preuves REA](preuves-rea-rompatch-utilitaires.json)
