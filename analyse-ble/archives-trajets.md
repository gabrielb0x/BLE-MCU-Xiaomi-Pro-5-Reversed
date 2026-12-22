# Archives des trajets et passage en charge

L’AppPatch BLE `2.7.0_0015` conserve le cumul de distance, dix fiches de trajet et dix ratios associés. Ce lot décrit la sauvegarde et la relecture, le ratio initial et les rappels de fin de trajet suivis par l’écran en charge. Le stockage et les journaux ROM sont des appels observés dans les essais. [Intégration du trajet](trajet.md) · [Relevés REA](preuves-rea-archives-trajets.json)

## Formats et appels de stockage

| Famille | Écriture | Lecture | Contenu observé |
| --- | --- | --- | --- |
| Fiche de trajet | `0x008188F4` | `0x00818936` | 12 octets et six demi-mots en little-endian. Durée, kilomètres, dixièmes de km, vitesse, maximum et un dernier demi-mot issu de la moitié haute de l’argument des dixièmes. Les appelants de la rotation transmettent des demi-mots élargis à zéro. |
| Cumul | `0x00818994` et `0x00818A20` | `0x00818970` | 12 octets. Après deux octets nuls viennent les centaines de km, les km, les dixièmes et le nombre de trajets. Les deux derniers octets sont nuls dans les demandes observées. |
| Ratio | `0x00818A94` | `0x00818AC2` | Quatre octets par fiche, avec élargissement à zéro du demi-mot écrit. La routine d’initialisation exploite ce demi-mot bas. |

Chaque rappel concerné renvoie 0 si l’API ROM renvoie 0 et 1 pour tout autre statut. La lecture d’une fiche appelle la conversion `0x0081887A` dans les deux cas. La conversion lit donc le tampon en RAM tel qu’il est après l’appel. Les essais reproduisent aussi une lecture simulée en échec qui laisse entièrement l’ancienne fiche ou n’en remplace qu’une partie. La possibilité d’une lecture partielle sur la ROM réelle reste ouverte.

`0x00818994` additionne le trajet au cumul lu en RAM et propage les retenues des dixièmes vers les kilomètres, puis vers les centaines. Le nombre de fiches atteint au plus dix. `0x00818A20` prépare un cumul à nombre de fiches nul et tronque le champ des kilomètres à 16 bits immédiatement après la première retenue si celle-ci se produit. Les deux chemins journalisent le nombre de dixièmes de l’instantané de trajet après la demande d’écriture.

## Reprise des données de trajet et rotation

`0x008190BC` commence par le cumul puis lit, pour chacun des dix indices, la fiche et son ratio. Il effectue **21 appels de lecture** dans cet ordre. Il laisse chacune des dix conversions produire sa ligne de vue RAM en s’appuyant sur le tampon qui lui a été livré. Ensuite, il initialise le ratio et le numéro du prochain enregistrement. Le numéro vaut le compteur relu lorsqu’il est inférieur à dix et 9 dans les autres cas. Le cumul affichable additionne les composantes de l’instantané actuel et celles du cumul relu.

`0x008177B8` recopie les dix ratios en ordre d’archive et appelle `0x00817752` pour trier une copie en ordre croissant. Le calcul saute les positions extrêmes du tableau trié, additionne les huit autres positions **sur 16 bits**, puis divise par le nombre de valeurs non nulles dans cette tranche. Un quotient nul, y compris le cas où la division native donne zéro pour zéro élément dans l’émulateur, choisit le repli **160**. La même valeur initialise trois champs RAM. Le calcul de trajet associe ce ratio à l’unité mAh/km. [Raccord des deux calculs](projection-trajet.md#ratio-de-consommation-mémorisé)

Lorsque le compteur d’archive atteint dix, `0x0081906C` fixe le prochain emplacement à 9. Il lit les entrées 1 à 9 dans le tampon existant et demande leur sauvegarde dans les emplacements 0 à 8. Pour chaque entrée, la fiche précède son ratio. Les données lues en RAM servent de source pendant toute la rotation. Le rappel continue sa boucle après un échec de sauvegarde simulé.

## Passage de l’écran en charge

Dans la branche de sélection normale de l’écran, `0x0081404E` appelle `0x008137CC` quand l’état reçu signale la charge. Au premier passage, le service demande la clôture du trajet. Au cinquième, en comptant celui qui a demandé la clôture, il demande la reprise du cumul et avance déjà le compteur de la phase suivante. Au neuvième, il demande la relecture des archives. Les appels passent par le répartiteur d’historique et chaque demande est suivie d’un journal. Le chemin normal hors charge remet les six octets de suivi à zéro via `0x008137BA`. Le nombre de passages décrit la logique du service, avec des branches de sélection d’écran susceptibles de suspendre son appel.

Le répartiteur `0x00817DA4` appelle le rappel de clôture, puis, lors de la reprise, recalcule le cumul avant de nettoyer les champs transitoires. La demande de relecture remet un indicateur à zéro puis appelle `0x008193C6`. Ce rappel examine l’état de marche et l’indicateur avant de déposer un événement interne en file. `0x008106F2` remet cet événement à `0x008190BC`. Les neuf passages déterminent la demande. Le traitement de la file détermine le moment de la lecture.

Deux fonctions préparent aussi les 21 emplacements de l’afficheur. `0x00813846` active tous les emplacements, aucun, le groupe 12 à 20 ou le groupe 0 à 10. L’emplacement 11 reste réservé au choix global dans ce sélecteur. `0x008138A0` programme un emplacement valide en remettant à zéro sa phase et son nombre de cycles écoulés. Le motif de segments déjà présent est conservé. [Rendu des segments](telemetrie-sortante.md#afficheur-et-possibilités-confirmées)

## Validation

Les **9 888 comparaisons** portent sur quinze entrées Thumb. Les dix opérations d’archive ont 384 cas par entrée et le tri en a 640. La remise à zéro de la séquence de charge a 2 048 cas et sa progression 2 336. Le sélecteur de groupe et la programmation d’emplacement ont 224 et 800 cas. Les comparaisons contrôlent les retours utiles, les octets des structures, les écritures demandées et les observations au moment des rappels. Les lectures, écritures et journaux ROM ont des substituts en mémoire. Ces essais établissent les effets de l’AppPatch en RAM et les demandes faites à la ROM. [Pseudo-C des archives](pseudo-source-ble-archives.c) · [Pseudo-C de l’écran](pseudo-source-ble-telemetrie.c) · [Vérificateur](verifier_archives.py)

Sous Windows, le C peut se compiler puis se comparer depuis la racine avec Zig et le module Python Unicorn disponibles localement.

```powershell
zig cc -std=c11 -O2 -ffp-contract=off -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-archives.c analyse-ble/pseudo-source-ble-trajet.c analyse-ble/pseudo-source-ble-telemetrie.c -o "$env:TEMP/pro5-archives.dll"
python analyse-ble/verifier_archives.py "$env:TEMP/pro5-archives.dll"
```
