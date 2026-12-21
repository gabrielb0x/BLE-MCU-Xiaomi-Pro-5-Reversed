# Énergie et quantité de charge cumulées en décharge

L’image BMS `DEPRD5C` du paquet MCU `0007` de la Xiaomi Electric Scooter 5 Pro entretient deux cumuls distincts. Les diviseurs employés et la cadence nominale de l'ordonnanceur précisent les unités de calcul des cinq premiers octets du groupe batterie `0x60`, repris par la propriété BLE de métadonnées 4/7. [Relevé REA](preuves-rea-consommation-cumulee-bms.json) · [Format des métadonnées](capacite-publiee-bms.md#cumuls-de-décharge-et-les-dix-octets-de-métadonnées)

## Origine des données et cadence nominale

Le courant signé mis à l'échelle par `0x0800ABEC` est conservé à `0x20000FBB`. Sa magnitude est mémorisée au mot suivant. Le résumé des cellules de `0x08007134` est copié par `0x080129C4` à `0x20000F95`. Le premier mot contient la somme des treize tensions. Le chemin de conversion BLE de la tension et celui du courant établissent la convention de mesure logicielle en mV pour cette somme et en mA pour le mot de courant mis à l'échelle. [Courant publié](courant-publie-bms.md) · [Télémétrie sortante](../analyse-ble/telemetrie-sortante.md#origine-et-conversion-des-mesures)

Le rappel `0x080148E4` se reprogramme après 100 ticks et parcourt dix phases. La phase 1 appelle `0x08014530`, qui exécute successivement les producteurs d'énergie `0x0800B57C` et de quantité de charge `0x0800B490` dans les modes BMS 0 et 1. La période visée est de **1 s**, compte tenu de la base SysTick de 1 ms. Les deux cumuls intègrent uniquement les passages où la classe du courant vaut 1, résultat de la classification du courant négatif. Ils utilisent la mesure acquise indépendamment du filtre de dix échantillons de `batCurrent`. [Rappels programmés](image-principale.md#démarrage-et-tâches) · [Résumé et classement du courant](revue-fonctions-principales.md#des-lectures-individuelles-au-contrôle-de-démarrage)

## Calcul des deux cumuls

Soient `V` la somme des tensions de cellule et `I` la magnitude du courant. En supposant une période de 1 s et les unités précédentes, voici les équivalences des expressions entières.

| Entrée | Valeur ajoutée au reste à chaque passage de décharge | Diviseur d'extraction | Unité du total interne |
| --- | --- | ---: | --- |
| `0x0800B57C`, énergie | `(V × I) / 1000`, tronqué, soit une puissance en mW | 1 800 000 | 0,5 Wh |
| `0x0800B490`, quantité de charge | `I` | 3 600 | 1 mAh |

Une unité de mAh correspond à 3 600 mA⋅s. Un demi-Wh correspond à 1 800 000 mW⋅s. Cette lecture dimensionnelle rend cohérents le calcul interne et la conversion des métadonnées. Le temps est implicite dans le nombre d'appels. La cadence réellement tenue par le planificateur et les échelles électriques sur carte restent à mesurer.

Chaque routine possède un total sur 32 bits, un reste et un compteur des nouvelles unités entières depuis le dernier marquage de mise à jour. La comparaison du reste avec son diviseur est strictement supérieure, tout comme celle du compteur avec son seuil. Le chemin de calcul en régime courant se résume à ce pseudo-C pour les mesures dans leur domaine nominal.

```c
void ajouter_echantillon(Cumul *c, uint32_t echantillon,
                         uint32_t diviseur, uint32_t seuil)
{
    c->reste += echantillon;
    if (c->reste > diviseur) {
        uint32_t increment = c->reste / diviseur;
        c->reste %= diviseur;
        c->total += increment;
        c->depuis_save += increment;
        if (c->depuis_save > seuil) {
            c->depuis_save %= seuil;
            marquer_donnee_actualisee();
        }
    }
}
```

Le seuil de marquage du cumul énergétique vaut 40 unités internes, soit 20 Wh dans cette convention. Celui du cumul de charge vaut 1 000 mAh. Si le reste tombe exactement sur le diviseur, l'extraction d'une nouvelle unité attend un passage admissible ultérieur. Les deux fonctions disposent aussi d'un chemin initial de reconstitution du total depuis une référence commune lorsque le total existant est encore faible. Le banc compare les deux cas avec cette référence synthétique. Le sens physique exact de cette référence demeure ouvert.

## Projection dans les métadonnées

| Octets du groupe | Calcul | Interprétation à cadence nominale |
| --- | --- | --- |
| 0–2 | Division du total énergétique par deux, arrondie vers le haut en cas de moitié, puis conservation de 24 bits. | Énergie cumulée en Wh |
| 3–4 | Division du total de quantité de charge par 1 000, avec arrondi au plus proche et demi-entier vers le haut, puis conservation de 16 bits. | Quantité cumulée en Ah |

Les deux entiers partent poids fort d'abord. La transformation est réalisée par le fragment `0x08015810–0x08015876` du producteur des mesures.

Par exemple, dans une simulation d'une décharge de 2 A sous 50 V pour 3 600 passages de 1 s, le cumul énergétique contient 199 unités internes et son reste représente une unité interne supplémentaire. Le cumul de charge contient 1 999 mAh et un reste de 3 600 mA⋅s. Les deux champs projetés donnent respectivement 100 Wh et 2 Ah, soit les cinq octets `00 00 64 00 02`. Ce résultat illustre l'effet combiné de l'extraction à seuil strict et de l'arrondi final.

## Vérification hors matériel

Le banc utilise les instructions Thumb des deux accumulateurs et du fragment de projection dans Unicorn. Les **2 291 états indépendants** couvrent les courants de charge, de faible magnitude et de décharge, les restes proches des diviseurs, les seuils de marquage et le rappel initial. Les **3 610 passages successifs** comprennent une heure nominale de décharge constante puis dix passages de courant positif. Chaque comparaison contrôle les deux accumulateurs et les 5 120 octets de RAM de test, y compris les champs voisins et le mot de marquage. Les **1 132 projections** comparent les cinq octets produits et la préservation des octets contigus. Cela représente **12 934** exécutions Thumb comparées, sans périphérique raccordé. [Vérificateur](verifier_consommation_cumulee_bms.py)

```powershell
python analyse-mcu/verifier_consommation_cumulee_bms.py
```
