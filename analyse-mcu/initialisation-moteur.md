# Préparation de la RAM et calendrier du MCU moteur

Trois points d’entrée de l’image secondaire du paquet `0007` sont reproduits avec le même pseudo-C isolé. Deux contrôlent les données privées du démarrage et le troisième fait avancer le calendrier logiciel. [Pseudo-C](initialisation_moteur.c) · [Structures](initialisation_moteur.h) · [Relevés REA](preuves-image-secondaire/rea-initialisation-calendrier-moteur.json)

Le parcours du vecteur de réinitialisation à cette préparation RAM a été comparé, tout comme les compteurs d’acquisition. [Amorce et compteurs](amorce-compteurs-moteur.md)

## Préparation de la RAM

`0x09A8` parcourt deux descripteurs de 16 octets, chacun formé de trois mots d’arguments et d’un mot d’adresse de routine. Le parcours appelle d’abord `0x09CC` pour décompacter une région de `0x838` octets à partir du bloc de données du fichier. Il appelle ensuite `0x83D4` pour mettre à zéro les `0x1370` octets qui suivent dans la RAM. La branche suivante atteint `0x00C8`, où l’émulation s’arrête. Les deux appels sont observés dans l’ordre avec leurs trois arguments. Les 7 080 octets initialisés et les sentinelles adjacentes concordent avec le C dans chacun des 16 essais.

`0x09CC` décode chaque enregistrement en deux temps. Il copie d’abord les octets littéraux. Il ajoute ensuite des zéros ou recopie des octets déjà produits. La copie avec recouvrement lit la sortie au fur et à mesure qu’elle s’allonge. Le pseudo-C conserve ces effets et vérifie les tailles des deux tampons pour l’usage hors cible. Les comparaisons sur le Thumb emploient le bloc d’origine et 256 blocs de données synthétiques bien formés. La décompression du bloc d’origine consomme `0x35A` octets. L’empreinte SHA-256 des `0x838` octets de sortie vaut `337bd3c85156c5858dd95ba211cb98118ae80c89e6f66592d598651e4958dd7c`.

## Calendrier logiciel

`0x7FEC` attend 1 000 incréments du compteur logiciel de ticks. Quand le seuil est atteint, il remet le compteur à zéro et ajoute une seconde au calendrier. Les secondes et les minutes basculent à 60. En mode 24 heures, une retenue journalière intervient à 24. En mode 12 heures, le demi-jour alterne et le jour avance après la deuxième retenue. Les années bissextiles suivent les règles des diviseurs 4, 100 et 400. Le banc vérifie les dix champs de l’horloge au retour. Les scénarios incluent chaque fin de mois sur un cycle grégorien de 400 ans et les limites de représentation des compteurs. La durée physique d’un tick dépend de l’horloge du cœur.

## Comparaison au Thumb

| Entrée | Cas concordants |
| --- | ---: |
| `0x09A8` | 16 |
| `0x09CC` | 257 |
| `0x7FEC` | 16 573 |
| **Total** | **16 846** |

Le lanceur utilise l’image d’origine extraite en mémoire, vérifie son empreinte et limite l’exécution aux plages des fonctions comparées. Les données et la pile restent dans une RAM privée. [Vérificateur](verifier_initialisation_moteur.py)

```powershell
zig cc -std=c11 -O2 -Wall -Wextra -Werror -shared '-Wl,--export-all-symbols' analyse-mcu/initialisation_moteur.c -o "$env:TEMP/pro5-initialisation-moteur.dll"
python analyse-mcu/verifier_initialisation_moteur.py "$env:TEMP/pro5-initialisation-moteur.dll"
```
