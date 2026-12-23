# Capacité restante calculée et exposée par le BMS

L’image BMS `DEPRD5C` du paquet `0007` calcule un mot de capacité restante à partir de la capacité de référence et du niveau de charge arrondi. Le second demi-mot de son bloc de mesures de 13 octets porte une version divisée par dix. Ce mot est relayé au BLE, qui multiplie par dix et l’expose sous le nom `batSoc`. L’usage de la même valeur dans le calcul d’un ratio en mAh par distance établit l’unité utilisée côté BLE. [Pseudo-C](capacite_publiee_bms.c) · [Désassemblage REA](preuves-rea-capacite-publiee-bms.json) · [Propriété et unité côté BLE](../analyse-ble/capacite-restante.md#pourquoi-lunité-correspond-aux-mah)

## Référence, état de charge et capacité restante

Dans `0x080090D8`, l’instruction à `0x080090E2` fixe la constante 9 772. Le fragment `0x080093C2–0x080093D8` multiplie cette constante par le coefficient non signé lu à `0x200012A9`. L’auxiliaire `0x08018266` divise par 1 000 et arrondit à l’entier le plus proche, vers le haut en cas d’égalité. `0x08013034` conserve le résultat aux adresses `0x20000FDB` et `0x200013BD`. Il recalcule également le restant en divisant d’abord la référence par 100, puis en multipliant le quotient entier par l’octet de niveau courant.

Ce coefficient est relu à `0x20001354` via `0x0800ADA8` dans plusieurs états de `0x080090D8`. Sur le chemin d’initialisation qui choisit la valeur de repli, le code à `0x080090A8` utilise 1 000. L’initialisation `0x080071D8` écrit par ailleurs une référence fixe de 10 000 à `0x20000FD7`. Ces deux références sont des champs distincts. La valeur de 9 772 peut être corrigée par le coefficient, alors que le chemin de métadonnées relevé divise la référence fixe par dix.

La même constante 9 772 normalise aussi le total net produit par l’intégrateur `0x08008618`. Le code ajoute dix fois l’échantillon à son reste puis en extrait les unités par division par 3 600 000. Avec un pas de 10 ms et un courant exprimé en mA, ce diviseur donne des mAh, puisqu’une heure vaut 3 600 000 ms. La programmation de la cadence et la normalisation renforcent cette lecture. L’étalonnage du courant reste à confirmer sur une carte. [Intégration du courant et cadence](revue-fonctions-principales.md#intégration-du-courant-et-publication)

| Adresse RAM | Valeur observée |
| --- | --- |
| `0x200013AB` | Estimation du niveau de charge en centièmes, gardée en interne. |
| `0x20000FD3` | Niveau de charge entier. `0x08012ED0` arrondit vers le haut lorsque le reste de la division par 100 dépasse strictement 50. |
| `0x20000FD7` | Référence fixe initialisée à 10 000. |
| `0x20000FDB` | Référence dépendant du coefficient, `arrondi(9 772 × coefficient / 1 000)`. |
| `0x20000FDF` | Estimation restante, `niveau entier × plancher(référence / 100)`. |

Par exemple, une référence de 9 772 et un niveau de 53 donnent 5 141 en RAM. Après transport du quotient 514 et remise à l’échelle par le BLE, `batSoc` vaut **5 140**. La quantification a lieu d’abord au niveau de charge entier, puis dans le passage du restant à un demi-mot transmis. [Publication de l’estimation de charge](publication-charge-bms.md)

## Les représentations série et leur rapport avec le BLE

La décompression Thumb à `0x0800352A` restaure deux tables de descripteurs de mesures en RAM. Les entrées ci-dessous ont été relues dans ces tables en exécutant les fonctions de recherche de l’image dans Unicorn. Les identifiants servent ici à relier producteurs et consommateurs observés.

| Groupe interne | Descripteur RAM | Source et taille | Rapport avec la capacité |
| --- | --- | --- | --- |
| `0x94` | `0x200003C4` | `0x20000FD3`, 20 octets | Contient la référence et le restant à `+8` et `+12`, sur 32 bits little-endian. |
| `0x45` | `0x2000083C` | `0x20001077`, 13 octets | Contient les cycles à `+0`, le restant divisé par dix à `+2` et la référence corrigée divisée par dix à `+4`. Les trois demi-mots suivants portent [deux durées horaires et la référence 54 600](age-batterie-bms.md). Les six demi-mots sont en ordre poids fort d’abord. Le dernier octet à `+12` contient [l’estimation de santé `batSOH`](sante-batterie-bms.md). |
| `0x60` | `0x200008C8` | `0x20001084`, 10 octets | Deux cumuls de décharge, un compteur d’événements, un octet dérivé et le demi-mot de capacité de référence. |
| `0x61` | `0x200008DC` | `0x200000F0`, 8 octets | Les six premiers octets décomposent une durée pondérée sous condition thermique. Le dernier demi-mot donne une durée de charge sous condition thermique, en secondes nominales, plafonnée à 65 000. |

`0x0801537C` compose les trois derniers groupes. Le moteur lit le second demi-mot de `0x45` et le transmet au BLE. La multiplication par dix du BLE reconstitue la valeur dans la limite de la troncature du BMS. Le premier octet de niveau du bloc périodique reste la source de `electricity`, tandis que `batCurrent` provient d’une moyenne des dix dernières mesures de courant et `remainMileage` d’une distance estimée. Les deux derniers groupes appartiennent au chemin des métadonnées hexadécimales. [Courant publié](courant-publie-bms.md) · [Télémétrie du MCU moteur](telemetrie-moteur.md) · [Télémétrie sortante du BLE](../analyse-ble/telemetrie-sortante.md)

## Durée de charge sous condition thermique

Le mot `0x20000F85` compte les passages de `0x08007FD4` pendant lesquels le BMS reconnaît un état de charge, classe le courant comme positif et relève une température dans l’une des deux plages ci-dessous. Le seuil de la classe positive est 100 dans l’échelle de courant employée par `0x08007A38`. La première plage porte sur le maximum et la seconde sur le minimum du résumé thermique publié à `0x20000FC7`.

| Mesure signée | Valeurs admises, bornes incluses |
| --- | --- |
| Maximum | 45 à 99 |
| Minimum | −29 à 1 |

Une seule des deux plages suffit si l’état de charge et la classe de courant sont remplis. Le compteur peut donc rester stable pendant une charge. Lors d’un appel admissible, le code avance aussi un compteur secondaire. Après un dépassement strict de 600, il conserve le reste modulo 600 et marque les données à sauvegarder. Le démarrage recharge la valeur cumulée depuis un enregistrement accepté par `0x0800F00C`, dont la copie à `0x0800F1DA` alimente ce même mot.

Le rappel `0x080149B4` se réarme tous les dix ticks de 1 ms et appelle `0x08014444` à la phase 3 sur dix. Ce dernier prépare les mesures dans `0x0801537C` avant de mettre à jour le compteur dans `0x08007FD4`. La période nominale d’un incrément est donc **100 ms**. Lors de la préparation du groupe `0x61`, `0x08015902–0x08015938` plafonne le mot à 650 000, le divise par dix avec troncature et écrit le résultat aux octets 6–7, poids fort d’abord. La valeur de lecture est bornée à **65 000 secondes** (18 h 03 min 20 s). Dans le BLE 5 Pro, elle se trouve dans les quatre derniers caractères de la propriété texte `4/8`, à lire en hexadécimal. [Cadence des tâches BMS](image-principale.md#démarrage-et-tâches) · [Relevés REA](preuves-rea-duree-conditionnee-bms.json)

Les vérifications isolées en émulation ont confronté **4 032 combinaisons** de compteurs, de températures et d’états synthétiques aux écritures Thumb, y compris les seuils et les rebouclages. Une seconde vérification couvre **30 492 combinaisons**, avec des températures juste en dessous et au-dessus des seuils, le rebouclage 32 bits et le marqueur de sauvegarde. Les **32 projections** du groupe comparent aussi le plafonnement et la préservation des octets voisins. La durée dépend de la cadence nominale du rappel, dont la régularité sur carte reste à mesurer.

## Durée pondérée et six premiers octets

`0x08008080` entretient le mot `0x20000F8F`. Il relit le même résumé thermique que le compteur de charge, avec deux classes de courant différentes. `0x08017588` produit la classe 1 pour un courant négatif de magnitude au moins égale au seuil de 100 et la classe 2 lorsque la magnitude est inférieure à ce seuil. La valeur signée extrême est un cas particulier déjà vérifié dans le classificateur. [Classement du courant](revue-fonctions-principales.md#des-lectures-individuelles-au-contrôle-de-démarrage)

| Classe | Maximum thermique admis | Minimum thermique admis |
| --- | --- | --- |
| Courant négatif | 65 à 99 | −29 à −20 |
| Courant de faible magnitude | 60 à 99 | −29 à −20 |

Une seule plage thermique doit correspondre. En état BMS 0, chaque passage admissible ajoute une unité. Le rappel `0x080148E4` se réarme à 100 ticks et appelle `0x08014530` une fois lors de sa rotation sur dix phases. C’est une cadence nominale de **1 s**. En état BMS 1, le code ajoute **720 unités** chaque sixième passage admissible, selon un compteur distinct. Le cumul peut donc avancer selon une pondération qui dépend de l’état du BMS. Le calcul borne le total à `0x0FFFFFFF` et le démarrage peut le recharger depuis l’enregistrement qui contient aussi le compteur de charge. [Relevé de la cadence et de la conversion](preuves-rea-duree-conditionnee-bms.json)

`0x08013BAC` décompose le total en six octets non signés dans l’ordre **années de 360 jours, mois de 30 jours, jours, heures, minutes, secondes**. Les mois et jours utilisent des restes sur des durées fixes, sans calendrier. `0x080158DC–0x08015900` recopie les six octets au début de la métadonnée `0x61`. Ils occupent les douze premiers caractères de la réponse BLE `4/8`, à convertir par paires hexadécimales en valeurs binaires. L’émulation a vérifié la décomposition et les mises à jour du total pour **2 592 combinaisons** synthétiques, puis la conversion seule sur **4 117 valeurs**, avec comparaison des deux octets voisins.

## Cumuls de décharge et les dix octets de métadonnées

`0x08015810–0x080158DA` construit le groupe `0x60`, lu par la propriété BLE texte `4/7`. Les valeurs de plusieurs octets sont écrites poids fort d’abord.

| Octets | Calcul avant copie |
| --- | --- |
| 0–2 | `0x0800B57C` cumule l’énergie en décharge en demi-Wh à cadence nominale. Le producteur des métadonnées divise ce cumul par deux, arrondit vers le haut s’il est impair et conserve 24 bits en Wh. |
| 3–4 | `0x0800B490` cumule la quantité en décharge en mAh à cadence nominale. Le producteur des métadonnées divise le cumul par 1 000, ajoute un si le reste atteint 500, puis conserve 16 bits en Ah. |
| 5–6 | Copie des 16 bits du compteur historique des épisodes de sous-tension de cellule détectés par le moniteur du BMS. [Producteur et chemin de conservation](compteur-evenements-bms.md) |
| 7 | Le BMS borne le mot `0x20000F81` entre 120 et 10 000, conserve l’octet bas et divise cet octet par 40. Le mot vient d’un [indice de baisse de la somme des tensions des cellules](variation-tension-bms.md). |
| 8–9 | Quotient entier par dix de la référence fixe en `0x20000FD7`, soit 1 000 pour la référence de 10 000 mAh. |

Les deux premiers champs ont des équivalents dans la télémétrie du 5 Plus. Les unités Wh et Ah sont établies à partir des diviseurs et de la cadence nominale. Leur précision physique reste à mesurer sur batterie. Deux comparaisons Thumb sur données synthétiques ont vérifié **504** et **4 228** projections, dont les seuils d’arrondi et de plafonnement, les troncatures et les octets voisins. [Intégration des cumuls](consommation-cumulee-bms.md) · [Raccord avec le BLE du 5 Plus](comparaison-serie-5.md#batterie-et-format-des-mesures) · [Désassemblage](preuves-rea-duree-conditionnee-bms.json)

## Comparaisons

Le banc confirme quatre descripteurs d’origine et compare 78 819 cas C/Thumb. Les 65 536 coefficients 16 bits couvrent la multiplication, l’arrondi, la mise à jour des deux capacités et le miroir de la référence. Les 4 196 projections de la plage `0x080156DA–0x08015726` vérifient les six octets produits et la préservation des sept octets suivants. Les 9 087 cas restants comparent l’indice de santé et les transitions du compteur de référence. Les entrées sont synthétiques. [Vérificateur](verifier_capacite_publiee_bms.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/capacite_publiee_bms.c -o "$env:TEMP/pro5-bms-capacite-publiee.dll"
python analyse-mcu/verifier_capacite_publiee_bms.py "$env:TEMP/pro5-bms-capacite-publiee.dll"
```
