#include <stdbool.h>
#include <stdint.h>

/* 0x00834BD8. Le signe est absent de la classification. */
uint32_t ble_classer_binary64(uint64_t bits)
{
    const uint32_t exposant = (uint32_t)(bits >> 52) & 0x7FF;
    const bool fraction_non_nulle = (bits & UINT64_C(0x000FFFFFFFFFFFFF)) != 0;

    if (exposant == 0)
        return fraction_non_nulle ? 4 : 0;
    if (exposant == 0x7FF)
        return fraction_non_nulle ? 7 : 3;
    return 5;
}

/* 0x00834C08. Prédicat ASCII sur le mot entier. */
uint32_t ble_est_chiffre_decimal(uint32_t caractere)
{
    return caractere - '0' < 10;
}

/* 0x00829F98. Le firmware compare à la base après le repli de casse. */
uint32_t ble_valeur_chiffre(uint32_t caractere, uint32_t base)
{
    uint32_t valeur = caractere < ':' ? caractere - '0' : caractere;
    const uint32_t majuscule = valeur & ~UINT32_C(0x20);

    if (majuscule >= 'A')
        valeur = majuscule - ('A' - 10);
    return valeur < base ? valeur : UINT32_MAX;
}

/* 0x0082A210. La routine Thumb trouve la table dans le contexte RAM. */
uint32_t ble_classe_basse(const uint8_t table[256], uint32_t caractere)
{
    return table[caractere] & 1;
}

/* 0x00829FB4. Lit l'ancien emplacement et met le curseur à jour. */
uint32_t ble_lire_puis_avancer(const uint8_t **curseur, int32_t pas)
{
    const uint8_t *const ancien = *curseur;
    const uint32_t valeur = *ancien;

    *curseur = ancien + pas;
    return valeur;
}

/* 0x0082A154. Le quotient revient dans r1:r0 et le reste dans r3:r2.
   Les additions de la valeur décalée approchent la division par dix.
   Le résidu corrige ensuite une approximation inférieure d'une unité. */
uint64_t ble_diviser_par_dix(uint64_t dividende, uint64_t *reste)
{
    uint64_t approximation = dividende - (dividende >> 2);
    approximation += approximation >> 4;
    approximation += approximation >> 8;
    approximation += approximation >> 16;
    approximation += approximation >> 32;

    uint64_t quotient = approximation >> 3;
    uint64_t residu = dividende - quotient * 10;
    if (residu >= 10) {
        ++quotient;
        residu -= 10;
    }
    *reste = residu;
    return quotient;
}

/* 0x0082A618. Le caractère courant est consommé dès qu'un chiffre est admis.
   Le mot d'erreur représente la cellule du contexte de bibliothèque du BLE. */
uint32_t ble_lire_entier_non_signe(const uint8_t *texte, const uint8_t **fin,
                                  uint32_t base, uint32_t *erreur)
{
    const uint8_t *curseur = texte;
    bool chiffre_lu = false;
    bool depassement = false;

    if (*curseur == '0') {
        chiffre_lu = true;
        ++curseur;
        if ((*curseur == 'x' || *curseur == 'X') && (base == 0 || base == 16)) {
            chiffre_lu = false;
            ++curseur;
            base = 16;
        } else if (base == 0) {
            base = 8;
        }
    } else if (base == 0) {
        base = 10;
    }

    uint32_t bas = 0;
    uint32_t haut = 0;
    for (;;) {
        const uint32_t chiffre = ble_valeur_chiffre(*curseur, base);
        if (chiffre > INT32_MAX)
            break;
        const uint32_t produit_bas = base * bas + chiffre;
        bas = produit_bas & UINT16_MAX;
        haut = base * haut + (produit_bas >> 16);
        depassement |= haut > UINT16_MAX;
        chiffre_lu = true;
        ++curseur;
    }

    if (fin != 0)
        *fin = chiffre_lu ? curseur : texte;
    if (depassement) {
        *erreur = 2;
        return UINT32_MAX;
    }
    return haut << 16 | bas;
}

/* 0x0082A020. Le premier octet de classe basse nulle peut être un signe. */
int32_t ble_lire_entier_signe(const uint8_t *texte, const uint8_t **fin, uint32_t base,
                             const uint8_t table[256], uint32_t *erreur)
{
    const uint8_t *chiffres = texte;
    while (*chiffres != 0 && ble_classe_basse(table, *chiffres))
        ++chiffres;

    const bool negatif = *chiffres == '-';
    if (negatif || *chiffres == '+')
        ++chiffres;
    const uint32_t module = ble_lire_entier_non_signe(chiffres, fin, base, erreur);
    if (fin != 0 && *fin == chiffres)
        *fin = texte;

    const uint32_t limite = negatif ? UINT32_C(0x80000000) : INT32_MAX;
    if (module > limite) {
        *erreur = 2;
        return negatif ? INT32_MIN : INT32_MAX;
    }
    return negatif ? (int32_t)-(int64_t)module : (int32_t)module;
}

/* 0x00829314. L'enveloppe décimale préserve le mot d'erreur. */
int32_t ble_lire_decimal(const uint8_t *texte, const uint8_t table[256], uint32_t *erreur)
{
    const uint32_t erreur_initiale = *erreur;
    const int32_t resultat = ble_lire_entier_signe(texte, 0, 10, table, erreur);
    *erreur = erreur_initiale;
    return resultat;
}
