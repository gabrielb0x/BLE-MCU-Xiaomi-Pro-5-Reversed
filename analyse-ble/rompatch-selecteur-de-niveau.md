# Sélection d’un niveau dans le RomPatch BLE

Dans la première plage lisible du BLE `2.7.0_0015` de la Xiaomi Electric Scooter 5 Pro, le rappel `0x1D34` peut recalculer le demi-octet haut du champ de configuration `0x0020034D`. Le calcul de `0x0438` utilise deux mots en RAM et une fiche fournie par la ROM. Les adresses de code ci-dessous sont les offsets dans le conteneur. [Relevé REA](preuves-rea-rompatch-selecteur-de-niveau.json)

## Installation et condition d’appel

- À `0x1DA6`, la routine d’installation `0x1D9A` construit le pointeur Thumb de `0x1D34`. Avec le code mappé à `0x10000000`, l’écriture à `0x1DAC` place `0x10001D35` dans le slot `0x00201340`.
- Le rappel `0x1D34` appelle le relais `0x2D20`, qui saute en ROM à `0x0000BF3A`. Il appelle `0x0438` si le résultat non signé de la ROM vaut au moins `4` et si le bit 3 du champ `0x0020034D` est à `1`. Le rappel renvoie `0` dans les trois chemins.
- `0x0438` passe l’adresse d’un pointeur local au relais `0x2A14`, qui saute en ROM à `0x0000A9A8`. Le pointeur de fiche fourni par la ROM donne un octet à `+0`, une référence non signée sur 32 bits à `+4` et un niveau sur 8 bits à `+8`.

## Calcul du niveau

La base de configuration est `0x00200164`. Si les deux mots en RAM aux offsets `+0x288` et `+0x28C` sont non nuls, la routine les prend pour opérandes. Sinon, elle prend les mots à `+0x280` et `+0x284`. La valeur comparée est leur somme moins `0x800000`, avec arithmétique sur 32 bits. Le pseudo-code ci-après commence après la lecture de ces opérandes et de la fiche. `LSL32` et `UDIV` désignent les opérations Thumb sur 32 bits. [Relevé REA](preuves-rea-rompatch-selecteur-de-niveau.json)

```c
uint8_t recalculer_champ(uint8_t champ, uint32_t valeur,
                        uint32_t reference, uint8_t marque, uint8_t niveau)
{
    uint8_t selection = 0;

    if (niveau == 0xFF)
        return champ;

    if (valeur == reference) {
        selection = niveau;
    } else if (marque == 0x7F && valeur >= (reference >> 1)) {
        selection = (uint8_t)(niveau - 1);
    } else if (marque != 0xFF && marque != 0x7F) {
        uint32_t diviseur = LSL32(1, niveau - 1);

        for (uint32_t indice = 1; indice < niveau; indice++) {
            uint32_t quotient = UDIV(reference, diviseur);
            uint32_t minimum = LSL32(quotient, indice - 1);
            uint32_t limite = LSL32(quotient, indice);

            if (valeur >= minimum && valeur < limite) {
                selection = (uint8_t)indice;
                break;
            }
        }
    }

    return (uint8_t)((champ & 0x0F) | ((selection & 0x0F) << 4));
}
```

La division entière intervient avant les décalages qui définissent les seuils. La borne inférieure est incluse et la borne supérieure est exclue. À `0x04C0`, `BFI` insère la sélection dans les bits 4 à 7. Le niveau `0xFF` emprunte le retour direct à `0x04C8` et évite l’écriture. Le sens physique des deux mots, l’origine de la fiche et le contexte d’appel du slot restent à établir.

## Vérification hors ligne

Quinze scénarios ont exécuté les instructions Thumb du firmware dans Unicorn 2.1.4, avec des données synthétiques en RAM et les deux relais ROM simulés. Douze scénarios couvrent le calcul, dont le niveau `0xFF`, l’égalité avec la référence, les deux replis vers la paire de secours et les deux marques spéciales. Trois scénarios couvrent les conditions du rappel et son retour à `0`. Un essai supplémentaire a exécuté `0x1D9A` et vérifié la valeur du slot installé.

| Cas | Résultat observé pour un champ initial `0xAB` |
| --- | --- |
| Niveau `0xFF` | `0xAB` |
| Valeur égale à la référence et niveau `4` | `0x4B` |
| Marque `0x7F`, référence `80`, niveau `4`, valeur `40` | `0x3B` |
| Marque ordinaire, référence `80`, niveau `4`, valeurs `10` puis `20` | `0x1B` puis `0x2B` |
| Marque ordinaire, référence `87`, niveau `4`, valeurs `40` puis `82` | `0x3B` puis `0x0B` |
