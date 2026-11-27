#include <stdint.h>

typedef struct {
    uint32_t coefficients[3];
    uint32_t commande;
    uint32_t recharge;
    uint32_t courant;
} EtatDelaiMoteur;

/* 0x90B4. Trois facteurs d'échelle, construits avec des quotients entiers. */
void moteur_delai_depuis_horloge(EtatDelaiMoteur *etat, uint32_t horloge,
                                uint32_t recharge, uint32_t courant,
                                uint8_t source, uint8_t options)
{
    const uint32_t predivisee = source == 0 ? horloge >> 3 : horloge;
    etat->coefficients[0] = predivisee / 1000;
    etat->coefficients[1] = predivisee / 10000;
    etat->coefficients[2] = predivisee / 100000;
    etat->recharge = recharge;
    etat->courant = courant;
    etat->commande = ((uint32_t)source << 2) | options;
}

/* 0x9114. La commande conserve les bits posés par l'appelant. */
void moteur_delai_initialiser_fixe(EtatDelaiMoteur *etat)
{
    etat->coefficients[0] = 4000;
    etat->coefficients[1] = 400;
    etat->coefficients[2] = 40;
    etat->recharge |= UINT32_C(0xffffff);
    etat->courant &= ~UINT32_C(0xffffff);
    etat->commande |= 5;
}

typedef uint32_t (*LireDelaiMoteur)(void *contexte);
typedef void (*EcrireDelaiMoteur)(void *contexte, uint32_t mot);

static void attendre_echeance(uint32_t seuil, LireDelaiMoteur lire, void *contexte)
{
    while ((lire(contexte) & UINT32_C(0xffffff)) > seuil) {
        /* Le vérificateur fournit une lecture qui évolue à chaque passage. */
    }
}

/* 0x9154. Le produit et la soustraction sont évalués sur des mots de 32 bits. */
void moteur_delai_attendre_variable(uint32_t valeur, uint32_t repetitions, uint32_t coefficient,
                                   LireDelaiMoteur lire, EcrireDelaiMoteur ecrire, void *contexte)
{
    const uint32_t seuil = UINT32_C(0x1000000) - coefficient * valeur;
    for (; repetitions != 0; repetitions = (uint16_t)(repetitions - 1)) {
        ecrire(contexte, UINT32_C(0xffffff));
        attendre_echeance(seuil, lire, contexte);
    }
}

/* 0x918C. Une lecture préalable fournit les bits hauts du mot écrit. */
void moteur_delai_attendre_fixe(uint32_t valeur, uint32_t repetitions, uint32_t coefficient,
                               LireDelaiMoteur lire, EcrireDelaiMoteur ecrire, void *contexte)
{
    const uint32_t seuil = UINT32_C(0x1000000) - coefficient * valeur;
    for (; repetitions != 0; repetitions = (uint16_t)(repetitions - 1)) {
        ecrire(contexte, lire(contexte) | UINT32_C(0xffffff));
        attendre_echeance(seuil, lire, contexte);
    }
}
