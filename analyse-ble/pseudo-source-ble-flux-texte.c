#include <stdint.h>

typedef void (*EcrireOctet)(uint32_t octet, uint8_t **curseur);
typedef uint32_t (*FormaterTexte)(const uint8_t *format, const uint32_t *arguments,
                                uint8_t **curseur, EcrireOctet ecrire);

/* 0x00829E88. Un zéro est lu comme tout autre octet. */
uint8_t ble_flux_lire_octet(const uint8_t **curseur)
{
    const uint8_t *position = *curseur;
    *curseur = position + 1;
    return *position;
}

/* 0x00829EB8. Seuls les huit bits de poids faible sont stockés. */
void ble_flux_ecrire_octet(uint32_t octet, uint8_t **curseur)
{
    uint8_t *position = *curseur;
    *position = (uint8_t)octet;
    *curseur = position + 1;
}

/* 0x00829E92. L'hôte injecte le formateur qui consomme le contexte. */
uint32_t ble_flux_formater(const uint8_t *format, uint8_t **curseur, const uint32_t *arguments,
                          EcrireOctet ecrire, FormaterTexte formater)
{
    return formater(format, arguments, curseur, ecrire);
}

/* 0x00828BB0. arguments représente le pointeur fourni dans r2. */
uint32_t ble_flux_formater_chaine(uint8_t *destination, const uint8_t *format,
                                 const uint32_t *arguments, FormaterTexte formater)
{
    uint8_t *curseur = destination;
    const uint32_t resultat =
        ble_flux_formater(format, &curseur, arguments, ble_flux_ecrire_octet, formater);
    ble_flux_ecrire_octet(0, &curseur);
    return resultat;
}

/* 0x00828BD4. Les deux premiers mots variadiques suivent le format dans
   l'ABI Thumb. Le modèle reçoit la liste déjà rassemblée par l'appelant. */
uint32_t ble_flux_formater_variadique(uint8_t *destination, const uint8_t *format,
                                     const uint32_t *mots_variadiques, FormaterTexte formater)
{
    return ble_flux_formater_chaine(destination, format, mots_variadiques, formater);
}
