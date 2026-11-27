#include <stddef.h>
#include <stdint.h>

/* Les tableaux représentent des instantanés de registres. Les fonctions
   s'appliquent à ces tableaux en mémoire, sans accéder à des périphériques. */
typedef struct {
    uint32_t instance;
    uint8_t choix_04;
    uint8_t choix_05;
    uint8_t choix_06;
    uint8_t reserve_07;
    uint8_t mode;
    uint8_t choix_09;
    uint8_t choix_0a;
    uint8_t choix_0b;
    uint8_t choix_0c;
    uint8_t reserve_0d[0x2b];
    uint8_t champ_38;
    uint8_t etat;
    uint8_t indicateurs;
    uint8_t reserve_3b[0x15];
} DescriptionAdc;

typedef struct {
    uint8_t canal;
    uint8_t rang;
    uint8_t reserve_02[2];
    uint32_t champ_canal;
    uint32_t seuil;
    uint8_t classe;
    uint8_t option;
    uint8_t reserve_0e[2];
} RangAdc;

typedef struct {
    uint32_t adc[32];
    uint32_t transfert[128];
    uint32_t activation_irq;
    uint32_t attente_irq;
    uint32_t priorite_irq12;
    uint32_t priorite_groupe_08;
} InstantaneAcquisitionMoteur;

enum {
    ADC_OK = 0,
    ADC_INDICATEUR_POSE = 1,
    ADC_PARAMETRE_REJETE = 2
};

_Static_assert(sizeof(DescriptionAdc) == 0x50, "Taille de la description ADC");
_Static_assert(offsetof(DescriptionAdc, etat) == 0x39, "Emplacement de l'état");
_Static_assert(sizeof(RangAdc) == 0x10, "Taille de la description du rang");

static uint32_t remplacer_champ(uint32_t mot, uint32_t masque, uint32_t valeur)
{
    return (mot & ~masque) | valeur;
}

static uint32_t decalage_thumb(uint32_t mot, unsigned decalage)
{
    return decalage < 32 ? mot << decalage : 0;
}

/* 0x8738. Le statut d'effacement est reproduit tel qu'il est écrit. */
uint32_t moteur_adc_reinitialiser(uint32_t registres[32], DescriptionAdc *description)
{
    static const uint8_t a_zero[] = {
        0x18, 0x1c, 0x7c, 0x58, 0x5c, 0x60, 0x64,
        0x54, 0x40, 0x44, 0x48, 0x4c
    };
    for (size_t i = 0; i < sizeof a_zero; ++i)
        registres[a_zero[i] / 4] = 0;
    registres[0x3c / 4] = UINT32_C(0x0fff0000);
    description->etat = 0;
    description->indicateurs = 0;
    return ADC_OK;
}

/* 0x8428. Le rejet représente l'arrêt par assertion du code natif. */
uint32_t moteur_adc_preparer(uint32_t registres[32], DescriptionAdc *description)
{
    if (description->instance != UINT32_C(0x40012400) ||
        description->choix_04 > 1 || description->choix_0b > 4 ||
        description->choix_0c > 5 || description->choix_0a > 3 ||
        description->choix_06 > 15 || description->choix_09 > 7)
        return ADC_PARAMETRE_REJETE;

    if (description->etat == 0)
        description->champ_38 = 0;
    moteur_adc_reinitialiser(registres, description);
    uint32_t configuration = ((uint32_t)description->choix_04 << 5)
                           | ((uint32_t)description->choix_0a << 3);
    registres[0x20 / 4] = remplacer_champ(registres[0x20 / 4], 7, description->choix_0b);

    if (description->mode == 1 || description->mode == 2) {
        description->choix_05 = 0;
        configuration |= description->mode == 1 ? UINT32_C(1) << 16 : UINT32_C(1) << 20;
        configuration |= (uint32_t)description->choix_09 << 17;
    }
    registres[0x40 / 4] = description->choix_06;
    registres[0x1c / 4] = configuration | ((uint32_t)description->choix_05 << 13);
    registres[0x7c / 4] = (uint32_t)description->choix_0c << 24;
    description->etat = 1;
    registres[0x18 / 4] = 1;
    return ADC_OK;
}

/* 0x8598. Le rang choisit la position du canal dans le mot de séquence. */
uint32_t moteur_adc_decrire_rang(uint32_t registres[32], DescriptionAdc *description,
                                const RangAdc *rang)
{
    if (rang->canal > 18 || rang->rang > 4 || rang->seuil > 4095 || rang->classe > 3)
        return ADC_PARAMETRE_REJETE;

    const unsigned position = 6u * rang->rang + 2;
    registres[0x54 / 4] = remplacer_champ(registres[0x54 / 4],
        (UINT32_C(0x1f) << position) | 3u,
        ((uint32_t)rang->canal << position) | rang->classe);

    uint32_t resultat = ADC_OK;
    const uint32_t bit_option = UINT32_C(1) << 25;
    registres[0x1c / 4] = remplacer_champ(registres[0x1c / 4], bit_option,
                                         rang->option == 1 ? bit_option : 0);
    if (description->mode == 2) {
        if (rang->option == 0) {
            registres[0x1c / 4] |= UINT32_C(1) << 20;
        } else {
            description->etat |= 8;
            description->indicateurs |= 1;
            resultat = ADC_INDICATEUR_POSE;
        }
    }

    const unsigned canal = rang->canal;
    const unsigned mot = canal < 3 ? 0x20 : 0x24 + 4 * ((canal - 3) / 4);
    const unsigned decalage = canal < 3 ? 8u * (canal + 1) : 8u * (canal - 3);
    registres[mot / 4] = remplacer_champ(registres[mot / 4],
        decalage_thumb(UINT32_C(0xff), decalage), decalage_thumb(rang->champ_canal, decalage));
    if (rang->rang != 0)
        registres[0x58 / 4 + rang->rang - 1] = rang->seuil;
    return resultat;
}

/* 0x83F4. Un mode accepté choisit un seul bit de la sélection. */
uint32_t moteur_adc_selectionner(uint32_t registres[32], uint32_t selection)
{
    const uint32_t masque_bas = 0xff;
    if (selection == 0 || (selection & (selection - 1)) != 0 ||
        (selection > masque_bas && selection != 0x8000))
        return ADC_PARAMETRE_REJETE;
    registres[0x14 / 4] = selection;
    return ADC_OK;
}

/* 0x2830. Le modèle de carte opère sur l'état fourni par le vérificateur. */
void moteur_preparer_acquisition(InstantaneAcquisitionMoteur *instantane)
{
    uint32_t *registres = instantane->adc;
    DescriptionAdc description = {.instance = UINT32_C(0x40012400), .choix_0a = 3, .choix_0b = 3};
    moteur_adc_reinitialiser(registres, &description);
    moteur_adc_preparer(registres, &description);

    static const uint8_t canaux[] = {12, 11, 10, 15};
    for (unsigned i = 0; i < sizeof canaux; ++i) {
        const RangAdc rang = {.canal = canaux[i], .rang = (uint8_t)(i + 1),
                             .champ_canal = 4, .classe = 3};
        moteur_adc_decrire_rang(registres, &description, &rang);
    }

    registres[0x20 / 4] |= UINT32_C(0x04040403);
    for (unsigned mot = 0x24; mot <= 0x2c; mot += 4)
        registres[mot / 4] |= UINT32_C(0x04040404);
    registres[0x40 / 4] |= UINT32_C(0x0e1c6104);
    registres[0x44 / 4] |= 9;
    registres[0x1c / 4] |= 1;
    registres[0x54 / 4] |= 0x40;
    registres[0] |= 0x40;

    instantane->priorite_irq12 = remplacer_champ(instantane->priorite_irq12, 0xff, 0x40);
    instantane->activation_irq = UINT32_C(1) << 12;
    instantane->attente_irq = UINT32_C(1) << 12;
    moteur_adc_selectionner(registres, 0x20);
    moteur_adc_selectionner(registres, 4);
    registres[0x18 / 4] |= 1;
}

/* 0x9D1C. Le banc réserve les 16 groupes du tableau simulé. */
void moteur_memoire_transfert(uint32_t registres[128], unsigned groupe, uint32_t valeur)
{
    if (groupe < 16) {
        uint32_t *mot = &registres[(0x108 + 16 * groupe) / 4];
        if (*mot != valeur)
            *mot = valeur;
    }
}

/* 0x292C. Les adresses sont les valeurs observées dans les mots de transfert. */
void moteur_preparer_transfert_acquisition(InstantaneAcquisitionMoteur *instantane)
{
    uint32_t *transfert = instantane->transfert;
    transfert[0x04 / 4] = 1;
    transfert[0x100 / 4] = UINT32_C(0x40012450);
    transfert[0x104 / 4] = UINT32_C(0x20001692);
    moteur_memoire_transfert(transfert, 0, UINT32_C(0x5d000041));
    transfert[0x28 / 4] = 1;
    transfert[0x14 / 4] = 1;
    transfert[0x70 / 4] = 0x19;
    transfert[0x50 / 4] |= 1;
    transfert[0x108 / 4] |= 1;
    instantane->activation_irq = 0x200;
    instantane->priorite_groupe_08 &= UINT32_C(0xffff00ff);
}
