/*
 * MCU 0007, image secondaire SZMC-ES-ZM-0283M.
 * Bibliothèque d'exécution Thumb reconstruite depuis les octets d'origine.
 * Les structures représentent les registres de résultat, au lieu d'imposer
 * à la compilation hôte la convention d'appel particulière du firmware.
 * Les noms décrivent les comportements observés.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef struct {
    uint32_t quotient;
    uint32_t reste;
} Division32;

typedef struct {
    uint64_t quotient;
    uint64_t reste;
} Division64;

/* 0x00E8. Retour en r0 (quotient) et r1 (reste). */
Division32 diviser_non_signe_32(uint32_t dividende, uint32_t diviseur)
{
    uint32_t quotient = 0;
    for (int bit = 31; bit >= 0; --bit) {
        if ((dividende >> bit) >= diviseur) {
            dividende -= diviseur << bit;
            quotient |= UINT32_C(1) << bit;
        }
    }
    return (Division32){quotient, dividende};
}

/* 0x0114. Division signée sur motifs de bits, y compris -2^31. */
Division32 diviser_signe_32(uint32_t dividende, uint32_t diviseur)
{
    bool dividende_negatif = (dividende >> 31) != 0;
    bool diviseur_negatif = (diviseur >> 31) != 0;
    Division32 resultat = diviser_non_signe_32(
        dividende_negatif ? 0u - dividende : dividende,
        diviseur_negatif ? 0u - diviseur : diviseur);

    if (dividende_negatif != diviseur_negatif) {
        resultat.quotient = 0u - resultat.quotient;
    }
    if (dividende_negatif) {
        resultat.reste = 0u - resultat.reste;
    }
    return resultat;
}

/* 0x013C. Retour en r0/r1 (quotient) et r2/r3 (reste). */
Division64 diviser_non_signe_64(uint64_t dividende, uint64_t diviseur)
{
    uint64_t quotient = 0;
    for (int bit = 63; bit >= 0; --bit) {
        if ((dividende >> bit) >= diviseur) {
            dividende -= diviseur << bit;
            quotient |= UINT64_C(1) << bit;
        }
    }
    return (Division64){quotient, dividende};
}

/* 0x019C. Le reste est remis au signe du dividende. */
Division64 diviser_signe_64(uint64_t dividende, uint64_t diviseur)
{
    bool dividende_negatif = (dividende >> 63) != 0;
    bool diviseur_negatif = (diviseur >> 63) != 0;
    Division64 resultat = diviser_non_signe_64(
        dividende_negatif ? 0u - dividende : dividende,
        diviseur_negatif ? 0u - diviseur : diviseur);

    if (dividende_negatif != diviseur_negatif) {
        resultat.quotient = 0u - resultat.quotient;
    }
    if (dividende_negatif) {
        resultat.reste = 0u - resultat.reste;
    }
    return resultat;
}

/* 0x01E8. Copie croissante, par mots lorsque les deux adresses sont alignées. */
void copier_vers_adresses_croissantes(void *destination, const void *source, size_t taille)
{
    uint8_t *sortie = destination;
    const uint8_t *entree = source;
    if ((((uintptr_t)sortie | (uintptr_t)entree) & 3u) == 0) {
        while (taille >= 4) {
            uint32_t mot;
            memcpy(&mot, entree, sizeof mot);
            memcpy(sortie, &mot, sizeof mot);
            entree += sizeof mot;
            sortie += sizeof mot;
            taille -= sizeof mot;
        }
    }
    while (taille != 0) {
        *sortie++ = *entree++;
        --taille;
    }
}

/* 0x020C. Seuls les huit bits de poids faible sont utilisés. */
void remplir_octets(void *destination, size_t taille, unsigned valeur)
{
    uint8_t *sortie = destination;
    for (size_t i = 0; i < taille; ++i) {
        sortie[i] = (uint8_t)valeur;
    }
}

/* 0x021A. Fixe l'octet à zéro et branche vers 0x020C. */
void mettre_octets_a_zero(void *destination, size_t taille)
{
    remplir_octets(destination, taille, 0);
}

/* 0x021E. Réordonne taille et valeur et retourne la destination initiale. */
void *remplir_et_retourner_destination(void *destination, int valeur, size_t taille)
{
    remplir_octets(destination, taille, (unsigned)valeur);
    return destination;
}

/*
 * LSLS, LSRS et ASRS utilisent les huit bits bas du registre de décalage.
 * En C, une distance de 32 ou plus doit être traitée avant le décalage.
 */
static uint32_t lsl_mot(uint32_t valeur, uint32_t distance)
{
    distance &= 0xFFu;
    return distance < 32 ? valeur << distance : 0;
}

static uint32_t lsr_mot(uint32_t valeur, uint32_t distance)
{
    distance &= 0xFFu;
    return distance < 32 ? valeur >> distance : 0;
}

static uint32_t asr_mot(uint32_t valeur, uint32_t distance)
{
    distance &= 0xFFu;
    uint32_t masque_signe = 0u - (valeur >> 31);
    if (distance >= 32) {
        return masque_signe;
    }
    return ((valeur ^ masque_signe) >> distance) ^ masque_signe;
}

static uint64_t joindre_mots(uint32_t bas, uint32_t haut)
{
    return ((uint64_t)haut << 32) | bas;
}

static bool branche_decalage_long(uint32_t distance)
{
    /* Comparaison signée CMP/BGE dans le binaire. */
    return (distance >> 31) == 0 && distance >= 32;
}

/* 0x0800. Décalage logique gauche du couple r1:r0. */
uint64_t decaler_gauche_64(uint64_t valeur, uint32_t distance)
{
    uint32_t bas = (uint32_t)valeur;
    uint32_t haut = (uint32_t)(valeur >> 32);
    if (branche_decalage_long(distance)) {
        return joindre_mots(0, lsl_mot(bas, distance - 32u));
    }
    return joindre_mots(lsl_mot(bas, distance),
                        lsl_mot(haut, distance) | lsr_mot(bas, 32u - distance));
}

/* 0x0820. Décalage logique droit. */
uint64_t decaler_droite_64(uint64_t valeur, uint32_t distance)
{
    uint32_t bas = (uint32_t)valeur;
    uint32_t haut = (uint32_t)(valeur >> 32);
    if (branche_decalage_long(distance)) {
        return lsr_mot(haut, distance - 32u);
    }
    return joindre_mots(lsr_mot(bas, distance) | lsl_mot(haut, 32u - distance),
                        lsr_mot(haut, distance));
}

/* 0x0842. Décalage arithmétique droit et propagation du signe. */
uint64_t decaler_droite_signee_64(uint64_t valeur, uint32_t distance)
{
    uint32_t bas = (uint32_t)valeur;
    uint32_t haut = (uint32_t)(valeur >> 32);
    if (branche_decalage_long(distance)) {
        bas = asr_mot(haut, distance - 32u);
        return joindre_mots(bas, asr_mot(haut, 31) | asr_mot(bas, 31));
    }
    return joindre_mots(lsr_mot(bas, distance) | lsl_mot(haut, 32u - distance),
                        asr_mot(haut, distance));
}

/* 0x082A4. Compte les zéros de tête. Le résultat sur zéro vaut 32. */
unsigned compter_zeros_de_tete(uint32_t valeur)
{
    unsigned nombre = 32;
    for (unsigned pas = 16; pas != 0; pas >>= 1) {
        if ((valeur >> pas) != 0) {
            valeur >>= pas;
            nombre -= pas;
        }
    }
    return nombre - valeur;
}

/* 0x0868. Arrondi au plus proche avec bit retenu pair à mi-distance. */
uint32_t arrondir_avec_residu_32(uint32_t retenu, uint32_t residu)
{
    const uint32_t milieu = UINT32_C(1) << 31;
    if (residu >= milieu) {
        ++retenu;
        if (residu == milieu) {
            retenu &= ~UINT32_C(1);
        }
    }
    return retenu;
}

/* 0x08EA. Même règle sur le couple de mots et sa retenue. */
uint64_t arrondir_avec_residu_64(uint64_t retenu, uint64_t residu)
{
    const uint64_t milieu = UINT64_C(1) << 63;
    if (residu >= milieu) {
        ++retenu;
        if (residu == milieu) {
            retenu &= ~UINT64_C(1);
        }
    }
    return retenu;
}

/* 0x0878. Normalise la paire mantisse/résidu avant l'arrondi binary32. */
uint32_t normaliser_binary32(uint32_t haut, uint32_t bas, uint32_t signe, uint32_t exposant)
{
    if ((haut | bas) == 0) {
        return 0;
    }
    unsigned distance = compter_zeros_de_tete(haut);
    uint32_t mantisse = lsl_mot(haut, distance);
    if (bas != 0) {
        mantisse |= lsr_mot(bas, 32u - distance);
        if (lsl_mot(bas, distance) != 0) {
            mantisse |= 1u;
        }
    }
    uint32_t exposant_corrige = exposant - distance + 7u;
    if (exposant_corrige >> 31) {
        return 0;
    }
    uint32_t avant_arrondi = (exposant_corrige << 23) + (mantisse >> 8) + signe;
    return arrondir_avec_residu_32(avant_arrondi, mantisse << 24);
}

static const uint32_t signe_binary32 = UINT32_C(1) << 31;
static const uint32_t bit_implicite_binary32 = UINT32_C(1) << 23;

/* 0x0230. Addition binary32 avec alignement puis renormalisation. */
uint32_t additionner_binary32(uint32_t premier, uint32_t second)
{
    bool signes_opposes = ((premier ^ second) & signe_binary32) != 0;
    if ((premier & ~signe_binary32) < (second & ~signe_binary32)) {
        uint32_t temporaire = premier;
        premier = second;
        second = temporaire;
    }
    if ((second & ~signe_binary32) == 0) {
        return premier;
    }

    uint32_t signe_et_exposant = premier >> 23;
    uint32_t exposant = signe_et_exposant & 0xFFu;
    uint32_t ecart = exposant - ((second >> 23) & 0xFFu);
    if (ecart >= 32) {
        return arrondir_avec_residu_32(premier - signes_opposes, 1u - 2u * signes_opposes);
    }

    uint32_t petit = (second & 0x7FFFFFu) | bit_implicite_binary32;
    if (signes_opposes) {
        petit = 0u - petit;
    }
    uint32_t residu = lsl_mot(petit, 32u - ecart);
    uint32_t resultat = premier + asr_mot(petit, ecart);
    if ((resultat >> 23) != signe_et_exposant) {
        uint32_t prefixe = signe_et_exposant << 23;
        if (signes_opposes && ecart <= 1) {
            return normaliser_binary32(resultat - prefixe + bit_implicite_binary32,
                                       residu, prefixe & signe_binary32, exposant);
        }
        if (signes_opposes) {
            resultat = (((resultat - prefixe) << 1) + prefixe) | (residu >> 31);
            residu <<= 1;
        } else {
            residu = (residu >> 1) | (resultat << 31);
            resultat = ((resultat - prefixe + bit_implicite_binary32) >> 1) + prefixe;
        }
    }
    return arrondir_avec_residu_32(resultat, residu);
}

/* 0x02D2. Courte entrée Thumb qui change le signe de r1. */
uint32_t soustraire_binary32(uint32_t premier, uint32_t second)
{
    return additionner_binary32(premier, second ^ signe_binary32);
}

/* 0x02DA. Entrée symétrique, qui change le signe de r0. */
uint32_t soustraire_binary32_inverse(uint32_t premier, uint32_t second)
{
    return additionner_binary32(premier ^ signe_binary32, second);
}

/* 0x02E2. Produit des significandes avec regroupement des bits perdus. */
uint32_t multiplier_binary32(uint32_t premier, uint32_t second)
{
    if ((premier & ~signe_binary32) == 0 || (second & ~signe_binary32) == 0) {
        return 0;
    }
    uint32_t signe = (premier ^ second) & signe_binary32;
    int exposants = (int)((premier >> 23) & 0xFFu) + (int)((second >> 23) & 0xFFu);
    uint64_t produit = (uint64_t)((premier & 0x7FFFFFu) | bit_implicite_binary32) *
                       ((second & 0x7FFFFFu) | bit_implicite_binary32);
    uint32_t mantisse = (uint32_t)(produit >> 16);
    if ((produit & 0xFFFFu) != 0) {
        mantisse |= 1u;
    }
    int exposant = exposants - 127;
    if ((mantisse >> 31) == 0) {
        mantisse <<= 1;
        --exposant;
    }
    if (exposant < 0) {
        return signe;
    }
    uint32_t encodage = ((uint32_t)exposant << 24) + (mantisse >> 7) + 1u;
    uint32_t resultat = encodage >> 1;
    if ((mantisse & 0xFFu) == 0x80u) {
        resultat &= ~UINT32_C(1);
    }
    return resultat | signe;
}

/* 0x035C. Division des significandes, avec un reste pour l'arrondi. */
uint32_t diviser_binary32(uint32_t premier, uint32_t second)
{
    if ((premier & ~signe_binary32) == 0 || (second & ~signe_binary32) == 0) {
        return 0;
    }
    uint32_t signe = (premier ^ second) & signe_binary32;
    int exposant = (int)((premier >> 23) & 0xFFu) - (int)((second >> 23) & 0xFFu) + 126;
    uint32_t numerateur = (premier & 0x7FFFFFu) | bit_implicite_binary32;
    uint32_t denominateur = (second & 0x7FFFFFu) | bit_implicite_binary32;
    if (numerateur < denominateur) {
        numerateur <<= 1;
        --exposant;
    }
    if (exposant < 0) {
        return 0;
    }

    uint32_t mantisse = 0;
    for (uint32_t bit = bit_implicite_binary32; bit != 0; bit >>= 1) {
        if (numerateur >= denominateur) {
            numerateur -= denominateur;
            mantisse |= bit;
        }
        numerateur <<= 1;
    }
    uint32_t residu = 0;
    if (numerateur != 0) {
        if (numerateur == denominateur) {
            residu = signe_binary32;
        } else {
            residu = numerateur < denominateur ? 1u : UINT32_MAX - 1u;
        }
    }
    return arrondir_avec_residu_32(signe + ((uint32_t)exposant << 23) + mantisse, residu);
}

/* 0x0904. Regroupe les bits du mot bas avant l'arrondi binary64. */
uint64_t normaliser_binary64(uint64_t haut, uint64_t bas, uint64_t prefixe, uint32_t exposant)
{
    uint32_t mot_haut = (uint32_t)(haut >> 32);
    unsigned distance = mot_haut != 0 ? compter_zeros_de_tete(mot_haut)
                                      : 32u + compter_zeros_de_tete((uint32_t)haut);
    uint64_t mantisse = decaler_gauche_64(haut, distance);
    if ((mantisse | bas) == 0) {
        return mantisse;
    }
    if (bas != 0) {
        mantisse |= decaler_droite_64(bas, 64u - distance);
        if (decaler_gauche_64(bas, distance) != 0) {
            mantisse |= 1u;
        }
    }
    uint32_t exposant_corrige = exposant - distance + 10u;
    if (exposant_corrige >> 31) {
        return 0;
    }
    uint64_t avant_arrondi = ((uint64_t)exposant_corrige << 52) + (mantisse >> 11) + prefixe;
    return arrondir_avec_residu_64(avant_arrondi, mantisse << 53);
}

typedef struct {
    uint64_t haut;
    uint64_t bas;
} ProduitEtendu;

static ProduitEtendu multiplier_mots(uint64_t premier, uint64_t second)
{
    uint64_t gauche_haut = premier >> 32;
    uint64_t droite_haut = second >> 32;
    uint64_t gauche_bas = (uint32_t)premier;
    uint64_t droite_bas = (uint32_t)second;
    uint64_t produit_bas = gauche_bas * droite_bas;
    uint64_t croise_gauche = gauche_bas * droite_haut;
    uint64_t croise_droite = gauche_haut * droite_bas;
    uint64_t milieu = (produit_bas >> 32) + (uint32_t)croise_gauche + (uint32_t)croise_droite;

    uint64_t bas = (milieu << 32) | (uint32_t)produit_bas;
    uint64_t haut = gauche_haut * droite_haut +
                    (croise_gauche >> 32) + (croise_droite >> 32) + (milieu >> 32);
    return (ProduitEtendu){haut, bas};
}

static const uint64_t signe_binary64 = UINT64_C(1) << 63;
static const uint64_t bit_implicite_binary64 = UINT64_C(1) << 52;
static const uint64_t masque_fraction_binary64 = (UINT64_C(1) << 52) - 1;

static uint32_t lire_exposant_binary64(uint64_t mot)
{
    return (uint32_t)((mot >> 52) & 0x7FFu);
}

/* 0x03D8. Addition binary64. L'alignement conserve un résidu de 64 bits. */
uint64_t additionner_binary64(uint64_t premier, uint64_t second)
{
    bool signes_opposes = ((premier ^ second) & signe_binary64) != 0;
    if ((premier & ~signe_binary64) < (second & ~signe_binary64)) {
        uint64_t temporaire = premier;
        premier = second;
        second = temporaire;
    }
    if ((second & ~signe_binary64) == 0) {
        return premier;
    }

    uint64_t signe_et_exposant = premier >> 52;
    uint32_t exposant = lire_exposant_binary64(premier);
    uint32_t ecart = exposant - lire_exposant_binary64(second);
    if (ecart >= 64) {
        return arrondir_avec_residu_64(premier - signes_opposes, UINT64_C(1) - 2u * signes_opposes);
    }

    uint64_t petit = (second & masque_fraction_binary64) | bit_implicite_binary64;
    if (signes_opposes) {
        petit = 0u - petit;
    }
    uint64_t residu = decaler_gauche_64(petit, 64u - ecart);
    uint64_t resultat = premier + decaler_droite_signee_64(petit, ecart);
    if ((resultat >> 52) != signe_et_exposant) {
        uint64_t prefixe = signe_et_exposant << 52;
        if (signes_opposes && ecart <= 1) {
            return normaliser_binary64(resultat - prefixe + bit_implicite_binary64,
                                       residu, prefixe & signe_binary64, exposant);
        }
        if (signes_opposes) {
            resultat = (((resultat - prefixe) << 1) + prefixe) | (residu >> 63);
            residu <<= 1;
        } else {
            residu = (residu >> 1) | (resultat << 63);
            resultat = ((resultat - prefixe + bit_implicite_binary64) >> 1) + prefixe;
        }
    }
    return arrondir_avec_residu_64(resultat, residu);
}

/* 0x0520. Change le signe de r3:r2, puis branche vers l'addition. */
uint64_t soustraire_binary64(uint64_t premier, uint64_t second)
{
    return additionner_binary64(premier, second ^ signe_binary64);
}

/* 0x052C. Change le signe de r1:r0. */
uint64_t soustraire_binary64_inverse(uint64_t premier, uint64_t second)
{
    return additionner_binary64(premier ^ signe_binary64, second);
}

/* 0x053C. Produit étendu de deux significandes de 53 bits. */
uint64_t multiplier_binary64(uint64_t premier, uint64_t second)
{
    if ((premier & ~signe_binary64) == 0 || (second & ~signe_binary64) == 0) {
        return 0;
    }
    uint64_t signe = (premier ^ second) & signe_binary64;
    uint32_t exposant = lire_exposant_binary64(premier) + lire_exposant_binary64(second) - 1011u;
    ProduitEtendu produit = multiplier_mots(
        (premier & masque_fraction_binary64) | bit_implicite_binary64,
        (second & masque_fraction_binary64) | bit_implicite_binary64);
    return normaliser_binary64(produit.haut, produit.bas, signe, exposant);
}

/* 0x060C. Division des significandes sur 53 bits. */
uint64_t diviser_binary64(uint64_t premier, uint64_t second)
{
    if ((premier & ~signe_binary64) == 0 || (second & ~signe_binary64) == 0) {
        return 0;
    }
    uint64_t signe = (premier ^ second) & signe_binary64;
    int exposant = (int)lire_exposant_binary64(premier) - (int)lire_exposant_binary64(second) + 1022;
    uint64_t numerateur = (premier & masque_fraction_binary64) | bit_implicite_binary64;
    uint64_t denominateur = (second & masque_fraction_binary64) | bit_implicite_binary64;
    if (numerateur < denominateur) {
        numerateur <<= 1;
        --exposant;
    }
    if (exposant < 0) {
        return 0;
    }

    uint64_t mantisse = 0;
    for (uint64_t bit = bit_implicite_binary64; bit != 0; bit >>= 1) {
        if (numerateur >= denominateur) {
            numerateur -= denominateur;
            mantisse |= bit;
        }
        numerateur <<= 1;
    }
    uint64_t residu = 0;
    if (numerateur != 0) {
        if (numerateur == denominateur) {
            residu = signe_binary64;
        } else {
            residu = numerateur < denominateur ? 1u : UINT64_MAX - 1u;
        }
    }
    return arrondir_avec_residu_64(signe + ((uint64_t)exposant << 52) + mantisse, residu);
}

/* 0x06FC. Ajuste le champ exposant par une puissance de deux. */
uint64_t ajuster_exposant_binary64(uint64_t valeur, int32_t difference)
{
    if ((valeur & ~signe_binary64) == 0) {
        return valeur;
    }
    if ((int64_t)lire_exposant_binary64(valeur) + difference <= 0) {
        return 0;
    }
    return valeur + ((uint64_t)(uint32_t)difference << 52);
}

static uint32_t coder_binary32_entier(uint32_t magnitude, uint32_t signe)
{
    if (magnitude == 0) {
        return 0;
    }
    unsigned bit_fort = 31u - compter_zeros_de_tete(magnitude);
    uint32_t exposant = (127u + bit_fort) << 23;
    const uint32_t bit_implicite = UINT32_C(1) << 23;
    if (bit_fort <= 23) {
        return signe | exposant | ((magnitude << (23 - bit_fort)) - bit_implicite);
    }

    unsigned decalage = bit_fort - 23;
    uint32_t fraction = (magnitude >> decalage) - bit_implicite;
    uint32_t residu = magnitude << (32 - decalage);
    return arrondir_avec_residu_32(signe | exposant | fraction, residu);
}

/* 0x0728. Entrée int32, résultat binary32 en r0. */
uint32_t coder_binary32_depuis_signe_32(uint32_t entier)
{
    uint32_t signe = entier & (UINT32_C(1) << 31);
    return coder_binary32_entier(signe != 0 ? 0u - entier : entier, signe);
}

/* 0x073E. Entrée uint32, résultat binary32. */
uint32_t coder_binary32_depuis_non_signe_32(uint32_t entier)
{
    return coder_binary32_entier(entier, 0);
}

static uint64_t coder_binary64_entier(uint32_t magnitude, uint64_t signe)
{
    if (magnitude == 0) {
        return 0;
    }
    unsigned bit_fort = 31u - compter_zeros_de_tete(magnitude);
    uint64_t exposant = (UINT64_C(1023) + bit_fort) << 52;
    uint64_t fraction = ((uint64_t)magnitude << (52 - bit_fort)) - (UINT64_C(1) << 52);
    return signe | exposant | fraction;
}

/* 0x074C. Entrée int32, résultat binary64 en r1:r0. */
uint64_t coder_binary64_depuis_signe_32(uint32_t entier)
{
    uint64_t signe = (uint64_t)(entier >> 31) << 63;
    return coder_binary64_entier(signe != 0 ? 0u - entier : entier, signe);
}

/* 0x0774. Entrée uint32, résultat binary64. */
uint64_t coder_binary64_depuis_non_signe_32(uint32_t entier)
{
    return coder_binary64_entier(entier, 0);
}

/* 0x0790. Troncature d'un binary32 vers le motif d'un entier signé. */
uint32_t tronquer_binary32_vers_mot_signe(uint32_t flottant)
{
    uint32_t exposant = (flottant >> 23) & 0xFFu;
    if (exposant < 127) {
        return 0;
    }
    uint32_t mantisse = (flottant & 0x7FFFFFu) | 0x800000u;
    uint32_t magnitude = exposant <= 150 ? lsr_mot(mantisse, 150u - exposant)
                                        : lsl_mot(mantisse, exposant - 150u);
    return flottant >> 31 ? 0u - magnitude : magnitude;
}

/* 0x07C4. Tronque la magnitude binary64 et retourne son mot bas. */
uint32_t tronquer_magnitude_binary64_vers_mot(uint64_t flottant)
{
    uint32_t exposant = (uint32_t)((flottant >> 52) & 0x7FFu);
    if (exposant < 1023) {
        return 0;
    }
    if (exposant <= 1075) {
        uint64_t mantisse = (flottant & UINT64_C(0xFFFFFFFFFFFFF)) | (UINT64_C(1) << 52);
        return (uint32_t)(mantisse >> (1075u - exposant));
    }
    return lsl_mot((uint32_t)flottant, exposant - 1075u);
}

/* 0x82D2. La table est à l'adresse de retour paire de l'appelant. */
uint32_t calculer_cible_switch8(uint32_t lr_thumb, uint32_t indice, const uint8_t *table)
{
    uint8_t dernier_indice = table[0];
    uint32_t ligne = indice < dernier_indice ? indice : dernier_indice;
    return lr_thumb + 2u * table[1u + ligne];
}

/* 0x83D4. Le descripteur d'amorçage fournit une taille multiple de quatre. */
void mettre_mots_a_zero(uint32_t *destination, size_t nombre_mots)
{
    for (size_t i = 0; i < nombre_mots; ++i) {
        destination[i] = 0;
    }
}
