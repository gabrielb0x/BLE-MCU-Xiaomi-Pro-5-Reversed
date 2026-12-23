# Réglages d’affichage de la 5 Pro et interface Xiaomi Home

L'AppPatch `2.7.0_0015` contient des préférences d'unité et d'entretien distinctes de ses mesures de télémétrie. La comparaison porte sur la Xiaomi Electric Scooter 5 Pro, son firmware et les descriptions publiques de son application. [Relevé des lecteurs et du rendu](preuves-rea-unites-et-mesures.json)

## Ce que Xiaomi Home propose

La fiche française de Xiaomi décrit le suivi des informations du véhicule, sa localisation sonore et visuelle à proximité, le phare automatique, le feu arrière permanent et le réglage de la récupération d'énergie. Le manuel de la 5 Pro décrit aussi le témoin d'entretien des pneus et son acquittement depuis l'application après contrôle. [Fiche constructeur](https://www.mi.com/fr/product/xiaomi-electric-scooter-5-pro/) · [Manuel 5 Pro, tableau de bord](https://cdn.azams0.fds.api.mi-img.com/xiaomi-b2c-i18n-upload/User-Guide-Upload-mi.com/Personal_Care/60555-Xiaomi-Electric-Scooter5-Pro-UserGuide-GL.pdf#page=14)

Le test de 01net confirme la présence du rappel pneus et des fonctions d'éclairage et de localisation dans son application testée. Il ne mentionne pas le choix d'unité du tableau de bord. Le plug-in mobile actuel reste à examiner pour savoir quels réglages sont réellement absents de ses menus selon le pays et la version. [Test de la 5 Pro, section application](https://www.01net.com/tests/xiaomi-electric-scooter-5-pro-trottinette.html)

## Préférences supplémentaires repérées dans le firmware

| Préférence ou comportement | État établi côté firmware | Comparaison avec les descriptions publiques |
| --- | --- | --- |
| Choix km/h ou mph (`mileageUint`) | Préférence locale persistante, utilisée pour le rendu des chiffres et du témoin d'unité. | Le choix d'unité est absent de la liste de fonctions du test cité. |
| Indicateur `isSwitchMile` | Valeur booléenne distincte, lue et mémorisée séparément. | Son effet fonctionnel sur les unités de présentation reste ouvert. |
| Période d'entretien des pneus | Le firmware travaille avec une période exprimée en jours, un repère de calendrier et un état d'échéance. | Le rappel existe dans l'application. Les périodes sélectionnables dans son menu actuel restent à vérifier. |
| Intensité de l'afficheur | Le rendu local choisit entre deux commandes selon l'état du phare. | Le changement automatique est établi dans le firmware. Un réglage indépendant reste à identifier. |

Le choix d'unité constitue ainsi la piste de personnalisation à confirmer dans le plug-in. Le rappel pneu suit un intervalle calendaire. Xiaomi recommande un contrôle de pression mensuel pour ce modèle. [FAQ officielle, questions 8 et 9](https://www.mi.com/fr/support/faq/details/KA-726066/)

## Les deux préférences d’unité sont indépendantes

Les instructions de rendu à `0x00813AF6` choisissent l'un des deux champs d'unité mémorisés dans le contexte selon la présentation active. L'instantané à `0x008275A8` choisit exactement le même champ. Le constructeur du cache reporte ensuite ce champ vers la valeur lue sous le nom `mileageUint`. À l'afficheur, il détermine le facteur numérique et le témoin d'unité.

Un autre chemin de lecture de l'instantané, à `0x0082743C`, projette un booléen distinct. Sa lecture applicative porte le nom `isSwitchMile`. Les deux valeurs peuvent différer dans le modèle de mémoire. En émulant la préparation de la vue ordinaire, le choix des chiffres correspond systématiquement au champ d'unité sélectionné pour cette présentation.

Les projections des distances courante, cumulée et restante utilisent chacune leur propre valeur en kilomètres. Leurs lecteurs retournent des valeurs en centièmes de kilomètre, également lorsque le tableau de bord présente la vitesse en miles par heure. Par exemple, une autonomie de 30,5 km donne 3 050 dans ces lectures sous les deux préférences d'affichage.

Le résultat est important pour l'interprétation de la télémétrie dans une application. La préférence locale sert à la présentation du tableau de bord. Les distances dans le cache conservent leur convention métrique.

## Vérification hors matériel

**240 comparaisons** ont exécuté les routines Thumb du rendu ordinaire, les fragments de sélection des deux champs dans l'instantané, leur projection vers le cache et les cinq lecteurs de préférence et de distance. Les états initiaux sont synthétiques, avec les deux unités possibles dans chaque champ de présentation et les deux valeurs booléennes de l'indicateur distinct. Le banc couvre cinq mesures pour le rendu et trois jeux de distances. Toutes les valeurs et tous les glyphes sélectionnés correspondent au modèle.

Les essais vérifient le rendu en RAM et la réponse des lecteurs. La disponibilité du choix d'unité dans le plug-in Xiaomi Home installé, ainsi que l'affectation physique des glyphes, restent à confronter à la trottinette. [Vérificateur](verifier_unites_et_mesures_ble.py)

```powershell
python analyse-ble/verifier_unites_et_mesures_ble.py
```
