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

## Accès externe et portée des vérifications

Le répartiteur et l’ordonnanceur lisent des états et des tâches internes. Ces preuves ne rattachent l’état demandé ni à une écriture GATT précise ni à une trame du câble officiel, dont le raccord au périphérique UART reste ouvert. La destination du journal ROM est distincte de cette question d’entrée.

Les trois rappels établissent un diagnostic d’état. La restauration établit une écriture de valeurs de configuration prédéfinies dans la RAM et des demandes de stockage. L’analyse n’établit aucune voie d’installation d’un firmware ni d’écriture de calibration via `FactoryTest`. Le niveau de vérification de la restauration via une interface externe reste indéterminé. La somme additive vérifiée sur les trames de télémétrie s’applique à ces trames. La vérification par certificats et signature s’applique au paquet de la voie OTA officielle. [UART interne et connecteur](architecture-ble.md#uart-interne-et-câble-officiel) · [Chemin de vérification OTA](architecture-ble.md#chemin-observé-de-mise-à-jour-du-mcu-via-ble)
