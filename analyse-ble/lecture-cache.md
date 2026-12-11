# Lecture locale du cache BLE

Cinq lecteurs de l’AppPatch convertissent des valeurs déjà disponibles en RAM en objets de réponse. Le pseudo-C couvre 35 propriétés scalaires, neuf lectures de texte ou de métadonnées et les cinq pages de trajet. Le producteur du cache et l’envoi des réponses sont décrits dans la cartographie de télémétrie. [Télémétrie sortante](telemetrie-sortante.md) · [Pseudo-C](pseudo-source-ble-lecture-cache.c) · [Relevés REA du premier lot](preuves-rea-lecture-cache.json) · [Relevés REA batterie et métadonnées](preuves-rea-lecture-cache-batterie.json)

| Entrée | Valeurs sélectionnées | Effets comparés |
| --- | --- | --- |
| `0x0081B7C8` | Neuf mesures générales, dont la tension, le courant et le code de défaut. | Lecture du champ, conversion selon son type, remise du pointeur de réponse et journalisation de la valeur brute. |
| `0x0081B8C8` | Dix-huit valeurs de conduite, dont la vitesse calculée sur le trajet et des témoins. | Même contrat. La branche de lecture du témoin de régulation pose aussi un octet de consultation en RAM. |
| `0x0081BAC4` | Huit valeurs batterie et état, deux textes de date. | Conversion typée, formatage, ordre des rappels et pointeur de réponse. |
| `0x0081BF86` | Quatre textes du cache et trois textes d’un second bloc, dont deux représentations hexadécimales. | Terminateurs écrits en RAM, deux témoins de consultation et ordre des rappels. |
| `0x0081C084` | Cinq pages de deux trajets chacune. | Lecture de huit demi-mots et mise en forme décimale. La seconde ligne est écrite à un décalage fixe de 16 octets dans le tampon. |

Sur les branches comparées, les cinq lecteurs conservent le mot d’état pour un indice reconnu. Ils renseignent le pointeur de résultat, y compris si l’allocation simulée rend un pointeur nul. Pour un indice hors table, ils écrivent `0xFFFFF05F` dans le mot d’état et conservent le pointeur préexistant. Les essais relisent le cache autour des champs utilisés et comparent les événements simulés de journalisation.

## Structure de la réponse en RAM

`0x0082FC00` demande neuf octets, remet les huit premiers à zéro et initialise le dernier à `0xFF`. Les constructeurs spécialisés remplacent cet octet de type et écrivent la charge utile en ordre little-endian. Les mesures entières mises en cache pour les propriétés flottantes passent par une conversion d’entier signé vers binary32. Le journal reçoit le mot brut du cache.

| Entrée | Octet de type | Charge utile |
| --- | --- | --- |
| `0x0082FC54` | `0x01` | Un octet booléen recopié tel quel. |
| `0x0082FDBC` | `0x02` | Mot binary32 reçu dans `s0`. |
| `0x0082FEA8`, `0x0082FDA8` | `0x80`, `0x81` | Un octet, interprété respectivement comme non signé et signé. |
| `0x0082FEE0` | `0x82` | Demi-mot non signé. |
| `0x0082FEBC`, `0x0082FE14` | `0x86`, `0x87` | Deux mots reçus dans `r0` puis `r1`. Le rôle applicatif des deux variantes reste ouvert. |

## Batterie et dates

Les températures batterie et véhicule proviennent de deux octets distincts du cache. Les deux portent le type signé `0x81` et le journal reçoit la valeur étendue avec son signe. Les autres lectures numériques du même groupe sont l’état batterie, le témoin de mouvement, l’unité de distance, l’état de charge, un compteur de charge et l’état de santé.

La date d’entretien des pneus concatène trois entiers décimaux. Le premier utilise sa largeur naturelle et les deux derniers ont une largeur minimale de trois. Cette branche journalise la chaîne, construit l’objet, puis sollicite un second rappel de diagnostic avec l’argument 6. La propriété `curCompTime` convertit quatre octets du calendrier applicatif en huit caractères en ajoutant `0x30` à chaque demi-octet. Pour les valeurs 10 à 15, le getter rend les caractères de `:` à `?`. Cette branche construit l’objet, appelle le second diagnostic avec l’argument 33, puis journalise. La branche liée à l’appariement est couverte par une abstraction et reste hors de l’émulation. [Provenance du calendrier](donnees-lecture-5pro.md#trajets-et-entretien)

## Textes et métadonnées

Quatre branches de `0x0081BF86` ajoutent un terminateur nul à la chaîne dans le cache RAM. Elles couvrent l’information de stockage batterie, l’identifiant batterie, la version du BMS et un second identifiant. La branche d’identifiant batterie pose aussi un témoin de consultation. La version BLE et les deux blocs de métadonnées viennent d’une autre zone RAM. Le formateur convertit ces deux blocs en 20 ou 16 caractères hexadécimaux minuscules. Les deux branches posent le même témoin de bloc consulté, y compris lorsque la construction simulée échoue. Les comparaisons couvrent les pointeurs de retour, les champs voisins et l’ordre des rappels.

## Comparaison au Thumb

Le banc couvre **27 008 cas**. Il compare 1 024 cas pour chacun des huit constructeurs, 6 016 pour les trois premiers lecteurs, 7 168 pour les lectures batterie et de dates et 5 632 pour les métadonnées. Les cas incluent des indices rejetés, les deux résultats de l’allocateur simulé, les 256 motifs des octets de température et des chaînes fictives de longueur variable. Pour l’historique, le banc couvre les valeurs qui tiennent dans les quatre caractères réservés à chaque champ. Le formateur Thumb réel s’exécute. Le banc simule la construction des objets texte et les journaux, et compare le texte et l’argument de longueur reçus par le second rappel. [Vérificateur](verifier_lecture_cache_ble.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-lecture-cache.c -o "$env:TEMP/pro5-lecture-cache.dll"
python analyse-ble/verifier_lecture_cache_ble.py "$env:TEMP/pro5-lecture-cache.dll"
```
