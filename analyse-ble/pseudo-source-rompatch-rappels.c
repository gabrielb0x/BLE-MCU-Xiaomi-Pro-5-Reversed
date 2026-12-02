#include <stdint.h>

typedef struct {
    uint8_t drapeaux;
    uint8_t drapeaux_paires;
    uint8_t octet;
    uint8_t paires[3];
} DonneesRappelsRomPatch;

typedef struct {
    const DonneesRappelsRomPatch *source;
    uint8_t *resultats;
    uint16_t *compteur;
} EtatRappelsRomPatch;

typedef enum {
    RAPPEL_AVANT_PREMIERE_COPIE,
    RAPPEL_PREMIERE_COPIE,
    RAPPEL_REPLI_PREMIERE_COPIE,
    RAPPEL_SECONDE_COPIE,
    RAPPEL_REPLI_SECONDE_COPIE,
    RAPPEL_JOURNAL_COPIE,
    RAPPEL_DEMI_MOT_BAS,
    RAPPEL_DEMI_MOT_HAUT,
    RAPPEL_FIN_PAIRE,
    RAPPEL_JOURNAL_COMPTEUR
} EffetRappelsRomPatch;

typedef void (*ObserverRappelsRomPatch)(void *, EffetRappelsRomPatch, uint16_t);

typedef struct {
    uint8_t drapeaux;
    uint8_t premier;
    uint8_t second;
} SourceDeuxOctets;

typedef struct {
    const SourceDeuxOctets *source;
    uint32_t mot_auxiliaire;
    uint8_t premier;
    uint8_t second;
} EtatDeuxOctets;

typedef void (*ObserverDeuxOctets)(void *contexte, unsigned etape, uint8_t premier, uint8_t second);

/* 0x00001E36. Les rappels précèdent la lecture de la source. */
void rompatch_actualiser_deux_octets(EtatDeuxOctets *etat, ObserverDeuxOctets observer,
                                     void *contexte)
{
    if (etat->mot_auxiliaire != 0) {
        observer(contexte, 0, 0, 0);
    }
    observer(contexte, 1, 0, 0);
    const SourceDeuxOctets *source = etat->source;
    if ((source->drapeaux & 4) == 0) {
        etat->premier = source->premier;
        etat->second = source->second;
        observer(contexte, 2, source->premier, source->second);
    }
}

/* 0x00001E74. Les rappels peuvent actualiser la source avant la copie. */
void rompatch_actualiser_premier_octet(EtatRappelsRomPatch *etat,
                                       ObserverRappelsRomPatch observer, void *contexte)
{
    if (etat->source->drapeaux & 0x18) {
        observer(contexte, RAPPEL_REPLI_PREMIERE_COPIE, 0);
        return;
    }
    observer(contexte, RAPPEL_AVANT_PREMIERE_COPIE, 0);
    observer(contexte, RAPPEL_PREMIERE_COPIE, 0);
    if (etat->source->drapeaux & 4) {
        observer(contexte, RAPPEL_JOURNAL_COPIE, 0);
    } else {
        etat->resultats[0] = etat->source->octet;
    }
}

/* 0x00001F10. La seconde copie possède son propre chemin de repli. */
void rompatch_actualiser_second_octet(EtatRappelsRomPatch *etat,
                                      ObserverRappelsRomPatch observer, void *contexte)
{
    if (etat->source->drapeaux & 0x40) {
        observer(contexte, RAPPEL_REPLI_SECONDE_COPIE, 0);
        return;
    }
    observer(contexte, RAPPEL_SECONDE_COPIE, 0);
    if (etat->source->drapeaux & 4) {
        observer(contexte, RAPPEL_JOURNAL_COPIE, 0);
    } else {
        etat->resultats[1] = etat->source->octet;
    }
}

/* 0x00001F4A. Les cinq premiers nibbles occupent les bits 31 à 12. */
void rompatch_assembler_paires(EtatRappelsRomPatch *etat, ObserverRappelsRomPatch observer,
                               void *contexte)
{
    const DonneesRappelsRomPatch *source = etat->source;
    if ((source->drapeaux_paires & 0x41) == 0x40) {
        const uint32_t mot = ((uint32_t)source->paires[0] << 24)
            | ((uint32_t)source->paires[1] << 16)
            | ((uint32_t)(source->paires[2] & 0xf0) << 8);
        observer(contexte, RAPPEL_DEMI_MOT_BAS, (uint16_t)mot);
        observer(contexte, RAPPEL_DEMI_MOT_HAUT, (uint16_t)(mot >> 16));
    }
    observer(contexte, RAPPEL_FIN_PAIRE, 0);
}

/* 0x0000196E. Le compteur est relu après journalisation. */
unsigned rompatch_traiter_compteur_impair(EtatRappelsRomPatch *etat,
                                          ObserverRappelsRomPatch observer, void *contexte)
{
    if (*etat->compteur & 1) {
        observer(contexte, RAPPEL_JOURNAL_COMPTEUR, 0);
        ++*etat->compteur;
    }
    return 0;
}
