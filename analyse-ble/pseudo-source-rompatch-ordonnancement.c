#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef uint16_t (*LireDemiMot)(void *contexte, unsigned moitie);
typedef uint32_t (*LireCompteur)(void *contexte, uint32_t index);

/* 0x00219C58. Le demi-mot haut est lu avant le demi-mot bas. */
uint32_t rompatch_assembler_compteur(LireDemiMot lire, void *contexte)
{
    const uint32_t haut = lire(contexte, 1);
    const uint16_t bas = lire(contexte, 0);
    return (haut << 16) | bas;
}

static uint32_t lire_paire_stable(LireCompteur lire, void *contexte, uint32_t index,
                                 uint32_t masque)
{
    uint32_t courant = lire(contexte, index);
    for (;;) {
        const uint32_t precedent = courant;
        courant = lire(contexte, index);
        if (((courant ^ precedent) & masque) == 0) {
            return precedent;
        }
    }
}

/* 0x00219C68. Le lecteur encapsule les deux accès du compteur précédent. */
uint32_t rompatch_stabiliser_compteur(LireCompteur lire, void *contexte)
{
    return lire_paire_stable(lire, contexte, 0, UINT32_C(0xffff0000));
}

/* 0x00219C80. La ROM propose trois index et deux bits de comparaison. */
uint32_t rompatch_stabiliser_lecture_indexee(LireCompteur lire, void *contexte, uint32_t index)
{
    if (index >= 3) {
        return UINT32_MAX;
    }
    return lire_paire_stable(lire, contexte, index, UINT32_C(0x00030000));
}

typedef struct EntreePhaseRomPatch {
    const struct EntreePhaseRomPatch *suivante;
    uint32_t instant;
    uint16_t intervalle;
    uint16_t parametre_a;
    uint16_t parametre_b;
    uint8_t indice;
} EntreePhaseRomPatch;

typedef struct {
    uint16_t phase;
    uint16_t intervalle_double;
    uint8_t qualifiant;
} LignePhaseRomPatch;

typedef struct {
    uint16_t resultat;
    uint16_t parametre;
    uint8_t option;
} DemandePhaseRomPatch;

typedef struct {
    void *contexte;
    uint32_t (*horloge)(void *);
    uint32_t (*caracteristiques)(void *, uint32_t, uint32_t);
    uint32_t (*qualifier)(void *, uint32_t, uint32_t, uint32_t, uint32_t);
    uint16_t (*evaluer)(void *, uint16_t, uint8_t, const LignePhaseRomPatch *, size_t);
} OperationsPhaseRomPatch;

uint16_t rompatch_phase(uint32_t instant, uint32_t intervalle, uint32_t reference);

/* 0x0021ABFE. Le tableau de travail fourni par l'appelant du modèle peut
 * contenir les lignes de la liste, hors entrée explicitement exclue. */
void rompatch_preparer_table_phases(const EntreePhaseRomPatch *liste,
                                  const EntreePhaseRomPatch *exclue,
                                  DemandePhaseRomPatch *demande,
                                  const OperationsPhaseRomPatch *operations,
                                  LignePhaseRomPatch *table)
{
    size_t nombre = 0;
    const uint32_t reference = operations->horloge(operations->contexte) >> 1;
    for (const EntreePhaseRomPatch *entree = liste; entree != NULL; entree = entree->suivante) {
        if (entree == exclue) {
            continue;
        }
        LignePhaseRomPatch *ligne = &table[nombre++];
        ligne->intervalle_double = (uint16_t)(entree->intervalle * 2u);
        ligne->phase = rompatch_phase(entree->instant, ligne->intervalle_double, reference);
        const uint32_t resume = operations->caracteristiques(operations->contexte, entree->indice, 14);
        ligne->qualifiant = (uint8_t)operations->qualifier(
            operations->contexte, (resume >> 13) & 3, entree->parametre_a,
            (resume >> 11) & 3, entree->parametre_b
        );
    }
    demande->resultat = operations->evaluer(
        operations->contexte, demande->parametre, demande->option, table, nombre
    );
}

/* 0x0021B338 et 0x0021B34C. Masques distincts, test identique. */
bool rompatch_tester_masque_evenement(uint16_t masque, uint32_t index)
{
    const uint8_t position = (uint8_t)index;
    return position < 16 && (masque & (UINT32_C(1) << position)) != 0;
}

static void effacer_plage(uint32_t *mots, unsigned premier, unsigned fin)
{
    for (unsigned i = premier; i < fin; ++i) {
        mots[i] = 0;
    }
}

/* 0x00219522. Les seuils déterminent les plages à effacer et leur ordre. */
void rompatch_effacer_plages_table(uint32_t mots[89], uint8_t indice)
{
    if (indice < 10) {
        effacer_plage(mots, 79, 89);
    }
    if (indice < 9) {
        effacer_plage(mots, 48, 78);
    }
    if (indice < 8) {
        effacer_plage(mots, 34, 48);
        mots[78] = 0;
    }
    if (indice < 7) {
        effacer_plage(mots, 32, 34);
    }
}

typedef struct {
    uint32_t adresse_mots;
    uint8_t capacite;
    uint8_t lecture;
    uint8_t ecriture;
    uint8_t nombre;
} EnteteFileRomPatch;

/* 0x00219578. Le descripteur commence huit octets après la base. */
void rompatch_initialiser_entete_file(EnteteFileRomPatch *entete, uint32_t base)
{
    *entete = (EnteteFileRomPatch){ base + 16, 11, 0, 0, 0 };
}

/* 0x0021A4DA. Conversion des codes rencontrés dans un champ de trois bits. */
uint32_t rompatch_convertir_code_etat(uint32_t code)
{
    static const uint8_t codes[] = {0, 1, 6, 2, 1};
    return code < sizeof(codes) ? codes[code] : 0;
}

/* 0x0021BB64. Le facteur est la valeur basse de 16 bits du résultat ROM. */
int32_t rompatch_correction_arrondie(uint16_t facteur, uint8_t indice, uint8_t reference,
                                    int8_t base, uint8_t ajustement)
{
    const int32_t somme = facteur * (reference - indice) + 100 * (base - ajustement);
    const int32_t arrondi = (somme + (somme < 0 ? -500 : 500)) / 1000;
    const uint8_t octet = (uint8_t)arrondi;
    return octet <= INT8_MAX ? octet : (int32_t)octet - 256;
}
