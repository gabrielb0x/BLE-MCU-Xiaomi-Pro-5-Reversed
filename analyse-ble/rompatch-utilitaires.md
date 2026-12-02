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

### Retrait ciblé et notification du prochain élément

`0x00219226` retire la tête et renvoie le mot retiré. Il lit ensuite la nouvelle tête ou un deuxième mot de repli quand la file est vide. Une fois la section protégée refermée, il traite ce prochain mot. Son octet bas doit être non négatif en lecture signée. Si le descripteur correspondant porte le bit 26, une seconde section protégée actualise un masque sur un octet. Le rappel final reçoit les deux octets bas du prochain mot.

`0x00219284` recherche un identifiant interprété comme un octet signé. Si la tête correspond, le code utilise le même retrait. S’il trouve l’identifiant plus loin dans la file, il décale les mots suivants, en respectant le rebouclage, et recule l’index d’écriture. Ce chemin réduit le compteur et conserve le masque ainsi que l’index de lecture. Une file vide ou un identifiant absent laisse les données de la file intactes.

Les **8 192 comparaisons supplémentaires** couvrent les files vides, partielles et pleines, ainsi que les retraits en tête et en position intérieure sur des états cohérents. Le vérificateur compare les mots de la file, les masques, la valeur de retour de `0x00219226` et l’ordre des appels. Les deux appels de protection et le rappel final sont simulés. Le rôle du destinataire du rappel reste à établir. [Relevés REA](preuves-rea-rompatch-retrait-file.json) · [Vérificateur](verifier_rompatch_retrait_file.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-rompatch-utilitaires.c -o "$env:TEMP/pro5-rompatch-utilitaires.dll"
python analyse-ble/verifier_rompatch_retrait_file.py "$env:TEMP/pro5-rompatch-utilitaires.dll"
```

## Copie et sélection d’un candidat

- `0x0021874C` recopie un octet à la fois en ordre croissant avec une longueur signée. Avec un recouvrement où la destination commence après la source, les écritures peuvent alimenter les lectures suivantes. Une longueur nulle ou négative ne touche pas la mémoire. Les **35 cas de copie** comparent la mémoire entière, y compris ces recouvrements.
- `0x0021BBAE` parcourt un tableau de flottants et renvoie le premier indice d’écart absolu minimal strictement inférieur à **100**. Il renvoie zéro par défaut, y compris pour un tableau vide. Les comparaisons non ordonnées sont ignorées. Le compteur natif est signé sur huit bits et les tailles vues chez l’appelant sont 4, 8 et 16. Les **1 065 essais** couvrent aussi les listes jusqu’à 127 éléments, les égalités, l’écart de 100, les infinis et les NaN.

Les essais exécutent les routines du firmware d’origine dans Unicorn, en RAM synthétique, et les comparent à une bibliothèque compilée depuis le pseudo-C. Ils couvrent **30 558 comparaisons** sur dix entrées. [Vérificateur](verifier_rompatch_utilitaires.py) · [Preuves REA](preuves-rea-rompatch-utilitaires.json)

### Mise à l’échelle avant la sélection

`0x0021BBF0` calcule l’entrée de `0x0021BBAE` à partir d’une mesure non signée. Il la convertit en binary32, la divise par 1 000, puis divise le résultat par un facteur tiré du contexte. Le facteur reste à 1 si le contexte est inactif ou si le masque contient le bit du choix. Sinon, le code divise un octet du contexte par 100, sauf pour le choix 11 qui le divise par 10. Les lectures des registres flottants ont confirmé les diviseurs 100 et 1 000. Le désassembleur affiche ces deux littéraux quatre octets plus loin que l’adresse effectivement lue.

| Choix | Nombre de valeurs dans la table |
| --- | ---: |
| 9 | 4 |
| 10 | 8 |
| 11 | 8 |
| 12 | 16 |

Un choix hors de cet ensemble est renvoyé tel quel. Si le facteur vaut zéro pour un choix pris en charge, le Thumb obtient un NaN pour une mesure nulle ou un infini pour une mesure positive. Sur les tables du banc, ces deux cas donnent l’indice zéro. Les **8 192 comparaisons** vérifient l’indice, l’argument flottant transmis au sélecteur et les copies des tables. Le banc injecte des tables en RAM et substitue la copie ROM pour trois d’entre elles. Le rôle physique des tables et leur contenu après initialisation restent à établir. [Relevé REA](preuves-rea-rompatch-echelles.json) · [Vérificateur](verifier_rompatch_echelles.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-rompatch-utilitaires.c -o "$env:TEMP/pro5-rompatch-echelles.dll"
python analyse-ble/verifier_rompatch_echelles.py "$env:TEMP/pro5-rompatch-echelles.dll"
```
