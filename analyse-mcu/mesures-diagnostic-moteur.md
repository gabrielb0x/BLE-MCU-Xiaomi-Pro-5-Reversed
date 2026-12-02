# Blocs de mesure et de diagnostic du MCU moteur

Le pseudo-C isole cinq calculs dans la chaîne de mesure. Chaque essai s’arrête à la fin du bloc comparé. Les entrées concernant le diagnostic désignent les fonctions parentes, et les bornes ci-dessous précisent le code exécuté pour chaque observation. [Pseudo-C](mesures_diagnostic_moteur.c) · [Relevés REA](preuves-rea-mesures-diagnostic-moteur.json)

| Entrée | Bloc comparé | Effet observé | Cas |
| --- | --- | --- | ---: |
| `0x0E08` | Préparation jusqu’à `0x0E62`, ou saut vers `0x0F10` | Avance le compteur de durée, qualifie une observation différente et conserve l’intersection et l’union des observations retenues. | 864 |
| `0x229C` | Début jusqu’à `0x2324`, ou saut vers `0x23BE` | Suit l’âge de la fenêtre, vérifie la succession des secteurs avec la table d’origine, mémorise la durée et additionne les durées des six secteurs utiles. | 1 920 |
| `0x1DFC` | Début jusqu’à `0x1E18` | Ajoute la mesure moins la sortie précédente à un accumulateur 32 bits. Le demi-mot de sortie correspond aux bits 5 à 20 du résultat. | 4 221 |
| `0x0A24` | Écritures de diagnostic en RAM de `0x0A4A` à `0x0A74` | Mémorise l’événement, réinitialise un témoin local et ajoute la cause associée pour deux valeurs de phase. | 4 096 |
| `0x7978` | Assemblage jusqu’à `0x7BEA` ou `0x7E20` pour les chemins testés | Construit les deux demi-octets d’affichage, assemble les bits d’état et copie les températures, le mot de vitesse et les indicateurs annexes. | 2 000 |

Quand une nouvelle observation est qualifiée dans `0x0E08`, sa durée remplace la précédente et le compteur courant repart à zéro. La fenêtre accepte une durée comprise entre la moitié et le double de la dernière durée, ou une mesure filtrée sous le seuil local. L’intersection et l’union sont mises à jour avec la dernière observation retenue.

Dans `0x229C`, le compteur de durée du secteur et le compteur de fenêtre ont des comportements distincts. Le premier cesse d’avancer au plafond observé. La fenêtre repart à zéro à son terme et efface le nombre de transitions. Lors d’un changement, la routine détecte la concordance avec le secteur suivant attendu et additionne les six demi-mots de durée après extension de signe. La vitesse mesurée copiée plus loin dans `0x7978` utilise deux octets, le plus fort d’abord, et les températures réutilisent le compactage signé décrit pour la télémétrie. [Mesures déjà reliées à la télémétrie](telemetrie-moteur.md)

Le banc vérifie **13 101 cas**. Les premiers blocs comparent leurs mots de travail et les octets voisins. Dans le bloc d’assemblage, la comparaison vise les octets reconstruits, en s’arrêtant avant le calcul de la somme et l’envoi. Les plages d’exécution sont bornées et les états de départ sont construits en RAM synthétique. [Vérificateur](verifier_mesures_diagnostic_moteur.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/mesures_diagnostic_moteur.c analyse-mcu/image_secondaire_telemetrie.c -o "$env:TEMP/pro5-mesures-diagnostic-moteur.dll"
python analyse-mcu/verifier_mesures_diagnostic_moteur.py "$env:TEMP/pro5-mesures-diagnostic-moteur.dll"
```
