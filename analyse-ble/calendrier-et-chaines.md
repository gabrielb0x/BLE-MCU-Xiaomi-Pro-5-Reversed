# Calendrier, horloge et chaînes de l’AppPatch BLE

Ce lot reconstruit la conversion utilisée par le calendrier de l’horloge et les routines de copie et de comparaison de chaînes. Les adresses appartiennent à l’AppPatch décompressé `2.7.0_0015`. [Relevés REA](preuves-rea-calendrier-chaines.json)

## Conversion du calendrier

`0x0082953E` reçoit neuf champs signés sur 32 bits dans l’ordre secondes, minutes, heures, jour du mois, mois indexé à partir de zéro, années depuis 1900, jour de semaine, jour d’année et heure d’été. Les trois derniers champs sont des sorties. La date est normalisée dans des variables locales. L’auxiliaire `0x00829500` additionne un champ à sa retenue, le divise par la base positive et remet le reste dans le champ. Il décompose ses arguments en demi-mots pour représenter les additions utilisées pendant la normalisation. Les bases usuelles du calendrier sont 60, 60, 24, 1 461 et 12.

La routine propage les retenues avant de parcourir la table des mois. Elle compte des cycles de quatre ans et déclare bissextile toute année divisible par quatre. Jusqu’en 2099, ce traitement donne le même résultat que le calendrier grégorien pour chacune des **47 482 dates** testées depuis le 1ᵉʳ janvier 1970. L’AppPatch accepte le 29 février 2100, puis ses horodatages portent un jour supplémentaire par rapport au calendrier grégorien.

En cas de succès, le résultat représente des secondes non signées depuis le début de 1970. Le calendrier est réécrit avec les champs normalisés, le dimanche numéroté zéro et le jour d’année numéroté à partir de zéro. Le champ d’heure d’été devient `-1`. En cas de dépassement numérique, la routine rend `0xFFFFFFFF` avec les neuf champs conservés. La valeur `0xFFFFFFFF` peut aussi être un horodatage valide au dernier instant représentable. Dans le calendrier de l’AppPatch, cet instant tombe le **6 février 2106 à 06:28:15**. Les champs sont alors normalisés et le marqueur d’heure d’été est réécrit. [Pseudo-C du calendrier](pseudo-source-ble-calendrier.c)

## Lecture et recalage RTC

`0x0081120E` lit le registre matériel `0x40000160`, lui ajoute les débordements mémorisés décalés de 24 bits, garde le mot bas et divise par 1 000. Il ajoute ensuite la base en secondes en RAM. La valeur est renvoyée par le registre de retour. Un argument de sortie non nul reçoit également la même valeur. `0x00810A1C` appelle cette routine sans pointeur de sortie et emploie directement le résultat dans le diagnostic `UTC`.

L’interruption `0x00811232` consulte le statut RTC dans la ROM. Pour la valeur 1, elle journalise un débordement, acquitte successivement les sélections 2 et 0 au même périphérique et incrémente le compteur RAM de débordements. Pour les autres valeurs testées, ce compteur est conservé. Le recalage `0x0081131C` ajuste uniquement la base en RAM par la différence entre l’instant cible et la valeur lue.

Le prologue à `0x00811268`, retrouvé entre le gestionnaire RTC et le recalage, passe une structure calendrier à `0x0082953E`. En l’absence d’argument, il part des littéraux `Oct 24 2024` et `14:35:25` de cette image, puis soustrait 28 800 secondes. Les deux chemins rejoignent la séquence d’initialisation RTC. Le pseudo-C reproduit le calcul de base. Le banc compare cette base, les neuf champs du calendrier et les appels de configuration simulés. L’appelant de cette entrée et l’horloge sur le matériel restent à confirmer. [Relevés et comparaisons](preuves-rea-calendrier-chaines.json)

## Copies et comparaison de chaînes

| Entrée | Effet vérifié |
| --- | --- |
| `0x00829390` | Recopie jusqu’au zéro inclus et retourne le début de la destination. Les essais couvrent les tampons disjoints, les quatre alignements et la conservation des octets après le zéro. |
| `0x008294A8` | Copie au plus le nombre d’octets demandé et retourne le début de la destination. Quand un zéro est rencontré avant la limite, la ROM complète le reste avec des zéros. Les longueurs nulles ou négatives laissent la destination intacte. Ce contrat est utilisé pour les noms longs de la publicité et dans une branche de construction d’objet texte. |
| `0x008293EC` | Compare jusqu’à la limite ou au premier zéro. Le signe donne l’ordre lexicographique d’octets non signés. Le chemin par mots alignés peut retourner `-1` ou `1` pour une différence. Lorsqu’un mot contient un zéro, le chemin soustrait des préfixes encodés en little-endian. Le premier écart sur le deuxième ou le troisième octet peut donc rendre la différence élémentaire multipliée par 256 ou 65 536. |

Les effets RAM sont comparés pour la copie simple et la copie bornée. Le retour signé exact est comparé pour la troisième fonction. [Pseudo-C des chaînes](pseudo-source-ble-chaines.c)

## Copies et remplissage de blocs binaires

Ces quatre entrées travaillent sur un nombre d’octets explicite. Des zéros dans le bloc restent des octets ordinaires. Les trois enveloppes publiques restaurent le pointeur de destination dans `r0` au retour.

| Entrée | Chemin suivi dans l’image | Comparaisons |
| --- | --- | ---: |
| `0x00829482` | Passe destination, source et longueur directement à la ROM `0x00059E9A`. Le banc utilise des régions disjointes. | 672 |
| `0x0082948A` | Appelle l’auxiliaire de déplacement à `0x0082A0D0`, puis restaure l’adresse initiale. | 1 520 |
| `0x0082A0D0` | Traite le déplacement de la fin vers le début quand la destination commence dans la source, destination égale comprise pour une longueur positive. Dans les autres cas, bifurque vers la copie ROM par `0x00834BD0`. À l’égalité entre l’écart des adresses et la longueur, les régions sont adjacentes et le chemin ROM est choisi. | 1 520 |
| `0x00829492` | Garde l’octet bas du motif, le répète quatre fois dans un mot et appelle `0x0005A020` avec, dans l’ordre, destination, longueur et mot répété. | 640 |

Le chemin local de déplacement aligne d’abord la fin de la destination sur quatre octets. Lorsque les deux fins sont alignées, il peut traiter des blocs de seize octets, puis les restes de huit, quatre, deux et un octet. Le pseudo-C exprime le même déplacement par une boucle à rebours. Les comparaisons vérifient la totalité du tampon, le choix du chemin et les arguments transmis à la ROM simulée. Elles vérifient aussi le retour des enveloppes avec une valeur de retour ROM volontairement différente du pointeur. Le corps des deux primitives ROM reste absent de l’image. [Pseudo-C](pseudo-source-ble-chaines.c) · [Relevés REA des copies binaires](preuves-rea-copies-octets.json)

## Vérification

| Entrée | Comparaisons exactes |
| --- | ---: |
| Retenue `0x00829500` | 5 064 |
| Calendrier `0x0082953E` | 52 609 |
| Lecture RTC `0x0081120E` | 2 264 |
| Recalage `0x0081131C` | 1 132 |
| Débordement RTC `0x00811232` | 35 |
| Initialisation RTC `0x00811268` | 256 |
| Copies `0x00829390` et `0x008294A8` | 128 et 1 152 |
| Comparaison `0x008293EC` | 1 872 |

Les **64 512 comparaisons** s’exécutent hors matériel avec des entrées synthétiques et une RAM privée. Le banc substitue le registre RTC et les appels ROM de statut, de journalisation, d’acquittement, de remplissage et de configuration. Pour l’initialisation à partir des littéraux de compilation, il substitue aussi le parseur de texte et le comparateur de mois. Les cas incluent les valeurs signées extrêmes, les retenues de champs de calendrier, les limites de représentation de l’horodatage et les chemins par octets et par mots dans la bibliothèque de chaînes.

Les **4 352 comparaisons supplémentaires** des blocs binaires couvrent les seize combinaisons d’alignement, les recouvrements dans les deux sens, les adresses identiques et les longueurs nulles. [Vérificateur](verifier_calendrier_ble.py)

Depuis la racine du dépôt, sous Windows, avec Zig et le module Python Unicorn installés localement.

```powershell
zig cc -std=c11 -O2 -shared '-Wl,--export-all-symbols' analyse-ble/pseudo-source-ble-calendrier.c analyse-ble/pseudo-source-ble-chaines.c -o "$env:TEMP/pro5-calendrier.dll"
python analyse-ble/verifier_calendrier_ble.py "$env:TEMP/pro5-calendrier.dll"
```
