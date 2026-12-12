# Arrêt au bouton et surveillance des commandes sur la Xiaomi 5 Pro

L’AppPatch BLE `2.7.0_0015` décide de l’arrêt au bouton à partir des états locaux et de la dernière mesure reçue du contrôleur. Dans le MCU moteur `0007`, la protection contre une commande de conduite trop ancienne peut couper les sorties moteur pendant que le BLE reste en marche. Ces deux trajets ont des compteurs et des conditions distincts. [Pseudo-C du BLE](pseudo-source-ble-arret-et-defauts.c) · [Instructions REA](preuves-rea-arret-et-defauts.json)

Le message de conduite ordinaire préparé par le BLE transmet le mode sélectionné dans le profil que le moteur a chargé au démarrage. La catégorie locale du BLE intervient dans le réglage de feu arrière sur ce trajet. Les parcours examinés laissent ouverte la possibilité d’un changement de profil depuis une interface de maintenance. [Choix du profil US](../docs/profil-vitesse-us.md) · [Provisionnement de l’identité](../docs/identite-vehicule-5-pro.md)

## Décision d’arrêt du BLE

Le balayage nominal de 10 ms produit l’événement d’appui long quand le compteur de maintien atteint 250. Dans la branche ordinaire de `0x008162D4`, l’événement est ensuite examiné dans cet ordre.

| Condition | Effet observé |
| --- | --- |
| Le statut moteur en cache vaut `2` et la vitesse en cache dépasse `3` dixièmes de km/h | L’arrêt est ignoré. L’afficheur utilise la même mesure après conversion et troncature, de sorte qu’il peut déjà afficher `0`. |
| Les deux valeurs de commande filtrées dépassent le seuil brut `1400` | L’arrêt est ignoré. |
| Le verrou `isBodyLock` est actif | La branche signale le verrou et ignore l’arrêt. |
| Les gardes précédentes passent et la marche vaut `1` | `0x00816180` efface l’état de marche, commande les sorties locales et le traitement prévoit une fin d’arrêt au relâchement. |

Au relâchement, le nettoyage exige que l’appui ait armé la fin d’arrêt et que les gardes de verrou et de commandes analogiques passent. `0x00815E8E` efface alors des états de travail et réinitialise des filtres. Les essais interceptent les appels de sortie et vérifient les décisions ainsi que le drapeau de nettoyage. La coupure électrique effective d’une carte n’est pas observée par ce banc. [Relevé du bouton et du verrou](preuves-rea-arret-et-defauts.json) · [État de verrouillage documenté par Xiaomi](https://www.mi.com/fr/support/faq/details/KA-721400/)

## Défaut de liaison et arrêt de la traction

- **BLE.** Une réception acceptée remet à zéro le compteur surveillé par `0x00816A46`. En marche, hors des états qui suspendent cette surveillance, le BLE pose le diagnostic local `0x10` quand le compteur dépasse **100 passages**. À la cadence nominale de 10 ms du rappel, cela représente environ une seconde. Sous le diagnostic `0x10`, le traitement attend un âge inférieur à 10 pour l’effacer. Les codes locaux 3, 4 et 6 prennent une branche qui efface le compteur et conserve le diagnostic. Ce sous-bloc ne redémarre pas la carte et conserve les derniers statut et vitesse moteur en cache. [Synthèse et affichage des défauts](diagnostics.md)
- **MCU moteur.** L’âge de la commande de conduite est remis à zéro à la réception ordinaire et augmente dans l’interruption d’acquisition, jusqu’à 64 000 unités. Dans le chemin de conduite armé, `0x2ACC` pose le bit d’inhibition et annule la demande si cet âge dépasse **32 000 unités d’acquisition**. Le superviseur `0x1DFC` exploite l’état d’inhibition et coupe l’autorisation des sorties PWM. Sur le trajet de retour observé, un message récent et une demande suffisamment basse permettent d’effacer le bit. Cette passe conserve encore une demande nulle. L’intervalle physique, la réaction des sorties sur carte et le délai de reprise restent à mesurer. [Relevé du MCU](preuves-rea-arret-et-defauts.json)

Une traction inhibée et un bouton qui refuse l’arrêt sont compatibles avec un BLE qui exécute encore ses rappels. Par exemple, la garde de mouvement peut continuer à consulter la dernière vitesse reçue pendant une absence de télémétrie valide. Le désassemblage et le banc ne permettent pas d’établir qu’un cache périmé, le verrou ou un blocage du BLE était la cause d’un incident après une écriture depuis une application. Il manque l’état affiché ou le code défaut, la propriété et le type réellement envoyés, ainsi que l’état des deux cartes au moment de la panne. Le délai de liaison seul peut inhiber la traction. L’effet exact de la déconnexion physique et la transition qui a rétabli le fonctionnement restent inconnus. [Signes de défaut décrits par Xiaomi](https://www.mi.com/fr/support/faq/details/KA-730811/)

## Diagnostic des mesures locales

`0x00815682` vérifie les deux commandes filtrées à l’entrée en marche, lorsque les mesures sont prêtes. Une valeur brute au-dessus de 900 sur la première voie pose le diagnostic local 3. Le frein est vérifié ensuite avec le même seuil et produit le diagnostic local 5. Lorsque les deux mesures passent, le firmware mémorise la marche vérifiée et efface le diagnostic.

`0x00815922` surveille la valeur filtrée du frein. Hors de l’intervalle strict `100 < mesure < 3200`, le compteur augmente. Au-delà de 400 passages, le firmware pose le diagnostic local 6 et fixe le compteur à 400. Tant que le défaut persiste, une mesure hors plage maintient le compteur à 400. Des mesures revenues dans la plage le décrémentent et le diagnostic est effacé quand il revient à zéro. Les seuils décrivent les valeurs internes filtrées. [Chaîne de filtrage](filtrage-analogique.md) · [Code de diagnostic affiché](diagnostics.md)

## Vérification hors matériel

Le banc utilise des états internes synthétiques, des appels d’entrées-sorties simulés et les instructions de l’AppPatch d’origine. Il compare le C compilé sur **12 369 cas** couvrant l’appui long, son relâchement, le diagnostic de liaison, les commandes au démarrage et la surveillance du frein. Le trajet d’inhibition du MCU est établi par désassemblage. [Vérificateur](verifier_arret_et_defauts_ble.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-arret-et-defauts.c -o "$env:TEMP/pro5-arret-et-defauts.dll"
python analyse-ble/verifier_arret_et_defauts_ble.py "$env:TEMP/pro5-arret-et-defauts.dll"
```
