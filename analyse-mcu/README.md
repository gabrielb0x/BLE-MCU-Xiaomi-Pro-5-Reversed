# Analyse du MCU

Le paquet `0007` contient deux images. Les adresses de l’image BMS et les offsets de l’image moteur suivent des conventions distinctes. [Format et découpage du paquet](format-conteneur.md)

| Pour étudier | Image BMS | Image moteur |
| --- | --- | --- |
| Les rôles et l’organisation | [Image principale](image-principale.md) | [Image secondaire](image-secondaire.md) |
| Le démarrage et le temps | [Amorce BMS](amorce-bms.md) · [Calendrier](calendrier-bms.md) · [Horloges et SysTick](horloges-bms.md) · [Durées de batterie](age-batterie-bms.md) | [Initialisation](initialisation-moteur.md) · [Compteurs](amorce-compteurs-moteur.md) |
| Les mesures | [Lectures et grilles BMS](lecture-mesures-bms.md) · [Estimations](estimation-bms.md) · [Charge et cycles](publication-charge-bms.md) · [Capacité publiée](capacite-publiee-bms.md) · [Santé batterie](sante-batterie-bms.md) · [Courant publié](courant-publie-bms.md) · [Variation de tension en veille](variation-tension-bms.md) | [Acquisition](pilote-acquisition-moteur.md) · [Filtres](filtres-acquisition-moteur.md) · [Télémétrie moteur](telemetrie-moteur.md) |
| Les diagnostics | [Supervision des mesures](supervision-diagnostic-bms.md) · [Tensions de cellule et sondes](diagnostic-cellules-sondes.md) · [Compteur historique d'événements](compteur-evenements-bms.md) | [Blocs de mesure et de diagnostic](mesures-diagnostic-moteur.md) · [Relais des tensions et températures](diagnostic-cellules-sondes.md#relais-dans-le-mcu-moteur) |
| Les calculs et les états | [Pas de correction BMS](variations-estimation-bms.md) · [Cumuls de courant](cumuls-courant-bms.md) · [Énergie et charge cumulées](consommation-cumulee-bms.md) | [Calculs Q15](calculs-q15-moteur.md) · [Files de télémétrie](files-telemetrie-moteur.md) · [Cadence de télémétrie](cadence-telemetrie-moteur.md) · [Paliers de récupération](classes-recuperation.md) |
| Une adresse ou une entrée de fonction | [Index BMS](decompilation-principale/README.md) | [Index moteur](decompilation-secondaire/README.md) |

Les rapports contiennent les liens vers le pseudo-C, les vérificateurs et les relevés. [Suivi des adresses](../suivi-reverse.tsv) · [Audit défensif](../docs/securite.md)

Les images BMS et moteur des quatre modèles fournis sont comparées à partir de leurs binaires. [Comparaison du code MCU](comparaison-serie-5.md) · [Conteneurs de la série 5](../docs/COMPARAISON-SERIE-5.md)
