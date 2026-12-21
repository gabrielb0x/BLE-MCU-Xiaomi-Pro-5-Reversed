# Lissage du courant publié par le BMS

Sur la Xiaomi Electric Scooter 5 Pro, le BMS `DEPRD5C` du paquet `0007` calcule, pour la télémétrie de batterie, une moyenne glissante de dix échantillons de courant signé. Le même demi-mot de mesure alimente aussi l’intégrateur par un chemin distinct. [Relevés REA](preuves-rea-courant-publie-bms.json)

## Origine et mise à l’échelle

Le relevé de mesure à `0x080042F4` alimente le demi-mot en RAM `0x2000162F`. Deux consommateurs prennent cette valeur comme entier signé.

| Consommateur | Traitement |
| --- | --- |
| `0x0800ABEC`, passage à `0x0800ACA8` | Met cette mesure à l’échelle en la multipliant par dix pour le chemin d’intégration du courant. |
| `0x0801537C`, passage à `0x080153DA` | Multiplie également la mesure signée par dix puis appelle le filtre `0x08006D48`. |

La seconde chaîne lit directement le demi-mot d’origine. Ce filtre de télémétrie tient donc une fenêtre d’échantillons propre, distincte du mot utilisé par l’intégrateur. [Acquisition et intégration des mesures](revue-fonctions-principales.md#intégration-du-courant-et-publication)

## Moyenne glissante sur dix passages

Le filtre `0x08006D48` conserve un tampon de dix mots signés à `0x20000F3C`, le nombre d’échantillons disponibles à `0x2000007A` et l’indice circulaire à `0x2000007B`. Les deux octets de gestion sont initialisés à zéro dans les données RAM décompressées au démarrage. Le nombre d’échantillons augmente jusqu’à dix, puis l’indice circulaire avance de zéro à neuf pour remplacer successivement les valeurs les plus anciennes.

Le pseudo-C ci-dessous décrit les états obtenus depuis l’initialisation, pour les échantillons signés de 16 bits fournis par le producteur.

```c
int32_t filtrer_courant(int16_t mesure)
{
    int32_t valeur = 10 * (int32_t)mesure;
    if (nombre < 10) {
        echantillons[nombre] = valeur;
        nombre++;
    } else {
        echantillons[indice] = valeur;
        indice = (indice + 1) % 10;
    }

    int32_t somme = 0;
    for (unsigned i = 0; i < nombre; i++)
        somme += echantillons[i];
    return somme / nombre;
}
```

Le quotient signé tronque vers zéro. Le tampon commence à contribuer dès le premier échantillon, puis la fenêtre grandit à chaque passage. À partir du dixième, elle conserve toujours les dix valeurs les plus récentes. Dans le domaine de mesure signé sur 16 bits, la somme des dix valeurs mises à l’échelle tient dans un mot signé de 32 bits.

Dans le rappel `0x080149B4`, qui se réarme tous les dix ticks de 1 ms et tourne sur dix phases, la phase 3 appelle `0x08014444`, puis le producteur `0x0801537C` dans les états où celui-ci est exécuté. La cadence nominale du filtre est donc de **100 ms**. Une variation brusque après stabilisation nécessite dix nouveaux passages pour être entièrement reflétée, soit environ une seconde à cette cadence. Par exemple, après dix échantillons stables à 10 A, un passage à 0 A donne successivement 9, 8, 7 A jusqu’à zéro. Cette illustration suppose une mise à jour régulière et une conversion physique conforme à l’échelle de télémétrie.

## Projection vers le BLE

Le producteur `0x0801537C` divise la moyenne signée par dix avec troncature. Le signe est prélevé avant cette seconde division. Le résultat est présenté en signe et magnitude, avec le bit haut du demi-mot pour une moyenne négative. Une moyenne de −1 dans l’échelle interne produit ainsi une magnitude nulle avec le bit de signe posé. Les écritures à `0x0801554A–0x08015550` déposent le demi-mot en ordre poids fort d’abord dans le bloc périodique BMS. Le descripteur d’origine associe ce bloc aux neuf octets de mesures à `0x2000106E`.

Le MCU moteur conserve ce champ de courant et le restitue lors de la publication des mesures de batterie. Côté BLE, l’AppPatch convertit la magnitude en centièmes d’ampère, rétablit le signe et la conserve pour la propriété `batCurrent`. Le calcul de `batPower` utilise cette même magnitude filtrée. Le facteur de conversion permet de retrouver la convention logicielle de 10 mA par unité du demi-mot brut. La précision physique et l’étalonnage du capteur restent à mesurer sur carte. [Relais vérifié dans le moteur](relais-mesures-batterie-moteur.md) · [Conversion électrique de l’AppPatch](../analyse-ble/telemetrie-sortante.md#origine-et-conversion-des-mesures)

## Comparaison Thumb

Le vérificateur a confirmé les deux octets d’initialisation du filtre et le descripteur de la zone de publication à partir des données restaurées par les instructions Thumb. Il a ensuite comparé **4 267 mesures consécutives**, réparties en sept séquences synthétiques. Les essais exécutent les branches réelles du producteur, le filtre et les deux écritures de publication. Ils vérifient la moyenne signée, l’emplacement physique des échantillons, le rebouclage de l’indice circulaire, les octets contigus au filtre et le demi-mot publié. Les séquences contiennent des échelons, des petits signaux positifs et négatifs, une inversion du courant et 4 096 valeurs pseudo-aléatoires. [Vérificateur](verifier_courant_publie_bms.py)

```powershell
python analyse-mcu/verifier_courant_publie_bms.py
```
