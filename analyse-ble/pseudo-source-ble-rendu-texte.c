#include <stdbool.h>
#include <stdint.h>

enum {
    ALIGNER_A_GAUCHE = 1u << 0,
    SIGNE_PLUS = 1u << 1,
    SIGNE_ESPACE = 1u << 2,
    COMPLETER_PAR_ZERO = 1u << 4,
    PRECISION_EXPLICITE = 1u << 5,
    ARGUMENT_DOUBLE_MOT = 1u << 7,
    ARGUMENT_DEMI_MOT = 1u << 8,
    ARGUMENT_OCTET = 1u << 10
};

typedef void (*DestinationOctet)(uint32_t octet, uint32_t argument);
typedef uint32_t (*ConvertisseurCaractere)(uint8_t *octets, uint32_t code, uint32_t etat[2]);

typedef struct {
    uint32_t options;
    DestinationOctet envoyer;
    uint32_t argument;
    uint32_t largeur;
    uint32_t precision;
    uint32_t compte;
    uint8_t chiffres[24];
} FormatTexteBle;

typedef struct {
    const uint8_t *classes;
    uint8_t mode;
    ConvertisseurCaractere convertir;
} EncodageTexteBle;

/* La plupart des boucles prennent un entier signé issu d'un mot ARM. */
static int32_t signe32(uint32_t valeur)
{
    return (int32_t)((int64_t)(valeur ^ UINT32_C(0x80000000)) - INT64_C(0x80000000));
}

static void emettre(FormatTexteBle *format, uint8_t octet)
{
    format->envoyer(octet, format->argument);
    ++format->compte;
}

/* 0x00828C00 et 0x00828C2C. Le test BPL porte sur le mot décrémenté. */
static void repeter(FormatTexteBle *format, uint8_t octet)
{
    uint32_t restants = format->largeur;
    while ((--restants & UINT32_C(0x80000000)) == 0)
        emettre(format, octet);
}

void ble_format_completer_avant(FormatTexteBle *format)
{
    if ((format->options & ALIGNER_A_GAUCHE) == 0)
        repeter(format, format->options & COMPLETER_PAR_ZERO ? '0' : ' ');
}

void ble_format_completer_apres(FormatTexteBle *format)
{
    if (format->options & ALIGNER_A_GAUCHE)
        repeter(format, ' ');
}

/* 0x00828C4E. L'octet prend la priorité lorsque les deux bits sont présents. */
int32_t ble_format_entier_signe(uint32_t argument, uint32_t options)
{
    if (options & ARGUMENT_OCTET)
        return (int32_t)((argument & 0xFF) ^ 0x80) - 0x80;
    if (options & ARGUMENT_DEMI_MOT)
        return (int32_t)((argument & 0xFFFF) ^ 0x8000) - 0x8000;
    return signe32(argument);
}

/* 0x00828C60. Même ordre de sélection avec extension nulle. */
uint32_t ble_format_entier_non_signe(uint32_t argument, uint32_t options)
{
    if (options & ARGUMENT_OCTET)
        return argument & 0xFF;
    if (options & ARGUMENT_DEMI_MOT)
        return argument & 0xFFFF;
    return argument;
}

/* 0x00828C72. Une longueur exactement égale à un désigne un octet littéral.
   La précision et le zéro final bornent les autres longueurs. */
void ble_format_chaine(FormatTexteBle *format, const uint8_t *texte, uint32_t limite)
{
    uint32_t taille = 1;
    if (limite != 1) {
        if (format->options & PRECISION_EXPLICITE)
            limite = format->precision;
        taille = 0;
        while (taille < limite && texte[taille] != 0)
            ++taille;
    }

    format->largeur -= taille;
    format->compte += taille;
    ble_format_completer_avant(format);
    for (uint32_t i = 0; i < taille; ++i)
        format->envoyer(texte[i], format->argument);
    ble_format_completer_apres(format);
}

/* 0x0082A090. Le mode 1 choisit le convertisseur du contexte de caractères. */
uint32_t ble_format_encoder(uint8_t *octets, uint32_t code, uint32_t etat[2],
                            const EncodageTexteBle *encodage)
{
    if (encodage->mode == 1)
        return encodage->convertir(octets, code, etat);
    if (code > 255 || encodage->classes[code] == 0)
        return UINT32_MAX;

    *octets = (uint8_t)code;
    return 1;
}

/* 0x00828D64. Les caractères sont encodés deux fois avec un état neuf à chaque
   passe. La première compte les octets et la seconde les soumet à la sortie. */
void ble_format_chaine_large(FormatTexteBle *format, const uint16_t *texte,
                             int32_t longueur_minimale, const EncodageTexteBle *encodage)
{
    uint32_t nombre = 0;
    uint32_t limite = 0;
    uint32_t etat[2] = {0, 0};
    uint8_t octets[4];

    while ((format->options & PRECISION_EXPLICITE) == 0
           || signe32(format->precision) > signe32(nombre)) {
        if (signe32(limite) >= longueur_minimale && texte[limite] == 0)
            break;
        const uint32_t taille = ble_format_encoder(octets, texte[limite], etat, encodage);
        if (taille != UINT32_MAX) {
            if ((format->options & PRECISION_EXPLICITE) && nombre + taille > format->precision)
                break;
            nombre += taille;
        }
        ++limite;
    }

    format->largeur -= nombre;
    ble_format_completer_avant(format);
    etat[0] = etat[1] = 0;
    for (uint32_t i = 0; i < limite; ++i) {
        const uint32_t taille = ble_format_encoder(octets, texte[i], etat, encodage);
        if (taille == UINT32_MAX)
            continue;
        for (uint32_t j = 0; j < taille; ++j)
            format->envoyer(octets[j], format->argument);
    }
    format->compte += nombre;
    ble_format_completer_apres(format);
}

/* 0x008296BC. Le nombre et le préfixe se composent à partir des chiffres
   dont la préparation a déjà rangé le chiffre de poids faible en premier. */
uint32_t ble_format_ecrire_nombre(FormatTexteBle *format, uint32_t nombre_chiffres,
                                  const uint8_t *prefixe, uint32_t longueur_prefixe)
{
    uint32_t minimum = 1;
    if (format->options & PRECISION_EXPLICITE) {
        minimum = format->precision;
        format->options &= ~COMPLETER_PAR_ZERO;
    }
    const uint32_t zeros = signe32(minimum) > signe32(nombre_chiffres)
                         ? minimum - nombre_chiffres : 0;
    format->largeur -= nombre_chiffres + zeros + longueur_prefixe;

    if ((format->options & COMPLETER_PAR_ZERO) == 0)
        ble_format_completer_avant(format);
    for (uint32_t i = 0; i < longueur_prefixe; ++i)
        emettre(format, prefixe[i]);
    if (format->options & COMPLETER_PAR_ZERO)
        ble_format_completer_avant(format);

    for (uint32_t i = 0; i < zeros; ++i)
        emettre(format, '0');
    while (nombre_chiffres != 0)
        emettre(format, format->chiffres[--nombre_chiffres]);
    ble_format_completer_apres(format);
    return format->options & ARGUMENT_DOUBLE_MOT ? 2 : 1;
}

/* 0x00828CC4. Entrée décimale du répartiteur interne. */
uint32_t ble_format_decimal(FormatTexteBle *format, uint32_t conversion, uint32_t argument)
{
    uint32_t module;
    uint8_t signe = 0;
    if (conversion == 'u') {
        module = ble_format_entier_non_signe(argument, format->options);
    } else {
        const int32_t entier = ble_format_entier_signe(argument, format->options);
        module = (uint32_t)entier;
        if (entier < 0) {
            module = 0u - module;
            signe = '-';
        } else if (format->options & SIGNE_PLUS) {
            signe = '+';
        } else if (format->options & SIGNE_ESPACE) {
            signe = ' ';
        }
    }

    uint32_t taille = 0;
    while (module != 0) {
        format->chiffres[taille++] = (uint8_t)('0' + module % 10);
        module /= 10;
    }
    return ble_format_ecrire_nombre(format, taille, &signe, signe != 0);
}
