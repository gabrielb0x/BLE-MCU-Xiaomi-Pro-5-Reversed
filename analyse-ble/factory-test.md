# État FactoryTest de l’AppPatch BLE 2.7.0_0015

L’AppPatch contient un état de la tâche système nommé `FactoryTest`. Ses trois rappels identifiés journalisent les états de la tâche. La chaîne qui mentionne la remise à zéro appartient à une autre fonction. Cette dernière restaure des données applicatives en RAM et demande au stockage ROM de mémoriser ces valeurs.

## Qui appelle les quatre journaux

Les adresses de chaînes du rapport initial désignent des données. Les entrées Thumb des fonctions et leurs conditions ont été établies par les pointeurs de rappel, leurs références et l’exécution isolée. [Relevés REA et résultats d’émulation](preuves-rea-factory-test.json)

| Chaîne | Entrée Thumb | Appelant et condition interne | Effet observé |
| --- | --- | --- | --- |
| `0x0081A14C` · entrée | `0x00819ECE` | `0x0081114E` constate un changement entre les états courant et demandé. Après le succès du rappel de sortie, il sélectionne la ligne demandée et appelle son rappel d’entrée. | Lit les deux octets d’état et journalise « demandé, courant ». Retourne zéro au répartiteur. |
| `0x0081A1C8` · sortie | `0x00819EF4` | Le même répartiteur sélectionne d’abord la ligne de l’état courant et appelle son rappel de sortie si un autre état est demandé. | Même lecture et même retour, avec le journal de sortie. |
| `0x0081A2F0` · exécution | `0x00819F60` | Le gestionnaire `0x00819F9E` exécute un rappel si son masque correspond à l’état courant, si la tâche est active et admissible, et si son échéance est dépassée. | Même lecture et même retour, avec le journal du traitement périodique. Le corps tient en neuf instructions. |
| `0x00814748` · remise à zéro | `0x0081445E` | La chaîne est journalisée quand ce wrapper est appelé. Il délègue ensuite à `0x008199F0`. Les trois rappels ci-dessus ont chacun un unique appel, au journaliseur. Le lien avec un déclencheur externe reste indéterminé. | Restauration de données applicatives et demandes de sauvegarde. |

Les trois rappels transmettent leurs arguments à `0x0081E0B4`. Ce wrapper formate le message sur la pile et appelle le journaliseur ROM `0x000079B0`. La destination physique du message et le filtrage dans la ROM restent inconnus. Dans **3 048 exécutions** avec le journaliseur intercepté, chaque rappel a lu exactement deux octets hors pile, émis un appel de journal avec les arguments attendus et retourné zéro, avec zéro écriture hors pile. [Pseudo-C des trois rappels](pseudo-source-ble-factory.c)

### Transition et ordonnancement

Si les deux états se confondent, le répartiteur conserve la ligne sélectionnée et passe directement à son gestionnaire. Si le rappel de sortie refuse la transition, le répartiteur conserve la ligne courante. Si la sortie réussit mais que l’entrée est refusée, le pointeur de ligne désigne la ligne demandée, tandis que l’octet d’état courant garde sa valeur précédente. Après succès des deux rappels, cet octet est mis à jour. Dans les quatre cas, le répartiteur relève le temps puis appelle le gestionnaire de la ligne sélectionnée. Les cinq lignes étudiées convergent vers le même ordonnanceur, qui relit l’octet d’état courant.

Pour l’échéance, le code compare l’écart absolu non signé au délai avec un test strictement supérieur. La valeur de retour est celle du dernier rappel exécuté, ou −5 si aucun rappel ne s’exécute. La vérification isolée couvre **32 scénarios de répartition** et **1 024 configurations d’ordonnancement** avec des rappels synthétiques. Elle observe les effets internes à la tâche, y compris le refus d’entrée ou de sortie.

## Effets de la remise à zéro

`0x008199F0` restaure plusieurs champs et remet des compteurs à zéro en RAM. Les appels aval présentent les **17 demandes de stockage** suivantes à l’API ROM.

| Nombre | Données demandées |
| ---: | --- |
| 2 | Deux enregistrements de configuration de 12 octets, repris de deux groupes successifs de constantes dans l’AppPatch. Le sens individuel des champs reste ouvert. |
| 11 | Onze enregistrements de trajet de 12 octets mis à zéro. Le protocole applicatif expose dix trajets historiques. |
| 4 | Date de référence, état d’alerte, périodicité et activation du rappel pneus. Les quatre lecteurs correspondants utilisent les mêmes enregistrements et les mêmes longueurs que les sauvegardes. |

Sur **236 exécutions Thumb**, ces appels ont présenté les mêmes valeurs avec quatre initialisations RAM et 59 combinaisons de retours simulés du stockage. Le traitement final est appelé même lorsque les 17 opérations signalent un échec. Le journaliseur, le stockage ROM et ce traitement final sont simulés. L’écriture physique et la persistance après redémarrage restent indéterminées. [Relevés REA et comparaison de la remise à zéro](preuves-rea-factory-test.json)

## Lectures de contrôle de production

L’AppPatch comporte aussi des routines de contrôle de production nommées `LINETEST` dans les journaux. Trois lecteurs ont été vérifiés indépendamment des rappels de transition de la tâche `FactoryTest`. [Désassemblage REA 7.0.0](preuves-rea-lectures-controle-production.json)

| Entrée | Valeur préparée |
| --- | --- |
| `0x008145A4` | Le lecteur nommé `LINETEST_HW_VERSION_GET` reformate en quatre chiffres la constante `0015` intégrée à l’AppPatch. |
| `0x00814624` | Le lecteur nommé `LINETEST_KEY_STATE_GET` teste trois niveaux d’entrée via `0x00814F80` et ramène leur combinaison à une valeur sur un octet selon leur priorité. |
| `0x00814688` | `LINETEST_TURN_STATE_GET` prépare deux octets, poids fort d’abord, à partir de la mesure filtrée en `0x002085C0`. L’acquisition locale la rattache à l’index ADC 1. |
| `0x0081484A` | `LINETEST_BRAKE_STATE_GET` prépare le demi-mot filtré voisin en `0x002085C2` dans le même ordre. L’acquisition le rattache à l’index ADC 0. Le diagnostic local de frein relit la même case RAM. |
| `0x00814882` | Le lecteur nommé `LINETEST_MILEAGE_GET` demande la relecture du cumul d’archive, additionne `100000 × centaines_de_km + 1000 × km + 100 × dixièmes_de_km`, puis prépare les 16 bits bas, poids fort d’abord. Ce format repart à zéro modulo 65 536 mètres. |

En RAM simulée, le code Thumb a préparé les quatre caractères attendus de la version, les huit combinaisons de niveaux d’entrée et 80 cumuls de distance. Le formateur a reçu la valeur décimale du littéral via un substitut, et le stockage, le journal et l’émission ont été interceptés. Ces essais établissent la préparation des réponses. L’accès à ces lectures dans une session BLE ordinaire reste à établir. [Cumul des archives](archives-trajets.md#formats-et-appels-de-stockage)

Les deux lectures analogiques lisent les sorties des filtres. En amont, `0x008154AC` convertit les échantillons et `0x00815582` alimente les filtres locaux. Le format de production conserve les 16 bits de ces résultats sans rééchantillonnage et sans conversion en pourcentage. Le Thumb et le formateur C compilé concordent sur les **65 536 valeurs de chaque lecteur**, avec journal et émission interceptés. La comparaison vérifie aussi que les deux demi-mots en RAM restent intacts. [Origine des échantillons](etalon-analogique.md#origine-et-préparation-des-mesures) · [Publication des deux filtres](filtrage-analogique.md#deux-filtres-et-une-fenêtre-de-huit-échantillons) · [Pseudo-C de la sérialisation](pseudo-source-ble-factory.c)

### Motifs fixes du tableau de bord

Le journal `LINETEST_TUBE_CTL` appartient au contrôle des segments de l’afficheur. Les appels à `0x0081441C`, `0x00814428`, `0x0081442E` et `0x00814434` mènent à l’effacement ou à trois motifs de segments prédéfinis. Le quatrième motif fixe documenté dans le pilote, à `0x0081A552`, a un autre appelant. Le traitement du bouton à `0x00815DB0` le présente dans une branche de réveil, après avoir marqué la mise en marche. Cette fonction est appelée tous les dix passages de `0x0081724E`, dans le même rappel que l’acquisition analogique. Voir un motif bref au réveil correspond donc à un chemin d’affichage ordinaire observé dans le code. [Pilote et motifs fixes](telemetrie-sortante.md#pilote-gpio-motifs-fixes-et-animation-de-charge) · [Appels relevés par REA](preuves-rea-lectures-controle-production.json)

## Accès externe et portée des vérifications

Le répartiteur et l’ordonnanceur lisent des états et des tâches internes. Ces preuves ne rattachent l’état demandé ni à une écriture GATT précise ni à une trame du câble officiel, dont le raccord au périphérique UART reste ouvert. La destination du journal ROM est distincte de cette question d’entrée.

Les trois rappels établissent un diagnostic d’état. La restauration établit une écriture de valeurs de configuration prédéfinies dans la RAM et des demandes de stockage. L’analyse n’établit aucune voie d’installation d’un firmware ni d’écriture de calibration via `FactoryTest`. Le niveau de vérification de la restauration via une interface externe reste indéterminé. La somme additive vérifiée sur les trames de télémétrie s’applique à ces trames. La vérification par certificats et signature s’applique au paquet de la voie OTA officielle. [UART interne et connecteur](architecture-ble.md#uart-interne-et-câble-officiel) · [Chemin de vérification OTA](architecture-ble.md#chemin-observé-de-mise-à-jour-du-mcu-via-ble)
