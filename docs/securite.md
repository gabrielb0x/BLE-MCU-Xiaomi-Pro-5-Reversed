# Audit défensif du firmware

L’analyse couvre le BLE `2.7.0_0015` et le paquet MCU `0007`, qui contient les images du BMS et du moteur. Dans le parcours de mise à jour étudié, le BLE vérifie les certificats et la signature du paquet avant de transmettre une demande de vérification au MCU. L’image BMS montre des contrôles d’intégrité pendant la réception et l’écriture. La politique appliquée par le chargeur au prochain démarrage reste à établir. [Architecture BLE](../analyse-ble/architecture-ble.md) · [Portée de l’analyse BMS](../analyse-mcu/image-principale.md#ce-que-cela-implique-pour-le-risque-de-briquage)

## Contrôles observés

| Frontière | Contrôle établi | Vérification encore ouverte |
| --- | --- | --- |
| Téléphone → BLE | Sur le chemin de mise à jour analysé, le logiciel examine l’état de session et la cohérence de la longueur avant de traiter les données. | Les propriétés de sécurité de toute la session dépendent de code et d’états supplémentaires. |
| Vérification du paquet par le BLE | Le BLE compare le build candidat au build en cours, contrôle l’identité de modèle portée par le certificat développeur, puis vérifie les certificats serveur et développeur et la signature du paquet. | Le contrôle de build visible établit une comparaison dans cette version. La protection contre un retour à une version ancienne après redémarrage reste à démontrer. |
| Mise à jour du BLE lui-même | L’AppPatch comporte un vérificateur dédié aux images de la carte radio, avec son propre analyseur et ses contrôles de certificat et de signature. Le désassemblage REA confirme que ce trajet et la vérification d’un paquet à destination du MCU appellent des routines distinctes. | La décision d’exécution au redémarrage dépend aussi de la ROM de la carte radio. |
| Réception et stockage côté BMS | Le BMS vérifie la séquence, la cohérence de la longueur et les CRC des blocs. Il contrôle aussi l’intégrité après écriture par une relecture. | Ces contrôles établissent l’intégrité de transfert et de stockage. La vérification cryptographique au moment de démarrer reste à examiner. |
| Activation → redémarrage | Le BLE distingue la vérification et l’activation. Les images montrent séparément un acquittement de la demande et une demande de redémarrage. | Les décisions du chargeur, la sélection de l’image moteur et la récupération après coupure restent ouvertes. |
| Diagnostic et service matériel | Les rappels `FactoryTest` examinés produisent des diagnostics. Une routine distincte restaure des paramètres prédéfinis et demande leur sauvegarde. | Le raccord de la prise de service aux périphériques série, les conditions d’accès et la protection du stockage sous-jacent restent indéterminés. |

Un **CRC** permet de vérifier que des octets transmis ou relus correspondent aux valeurs attendues après le transfert. Une **signature numérique** permet de vérifier l’origine et l’intégrité du contenu couvert à l’aide d’une clé de confiance. La **politique de démarrage** décide quelle image la puce accepte d’exécuter. Ces trois propriétés sont vérifiées à des étapes différentes dans les documents disponibles. [Format MCU et CRC](../analyse-mcu/format-conteneur.md) · [Diagnostics et portée des vérifications](../analyse-ble/factory-test.md#accès-externe-et-portée-des-vérifications)

## Reproductibilité et limites

Les empreintes SHA-256 des fichiers d’entrée ont été comparées à celles des relevés REA. Le désassemblage établit l’ordre des contrôles et les branches d’échec observées. Une exécution en émulation de `python verifier_routines.py` a confirmé **84 comparaisons** pour les CRC du BMS et du BLE, ainsi que **269 comparaisons** pour la somme de télémétrie du BLE. La comparaison porte sur les calculs isolés. [Versions et empreintes](../README.md#entrées-locales) · [Vérificateur](../verifier_routines.py)

L’audit utilise les fichiers locaux et une mémoire émulée. L’image du chargeur de démarrage et la ROM du circuit ne sont pas incluses. Une partie du RomPatch reste opaque. Les données disponibles ne permettent donc pas d’établir une garantie de démarrage, l’acceptation d’une image modifiée ou le comportement de la carte après une coupure. [Limites de la reconstruction BLE](../analyse-ble/architecture-ble.md#couverture-de-la-reconstruction) · [Redémarrage et récupération côté moteur](../analyse-mcu/image-secondaire.md#lien-avec-le-redémarrage-et-la-récupération)

## Priorités de vérification pour le constructeur

1. Vérifier que chaque contrôleur valide lui-même la signature et l’identité matérielle de l’image avant de l’exécuter, quel que soit le canal de réception.
2. Vérifier que la version minimale admise est conservée au redémarrage et que la politique de version s’applique aussi à la récupération.
3. Garantir qu’une interruption pendant la mise à jour laisse une image authentifiée exploitable et prévoir un retour vers une image valide.
4. Réserver les opérations de service sensibles à une session authentifiée et traiter leurs résultats séparément des simples acquittements de transport.
