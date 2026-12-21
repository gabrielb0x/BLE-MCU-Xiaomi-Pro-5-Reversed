# Deux indicateurs du tableau de bord issus de lectures GPIO

L'AppPatch `2.7.0_0015` de la Xiaomi Electric Scooter 5 Pro contient un chemin qui observe deux bits du mot GPIO `0x40001000` et les traduit en deux masques d'affichage exclusifs. Les deux masques se retrouvent dans les groupes de segments du tableau de bord. [Relevé REA](preuves-rea-indicateurs-gpio.json)

## Lecture et préparation des indicateurs

La routine `0x008136F8` appelle deux fois `0x0080ED9E` puis le lecteur `0x0081427E`. Ce dernier charge le mot GPIO, teste le masque fourni et retourne 1 si au moins un bit correspond. Pour les deux entrées utilisées ici, le premier auxiliaire traduit le code 32 en un masque au bit 28 et le code 4 en un masque au bit 4.

Les observations successives alimentent deux octets voisins du contexte vidéo `0x00208660`. L'état de chacun correspond au bit haut d'un motif de segments.

| Première observation | Seconde observation | Octet `+7` | Octet `+8` |
| ---: | ---: | ---: | ---: |
| 0 | 0 | `0x00` | `0x00` |
| 0 | 1 | `0x00` | `0x80` |
| 1 | 0 | `0x80` | `0x00` |
| 1 | 1 | `0x00` | `0x00` |

Le résultat est équivalent au pseudo-C suivant, à partir de deux observations déjà lues.

```c
void projeter_indicateurs(bool premier, bool second, uint8_t sortie[2])
{
    sortie[0] = premier && !second ? 0x80 : 0;
    sortie[1] = second && !premier ? 0x80 : 0;
}
```

Le mot GPIO n'est pas modifié dans ce calcul. Les deux observations proviennent de deux lectures distinctes.

## Intégration dans le rafraîchissement du tableau de bord

`0x008140F4` appelle cette projection à chaque mise à jour des indicateurs communs. Les instructions à `0x0081412E` et `0x00814134` lisent respectivement les octets `+8` et `+7` précités. Elles les enregistrent dans les emplacements 9 et 10 des 21 fiches du tableau de segments.

Le regroupement à `0x0081A6B2` applique ensuite la logique de clignotement des fiches et combine leurs motifs avec ceux des autres emplacements.

| Octet du contexte | Emplacement | Groupe de segments |
| --- | ---: | --- |
| `+7` | 10 | OR avec l'emplacement 13, après la commande de groupe `0xC6`. |
| `+8` | 9 | OR avec l'emplacement 14, après la commande de groupe `0xC2`. |

Cette disposition est compatible avec deux pictogrammes de direction distincts. L'affectation physique des pictogrammes et le sens des lignes restent à mesurer sur une carte. Les groupes et la composition logique des motifs sont établis dans le firmware. [Vues locales](vues-locales.md) · [Rendu des groupes](telemetrie-sortante.md#afficheur-et-possibilités-confirmées)

## Comparaisons Thumb

Le banc utilise un mot GPIO synthétique en mémoire privée. Les **1 024 lectures masquées** de `0x0081427E` vérifient les deux résultats booléens et la conservation du mot. Les **1 024 projections** de `0x008136F8` couvrent les quatre combinaisons nominales, avec des états variés des autres bits et du contenu précédent des deux octets. Elles vérifient également l'ordre des deux masques, la taille et le nombre des lectures.

Les **1 024 rendus** suivent les deux octets à travers `0x008140F4` puis les deux groupes de `0x0081A6B2`, avec des motifs synthétiques dans les autres fiches et les emplacements actifs. Les autres producteurs d'indicateurs communs et la sortie matérielle sont simulés. Le banc vérifie aussi la conservation des champs voisins. [Vérificateur](verifier_indicateurs_gpio_ble.py)

```powershell
python analyse-ble/verifier_indicateurs_gpio_ble.py
```
