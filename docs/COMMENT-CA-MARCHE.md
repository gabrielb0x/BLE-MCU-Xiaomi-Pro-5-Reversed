# Comment marche la Xiaomi Electric Scooter 5 Pro ?

La batterie fournit l’énergie. Le contrôleur moteur l’utilise pour faire tourner la roue et envoie ses mesures à la carte qui gère l’écran et le Bluetooth. Ces éléments ont chacun un **firmware**, le programme qui tourne dans leur puce. Voici comment ils coopèrent, d’après les firmwares BLE `2.7.0_0015` et MCU `0007` étudiés dans ce dépôt.

| Carte | Ce qu’elle fait |
| --- | --- |
| **BMS** (*Battery Management System*, ou gestion de la batterie) | Surveille les groupes de cellules, le courant et les températures. Estime la charge restante et signale les anomalies. |
| **Contrôleur moteur** | Ajuste l’action du moteur, mesure sa rotation et relaie des informations de la batterie. |
| **Carte BLE** (*Bluetooth Low Energy*, ou Bluetooth basse consommation) | Pilote l’écran, calcule des statistiques de trajet et communique avec Xiaomi Home. |

## Au démarrage

Le contrôleur moteur prépare sa **RAM**, la mémoire de travail qui contient les mesures et les états en cours. Il y place les valeurs initiales, remet certaines zones à zéro et configure les deux liaisons série qui lui servent à échanger avec la batterie et la carte BLE. Il lance aussi un minuteur interne. Celui-ci déclenche régulièrement des traitements comme le filtrage des mesures, la supervision et la gestion des échanges entre cartes.

De son côté, le logiciel de la batterie vérifie notamment que les mesures sont disponibles et que les valeurs minimales et maximales des cellules et des températures sont dans les plages attendues. Ces vérifications font partie de la préparation du système. [Démarrage du contrôleur moteur](../analyse-mcu/image-secondaire.md#démarrage-et-traitement-périodique) · [Contrôles au démarrage du BMS](../analyse-mcu/revue-fonctions-principales.md#des-lectures-individuelles-au-contrôle-de-démarrage)

## Quand tu accélères ou freines

La gâchette représente ta demande d’accélération. Le contrôleur moteur adapte sa commande en fonction du mode de conduite et de la vitesse mesurée. Des capteurs suivent la position du **rotor**, la partie du moteur qui tourne. Le logiciel observe le temps passé entre des positions successives pour suivre la rotation. Il filtre sa mesure de vitesse pour atténuer les variations d’une lecture à la suivante.

Le contrôleur réévalue sa commande pendant que tu roules. Une montée, par exemple, peut faire baisser la vitesse mesurée même si tu gardes la gâchette au même endroit. Le calcul suivant tient alors compte de cette nouvelle mesure. C’est le principe d’une **boucle de régulation**. Le contrôleur surveille aussi plusieurs températures. Un **convertisseur analogique-numérique**, ou ADC, transforme le signal électrique des capteurs en nombres que le programme peut filtrer et convertir en degrés. [Régulation moteur](../analyse-mcu/image-secondaire.md#profil-de-vitesse-et-antipatinage) · [Conversion des mesures de température](../analyse-mcu/telemetrie-moteur.md#acquisition-et-conversion-des-trois-voies-thermiques-locales)

Quand tu freines, le frein mécanique ralentit la roue par frottement. Le moteur peut aussi produire un effort qui s’oppose à la rotation. Dans ce cas, la roue entraîne le moteur, qui agit comme une génératrice. Une partie de l’énergie du mouvement peut retourner à la batterie. C’est le **freinage régénératif**. [États et réglages de freinage](../analyse-ble/telemetrie-sortante.md#origine-et-conversion-des-mesures)

## Comment la batterie estime sa charge

Le BMS suit **treize mesures de tension** correspondant aux groupes de cellules. Il en calcule notamment la moyenne, la plus basse et la plus haute. La valeur la plus faible reste utile même quand la moyenne est normale. Elle permet de repérer un groupe dont la tension s’écarte des autres ou sort de la plage attendue.

Le BMS mesure aussi le courant et en additionne les effets au fil du temps. À titre d’exemple, un courant constant de **2 ampères pendant 30 minutes** correspond à **1 ampère-heure** entré ou sorti selon son sens. C’est le principe de l’**intégration du courant**. Le firmware étudié utilise aussi les tensions et la température pour corriger certaines estimations, puis lisse des résultats pour limiter les variations brusques entre deux publications. [Mesures de cellule et intégration du courant](../analyse-mcu/revue-fonctions-principales.md) · [Correction et lissage de l’estimation](../analyse-mcu/estimation-bms.md)

Le contrôleur moteur relaie le niveau de batterie vers la carte BLE. Si la mesure de la batterie devient trop ancienne, il peut envoyer une estimation calculée à partir de sa propre mesure électrique. [Estimation de secours](../analyse-mcu/telemetrie-moteur.md#estimation-locale-sans-mesure-récente)

### Ce que l’écran montre pendant la charge

La carte BLE regroupe le pourcentage en tranches pour choisir les barres de la jauge. Pendant la charge, elle utilise une animation avec des paliers à 20, 40, 60, 80 et 100 %. Le logiciel fait défiler des motifs pour animer les barres et conserve un motif fixe dans la classe la plus élevée. Les mesures électriques restent prises en charge côté batterie. [Jauge et animation de charge](../analyse-ble/telemetrie-sortante.md#afficheur-et-possibilités-confirmées)

## Comment les mesures arrivent à l’écran et au téléphone

```text
BMS ── mesures batterie ──▶ Contrôleur moteur
                                    │
                  mesures moteur et batterie
                                    ▼
                              Carte BLE ──▶ Écran
                                    └─────▶ Téléphone (Bluetooth)
```

Entre les cartes, les données circulent sur des liaisons série filaires **UART**. Les octets sont envoyés les uns après les autres et regroupés en messages. Le contrôleur moteur transmet un groupe avec ses propres résultats, comme la vitesse et l’état du moteur, et un autre qui reprend des informations de la batterie. Par exemple, la vitesse est transportée en dixièmes de km/h. Le nombre `183` dans le message représente **18,3 km/h**. [Messages émis par le contrôleur](../analyse-mcu/telemetrie-moteur.md)

La carte BLE conserve les dernières valeurs dans un **cache**, une zone de mémoire prévue pour les retrouver rapidement. Xiaomi Home peut y lire des propriétés comme la tension de la batterie ou la distance du trajet. L’application peut aussi s’abonner à certaines valeurs. La carte envoie alors une **notification Bluetooth**, par exemple lorsque la valeur change, sans attendre une nouvelle demande de lecture. Dans l’autre sens, l’application peut envoyer certains réglages pris en charge, que la carte BLE relaie au contrôleur lorsque le réglage le concerne. [Traitement des mesures et conditions d’envoi](../analyse-ble/telemetrie-sortante.md#de-la-mesure-au-téléphone)

## Comment la trottinette calcule un trajet

La carte BLE prélève régulièrement des valeurs de vitesse quand le trajet est actif. Elle estime la distance parcourue entre les mesures et additionne ces petites distances. À titre d’exemple, **18 km/h** correspondent à **5 mètres par seconde**. Cinq secondes à cette vitesse donnent environ **25 mètres**. Dans le firmware, les mesures acceptées sont traitées par groupes de cinq.

Le logiciel calcule également une vitesse à partir de la distance et du temps. Cette valeur de trajet peut différer de la vitesse instantanée affichée au guidon. L’historique conserve jusqu’à dix résumés, avec notamment la durée, la distance et des statistiques de vitesse. L’autonomie restante est aussi une estimation logicielle dépendant du niveau de batterie. [Calcul du trajet](../analyse-ble/trajet.md) · [Historique et données envoyées à l’application](../analyse-ble/telemetrie-sortante.md#historique-des-trajets)

## D’où vient un code d’erreur

Le moteur et la batterie produisent des états de diagnostic, auxquels s’ajoutent ceux de la carte BLE. Par exemple, le moteur surveille certaines mesures de température, et la carte BLE surveille aussi si elle reçoit encore les messages filaires. Quand le logiciel doit présenter un défaut, il choisit le code à retenir selon un ordre de priorité. Le même code alimente le tableau de bord et la propriété `fault` que l’application peut lire. [Du diagnostic au code affiché](../analyse-ble/diagnostics.md)
