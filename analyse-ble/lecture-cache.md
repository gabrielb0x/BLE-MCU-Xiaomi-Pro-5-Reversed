# Lecture locale du cache BLE

Trois lecteurs de l’AppPatch convertissent une valeur déjà disponible en RAM en objet de réponse. Ils couvrent 27 propriétés scalaires et les cinq pages de trajet. Le producteur du cache et l’envoi des réponses sont décrits dans la cartographie de télémétrie. [Télémétrie sortante](telemetrie-sortante.md) · [Pseudo-C](pseudo-source-ble-lecture-cache.c) · [Relevés REA](preuves-rea-lecture-cache.json)

| Entrée | Valeurs sélectionnées | Effets comparés |
| --- | --- | --- |
| `0x0081B7C8` | Neuf mesures générales, dont la tension, le courant et le code de défaut. | Lecture du champ, conversion selon son type, remise du pointeur de réponse et journalisation de la valeur brute. |
| `0x0081B8C8` | Dix-huit valeurs de conduite, dont la vitesse calculée sur le trajet et des témoins. | Même contrat. La branche de lecture du témoin de régulation pose aussi un octet de consultation en RAM. |
| `0x0081C084` | Cinq pages de deux trajets chacune. | Lecture de huit demi-mots et mise en forme décimale. La seconde ligne est écrite à un décalage fixe de 16 octets dans le tampon. |

Les trois lecteurs conservent le mot d’état pour un indice reconnu. Ils renseignent le pointeur de résultat, y compris si l’allocation simulée rend un pointeur nul. Pour un indice hors table, ils écrivent `0xFFFFF05F` dans le mot d’état et conservent le pointeur préexistant. Les essais relisent le cache autour des champs utilisés et comparent les événements simulés de journalisation.

## Structure de la réponse en RAM

`0x0082FC00` demande neuf octets, remet les huit premiers à zéro et initialise le dernier à `0xFF`. Les constructeurs spécialisés remplacent cet octet de type et écrivent la charge utile en ordre little-endian. Les mesures entières mises en cache pour les propriétés flottantes passent par une conversion d’entier signé vers binary32. Le journal reçoit le mot brut du cache.

| Entrée | Octet de type | Charge utile |
| --- | --- | --- |
| `0x0082FC54` | `0x01` | Un octet booléen recopié tel quel. |
| `0x0082FDBC` | `0x02` | Mot binary32 reçu dans `s0`. |
| `0x0082FEA8`, `0x0082FDA8` | `0x80`, `0x81` | Un octet, interprété respectivement comme non signé et signé. |
| `0x0082FEE0` | `0x82` | Demi-mot non signé. |
| `0x0082FEBC`, `0x0082FE14` | `0x86`, `0x87` | Deux mots reçus dans `r0` puis `r1`. Le rôle applicatif des deux variantes reste ouvert. |

## Comparaison au Thumb

Le banc couvre **14 208 cas**. Il compare 1 024 cas pour chacun des huit constructeurs et 6 016 cas pour les trois lecteurs. Les cas traversent tous les indices reconnus, une sélection d’indices rejetés et les deux résultats de l’allocateur simulé. Pour l’historique, le banc couvre les valeurs qui tiennent dans les quatre caractères réservés à chaque champ. Le formateur Thumb réel s’exécute, tandis que le constructeur de texte et le journal sont simulés. [Vérificateur](verifier_lecture_cache_ble.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-lecture-cache.c -o "$env:TEMP/pro5-lecture-cache.dll"
python analyse-ble/verifier_lecture_cache_ble.py "$env:TEMP/pro5-lecture-cache.dll"
```
