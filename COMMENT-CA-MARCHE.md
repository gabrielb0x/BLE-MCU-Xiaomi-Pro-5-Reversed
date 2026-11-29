# Comment marche la Xiaomi Electric Scooter 5 Pro ?

Trois cartes électroniques se partagent le travail. Chacune exécute son propre **firmware**, le programme qui tourne dans sa puce.

| Carte | Son rôle |
| --- | --- |
| **BMS** | Gère la batterie. Surveille les tensions des cellules, le courant et les températures, puis estime la charge restante. |
| **Contrôleur moteur** | Ajuste le courant qui passe dans le moteur et mesure la vitesse de rotation. Il relaie aussi les mesures de la batterie. |
| **Carte BLE et écran** | Reçoit les mesures, actualise l’afficheur, calcule les statistiques de trajet et communique avec le téléphone. **BLE** signifie Bluetooth basse consommation. |

## Comment les mesures circulent

```text
BMS ── mesures batterie ──▶ Contrôleur moteur
                                    │
                  mesures moteur et batterie
                                    ▼
                              Carte BLE ──▶ Écran
                                    └─────▶ Téléphone (Bluetooth)
```

Entre les cartes, les mesures circulent sur des liaisons série filaires appelées **UART**. Les valeurs sont regroupées dans des messages. Par exemple, le contrôleur moteur filtre sa mesure de vitesse pour atténuer les variations brusques de lecture, puis l’envoie en dixièmes de km/h. La valeur brute `183` représente donc **18,3 km/h**. [Mesures du contrôleur moteur](analyse-mcu/telemetrie-moteur.md)

## Comment le moteur ajuste sa puissance

Quand tu appuies sur la gâchette, tu demandes au contrôleur de faire avancer la trottinette. Il tient compte du mode de conduite et de la vitesse mesurée pour ajuster la commande du moteur. Il répète ce calcul pendant que tu roules. C’est une **boucle de régulation**. [Traitement côté moteur](analyse-mcu/image-secondaire.md#démarrage-et-traitement-périodique)

Au freinage, le frein mécanique ralentit la roue par frottement. Le moteur peut aussi freiner en agissant comme une génératrice. La roue l’entraîne et une partie de l’énergie du mouvement peut retourner à la batterie. C’est la **récupération d’énergie**.

## Comment sont calculés la jauge et le trajet

Le **BMS** suit la quantité d’électricité qui entre et sort au fil du temps. Il surveille aussi séparément les tensions des cellules. Par exemple, le logiciel conserve la plus basse et la plus haute pour repérer une cellule en dehors de la plage attendue. [Mesures et estimation de la batterie](analyse-mcu/revue-fonctions-principales.md)

La **carte BLE** utilise la vitesse reçue pour l’écran et échantillonne cette mesure pendant le trajet. Elle additionne les petites distances estimées à partir de la vitesse et du temps pour calculer la distance parcourue. L’application Xiaomi Home reçoit notamment des données de batterie et de trajet. Elle peut aussi envoyer certains réglages à la carte BLE, qui les relaie au contrôleur concerné. [Calcul du trajet](analyse-ble/trajet.md) · [Écran et échanges Bluetooth](analyse-ble/telemetrie-sortante.md)
