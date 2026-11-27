#include <stdint.h>
#include <string.h>

static uint16_t lire16(const uint8_t *octets)
{
    return octets[0] | (uint16_t)octets[1] << 8;
}

static uint32_t lire32(const uint8_t *octets)
{
    return octets[0] | (uint32_t)octets[1] << 8 | (uint32_t)octets[2] << 16
         | (uint32_t)octets[3] << 24;
}

static void ecrire16(uint8_t *octets, uint16_t valeur)
{
    octets[0] = (uint8_t)valeur;
    octets[1] = (uint8_t)(valeur >> 8);
}

static void ecrire32(uint8_t *octets, uint32_t valeur)
{
    ecrire16(octets, (uint16_t)valeur);
    ecrire16(octets + 2, (uint16_t)(valeur >> 16));
}

static uint32_t decalage_droite_logique(uint32_t mot, uint8_t distance)
{
    return distance < 32 ? mot >> distance : 0;
}

static uint32_t decalage_gauche(uint32_t mot, uint8_t distance)
{
    return distance < 32 ? mot << distance : 0;
}

static uint32_t decalage_droite_signe(uint32_t mot, uint8_t distance)
{
    const uint32_t signe = 0u - (mot >> 31);
    if (distance >= 32)
        return signe;
    return ((mot ^ signe) >> distance) ^ signe;
}

/* 0x00828B88. Les décalages par registre Thumb prennent l'octet bas. */
uint64_t ble_decaler_signe_64(uint64_t bits, uint32_t distance)
{
    const uint32_t haut = (uint32_t)(bits >> 32);
    const uint32_t distance_haut = distance - 32;
    uint32_t resultat_bas;
    uint32_t resultat_haut;

    if ((distance_haut & UINT32_C(0x80000000)) != 0) {
        resultat_bas = decalage_droite_logique((uint32_t)bits, (uint8_t)distance)
                     | decalage_gauche(haut, (uint8_t)(32u - distance));
        resultat_haut = decalage_droite_signe(haut, (uint8_t)distance);
    } else {
        resultat_bas = decalage_droite_signe(haut, (uint8_t)distance_haut);
        resultat_haut = decalage_droite_signe(haut, 31);
    }
    return (uint64_t)resultat_haut << 32 | resultat_bas;
}

/* Les offsets suivants partent de 0x00208588, soit le littéral 0x00208608 moins 0x80. */

/* 0x00815370. Deux mots et un demi-mot en fin de bloc. */
void ble_effacer_mesures_auxiliaires(uint8_t *etat)
{
    memset(etat + 0x90, 0, 10);
}

/* 0x0081537C. Quatre mots avant les valeurs publiées. */
void ble_effacer_etat_intermediaire(uint8_t *etat)
{
    memset(etat + 0x28, 0, 16);
}

/* 0x0081538C. L'octet qui suit chaque champ de décalage est conservé. */
void ble_initialiser_filtres_analogiques(uint8_t *etat)
{
    memset(etat + 0x38, 0, 20);
    ble_effacer_etat_intermediaire(etat);
    memset(etat + 0x50, 0, 30);
    memset(etat + 0x70, 0, 30);
    etat[0x6E] = 3;
    etat[0x8E] = 3;
}

/* 0x00815550. Le mot préparé est tronqué avant son extension à 64 bits. */
void ble_filtrer_echantillon(uint32_t mesure, uint8_t *filtre)
{
    const uint8_t dec = filtre[0x1E];
    const uint32_t mesure_preparee = decalage_gauche(mesure, dec);
    const uint64_t ancien = (uint64_t)lire32(filtre + 4) << 32 | lire32(filtre);
    const uint64_t residue = mesure_preparee - ancien;
    const uint64_t nouveau = ancien + ble_decaler_signe_64(residue, dec);

    ecrire32(filtre + 0x18, mesure_preparee);
    ecrire32(filtre, (uint32_t)nouveau);
    ecrire32(filtre + 4, (uint32_t)(nouveau >> 32));
    ecrire16(filtre + 0x1C, (uint16_t)ble_decaler_signe_64(nouveau, dec));
}

/* 0x00815582. Les valeurs d'acquisition injectées sont les trois demi-mots
   situés après la conversion, au retour de 0x008154AC. */
void ble_traiter_mesures_analogiques(uint8_t *etat, const uint16_t mesures[3])
{
    ecrire16(etat + 0x1C, mesures[0]);
    ecrire16(etat + 0x1E, mesures[1]);
    ecrire16(etat + 0x20, mesures[2]);
    ble_filtrer_echantillon(mesures[1], etat + 0x50);
    ecrire16(etat + 0x38, lire16(etat + 0x6C));
    ble_filtrer_echantillon(mesures[0], etat + 0x70);
    ecrire16(etat + 0x3A, lire16(etat + 0x8C));

    const uint16_t compteur = lire16(etat + 8);
    if (compteur < 8) {
        ecrire32(etat + 0x18, lire32(etat + 0x18) + mesures[2]);
        ++etat[1];
        ++etat[0];
        ++etat[2];
        ecrire16(etat + 8, compteur + 1);
    } else {
        ecrire16(etat + 0x3C, (uint16_t)(lire32(etat + 0x10) >> 3));
        ecrire16(etat + 0x3E, (uint16_t)(lire32(etat + 0x18) >> 3));
        memset(etat + 0x10, 0, 12);
        memset(etat, 0, 3);
        ecrire16(etat + 8, 0);
    }
}
