# Réglages d’unités et rappel d’entretien dans le BLE

L’AppPatch `2.7.0_0015` traite un rappel calendaire d’entretien des pneus et deux propriétés dont les noms évoquent les unités. Le tableau de bord utilise directement l’une des deux. Le code confirme ces fonctions côté trottinette. Leur présence dans l’interface de Xiaomi Home dépend du plug-in mobile, qui ne fait pas partie des images analysées. [Relevés REA 7.0.0](preuves-rea-preferences-locales.json) · [Pseudo-C des réglages et de l’instantané](pseudo-source-ble-preferences.c)

## Choisir l’unité du tableau de bord

| Propriété Mi | Effet observé sur le chemin d’écriture normal |
| --- | --- |
| `mileageUint` (service 3, propriété 5) | L’octet **0** sélectionne les mph et **1** les km/h à l’afficheur. `0x0081AB44` met à jour deux champs d’échelle du contexte, puis `0x00818364` et `0x0081875E` les enregistrent séparément sous les clés `0xA60` et `0xA94`. Les enregistrements convertissent toute valeur non nulle en 1. |
| `isSwitchMile` (service 2, propriété 11) | L’écriture différée à `0x00826C48` copie la valeur vers un autre champ, à `0x0020826C+0x40`. Le rappel `0x00819B2C` retourne immédiatement. Ce chemin ne modifie aucun des deux champs d’échelle utilisés par l’afficheur. |

`0x00813AF6` sélectionne le champ `+0x2E` pour la variante de présentation 4 et `+0x2D` dans les autres cas. Le facteur de `0x008138BE` vaut environ 0,621 si le champ vaut zéro, et exactement 1 sinon. Au démarrage, `0x0081154E` relit les deux emplacements via `0x00818398` et `0x00818794`. Le réglage change le rendu local des chiffres et du témoin d’unité. [Calcul des glyphes](utilitaires-instantane.md#deux-glyphes-dans-la-vue-locale)

Les lecteurs de l’instantané sélectionnent le même champ pour la préférence d’unité. Les distances du trajet, du cumul et de l’autonomie conservent leur échelle métrique sous les deux unités d’affichage. La présence de cette préférence dans le menu actuel reste à confirmer. [Comparaison avec Xiaomi Home et essais du rendu](reglages-affichage-application.md)

## Configurer le rappel d’entretien des pneus

Sur la **Xiaomi Electric Scooter 5 Pro**, `tyreKeepDate` se lit et s’écrit dans la session BLE Mi appairée, avec **SIID `3` et PIID `7`**. La valeur est de type texte. Le rappel indique quand contrôler les pneus selon un calendrier. La pression réelle se mesure au manomètre. [Relevés du rappel](preuves-rea-rappel-pneus.json)

### Écrire le réglage

Écrire quatre chiffres ASCII au format `XDDD`. `X` sélectionne l’action et `DDD` configure la période en jours, avec les zéros en tête. Dans un client qui expose les propriétés Mi, l’objet de réglage est par exemple `{"siid":3,"piid":7,"value":"0030"}`.

| Valeur pour 30 jours | Effet demandé |
| --- | --- |
| `"0030"` | Active le rappel et efface l’alerte. |
| `"3030"` | Efface l’alerte et demande un nouveau départ à la date courante. Le rappel garde son état activé ou désactivé. |
| `"2030"` | Désactive le rappel et efface l’alerte. |
| `"1030"` | Active le rappel et pose le drapeau d’alerte dans le traitement différé. Si le rappel passe de désactivé à activé, le cycle suivant réinitialise ce drapeau. |

Chaque écriture renseigne aussi la période. Pour repartir après avoir contrôlé les pneus en gardant la période existante, lire `3/7`, puis remettre ses trois chiffres de période après le `3`. Par exemple, après une lecture `1060060`, écrire `"3060"` pour reprendre avec 60 jours. Choisir une période explicite. Le cycle calendaire remplace une période `000` par 30 jours en RAM.

### Lire et interpréter la réponse

Lire la même propriété **`3/7`** après application du réglage. Le GET ordinaire formate l’état, la période et le nombre de jours restants avec `%d%03d%03d`.

| Chaîne reçue | Découpage | Sens |
| --- | --- | --- |
| `0030030` | `0` · `030` · `030` | Rappel actif, période de 30 jours, 30 jours restants. |
| `0030017` | `0` · `030` · `017` | Rappel actif, période de 30 jours, 17 jours restants. |
| `1030030` | `1` · `030` · `030` | Alerte active. Le firmware a remis à zéro son compteur de jours écoulés. |
| `2030030` | `2` · `030` · `030` | Rappel désactivé. |

Donner la priorité au premier chiffre dans un client. L’état `1` signale une échéance même si le dernier champ affiche la période complète. Ce champ est une soustraction sur 16 bits sans saturation. Un instantané intermédiaire où l’écoulé dépasse la période peut produire une valeur sur cinq chiffres. Le SET est mis en attente pour application différée. Une relecture après actualisation du cache permet de confirmer l’état appliqué. Le chemin de notifications spontanées examiné à `0x0081CD0C` omet `3/7`. [Lecture du cache](lecture-cache.md#batterie-et-dates) · [Rapports spontanés](telemetrie-sortante.md)

### Calendrier et témoin au tableau de bord

La branche `0x0081ABA2` décode le SET et met en attente l’action et la période. `0x00826BA4` les applique et enregistre la période via `0x00818ECC` (clé `0xA10`). Le callback du scan à 1 seconde poste l’événement `0x21` qui mène à `0x00817EA0`, puis `0x00812A16`. Dans ce cycle, `0x008128C0` enregistre les transitions d’alerte et d’activation via `0x00818E88` et `0x00818F10` (clés `0xA0C` et `0xA74`). Pour un redémarrage demandé par l’action `3`, le cycle copie la date interne si elle est renseignée et appelle `0x00818E44` pour sauvegarder le nouveau repère (clé `0xA04`). En l’absence de date, la fonction de copie peut sortir sans sauvegarder.

Quand le calcul est armé, `0x00812988` compare le repère à la date courante `0x002082FC`. Les deux dates sont converties en nombres de jours depuis le 1er janvier 2017, avec validation du calendrier grégorien de 2017 à 2100. Le cycle compare la période au nombre de jours écoulés déjà calculé. À l’échéance, il pose l’alerte et remet l’écoulé à zéro. Le cycle emploie des indicateurs de disponibilité et de calcul déjà effectué. La mise à jour de la date interne au fil des jours reste à confirmer.

L’alerte alimente aussi l’afficheur. `0x008136E8` produit le masque `0x40` lorsque l’alerte vaut `1`. Le rendu ordinaire `0x008140F4` transmet le masque au pilote, qui l’envoie dans l’octet d’indicateurs après la commande `0xCA`. Le SET `3/7` appelle le pilote de l’avertisseur à `0x00816BA2` avec l’argument `5`. Le chemin d’échéance automatique relu enregistre l’alerte et met à jour le témoin. [Instructions du calendrier et de l’afficheur](preuves-rea-rappel-pneus.json)

Le firmware prévoit aussi un acquittement local. À l’arrêt, maintenir le frein, faire un appui bref sur le bouton d’alimentation, puis maintenir le frein environ une demi-seconde après avoir relâché le bouton. Le délai vient des 50 balayages de 10 ms que `0x00816260` attend pour distinguer l’appui simple du double. `0x008162D4` efface alors le drapeau si l’alerte vaut `1`, la vitesse vaut zéro, la lecture filtrée du frein dépasse `1400` et les deux gardes de `0x0081264E` sont à zéro. Le cycle calendaire traite ensuite le passage de `1` à `0` et demande un nouveau repère. Ce geste a été vérifié en émulation. [Instructions du bouton](preuves-rea-rappel-pneus.json)

## Comparaison hors matériel

Le banc compare les champs et les demandes de stockage du C aux instructions Thumb. Il couvre **512 écritures d’unité**, **4 000 décodages décimaux**, **160 transitions différées** et les **30 680 dates valides** de 2017 à 2100, avec huit dates rejetées. Cinq scénarios exécutent le cycle de suivi réel en RAM simulée, dont l’échéance, le redémarrage du rappel et la désactivation. La ROM de stockage, le journal et l’avertisseur sont simulés. Les échanges radio et l’afficheur physique restent à vérifier sur la trottinette. [Vérificateur](verifier_preferences_ble.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-preferences.c -o "$env:TEMP/pro5-preferences.dll"
python analyse-ble/verifier_preferences_ble.py "$env:TEMP/pro5-preferences.dll"
```
