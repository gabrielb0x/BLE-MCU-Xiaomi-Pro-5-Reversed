# Aides de délai du MCU moteur

Dans l’image secondaire, quatre fonctions préparent les coefficients d’attente et comparent la valeur courante de SysTick à un seuil. Le modèle représente l’horloge et le compteur par des données injectées. [Pseudo-C des délais](delais_moteur.c) · [Relevés REA](preuves-image-secondaire/rea-delais-moteur.json)

| Adresse | Comportement observé |
| --- | --- |
| `0x90B4` | Lit un mot d’horloge et le divise par huit si l’octet de choix vaut zéro. Écrit ensuite les quotients entiers de cette valeur par 1 000, 10 000 et 100 000 dans trois mots RAM. Deux mots du descripteur fournissent directement la recharge et la valeur courante. Dans la commande, le firmware combine l’octet de source décalé de deux bits avec l’octet d’options. |
| `0x9114` | Utilise une zone RAM distincte pour les coefficients 4 000, 400 et 40. Pose les 24 bits bas du mot de recharge et efface les 24 bits bas du compteur courant. Dans les deux mots, les bits hauts restent tels quels. Deux écritures successives posent les bits 2 puis 0 de la commande. |
| `0x9154` | Calcule le seuil `2^24 − valeur × coefficient` avec arithmétique sur 32 bits. Le coefficient est le troisième mot de la zone remplie par `0x90B4`. À chaque répétition, écrit `0xFFFFFF` dans le mot du compteur courant puis continue ses lectures tant que les 24 bits bas dépassent le seuil. |
| `0x918C` | Utilise le premier coefficient de la zone remplie par `0x9114`. Le seuil et le critère de sortie sont identiques. Une lecture supplémentaire précède chaque écriture afin de conserver les bits hauts du mot du compteur. |

Les deux attentes quittent la boucle quand la valeur atteint le seuil ou passe en dessous. La première décision sur le nombre de répétitions utilise le mot entier. Les suivantes utilisent le demi-mot bas du résultat décrémenté. L’émulation reproduit les motifs de multiplication et de soustraction qui débordent sur 32 bits et les suites où la valeur du compteur franchit le seuil après plusieurs lectures. Les coefficients et effets du premier démarrage SysTick sont documentés à part. [Surveillance périodique et compteurs](mesures-periodiques-moteur.md)

## Comparaison au Thumb

| Entrée | Cas concordants |
| --- | ---: |
| `0x90B4` | 240 |
| `0x9114` | 512 |
| `0x9154` | 540 |
| `0x918C` | 540 |
| **Total** | **1 832** |

Les essais de préparation comparent six mots de RAM et de registres simulés. Les essais d’attente comparent le contenu et l’ordre de chaque lecture et écriture. Un compteur fictif évolue selon un scénario déterministe. Les durées physiques et le fonctionnement électrique de SysTick restent hors de cette comparaison. [Vérificateur](verifier_delais_moteur.py)

```powershell
zig cc -std=c11 -O2 -shared '-Wl,--export-all-symbols' analyse-mcu/delais_moteur.c -o "$env:TEMP/pro5-delais-moteur.dll"
python analyse-mcu/verifier_delais_moteur.py "$env:TEMP/pro5-delais-moteur.dll"
```
