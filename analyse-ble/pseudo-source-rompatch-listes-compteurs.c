#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct NoeudRomPatch NoeudRomPatch;
struct NoeudRomPatch {
    const NoeudRomPatch *suivant;
};

typedef struct {
    const NoeudRomPatch *tete;
} ListeAssocieeRomPatch;

typedef struct {
    const NoeudRomPatch *tete;
    const ListeAssocieeRomPatch *liste_associee;
    uint32_t reference;
    uint32_t compteur_local;
    uint8_t indicateur;
} DescripteurRomPatch;

typedef struct {
    uint32_t etat;
    DescripteurRomPatch *descripteur;
} ContexteListesRomPatch;

typedef struct {
    void *contexte;
    void (*liberer)(void *contexte, const void *objet);
    void (*apres_detachement)(void *contexte, DescripteurRomPatch *descripteur);
    void (*notifier)(void *contexte, uint32_t reference, uint32_t valeur);
} RappelsListesRomPatch;

static void liberer_maillons(ContexteListesRomPatch *contexte, const NoeudRomPatch *noeud,
                             const RappelsListesRomPatch *rappels)
{
    const unsigned maximum_par_appel = 11;
    const uint32_t unite_compteur = UINT32_C(1) << 27;
    const uint32_t bit_superieur = UINT32_C(1) << 31;
    for (unsigned i = 0; noeud != NULL && i < maximum_par_appel; ++i) {
        /* Le prochain maillon est lu avant de remettre l'actuel à la ROM. */
        const NoeudRomPatch *suivant = noeud->suivant;
        rappels->liberer(rappels->contexte, noeud);
        const uint32_t avant = contexte->etat;
        contexte->etat = (avant & bit_superieur) |
                         ((avant - unite_compteur) & ~bit_superieur);
        noeud = suivant;
    }
}

/* 0x0021B1A6. Détache la liste principale et traite le descripteur restant. */
void rompatch_detacher_liste_principale(ContexteListesRomPatch *contexte,
                                       const RappelsListesRomPatch *rappels)
{
    DescripteurRomPatch *descripteur = contexte->descripteur;
    if (descripteur == NULL) {
        return;
    }
    if (descripteur->tete != NULL) {
        liberer_maillons(contexte, descripteur->tete, rappels);
        descripteur->tete = NULL;
        rappels->apres_detachement(rappels->contexte, descripteur);
    }

    if (descripteur->liste_associee != NULL) {
        rappels->notifier(rappels->contexte, descripteur->reference, 252);
        descripteur->indicateur = 0;
    } else {
        descripteur->compteur_local = 0;
        rappels->liberer(rappels->contexte, descripteur);
        contexte->descripteur = NULL;
        contexte->etat &= ~(UINT32_C(15) << 27);
    }
}

/* 0x0021B214. Détache la liste associée en laissant le descripteur principal. */
void rompatch_detacher_liste_associee(ContexteListesRomPatch *contexte,
                                    const RappelsListesRomPatch *rappels)
{
    DescripteurRomPatch *descripteur = contexte->descripteur;
    if (descripteur == NULL || descripteur->liste_associee == NULL) {
        return;
    }
    const ListeAssocieeRomPatch *liste = descripteur->liste_associee;
    liberer_maillons(contexte, liste->tete, rappels);
    rappels->liberer(rappels->contexte, liste);
    descripteur->liste_associee = NULL;
}

/* 0x00219062 et 0x00219064, après lecture du demi-mot. */
bool rompatch_observer_trois_champs(uint16_t observation, void (*journal)(void *), void *contexte)
{
    for (unsigned i = 0; i < 3; ++i, observation >>= 4) {
        if ((observation & 15u) == 8u) {
            journal(contexte);
            return true;
        }
    }
    return false;
}

typedef struct {
    uint32_t compteur;
    uint32_t facteur_division;
    uint32_t duree;
    uint8_t observation_active;
} MesureDureeRomPatch;

/* 0x002194E2. Le bit d'observation peut être effacé pendant l'appel simulé.
 * S'il est posé à la fin, il doit l'avoir été au début et le diviseur est non nul. */
void rompatch_mesurer_duree(MesureDureeRomPatch *mesure, void (*routine)(void *), void *contexte)
{
    const unsigned actif = 1u << 5;
    const uint32_t masque_compteur = (UINT32_C(1) << 26) - 1;
    const uint32_t debut = mesure->observation_active & actif ? mesure->compteur : 0;
    routine(contexte);
    if (mesure->observation_active & actif) {
        const uint32_t duree_ticks = (mesure->compteur - debut) & masque_compteur;
        const uint64_t produit = (uint64_t)duree_ticks * UINT64_C(1000000);
        mesure->duree = (uint32_t)(produit / mesure->facteur_division) + 1u;
    }
}
