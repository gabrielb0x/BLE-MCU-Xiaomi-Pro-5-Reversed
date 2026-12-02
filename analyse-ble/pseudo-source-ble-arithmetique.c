#include <stdint.h>

/* Modèle des résultats de l'AppPatch, dans le format d'échange des registres.
 * Les opérations à état reproduisent le registre de contrôle flottant FPSCR. */

static const uint64_t signe64 = UINT64_C(0x8000000000000000);
static const uint64_t infini64 = UINT64_C(0x7ff0000000000000);
static const uint64_t silencieux64 = UINT64_C(0x0008000000000000);

static int est_nan64(uint64_t bits)
{
    return (bits & ~signe64) > infini64;
}

static int est_nan_signalant64(uint64_t bits)
{
    return est_nan64(bits) && !(bits & silencieux64);
}

static uint64_t propager_nan64(uint64_t a, uint64_t b)
{
    if (est_nan_signalant64(a)) {
        return a | silencieux64;
    }
    if (est_nan_signalant64(b)) {
        return b | silencieux64;
    }
    return est_nan64(a) ? a : b;
}

/* 0x00835412. Le premier 1 du significande est ajouté au mot haut :
 * il complète l'exposant et ne figure plus dans la fraction encodée. */
uint64_t ble_compacter_significande64(uint32_t significande, uint32_t biais_mot_haut)
{
    uint32_t normalise = significande;
    unsigned zeros_initiaux = significande == 0 ? 32u : 0u;
    while (normalise != 0 && (normalise & UINT32_C(0x80000000)) == 0) {
        normalise <<= 1;
        ++zeros_initiaux;
    }
    const uint32_t haut = biais_mot_haut + ((UINT32_C(29) - zeros_initiaux) << 20)
                            + (normalise >> 11);
    const uint32_t bas = normalise << 21;
    return ((uint64_t)haut << 32) | bas;
}

/* 0x008353E4. */
uint64_t ble_i32_vers_binary64(int32_t valeur)
{
    const uint32_t motif = (uint32_t)valeur;
    const uint32_t signe = motif & UINT32_C(0x80000000);
    const uint32_t magnitude = signe != 0 ? UINT32_C(0) - motif : motif;
    return magnitude == 0 ? 0
           : ble_compacter_significande64(magnitude, signe | UINT32_C(0x40000000));
}

/* 0x0083542C. Le même motif d'entrée est traité comme non signé. */
uint64_t ble_u32_vers_binary64(uint32_t valeur)
{
    return valeur == 0 ? 0 : ble_compacter_significande64(valeur, UINT32_C(0x40000000));
}

enum {
    FPSCR_INVALIDE = 1u << 0,
    FPSCR_DEPASSEMENT = 1u << 2,
    FPSCR_SOUS_DEPASSEMENT = 1u << 3,
    FPSCR_INEXACT = 1u << 4,
    FPSCR_POSITION_ARRONDI = 22,
    FPSCR_SUBNORMAUX_NULS = 1u << 24,
};

typedef enum {
    ARRONDI_PAIR, ARRONDI_PLUS_INFINI, ARRONDI_MOINS_INFINI, ARRONDI_ZERO
} ArrondiBle;

/* 0x00835308. La troncature ignore les deux bits de mode d'arrondi. */
uint32_t ble_binary64_vers_u32_etat(uint64_t bits, uint32_t *fpscr)
{
    const uint64_t valeur = bits & ~signe64;
    if (valeur < UINT64_C(0x3ff0000000000000)) {
        if (valeur != 0) {
            *fpscr |= FPSCR_INEXACT;
        }
        return 0;
    }
    if (est_nan64(bits) || (bits & signe64)) {
        *fpscr |= FPSCR_INVALIDE;
        return 0;
    }
    if (valeur >= UINT64_C(0x41f0000000000000)) {
        *fpscr |= FPSCR_INVALIDE;
        return UINT32_MAX;
    }

    const unsigned exposant = (unsigned)(valeur >> 52) - 1023;
    const unsigned decalage = 52 - exposant;
    const uint64_t bit_implicite = UINT64_C(1) << 52;
    const uint64_t significande = (valeur & (bit_implicite - 1)) | bit_implicite;
    if ((significande & ((UINT64_C(1) << decalage) - 1)) != 0) {
        *fpscr |= FPSCR_INEXACT;
    }
    return (uint32_t)(significande >> decalage);
}

uint32_t ble_binary64_vers_u32(uint64_t bits)
{
    uint32_t fpscr = 0;
    return ble_binary64_vers_u32_etat(bits, &fpscr);
}

static int arrondi_vers_infini(ArrondiBle mode, uint32_t signe)
{
    return signe ? mode == ARRONDI_MOINS_INFINI : mode == ARRONDI_PLUS_INFINI;
}

static uint32_t arrondir_significande(uint64_t significande, unsigned decalage, ArrondiBle mode,
                                     uint32_t signe, uint32_t *inexact)
{
    if (decalage >= 64) {
        *inexact = significande != 0;
        return *inexact && arrondi_vers_infini(mode, signe);
    }
    uint32_t valeur = (uint32_t)(significande >> decalage);
    const uint64_t milieu = UINT64_C(1) << (decalage - 1);
    const uint64_t reste = significande & ((milieu << 1) - 1);
    *inexact = reste != 0;
    if ((reste != 0 && arrondi_vers_infini(mode, signe)) ||
        (mode == ARRONDI_PAIR && (reste > milieu || (reste == milieu && (valeur & 1))))) {
        ++valeur;
    }
    return valeur;
}

/* 0x00834DF8. FPSCR ordinaire, sans exceptions activées en mode piège. */
uint32_t ble_binary64_vers_binary32_etat(uint64_t bits, uint32_t *fpscr)
{
    const unsigned premier_exposant_normal32 = 1023 - 126;
    const unsigned dernier_exposant_fini32 = 1023 + 127;
    const uint32_t signe = (uint32_t)(bits >> 32) & UINT32_C(0x80000000);
    const uint64_t valeur = bits & ~signe64;
    const unsigned exposant = (unsigned)(valeur >> 52);
    const ArrondiBle mode = (ArrondiBle)((*fpscr >> FPSCR_POSITION_ARRONDI) & 3);
    if (est_nan64(bits)) {
        if (est_nan_signalant64(bits)) {
            *fpscr |= FPSCR_INVALIDE;
        }
        return signe | UINT32_C(0x7fc00000) | ((uint32_t)(bits >> 29) & UINT32_C(0x003fffff));
    }
    if (valeur == infini64) {
        return signe | UINT32_C(0x7f800000);
    }
    if (valeur == 0) {
        return signe;
    }

    const uint64_t bit_implicite = UINT64_C(1) << 52;
    const uint64_t significande = (valeur & (bit_implicite - 1)) | (exposant ? bit_implicite : 0);
    uint32_t inexact = 0;
    if (exposant < premier_exposant_normal32) {
        if ((*fpscr & FPSCR_SUBNORMAUX_NULS) != 0) {
            return signe;
        }
        /* Le significande binary64 a 52 bits de fraction. Le quantum
         * subnormal binary32 est 2^-149. */
        const unsigned decalage = 1023 + 52 - 149 - (exposant ? exposant : 1);
        uint32_t resultat = arrondir_significande(significande, decalage, mode, signe, &inexact);
        if (inexact) {
            *fpscr |= FPSCR_SOUS_DEPASSEMENT | FPSCR_INEXACT;
        }
        return signe | resultat;
    }

    if (exposant <= dernier_exposant_fini32) {
        uint32_t resultat = arrondir_significande(significande, 29, mode, signe, &inexact);
        uint32_t magnitude = ((exposant - premier_exposant_normal32) << 23) + resultat;
        if (magnitude < UINT32_C(0x7f800000)) {
            if (inexact) {
                *fpscr |= FPSCR_INEXACT;
            }
            return signe | magnitude;
        }
    }
    *fpscr |= FPSCR_DEPASSEMENT | FPSCR_INEXACT;
    return signe | (mode == ARRONDI_PAIR || arrondi_vers_infini(mode, signe)
                    ? UINT32_C(0x7f800000) : UINT32_C(0x7f7fffff));
}

uint32_t ble_binary64_vers_binary32(uint64_t bits)
{
    uint32_t fpscr = 0;
    return ble_binary64_vers_binary32_etat(bits, &fpscr);
}

/* 0x00835E04. Transfert de la fraction déjà préparée par le répartiteur. */
uint64_t ble_etendre_fraction_speciale32(uint32_t motif)
{
    const uint32_t extension = motif >> 31 ? UINT32_C(0xf0000000) : UINT32_C(0x70000000);
    const uint32_t haut = extension | (motif >> 3);
    const uint32_t bas = motif << 29;
    return ((uint64_t)haut << 32) | bas;
}

/* 0x00835D98. */
uint64_t ble_binary32_vers_binary64_etat(uint32_t bits, uint32_t *fpscr)
{
    const uint32_t signe = bits & UINT32_C(0x80000000);
    const uint32_t exposant = (bits >> 23) & UINT32_C(0xff);
    const uint32_t fraction = bits & UINT32_C(0x007fffff);
    const uint64_t signe_etendu = (uint64_t)signe << 32;
    if (exposant == 0) {
        return fraction == 0 ? signe_etendu
               : ble_compacter_significande64(fraction, signe | UINT32_C(0x36b00000));
    }
    if (exposant == UINT32_C(0xff)) {
        if (fraction == 0) {
            return signe_etendu | infini64;
        }
        if (!(fraction & UINT32_C(0x00400000))) {
            *fpscr |= FPSCR_INVALIDE;
        }
        return ble_etendre_fraction_speciale32(bits | UINT32_C(0x00400000));
    }
    return signe_etendu | ((uint64_t)(exposant + 896u) << 52) | ((uint64_t)fraction << 29);
}

uint64_t ble_binary32_vers_binary64(uint32_t bits)
{
    uint32_t fpscr = 0;
    return ble_binary32_vers_binary64_etat(bits, &fpscr);
}

/* 0x00835F04. Retourne zéro et remet le registre à zéro. */
uint32_t ble_initialiser_fpscr(uint32_t *fpscr)
{
    *fpscr = 0;
    return 0;
}

/* 0x00836054. Retourne la valeur lue avant d'appliquer la transformation. */
uint32_t ble_modifier_fpscr(uint32_t effacer, uint32_t inverser, uint32_t *fpscr)
{
    const uint32_t preserves = UINT32_C(0xf63f6060);
    const uint32_t ancien = *fpscr;
    *fpscr = (ancien & ~(effacer & ~preserves)) ^ (inverser & ~preserves);
    return ancien;
}

/* 0x00835F0E et 0x00835786. Seul le signe est repris. */
uint32_t ble_infini_binary32(uint32_t signe)
{
    return (signe & UINT32_C(0x80000000)) | UINT32_C(0x7f800000);
}

uint64_t ble_infini_binary64(uint32_t signe)
{
    return ((uint64_t)(signe & UINT32_C(0x80000000)) << 32) | infini64;
}

/* Formats de sortie internes des entrées 0x00835780 et 0x00835716.
 * L'exposant est encore biaisé et le signe est renvoyé à part. */
uint64_t ble_decomposer_binary64(uint64_t bits, int32_t *exposant)
{
    const uint64_t implicite = UINT64_C(1) << 52;
    uint64_t significande = bits & (implicite - 1);
    *exposant = (int32_t)((bits >> 52) & 0x7ff);
    if (*exposant != 0) {
        return significande | implicite;
    }
    if (significande == 0) {
        *exposant = -72;
        return 0;
    }
    *exposant = 1;
    while (significande < implicite) {
        significande <<= 1;
        --*exposant;
    }
    return significande;
}

uint32_t ble_decomposer_paire_binary64(uint64_t a, uint64_t b, uint64_t significandes[2],
                                     int32_t exposants[2])
{
    significandes[0] = ble_decomposer_binary64(a, &exposants[0]);
    significandes[1] = ble_decomposer_binary64(b, &exposants[1]);
    return (uint32_t)((a & signe64) >> 32) | (uint32_t)((b & signe64) >> 33);
}

#define BIT_IMPLICITE64 (UINT64_C(1) << 52)
#define SIGNIFICANDE_ETENDU (BIT_IMPLICITE64 << 3)

static ArrondiBle mode_fpscr(uint32_t fpscr)
{
    return (ArrondiBle)((fpscr >> FPSCR_POSITION_ARRONDI) & 3);
}

/* Les deux répartiteurs utilisent le même ordre de priorité pour les NaN. */
static unsigned classe_speciale_flottante(uint64_t a, uint64_t b, uint64_t signe,
                                         uint64_t infini, uint64_t silencieux,
                                         uint32_t table, uint32_t mot_herite)
{
    const uint64_t magnitude_a = a & ~signe;
    const uint64_t magnitude_b = b & ~signe;
    const unsigned signe_a = (a & signe) != 0;
    const unsigned signe_b = (b & signe) != 0;
    const int unaire = (table >> 31) != 0;
    const int signalant_a = magnitude_a > infini && !(a & silencieux);
    const int signalant_b = magnitude_b > infini && !(b & silencieux);
    if (signalant_a || (!unaire && signalant_b)) {
        return 9;
    }
    if (magnitude_a > infini || (!unaire && magnitude_b > infini)) {
        return 8;
    }
    if (magnitude_a == infini) {
        const int second_infini = unaire ? mot_herite == 0 : magnitude_b == infini;
        return 2u + 3u * signe_a + (second_infini ? 1u + signe_b : 0u);
    }
    return signe_b;
}

/* 0x00835614 et 0x00835E12. L'appelant place les dix cases de trois bits
 * dans un mot en ligne, suivi d'un second mot décrivant l'opération. */
unsigned ble_action_speciale64(uint64_t a, uint64_t b, uint32_t table, uint32_t mot_herite)
{
    const unsigned classe = classe_speciale_flottante(a, b, signe64, infini64, silencieux64,
                                                       table, mot_herite);
    return (table >> (3u * classe)) & 7u;
}

unsigned ble_action_speciale32(uint32_t a, uint32_t b, uint32_t table, uint32_t mot_herite)
{
    const unsigned classe = classe_speciale_flottante(a, b, UINT32_C(0x80000000),
                                                       UINT32_C(0x7f800000), UINT32_C(0x00400000),
                                                       table, mot_herite);
    return (table >> (3u * classe)) & 7u;
}

/* 0x00835F18. Domaine du modèle : exposant de travail entre 0 et 193,
 * exceptions flottantes non bloquantes. La fraction ne contient pas le bit implicite. */
uint32_t ble_reduire_sous_depassement32(uint32_t motif, uint32_t continuation, uint32_t *fpscr)
{
    const uint32_t signe = motif & UINT32_C(0x80000000);
    if (*fpscr & FPSCR_SUBNORMAUX_NULS) {
        return signe;
    }

    const unsigned distance = 193u - ((motif >> 23) & 255u);
    const uint32_t significande = (motif & UINT32_C(0x007fffff)) | UINT32_C(0x00800000);
    const uint32_t partie = distance < 24u ? significande >> distance : 0;
    const uint32_t reste = distance < 24u ? significande - (partie << distance) : significande;
    const int inexact_en_amont = (continuation & UINT32_C(0x40000000)) != 0;
    if (reste == 0) {
        if (inexact_en_amont) {
            *fpscr |= FPSCR_SOUS_DEPASSEMENT | FPSCR_INEXACT;
        }
        return signe | partie;
    }

    *fpscr |= FPSCR_SOUS_DEPASSEMENT | FPSCR_INEXACT;
    const ArrondiBle mode = mode_fpscr(*fpscr);
    if (mode == ARRONDI_PAIR) {
        if (distance > 24u) {
            return signe;
        }
        const uint32_t milieu = UINT32_C(1) << (distance - 1u);
        /* Au milieu apparent, les indicateurs disent si l'étape précédente
         * a déjà arrondi le significande vers le haut ou vers le bas. */
        const int au_dessus = (continuation >> 31) != 0;
        const int arrondir_milieu = au_dessus || (!inexact_en_amont && (partie & 1u));
        const int arrondir = reste > milieu || (reste == milieu && arrondir_milieu);
        return signe | (partie + arrondir);
    }
    return signe | (partie + arrondi_vers_infini(mode, signe));
}

/* 0x00836016. Entrée utilisée quand le mot est déjà sous forme subnormale. */
uint32_t ble_conserver_subnormal32(uint32_t motif, uint32_t fpscr)
{
    return (fpscr & FPSCR_SUBNORMAUX_NULS) ? motif & UINT32_C(0x80000000) : motif;
}

static uint64_t nan_operandes64(uint64_t a, uint64_t b, uint32_t *fpscr)
{
    if (est_nan_signalant64(a) || est_nan_signalant64(b)) {
        *fpscr |= FPSCR_INVALIDE;
    }
    return propager_nan64(a, b);
}

/* La position basse résume tous les bits perdus pendant l'alignement. */
static uint64_t decaler_avec_reste(uint64_t mot, unsigned distance)
{
    if (distance == 0) {
        return mot;
    }
    if (distance >= 64) {
        return mot != 0;
    }
    const uint64_t masque = (UINT64_C(1) << distance) - 1;
    return (mot >> distance) | ((mot & masque) != 0);
}

/* Trois bits sont réservés à l'arrondi. L'exposant est biaisé. */
static uint64_t composer_binary64(uint64_t signe, int32_t exposant,
                                  uint64_t significande, uint32_t *fpscr)
{
    const ArrondiBle mode = mode_fpscr(*fpscr);
    const int vers_infini = arrondi_vers_infini(mode, signe != 0);
    const int subnormal = exposant <= 0;
    if (subnormal) {
        if (*fpscr & FPSCR_SUBNORMAUX_NULS) {
            return signe;
        }
        significande = decaler_avec_reste(significande, (unsigned)(1 - exposant));
        exposant = 1;
    }

    uint64_t valeur = significande >> 3;
    const unsigned reste = (unsigned)(significande & 7);
    if (reste != 0) {
        *fpscr |= FPSCR_INEXACT;
        if (subnormal) {
            *fpscr |= FPSCR_SOUS_DEPASSEMENT;
        }
        if (vers_infini || (mode == ARRONDI_PAIR && (reste > 4 || (reste == 4 && (valeur & 1))))) {
            ++valeur;
        }
    }
    if (valeur == (BIT_IMPLICITE64 << 1)) {
        ++exposant;
        valeur >>= 1;
    }
    if (exposant >= 0x7ff) {
        *fpscr |= FPSCR_DEPASSEMENT | FPSCR_INEXACT;
        return signe | ((vers_infini || mode == ARRONDI_PAIR) ? infini64 : infini64 - 1);
    }
    return signe | (((uint64_t)(exposant - 1) << 52) + valeur);
}

static uint64_t addition_finie64(uint64_t a, uint64_t b, uint32_t *fpscr)
{
    if ((a & ~signe64) < (b & ~signe64)) {
        const uint64_t ordre = a;
        a = b;
        b = ordre;
    }
    const uint64_t signe = a & signe64;
    const int signes_opposes = ((a ^ b) & signe64) != 0;
    if ((a & ~signe64) == 0 || (signes_opposes && (a ^ b) == signe64)) {
        if (!signes_opposes) {
            return signe;
        }
        return mode_fpscr(*fpscr) == ARRONDI_MOINS_INFINI ? signe64 : 0;
    }
    if ((b & ~signe64) == 0) {
        return (a & ~signe64) < BIT_IMPLICITE64 && (*fpscr & FPSCR_SUBNORMAUX_NULS) ? signe : a;
    }

    int32_t exp_a, exp_b;
    uint64_t sig_a = ble_decomposer_binary64(a, &exp_a) << 3;
    uint64_t sig_b = ble_decomposer_binary64(b, &exp_b) << 3;
    sig_b = decaler_avec_reste(sig_b, (unsigned)(exp_a - exp_b));

    uint64_t somme = signes_opposes ? sig_a - sig_b : sig_a + sig_b;
    if (somme >= (SIGNIFICANDE_ETENDU << 1)) {
        somme = decaler_avec_reste(somme, 1);
        ++exp_a;
    } else {
        while (somme < SIGNIFICANDE_ETENDU) {
            somme <<= 1;
            --exp_a;
        }
    }
    return composer_binary64(signe, exp_a, somme, fpscr);
}

/* 0x008350BC. L'infini de signe opposé produit le NaN silencieux positif. */
uint64_t ble_addition_binary64_etat(uint64_t a, uint64_t b, uint32_t *fpscr)
{
    if (est_nan64(a) || est_nan64(b)) {
        return nan_operandes64(a, b, fpscr);
    }
    if ((a & ~signe64) == infini64 && (a ^ b) == signe64) {
        *fpscr |= FPSCR_INVALIDE;
        return infini64 | silencieux64;
    }
    if ((a & ~signe64) == infini64) {
        return a;
    }
    if ((b & ~signe64) == infini64) {
        return b;
    }
    return addition_finie64(a, b, fpscr);
}

/* 0x00835794. Les NaN gardent leur signe avant l'inversion du second terme. */
uint64_t ble_soustraction_binary64_etat(uint64_t a, uint64_t b, uint32_t *fpscr)
{
    if (est_nan64(a) || est_nan64(b)) {
        return nan_operandes64(a, b, fpscr);
    }
    return ble_addition_binary64_etat(a, b ^ signe64, fpscr);
}

/* 0x00835454. Le significande exact du produit tient sur 106 bits. */
uint64_t ble_produit_binary64_etat(uint64_t a, uint64_t b, uint32_t *fpscr)
{
    if (est_nan64(a) || est_nan64(b)) {
        return nan_operandes64(a, b, fpscr);
    }
    const uint64_t signe = (a ^ b) & signe64;
    const uint64_t magnitude_a = a & ~signe64;
    const uint64_t magnitude_b = b & ~signe64;
    if (magnitude_a == infini64 || magnitude_b == infini64) {
        if (magnitude_a == 0 || magnitude_b == 0) {
            *fpscr |= FPSCR_INVALIDE;
            return infini64 | silencieux64;
        }
        return signe | infini64;
    }
    if (magnitude_a == 0 || magnitude_b == 0) {
        return signe;
    }

    int32_t exp_a, exp_b;
    const uint64_t sig_a = ble_decomposer_binary64(a, &exp_a);
    const uint64_t sig_b = ble_decomposer_binary64(b, &exp_b);
    const uint64_t bas_a = (uint32_t)sig_a;
    const uint64_t bas_b = (uint32_t)sig_b;
    const uint64_t haut_a = sig_a >> 32;
    const uint64_t haut_b = sig_b >> 32;
    const uint64_t croises = haut_a * bas_b + bas_a * haut_b;
    const uint64_t bas = bas_a * bas_b;
    const uint64_t mot_bas = bas + (croises << 32);
    const uint64_t mot_haut = haut_a * haut_b + (croises >> 32) + (mot_bas < bas);
    const int retenue = (mot_haut >> 41) != 0;
    const unsigned distance = 49u + (unsigned)retenue;
    const uint64_t significande = (mot_haut << (64 - distance)) | decaler_avec_reste(mot_bas, distance);
    return composer_binary64(signe, exp_a + exp_b - 1023 + retenue, significande, fpscr);
}

uint64_t ble_addition_binary64(uint64_t a, uint64_t b)
{
    uint32_t fpscr = 0;
    return ble_addition_binary64_etat(a, b, &fpscr);
}

uint64_t ble_soustraction_binary64(uint64_t a, uint64_t b)
{
    uint32_t fpscr = 0;
    return ble_soustraction_binary64_etat(a, b, &fpscr);
}

uint64_t ble_produit_binary64(uint64_t a, uint64_t b)
{
    uint32_t fpscr = 0;
    return ble_produit_binary64_etat(a, b, &fpscr);
}
