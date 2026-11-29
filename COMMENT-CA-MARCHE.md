# Comment marche la Xiaomi Electric Scooter 5 Pro ?

La batterie fournit l’électricité, le moteur fait tourner la roue et de petites cartes électroniques se partagent le travail. L’une surveille la batterie, une autre commande le moteur et une troisième s’occupe de l’écran et du Bluetooth.

## Quand tu accélères

La gâchette envoie une demande au contrôleur du moteur. Ce contrôleur dose le courant que la batterie envoie au moteur. Il suit aussi la vitesse et adapte son action selon le mode de conduite. C’est ce qui permet à la trottinette de démarrer et d’accélérer progressivement.

## Quand tu ralentis ou freines

Le frein mécanique ralentit la roue par frottement. Le moteur peut aussi aider à ralentir la trottinette. Dans ce cas, la roue entraîne le moteur, qui agit comme une petite génératrice. Une partie de l’énergie du mouvement peut alors retourner à la batterie. C’est le **freinage régénératif**.

## Comment la batterie est surveillée

La batterie contient plusieurs cellules. Sa carte de gestion, appelée **BMS**, surveille notamment leurs tensions, la température et le courant. Elle se sert de ces mesures pour estimer la charge restante et signaler des anomalies. La jauge que tu vois à l’écran correspond à cette estimation.

## Ce que fait le Bluetooth

La carte de l’écran reçoit les informations de la batterie et du moteur par des liaisons internes. Elle affiche des informations comme la vitesse, le niveau de charge ou un code d’erreur. Avec le Bluetooth, elle transmet aussi des données à l’application Xiaomi Home, qui peut lire l’état de la trottinette et lui envoyer certains réglages.

*Pour aller plus loin dans le dépôt.* [Gestion de la batterie](analyse-mcu/image-principale.md) · [Mesures du moteur](analyse-mcu/telemetrie-moteur.md) · [Écran et échanges Bluetooth](analyse-ble/telemetrie-sortante.md)
