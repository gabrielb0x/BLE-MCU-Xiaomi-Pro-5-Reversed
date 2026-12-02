#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint16_t entree;
    uint16_t retour;
    uint8_t indicateurs;
} EtatDiagnosticBms;

typedef struct {
    /* Les mesures thermiques sont signées. Les tensions et le courant
       peuvent utiliser toute leur largeur non signée. */
    int64_t seuil_entree;
    int64_t seuil_retour;
    uint16_t duree_entree;
    uint16_t duree_retour;
} ProfilDiagnosticBms;

typedef enum {
    TENSION_MAXIMALE,
    TENSION_MINIMALE,
    TEMPERATURE_BASSE,
    TENSION_MOYENNE,
    TENSION_MINIMALE_SECONDAIRE,
    TEMPERATURE_HAUTE_SOUS_COURANT,
    TEMPERATURE_BASSE_SOUS_COURANT,
    TENSION_MOYENNE_SECONDAIRE,
    MAGNITUDE_COURANT
} DiagnosticBms;

typedef struct {
    uint8_t masque;
    uint8_t modes_entree;
    bool seuil_haut;
    bool entree_sous_courant;
    bool reinitialiser_retour;
    int8_t mode_retour_immediat;
} ReglageDiagnosticBms;

static const ReglageDiagnosticBms reglages[] = {
    [TENSION_MAXIMALE]          = {1u << 0, 0x05, true,  false, false,  1}, /* 0x08011BF8 */
    [TENSION_MINIMALE]          = {1u << 3, 0x06, false, false, true,   0}, /* 0x08011CD0 */
    [TEMPERATURE_BASSE]        = {1u << 5, 0x06, false, false, false, -1}, /* 0x08012468 */
    [TENSION_MOYENNE]           = {1u << 6, 0x06, false, false, true,   0}, /* 0x080125C4 */
    [TENSION_MINIMALE_SECONDAIRE] = {1u << 2, 0x06, false, false, false,  0}, /* 0x08016A54 */
    [TEMPERATURE_HAUTE_SOUS_COURANT] = {1u << 2, 0x02, true,  true, false, -1}, /* 0x08016B2C */
    [TEMPERATURE_BASSE_SOUS_COURANT] = {1u << 4, 0x02, false, true, false, -1}, /* 0x08016BEC */
    [TENSION_MOYENNE_SECONDAIRE] = {1u << 5, 0x06, false, false, false,  0}, /* 0x08016DF8 */
};

static bool franchit(int64_t mesure, int64_t seuil, bool vers_le_haut)
{
    return vers_le_haut ? mesure >= seuil : mesure <= seuil;
}

/* 0x08016CAC. Le compteur de retour avance à chaque appel avec bit actif,
   même lorsque la magnitude reste supérieure au seuil de retour. */
static void evaluer_magnitude(EtatDiagnosticBms *etat, const ProfilDiagnosticBms *profil,
                             uint8_t mode, uint32_t magnitude)
{
    const unsigned masque = 1u << 2;
    if (mode != 1) {
        etat->entree = 0;
    } else if (!(etat->indicateurs & masque)) {
        if (magnitude < profil->seuil_entree) {
            etat->entree = 0;
        } else if (++etat->entree >= profil->duree_entree) {
            etat->indicateurs |= masque;
            etat->entree = 0;
        }
    }

    if (etat->indicateurs & masque) {
        ++etat->retour;
        if (magnitude <= profil->seuil_retour && etat->retour >= profil->duree_retour) {
            etat->retour = 0;
            etat->indicateurs &= (uint8_t)~masque;
        }
    }
}

void bms_evaluer_diagnostic(EtatDiagnosticBms *etat, const ProfilDiagnosticBms *profil,
                           DiagnosticBms diagnostic, uint8_t mode, int64_t mesure,
                           uint32_t magnitude)
{
    if (diagnostic == MAGNITUDE_COURANT) {
        evaluer_magnitude(etat, profil, mode, magnitude);
        return;
    }

    const ReglageDiagnosticBms *const r = &reglages[diagnostic];
    const bool entree_active = mode <= 2 && (r->modes_entree & (1u << mode))
                               && (!r->entree_sous_courant || magnitude >= 100);
    if (entree_active && !(etat->indicateurs & r->masque)) {
        if (!franchit(mesure, profil->seuil_entree, r->seuil_haut)) {
            etat->entree = 0;
        } else if (++etat->entree >= profil->duree_entree) {
            etat->indicateurs |= r->masque;
            etat->entree = 0;
            if (r->reinitialiser_retour)
                etat->retour = 0;
        }
    }

    /* Le firmware relit l'indicateur après la première décision. */
    if (etat->indicateurs & r->masque) {
        if (mode == r->mode_retour_immediat && magnitude >= 100) {
            etat->indicateurs &= (uint8_t)~r->masque;
            etat->retour = 0;
        } else if (!franchit(mesure, profil->seuil_retour, !r->seuil_haut)) {
            etat->retour = 0;
        } else if (++etat->retour >= profil->duree_retour) {
            etat->indicateurs &= (uint8_t)~r->masque;
            etat->retour = 0;
        }
    }
}
