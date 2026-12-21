# Variation de la tension pendant les phases de veille du BMS

L'image BMS `DEPRD5C` du paquet MCU `0007` calcule un indice de baisse de la somme des tensions des treize cellules lors d'un suivi lié aux réveils RTC. Le résultat alimente le mot `0x20000F81`, à l'origine de l'octet 7 du groupe BMS `0x60`. La signification physique et l'usage de cet indice en vieillissement restent à établir. [Relevé REA](preuves-rea-variation-tension-bms.json)

## Origine et mise à jour de la référence

Le calcul du résumé des cellules à `0x08007134` additionne les treize mesures et écrit le résultat à `0x20000F2C`. `0x080129C4` recopie le mot de somme à `0x20000F95`. Au passage par la branche 0 de la machine d'états du BMS, `0x080194FC` remet deux compteurs à zéro et prend une copie de la somme courante à `0x20000010`. C'est la référence de tension. [Résumé des cellules](revue-fonctions-principales.md#des-lectures-individuelles-au-contrôle-de-démarrage)

La routine de suivi `0x080132BC` est appelée par `0x08012A20`, dans le traitement `0x08014530` admis en modes BMS 0 et 1. Ce traitement est prévu une fois par seconde dans l'ordonnanceur. L'actualisation de l'indice dépend cependant d'un compteur distinct, lié aux réveils.

- `0x08005168`, appelée par le rappel d'interruption RTC, cumule la valeur d'intervalle de réveil mémorisée dans un compteur temporaire de 16 bits. Il livre un événement de groupe et remet ce compteur temporaire à zéro lorsque sa valeur dépasse strictement 600.
- Le passage à `0x08013154` ne compte qu'un événement de groupe traité par l'état de veille. Il incrémente le compteur `0x2000000C`. Le producteur `0x080132BC` attend 2 160 groupes avant d'effectuer une mesure et réinitialise alors ce compteur.

Avec l'intervalle programmé à 5 sur le chemin de veille étudié, un groupe représente 121 événements d'intervalle, soit 605 unités de durée programmée. Une période complète représente ainsi 1 306 800 unités (15 j 3 h si chaque unité représente une seconde). La cadence et le temps de veille effectif restent à mesurer sur une carte. [Rappels programmés du BMS](image-principale.md#démarrage-et-tâches)

## Calcul de l'indice

À chaque échéance, si la somme courante est supérieure ou égale à la référence, le BMS la mémorise et conserve l'indice précédent. Si la somme courante est inférieure, il conserve la référence et calcule une valeur à partir de la différence positive. Le facteur de normalisation vaut 18 200 dans l'échelle de tension utilisée par le résumé.

```c
uint32_t variation_tension(uint32_t *groupes, uint32_t *reference,
                           uint32_t somme, uint32_t *variation)
{
    if (*groupes < 2160)
        return 0;
    *groupes = 0;

    if (somme >= *reference) {
        *reference = somme;
        return 0;
    }

    uint32_t difference = *reference - somme;
    uint32_t indice = (difference * 10000u) / 18200u;
    *variation = indice < 40u ? 40u : (indice > 10000u ? 10000u : indice);
    marquer_donnee_actualisee();
    return difference;
}
```

Le quotient est tronqué. La multiplication du Thumb se fait sur 32 bits. Dans le chemin de baisse, le BMS pose aussi un marqueur de mise à jour de la donnée persistante. La référence n'est pas ramenée vers le bas lors de ces mesures, elle reste donc la plus haute des sommes mémorisées aux échéances depuis l'initialisation du suivi.

## Format de lecture du groupe 0x60

Le fragment `0x08015888–0x080158BC` borne le mot en RAM à 120–10 000, puis prend son octet bas avant de le diviser par 40. La projection donne ainsi un octet compris entre 0 et 6, avec un résultat qui dépend du rebouclage de l'octet bas. Cette deuxième borne intervient au moment de publier le groupe. La propriété BLE texte de métadonnées 4/7 restitue ce champ dans sa huitième paire hexadécimale. [Format du groupe](capacite-publiee-bms.md#cumuls-de-décharge-et-les-dix-octets-de-métadonnées)

Par exemple, une somme de référence de 52 000 et une somme courante de 51 500 donnent une différence de 500 et un quotient de 274. L'octet bas de 274 est 18, ce qui produit zéro après la division par 40. Le format publié possède donc une résolution et une plage différentes du calcul interne.

## Comparaison hors matériel

Le vérificateur utilise les instructions de l'image d'origine dans Unicorn 2.1.4 et des mots de mesure synthétiques. Les **4 354 cas** de variation couvrent les échéances, la conservation de la référence, les bornes du quotient et la publication du marqueur. Les **7 cas** d'initialisation comparent la copie des références et la remise à zéro des deux compteurs. Les **10 002 projections** comparent la totalité de l'intervalle de sortie du calcul, ses bornes et les octets voisins du bloc de métadonnées. Le suivi des événements RTC a été établi par lecture des fonctions et sa cadence réelle n'a pas été mesurée.

[Modèle et vérificateur](verifier_variation_tension_bms.py) · [Désassemblage REA](preuves-rea-variation-tension-bms.json)
