# Réglages d’unités et rappel d’entretien dans le BLE

L’AppPatch `2.7.0_0015` traite un rappel calendaire d’entretien des pneus et deux propriétés dont les noms évoquent les unités. Le tableau de bord utilise directement l’une des deux. Le code confirme ces fonctions côté trottinette. Leur présence dans l’interface de Xiaomi Home dépend du plug-in mobile, qui ne fait pas partie des images analysées. [Relevés REA 7.0.0](preuves-rea-preferences-locales.json) · [Pseudo-C des réglages et de l’instantané](pseudo-source-ble-preferences.c)

## Choisir l’unité du tableau de bord

| Propriété Mi | Effet observé sur le chemin d’écriture normal |
| --- | --- |
| `mileageUint` (service 3, propriété 5) | L’octet **0** sélectionne les mph et **1** les km/h à l’afficheur. `0x0081AB44` met à jour deux champs d’échelle du contexte, puis `0x00818364` et `0x0081875E` les enregistrent séparément sous les clés `0xA60` et `0xA94`. Les enregistrements convertissent toute valeur non nulle en 1. |
| `isSwitchMile` (service 2, propriété 11) | L’écriture différée à `0x00826C48` copie la valeur vers un autre champ, à `0x0020826C+0x40`. Le rappel `0x00819B2C` retourne immédiatement. Ce chemin ne modifie aucun des deux champs d’échelle utilisés par l’afficheur. |

`0x00813AF6` sélectionne le champ `+0x2E` pour la variante de présentation 4 et `+0x2D` dans les autres cas. Le facteur de `0x008138BE` vaut environ 0,621 si le champ vaut zéro, et exactement 1 sinon. Au démarrage, `0x0081154E` relit les deux emplacements via `0x00818398` et `0x00818794`. Le réglage change le rendu local des chiffres et du témoin d’unité. [Calcul des glyphes](utilitaires-instantane.md#deux-glyphes-dans-la-vue-locale)

## Configurer le rappel d’entretien des pneus

`tyreKeepDate` (service 3, propriété 7) est une propriété textuelle. À l’écriture, la branche à `0x0081ABA2` lit quatre chiffres sous la forme `XDDD`. Le premier chiffre demande un état et les trois suivants donnent une période en jours. Le traitement différé à `0x00826E0E` applique l’état et appelle `0x00818ECC` pour conserver la période sous la clé `0xA10`.

| Premier chiffre | État appliqué |
| --- | --- |
| 0 | Active le rappel et efface l’alerte courante. `0030` demande un rappel actif avec une période de 30 jours. |
| 1 | Active le rappel avec l’indicateur d’alerte déjà posé. |
| 2 | Désactive le rappel calendaire et efface l’alerte. |
| 3 | Efface l’alerte et demande de reprendre le calcul depuis la date courante. L’activation conserve sa valeur précédente. |

`0x00812A16` appelle le calcul des jours calendaires à `0x00812988` lorsque le rappel est actif et sans alerte. Il utilise une période de 30 jours lorsque la période configurée vaut zéro. Une comparaison entre le délai et le nombre de jours écoulés détermine l’échéance. Le suivi des dates et du délai se fait dans l’AppPatch. Aucune mesure de pression n’intervient dans ces branches.

La lecture ordinaire formate l’instantané avec `%d%03d%03d`. Les champs donnent l’état (0 actif sans alerte, 1 avec alerte, 2 inactif), la période et le nombre de jours restants. Le dernier champ est calculé par soustraction sur un demi-mot. La largeur 3 du format est minimale. Les exemples sont tirés de l’analyse statique et aucun réglage n’a été envoyé à une trottinette. [Chemins de lecture du cache](lecture-cache.md) · [Inventaire des propriétés](telemetrie-sortante.md)

## Comparaison hors matériel

Le banc compare les champs et les demandes de stockage du C aux instructions Thumb. Il couvre **512 écritures d’unité** (256 valeurs et deux retours de stockage), **4 000 décodages décimaux** du rappel et **160 transitions différées** qui font varier les trois indicateurs initiaux. La ROM de stockage, le journal et l’avertisseur sont simulés. Le banc vérifie les deux branches de réglage, sans simuler le calendrier complet ni une session Bluetooth. [Vérificateur](verifier_preferences_ble.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-preferences.c -o "$env:TEMP/pro5-preferences.dll"
python analyse-ble/verifier_preferences_ble.py "$env:TEMP/pro5-preferences.dll"
```
