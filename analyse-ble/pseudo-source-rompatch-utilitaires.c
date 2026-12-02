#include <stdbool.h>
#include <stdint.h>

/* Le compteur du calcul de phase couvre 2^27 unités. Les troncatures à
 * 16 bits interviennent aussi pendant le calcul, avant le résultat final. */
static const uint32_t periode_compteur = UINT32_C(1) << 27;

/* UDIV avec DIV_0_TRP désactivé, comme dans l'émulateur de comparaison. */
static uint32_t quotient_thumb(uint32_t dividende, uint32_t diviseur)
{
    return diviseur == 0 ? 0 : dividende / diviseur;
}

/* 0x0021ABBA. Deuxième entrée du calcul, avec un quotient déjà fourni. */
uint16_t rompatch_phase_avec_quotient(uint32_t quotient, uint32_t intervalle,
                                    uint32_t reference, uint32_t instant)
{
    uint32_t reste = (uint16_t)(instant - intervalle * quotient);
    const uint32_t demi_periode = periode_compteur / 2;
    if (instant < reference && reference - instant >= demi_periode) {
        reste = (reste - intervalle) & (periode_compteur - 1);
    } else if (instant > reference && instant - reference >= demi_periode) {
        const uint32_t reste_rebouclage = periode_compteur
            - intervalle * quotient_thumb(periode_compteur, intervalle);
        reste += (uint16_t)(intervalle - reste_rebouclage);
    } else {
        return (uint16_t)reste;
    }
    return (uint16_t)(reste - intervalle * quotient_thumb(reste, intervalle));
}

/* 0x0021ABB4. 0x00002B04 renvoie à cette entrée depuis le premier bloc. */
uint16_t rompatch_phase(uint32_t instant, uint32_t intervalle, uint32_t reference)
{
    return rompatch_phase_avec_quotient(
        quotient_thumb(instant, intervalle), intervalle, reference, instant
    );
}

/* 0x0021874C. Copie en ordre croissant, y compris en cas de recouvrement. */
void rompatch_copier_octets(uint8_t *destination, const uint8_t *source, int32_t longueur)
{
    for (int32_t i = 0; i < longueur; ++i) {
        destination[i] = source[i];
    }
}

typedef struct {
    uint32_t *mots;
    uint8_t capacite;
    uint8_t lecture;
    uint8_t ecriture;
    uint8_t nombre;
} FileRomPatch;

static uint8_t avancer_index(uint8_t index, uint8_t capacite)
{
    const uint32_t suivant = (uint32_t)index + 1;
    return (uint8_t)(suivant - capacite * quotient_thumb(suivant, capacite));
}

/* LSLS utilise l'octet bas de l'index et donne zéro pour un décalage >=32. */
static uint32_t bit_evenement(uint32_t mot)
{
    const uint8_t identifiant = (uint8_t)mot;
    return identifiant < 32 ? UINT32_C(1) << identifiant : 0;
}

/* Effet commun des producteurs 0x002187AC et 0x00218EEA sur une file.
 * Sélection de la file et du masque réalisée par leurs appelants dans ce C. */
void rompatch_ajouter_evenement(FileRomPatch *file, uint32_t *en_attente, uint32_t mot)
{
    const uint32_t bit = bit_evenement(mot);
    if ((*en_attente & bit) != 0) {
        return;
    }
    if (file->nombre != file->capacite) {
        file->mots[file->ecriture] = mot;
        file->ecriture = avancer_index(file->ecriture, file->capacite);
        ++file->nombre;
    }
    *en_attente |= bit;
}

/* 0x002191EA. Le mot de repli est lu même quand la file est vide. */
uint32_t rompatch_retirer_evenement(FileRomPatch *file, uint32_t *en_attente, uint32_t repli)
{
    uint32_t mot = repli;
    if (file->nombre != 0) {
        mot = file->mots[file->lecture];
        file->lecture = avancer_index(file->lecture, file->capacite);
        --file->nombre;
    }
    if ((mot & UINT32_C(0x80)) == 0) {
        *en_attente &= ~bit_evenement(mot);
    }
    return mot;
}

/* 0x0021B360 et 0x0021B370. La tête est consultée après le test de vacuité. */
bool rompatch_file_vide(const FileRomPatch *file)
{
    return file->nombre == 0;
}

uint32_t rompatch_lire_tete(const FileRomPatch *file)
{
    return file->mots[file->lecture];
}

typedef struct {
    FileRomPatch *file;
    uint32_t *attente;
    uint8_t *masque_octet;
    uint32_t repli_retrait;
    uint32_t repli_notification;
} FileRomPatchSuivie;

typedef struct {
    uint32_t (*entrer)(void *contexte);
    void (*sortir)(void *contexte, uint32_t etat);
    bool (*doit_marquer)(void *contexte, uint8_t identifiant);
    void (*notifier)(void *contexte, uint8_t identifiant, uint8_t argument);
    void *contexte;
} RappelsFileRomPatch;

/* 0x00219226. Le mot retiré et le mot présenté au rappel sont distincts. */
uint32_t rompatch_servir_file(FileRomPatchSuivie *etat, const RappelsFileRomPatch *rappels)
{
    const uint32_t garde = rappels->entrer(rappels->contexte);
    const uint32_t retire = rompatch_retirer_evenement(etat->file, etat->attente, etat->repli_retrait);
    const uint32_t prochain = rompatch_file_vide(etat->file)
                             ? etat->repli_notification : rompatch_lire_tete(etat->file);
    rappels->sortir(rappels->contexte, garde);

    const uint8_t identifiant = (uint8_t)prochain;
    if (identifiant < 128) {
        if (rappels->doit_marquer(rappels->contexte, identifiant)) {
            const uint32_t marque = rappels->entrer(rappels->contexte);
            *etat->masque_octet |= (uint8_t)bit_evenement(prochain);
            rappels->sortir(rappels->contexte, marque);
        }
        rappels->notifier(rappels->contexte, identifiant, (uint8_t)(prochain >> 8));
    }
    return retire;
}

static int32_t identifiant_signe(uint32_t mot)
{
    const uint8_t bas = (uint8_t)mot;
    return bas < 128 ? bas : (int32_t)bas - 256;
}

/* 0x00219284. Le contexte est une file cohérente, d'une capacité non nulle.
 * Pour un retrait intérieur, le firmware ne touche ni au masque ni à la tête. */
void rompatch_retirer_identifiant(FileRomPatchSuivie *etat, int32_t identifiant,
                                 const RappelsFileRomPatch *rappels)
{
    const uint32_t garde = rappels->entrer(rappels->contexte);
    FileRomPatch *const file = etat->file;
    if (!rompatch_file_vide(file)) {
        if (identifiant_signe(rompatch_lire_tete(file)) == identifiant) {
            rompatch_servir_file(etat, rappels);
        } else {
            uint8_t pos = avancer_index(file->lecture, file->capacite);
            while (pos != file->ecriture && identifiant_signe(file->mots[pos]) != identifiant) {
                pos = avancer_index(pos, file->capacite);
            }
            if (pos != file->ecriture) {
                uint8_t suivant = avancer_index(pos, file->capacite);
                while (suivant != file->ecriture) {
                    file->mots[pos] = file->mots[suivant];
                    pos = suivant;
                    suivant = avancer_index(pos, file->capacite);
                }
                file->ecriture = pos;
                --file->nombre;
            }
        }
    }
    rappels->sortir(rappels->contexte, garde);
}

/* 0x0021BBAE. Le compteur natif est signé sur un octet. L'appelant visible
 * utilise uniquement 4, 8 ou 16 éléments. Domaine fini ici : longueur <=127. */
uint8_t rompatch_indice_candidat(float valeur, const float *candidats, int32_t longueur)
{
    float meilleur_ecart = 100.0f;
    uint8_t indice = 0;
    for (int32_t i = 0; i < longueur; ++i) {
        float ecart = valeur - candidats[i];
        if (ecart < 0.0f) {
            ecart = -ecart;
        }
        if (ecart < meilleur_ecart) {
            meilleur_ecart = ecart;
            indice = (uint8_t)i;
        }
    }
    return indice;
}

typedef struct {
    uint8_t actif;
    uint16_t masque;
    uint8_t echelles[4];
} EchellesCandidatsRomPatch;

typedef struct {
    const float *courte;
    const float *intermediaire;
    const float *speciale;
    const float *longue;
} TablesCandidatsRomPatch;

/* 0x0021BBF0. La base des quatre tables est en RAM et les diviseurs sont des littéraux. */
uint32_t rompatch_indice_candidat_avec_echelle(uint32_t choix, uint32_t mesure,
                                               const EchellesCandidatsRomPatch *echelles,
                                               const TablesCandidatsRomPatch *tables)
{
    if (choix < 9 || choix > 12) {
        return choix;
    }

    const unsigned index = choix - 9;
    float echelle = 1.0f;
    if (!(echelles->masque & (1u << choix)) && echelles->actif != 0) {
        const float diviseur = choix == 11 ? 10.0f : 100.0f;
        echelle = (float)echelles->echelles[index] / diviseur;
    }
    const float mesure_unitaire = (float)mesure / 1000.0f;
    const float cible = mesure_unitaire / echelle;
    const float *const candidats[] = {
        tables->courte, tables->intermediaire, tables->speciale, tables->longue
    };
    const int32_t nombres[] = {4, 8, 8, 16};
    return rompatch_indice_candidat(cible, candidats[index], nombres[index]);
}
