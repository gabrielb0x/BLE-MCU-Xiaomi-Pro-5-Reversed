# BLE 2.7.0_0015 · Codes et champs masqués du RomPatch 2

Sur la Xiaomi Electric Scooter 5 Pro, `0x0021BCAE` calcule quatre codes et les conserve en RAM. Le rappel `0x0021BD44` relit deux de ces octets dans le cache et les réapplique. Il peut aussi appliquer un champ distinct de six bits extrait de la structure de configuration. Les trois routines transmettent des indices, masques et valeurs à une fonction indirecte. Le périphérique physique et les unités des mesures restent à identifier. [Relevés REA](preuves-rea-rompatch-registres-masques.json)

## Calcul et mise en cache

`0x0021BCAE` appelle le [sélecteur de table](rompatch-utilitaires.md#mise-à-léchelle-avant-la-sélection) `0x0021BBF0` quatre fois. À chaque passage, le Thumb écrit l’octet bas du résultat dans le cache à `0x00206958`, puis transmet le résultat décalé à la fonction chargée depuis le mot RAM `0x002005EC`. La dernière valeur est tronquée à 16 bits après le décalage. Le rappel reçoit toujours le masque en argument séparé.

| Choix | Mesure brute | Décalage dans le cache | Index transmis | Masque transmis | Valeur transmise |
| ---: | ---: | ---: | ---: | ---: | --- |
| 9 | 1 880 | `+2` | `0x20` | `0x0060` | `code << 5` |
| 11 | 12 010 | `+3` | `0x20` | `0x0380` | `code << 7` |
| 10 | 1 040 | `+1` | `0x27` | `0x0038` | `code << 3` |
| 12 | 1 637 | `+0` | `0x28` | `0xF000` | `(code << 12) & 0xFFFF` |

Le relevé couvre les quatre appels au sélecteur entre `0x0021BCB6` et `0x0021BCFE`. Le site qui déclenche `0x0021BCAE` reste à localiser. [Désassemblage](preuves-rea-rompatch-registres-masques.json)

```c
void calculer_codes(void) // 0x0021BCAE
{
    uint32_t code = selectionner(9, 1880);
    ecrire8(0x0020695A, (uint8_t)code);
    rappel(0x002005EC, 0x20, 0x0060, code << 5);

    code = selectionner(11, 12010);
    ecrire8(0x0020695B, (uint8_t)code);
    rappel(0x002005EC, 0x20, 0x0380, code << 7);

    code = selectionner(10, 1040);
    ecrire8(0x00206959, (uint8_t)code);
    rappel(0x002005EC, 0x27, 0x0038, code << 3);

    code = selectionner(12, 1637);
    ecrire8(0x00206958, (uint8_t)code);
    rappel(0x002005EC, 0x28, 0xF000, (code << 12) & 0xFFFFu);
}
```

## Structure de configuration et rappel

`0x0021BD1A` suit le pointeur stocké à `0x0020695C`. Si le bit 5 de l’octet `+2` de la structure est à un, la routine retourne immédiatement. Sinon, elle prend l’octet `+0x5A` et place ses bits `[2:0]` et `[6:4]` dans les bits `[6:4]` et `[9:7]` de la valeur envoyée avec l’index `0x23` et le masque `0x03F0`. L’instruction à `0x0021BD96` appelle cette routine depuis le rappel de réapplication.

Le premier RomPatch installe le pointeur Thumb `0x0021BD45` dans le mot RAM `0x00200958`. Le code à `0x00001FEE–0x00001FF2` charge les littéraux `0x2040` et `0x2044`, puis réalise l’affectation. Le site qui appelle ce pointeur reste à localiser. [Installation de la table](rompatch-tables-rappels.md)

Le pseudo-code ci-dessous suit l’ordre des appels. `rappel(slot, ...)` recharge le pointeur au moment de l’appel. Les opérations `lire8`, `lire16` et `lire32` consultent l’état du modèle.

```c
void appliquer_champ_compact(void) // 0x0021BD1A
{
    uint32_t configuration = lire32(0x0020695C);
    if (lire8(configuration + 2) & 0x20u)
        return;

    uint32_t compact = lire8(configuration + 0x5A);
    uint32_t valeur = ((compact & 7u) | ((compact >> 1) & 0x38u)) << 4;
    rappel(0x002005EC, 0x23, 0x03F0, valeur);
}

void reappliquer_codes(void) // 0x0021BD44
{
    rappel(0x00200950);
    rappel(0x0020095C, lire32(0x002009AC), lire16(0x00200940));
    if (lire8(0x002028F3) == 0x29)
        rappel(0x002005BC, 0x26, 0x3A14);

    rappel(0x002005EC, 0x27, 0x0038, (uint32_t)lire8(0x00206959) << 3);
    rappel(0x002005EC, 0x28, 0xF000, ((uint32_t)lire8(0x00206958) << 12) & 0xFFFFu);
    appliquer_champ_compact();

    rappel(0x0020095C, 0x002064C0, 10);
    rappel(0x002005C4, 3, 0x6F, 1, lire16(0x00201E12));
    rappel(0x002068FC, 16);
    rappel(0x0020094C);
}
```

## Comparaison Thumb

Unicorn 2.1.4 a exécuté les instructions du fichier `xiaomi.scooter.5pro-ble-2.7.0_0015.bin` dans un espace mémoire synthétique. Le banc a substitué le sélecteur et les cibles indirectes pour comparer leurs arguments, leur ordre et l’état du cache.

| Entrée | Cas en accord | Observations comparées |
| --- | ---: | --- |
| `0x00001FB8` | 1 | Affectation du pointeur Thumb à `0x00200958`. |
| `0x0021BCAE` | 256 | Arguments du sélecteur, quatre écritures de cache avant appel, décalages et ordre des appels. |
| `0x0021BD1A` | 512 | Les 256 octets possibles pour chacun des deux états du bit 5. |
| `0x0021BD44` | 1 024 | Les 256 octets pour chacun des deux états du bit 5 et chaque branche du test sur `0x29`. Traces complètes et contenu du cache préservé. |

L’effet électrique des rappels et le moment de leur exécution sur l’appareil restent à déterminer.
