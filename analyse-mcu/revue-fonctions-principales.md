# MCU DEPRD5C · Revue par fonction des mesures et diagnostics

Cette passe relie l’acquisition DMA, la télémétrie déjà décodée et les diagnostics exécutés par l’ordonnanceur. Les adresses incluent la base `0x08002000` et omettent le bit Thumb. Les noms dans le pseudo-C indiquent le rôle déduit et conservent l’adresse d’origine pour recouper le rendu Ghidra. [Pseudo-C MCU principal](image_principale_pseudo.c) · [Index complet](decompilation-principale/index.tsv)

## Acquisition analogique

| Fonction | Appelant établi | Entrées et effet observés |
| --- | --- | --- |
| `0x0800375C` | `0x08005034`, `0x0800E20C` | Réinitialise et configure le bloc ADC, lit les deux entrées du tableau à `0x0801A8D0`, configure leurs GPIO, prépare le DMA pour chaque rang, puis pose l’indicateur de séquence active. Les canaux sont 2 et 9 dans cet ordre. |
| `0x08003670` | `0x0800375C` | Réinitialise le canal DMA, prépare deux transferts depuis le registre ADC `0x4002084C` vers les demi-mots à `0x20000B7E`, associe la requête et active le canal. |
| `0x080036D4` | `0x080069B8`, `0x0800E20C` | Réinitialise puis arrête le bloc ADC, réinitialise deux fois le même canal DMA et efface l’indicateur de séquence active. Retourne 1. |
| `0x08003984` | `0x0801477C`, rotation d’entretien | Si la séquence est arrêtée, pose l’indisponibilité et remet le compteur à zéro. Une séquence redevenue active efface cette indisponibilité après trois observations. Lorsque le résultat est disponible, rafraîchit la voie 1 puis la voie 0. |
| `0x0800370C` | `0x0800AB10`, `0x0800AB58` | Lit sept fois le demi-mot de la voie sélectionnée, applique les permutations puis la moyenne, et mémorise le résultat. L’appel hors des deux rangs observés revient à la dernière moyenne dans la plage non négative du modèle. |
| `0x0800706A` | `0x0800370C` | Effectue cinq passes de comparaisons de voisins de droite à gauche, en reculant la borne droite après chaque passe. Le septième demi-mot reste hors des permutations. |
| `0x08007044` | `0x0800370C` | Additionne les demi-mots d’indice 2, 3 et 4 de la fenêtre obtenue, divise la somme par trois et retourne le résultat tronqué. |
| `0x08014804` | `0x0800AB10`, `0x0800AB58` | Convertit une tension nominale avec 131 valeurs décroissantes à `0x08019B3C`. Recherche binaire, puis comparaison de proximité par un milieu entier. Les points tabulés couvrent 3023 à 283 et l’index de sortie est décalé de −30. |
| `0x0800AB10` | `0x08003984` | Convertit la voie 0 avec `(échantillon × 3300) >> 12`, applique le décalage signé commun et alimente le second octet de la paire thermique. Efface aussi un indicateur de mesure en attente. |
| `0x0800AB58` | `0x08003984` | Même conversion pour la voie 1. Son résultat est publié dans un autre bloc RAM puis lu par des diagnostics distincts. |

La première hypothèse d’un tri complet des six échantillons a été écartée en comparant la fenêtre finale native. Par exemple, `[6, 5, 4, 3, 2, 1, 0]` donne `[1, 3, 5, 6, 4, 2, 0]`. À 283 mV, la dernière comparaison de `0x08014804` lit le demi-mot suivant le tableau et retourne 101. Le C restitue ce résultat observé. La courbe, les seuils signés et l’association avec la télémétrie donnent une attribution probable à des thermistances. Les emplacements physiques des deux sondes restent inconnus. [Observation REA ADC et mesures](preuves-rea-principal-fonctions.json)

## Télémétrie et publication des mesures

| Fonction | Appelant établi | Entrées et effet observés |
| --- | --- | --- |
| `0x080147E4` | `0x080149B4`, phases 4 et 9 | En modes 0 et 1, rafraîchit les mesures reçues, puis appelle `0x08007A38` pour classer le courant et publier les statistiques des treize cellules. |
| `0x0800ABEC` | `0x080147E4` | Transforme un bloc déjà présent en RAM. Copie treize demi-mots, met à l’échelle un mot signé et conserve sa magnitude, décale deux mesures thermiques de 2735 puis divise par dix. Applique des valeurs de repli et des indicateurs distincts quand la source est indisponible. |
| `0x0801455C` | `0x080148E4`, phase 2 de la rotation principale | En modes 0 et 1, appelle `0x080148C8`. |
| `0x080148C8` | `0x0801455C` | Calcule le résumé thermique, puis le publie. |
| `0x080070B0` | `0x080148C8` | Réduit les deux octets à `0x20000044` en moyenne, minimum, maximum et positions du premier minimum et du premier maximum, celles-ci commençant à 1. La paire réunit une mesure reçue et la voie ADC 0. |
| `0x0801293C` | `0x080148C8` | Publie les cinq octets dans le bloc thermique. Après onze observations supérieures au précédent maximum et sans inhibition, met à jour le maximum historique et positionne un indicateur de données à sauvegarder. |
| `0x080064C0` | `0x08013894` | Relit la présence de la mesure reçue, le minimum et le maximum de cellule publiés, ainsi que les deux bornes thermiques signées. Retourne un booléen. |

### Des lectures individuelles au contrôle de démarrage

`0x0800ABEC` dispose de deux traitements distincts pour les cellules. Quand la source est déclarée indisponible, il remplit les treize lectures avec **2 500**. Quand un instantané est présent et que la source est disponible, il copie les treize demi-mots reçus. Dans le troisième cas, il conserve les lectures précédentes. La voie courant a sa propre condition. Quand la source est disponible, elle lit le courant signé, le multiplie par dix et ramène à zéro les magnitudes inférieures ou égales à dix. L’unité physique du courant reste à confirmer. [Relevés REA de l’acquisition et de la publication](preuves-rea-statistiques-cellules.json)

| Fonction appelée par `0x08007A38` | Effet observé |
| --- | --- |
| `0x08017588` | Classe le courant mis à l’échelle avec un seuil de 100. La classe 2 couvre les magnitudes strictement inférieures au seuil. Les valeurs positives à partir de +100 donnent la classe 0. Les valeurs négatives inférieures ou égales à −100 donnent la classe 1, à l’exception de la limite signée. Le calcul de magnitude est signé sur 32 bits. À l’extrême `INT32_MIN`, la négation conserve le motif binaire et le test signé classe aussi cette valeur en 2. |
| `0x08007134` | Examine chaque demi-mot comme une valeur signée. Une lecture nulle ou négative devient **300** dans le tableau RAM lui-même. Les valeurs positives de 1 à 299 sont conservées. À partir du tableau corrigé, calcule la somme sur 32 bits, la moyenne entière tronquée, le minimum et le maximum. Les deux positions commencent à 1. En cas d’égalité, la première cellule conserve sa position. |
| `0x080129C4` | Copie successivement les six champs, soit 12 octets, du résumé à `0x20000F2C` vers le bloc publié à `0x20000F95`. Le consommateur de démarrage lit le minimum à +6 et le maximum à +8. |

Au démarrage, `0x080064C0` exige un indicateur de présence non nul, un minimum d’au moins 2 001, un maximum d’au plus 4 499, une borne thermique basse d’au moins −39 et une borne haute d’au plus 99. Par exemple, pour douze lectures de 3 700 et une lecture nulle, le résumé contient un minimum de 300 et ce contrôle échoue. Le résultat porte sur cette étape logicielle de qualification. [Pseudo-C des mesures](image_principale_pseudo.c) · [Relevés REA des calculs et de leurs appelants](preuves-rea-statistiques-cellules.json)

### Intégration du courant et publication

Le rappel périodique `0x080149B4` se réarme avec un délai de dix ticks, puis passe par `0x08014470` vers `0x08010658`. Le service appelle l’intégrateur `0x08008618` en modes 0, 1 ou 2 si le drapeau d’activation vaut exactement 1. Il exécute ensuite un rappel complémentaire pour les phases 0 à 5. De 6 à 9, seule l’intégration a lieu. Après 9, le compteur revient à 0. Une phase hors plage est remise à zéro avant l’incrémentation et laisse le compteur à 1. [Désassemblage REA de l’intégration et de la rotation](preuves-rea-integration-courant.json)

| Calcul | Observation à `0x08008618` |
| --- | --- |
| Échantillon | `0x0800AF24` met à jour le miroir RAM du courant déjà mis à l’échelle par la télémétrie. L’intégrateur le lit deux fois pour tester le signe et la magnitude, puis une troisième fois quand la magnitude est strictement inférieure à 500 000. Dans les autres cas, il emploie zéro. Le test est signé sur 32 bits. Pour le motif extrême `INT32_MIN`, la négation native conserve le motif et le test d’admission réussit. |
| Accumulation nette | Ajoute dix fois l’échantillon au reste signé, puis extrait des unités entières par division tronquée par 3 600 000. Le reste est conservé. Si le précédent total était marqué pour abandon, la contribution de ce pas repart d’un total nul. Le nouveau total reçoit cette marque lorsque sa valeur est hors de l’intervalle fermé [−150 000, 150 000]. |
| Cumul par sens | Deux accumulateurs indépendants conservent le reste lié à la magnitude du courant selon son signe. Une fois une unité extraite, les totaux non signés sont additionnés sur 32 bits. Un résultat compris entre `0xFFFFFFFD` et `0xFFFFFFFF` revient à zéro. |
| Normalisation | Le demi-mot lu par `0x08018564` est borné à [3 000, 10 000]. Le diviseur est l’arrondi de cette valeur multipliée par 9 772 puis divisée par 10 000. Le total net multiplié par 10 000 est divisé avec arrondi par ce facteur. `0x0801305C` publie le résultat. |
| Instantané | `0x08012FB0` pose l’indicateur de disponibilité à 0 puis à 1 autour de la mise à jour. `0x08013068` et `0x08013074` publient les deux cumuls. `0x08013080` publie aussi l’échantillon filtré divisé par quatre avec arrondi. Les lectures `0x08018534`, `0x08018540`, `0x08018528` et `0x0801854C` reprennent ces champs depuis le même bloc RAM. |

La conservation des restes et la séparation par signe caractérisent une intégration du courant. La durée physique des ticks et l’échelle électrique de ce courant restent à mesurer sur une carte. Le modèle conserve les effets du calcul sur des mots de 32 bits et l’ordre des publications. [Pseudo-C de l’intégrateur et du service](image_principale_pseudo.c)

### Correction thermique d’une estimation

La phase 2 du service de courant appelle `0x0800999C`. Cette routine lit le minimum thermique signé déjà publié par `0x0801293C` via `0x0800AF58`. Elle lit aussi une estimation signée de 16 bits via `0x080184F8`. Le chemin `0x0801017C` applique le même calcul à des arguments explicites. Il est appelé depuis deux chemins qui combinent les estimations issues des tensions de cellule.

`0x08010160` charge deux tables de sept points pour `0x08018880`. Les abscisses sont −10, −5, 0, 10, 25, 40 et 50. Les sorties correspondantes sont 1 879, 1 909, 2 037, 2 323, 2 443, 2 551 et 2 622. Aux extrémités, la sortie reste à la valeur du premier ou du dernier point. Entre deux points, la fraction sur 31 bits puis son produit par l’écart entre ordonnées sont tronqués séparément.

Si `R` est la sortie de la table et `P` l’estimation d’entrée, le code soustrait de `R` l’arrondi de `(10000 − P) × 2443 / 10000`, multiplie cette différence par 10 000 puis la divise par `R` avec arrondi. Le résultat est borné à [−10 000, 10 000]. À la température du nœud 25, `R` vaut 2 443 et une entrée de 5 000 donne 4 998 à cause des deux arrondis. Le chemin périodique écrit le résultat dans un champ distinct via `0x080130CC`. Son indicateur temporaire est posé à 1 puis à 0 autour de la lecture et de l’interpolation. [Table, calculs et publication dans REA](preuves-rea-integration-courant.json)

La phase 3 relit ce champ comme cible du lissage. Certaines branches de la phase 4 l’utilisent comme coordonnée dans une grille qui tient aussi compte du courant et de la température. [Lissage et référence à trois axes](estimation-bms.md)

## Diagnostics et arithmétique

L’[estimation sur grille à trois axes](estimation-bms.md) prolonge le trajet de la correction thermique. Le rapport décrit aussi le lissage au fil des publications.

| Fonction | Appelant établi | Entrées et effet observés |
| --- | --- | --- |
| `0x080143D4` | `0x080149B4`, phase 1 | En modes 0 et 1, appelle `0x0800B482`, `0x08003ABC` puis les trois familles de diagnostics `0x080139C4`, `0x08013998` et `0x08013978`. En modes 0, 1, 2 et 4, recharge la garde matérielle. |
| `0x08011290` | `0x08013978` | Qualifie une magnitude avec états de disponibilité, de protection et de mode. Le bit correspondant est posé après 300 observations admissibles. Une fois posé, il reste hors de cette routine. |
| `0x08011304` | `0x08013978` | Second indicateur à 300 observations, avec un autre bit de protection et une autre condition de mode. |
| `0x0801136C` | `0x08013978` | Contrôle l’octet signé de la voie ADC 1. L’indicateur bascule après 50 observations dans la branche active. La détection et le retour à la normale ont des compteurs distincts. |
| `0x080115C4` | `0x08013978` | Contrôle la paire thermique avec le même mécanisme sur 50 observations. Un seul canal hors plage suffit à poursuivre la détection. |
| `0x080123B8` | `0x08013998` | Compare le maximum thermique publié à un profil en flash. Évalue la détection puis la disparition dans le même appel, en relisant le bit. |
| `0x08012524` | `0x08013998` | Applique les seuils et durées de détection et de retour propres à la voie ADC 1. La branche dépend du bit déjà posé à l’entrée. |
| `0x080169A4` | `0x080139C4` | Applique un profil à l’écart maximum moins minimum, calculé sans réduction à huit bits. |
| `0x08016D58` | `0x080139C4` | Autre seuil haut appliqué à la voie ADC 1 avec temporisations distinctes. |
| `0x08018222` | `0x080083B8`, `0x08008618`, `0x0800999C`, `0x0801017C` | Division signée par magnitude, arrondie au plus proche. Les demi-entiers avancent vers la magnitude supérieure. Le modèle prend un diviseur non nul. |
| `0x080182CE` | `0x08008618`, `0x0800999C`, `0x0801017C` | Même arrondi et saturation selon le signe du numérateur si le diviseur vaut zéro. |
| `0x08018328` | `0x080089E4`, `0x0801036C`, `0x08010808` | Division tronquée, avec saturation aux limites signées, dont les cas où le diviseur vaut zéro. |
| `0x08018AA2` | `0x080103EC` | Recherche l’intervalle dans une table croissante, interpole avec une fraction entière sur 16 bits et retourne un demi-mot signé. |
| `0x080103EC` | `0x080083B8`, `0x08008FC0` | Évalue 22 couples de valeurs. Les entrées couvrent 3412 à 4111 et les sorties −240 à 10000. Le comportement est compatible avec une estimation de charge à partir d’une tension de cellule. |
| `0x0801036C` | `0x080083B8`, `0x08008FC0` | Ordonne deux estimations, traite les valeurs en dehors de la plage nominale et combine les autres par division tronquée. |

Les seuils de durée sont des nombres d’appels. Le lien entre les bits de diagnostic, leur libellé public et les actions de puissance demande une observation des consommateurs. Les seize autres routines des trois familles restent au niveau du rendu et de l’index. [Index des autres routines](decompilation-principale/index.tsv) · [Observation REA des diagnostics](preuves-rea-principal-fonctions.json)

## Vérifications

Les comparaisons utilisent Unicorn sur des plages Thumb bornées, avec la mémoire RAM simulée. Les modèles décrivent les calculs et les transitions du pseudo-C. Le binaire complet et ses périphériques restent hors de l’émulation.

| Point comparé | Cas concordants |
| --- | ---: |
| Table de conversion ADC `0x08014804` | 3301 tensions nominales entières, de 0 à 3300 mV |
| Permutations et moyenne `0x0800706A`, `0x08007044` | 258 fenêtres, comparées après chacune des deux routines |
| Acquisition sur mémoire DMA `0x0800370C` | 258 appels, dont réutilisation de la dernière moyenne |
| Résumé thermique `0x080070B0` | 1028 paires, dont égalités et extrêmes signés |
| Qualification `0x080064C0` | 243 combinaisons autour des seuils |
| Publication `0x0801293C` | 256 états et paramètres d’historique |
| Huit vérifications de diagnostic | 256 cas par fonction, soit 2048 comparaisons |
| Divisions `0x08018222`, `0x080182CE`, `0x08018328` | 350 paires pour les variantes applicables |
| Interpolation `0x08018AA2` | 901 entrées entières, de 3300 à 4200 |
| Combinaison `0x0801036C` | 208 paires, dont les cas hors plage nominale |
| Classe de courant `0x08017588` | 2 484 paires courant/seuil, dont les limites signées sur 32 bits et les égalités au seuil |
| Acquisition, résumé des cellules et qualification | 312 cas par entrée pour `0x080147E4`, `0x0800ABEC`, `0x08007A38`, `0x08007134`, `0x080129C4` et `0x080064C0`. Pour chaque cas, le C compilé et le Thumb donnent les mêmes octets sur les 6 144 octets de RAM observés. La qualification donne aussi le même booléen. |
| Intégration du courant `0x08008618` | 4 096 états indépendants et 4 096 pas consécutifs. Le C compilé et l’exécution isolée de l’intégrateur et de tous ses appels donnent les mêmes 6 144 octets de RAM. Les traces Thumb vérifient les deux ou trois lectures et l’indicateur à 0 puis à 1. |
| Rotation du service courant `0x08010658` | 6 144 cas combinant chaque valeur de phase, six valeurs de mode et quatre valeurs du drapeau d’activation. Les appels de l’intégrateur et des six tâches sont interceptés pour vérifier leur ordre. |
| Correction thermique `0x08010160`, `0x0801017C`, `0x0800999C` | 260 températures pour l’interpolation, 5 200 couples pour la correction directe et 1 792 états de publication avec 6 144 octets de RAM comparés. Tous les sous-appels Thumb sont exécutés. |

Les trois nouvelles observations REA lient le désassemblage au SHA-256 de l’image d’origine. Les données de périphériques, l’état logiciel et les adresses sont des constats statiques. L’analogie avec la température ou la charge constitue une attribution fonctionnelle.
