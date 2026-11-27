/*
 * Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015.
 * Services AppPatch : temporisateurs, file GAP, événements de liaison,
 * représentation des propriétés Mi et utilitaires de recherche.
 *
 * Les structures C donnent le rôle des champs, sans imposer la disposition
 * RAM du Cortex-M. Les fonctions externes désignent les effets de la ROM
 * et du contrôleur radio. Les adresses sont celles de l'AppPatch décompressé.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* Temporisateurs --------------------------------------------------------- */

typedef uintptr_t IdentifiantTimer;
typedef void (*RappelTimer)(uint32_t argument);

typedef enum {
    SERVICE_OK = 0,
    SERVICE_ABSENT = 2,
    SERVICE_PLEIN = 4,
    SERVICE_ARGUMENT_INVALIDE = 6,
    SERVICE_ALLOCATION_REFUSEE = 12
} ResultatService;

typedef struct {
    IdentifiantTimer identifiant;
    RappelTimer rappel;
    uint32_t argument;
} EntreeTimer;

enum { NOMBRE_TIMERS = 20, PREMIER_TIMER_RECHERCHE_RESTREINTE = 10 };

typedef struct {
    EntreeTimer entrees[NOMBRE_TIMERS];
} RegistreTimers;

extern IdentifiantTimer creer_temporisateur_rom(bool periodique);
extern void programmer_temporisateur_rom(IdentifiantTimer identifiant,
                                          uint32_t delai, uint32_t argument);
extern void arreter_temporisateur_rom(IdentifiantTimer identifiant);
extern void liberer_temporisateur_rom(IdentifiantTimer identifiant);

/* Recherche commune des cinq parcours observés du registre. */
static EntreeTimer *chercher_timer(RegistreTimers *registre,
                                  IdentifiantTimer identifiant, size_t debut)
{
    for (size_t i = debut; i < NOMBRE_TIMERS; ++i) {
        if (registre->entrees[i].identifiant == identifiant) {
            return &registre->entrees[i];
        }
    }
    return NULL;
}

static ResultatService creer_timer_dans_plage(RegistreTimers *registre,
                                             IdentifiantTimer *sortie,
                                             RappelTimer rappel, bool periodique,
                                             size_t premier)
{
    if (sortie == NULL) {
        return SERVICE_ARGUMENT_INVALIDE;
    }
    EntreeTimer *entree = chercher_timer(registre, 0, premier);
    if (entree == NULL) {
        return SERVICE_PLEIN;
    }

    *sortie = creer_temporisateur_rom(periodique);
    if (*sortie == 0) {
        return SERVICE_ALLOCATION_REFUSEE;
    }
    entree->identifiant = *sortie;
    entree->rappel = rappel;
    return SERVICE_OK;
}

/* 0x0082003A. Recherche libre depuis la première entrée. */
ResultatService creer_timer_ble(RegistreTimers *registre, IdentifiantTimer *sortie,
                               RappelTimer rappel, bool periodique)
{
    return creer_timer_dans_plage(registre, sortie, rappel, periodique, 0);
}

/* 0x00820094. Recherche libre dans la seconde moitié du même registre. */
ResultatService creer_timer_ble_plage_restreinte(RegistreTimers *registre,
                                                IdentifiantTimer *sortie,
                                                RappelTimer rappel, bool periodique)
{
    return creer_timer_dans_plage(registre, sortie, rappel, periodique,
                                  PREMIER_TIMER_RECHERCHE_RESTREINTE);
}

/* 0x00820130. Enregistre l'argument du rappel avant l'appel ROM. */
ResultatService programmer_timer_ble(RegistreTimers *registre,
                                     IdentifiantTimer identifiant,
                                     uint32_t delai, uint32_t argument)
{
    if (identifiant == 0) {
        return SERVICE_ARGUMENT_INVALIDE;
    }
    EntreeTimer *entree = chercher_timer(registre, identifiant, 0);
    if (entree == NULL) {
        return SERVICE_ABSENT;
    }
    entree->argument = argument;
    programmer_temporisateur_rom(identifiant, delai, argument);
    return SERVICE_OK;
}

/* 0x0082016A. L'arrêt conserve les trois champs du registre. */
ResultatService arreter_timer_ble(RegistreTimers *registre,
                                  IdentifiantTimer identifiant)
{
    if (identifiant == 0) {
        return SERVICE_ARGUMENT_INVALIDE;
    }
    if (chercher_timer(registre, identifiant, 0) == NULL) {
        return SERVICE_ABSENT;
    }
    arreter_temporisateur_rom(identifiant);
    return SERVICE_OK;
}

/* 0x008200EE. Effacement des champs avant libération ROM. */
ResultatService liberer_timer_ble(RegistreTimers *registre,
                                  IdentifiantTimer identifiant)
{
    if (identifiant == 0) {
        return SERVICE_ARGUMENT_INVALIDE;
    }
    EntreeTimer *entree = chercher_timer(registre, identifiant, 0);
    if (entree == NULL) {
        return SERVICE_ABSENT;
    }
    *entree = (EntreeTimer){0};
    liberer_temporisateur_rom(identifiant);
    return SERVICE_OK;
}

/* 0x0082000E. Tail-call indirect avec l'argument mémorisé. */
void distribuer_expiration_timer_ble(RegistreTimers *registre,
                                     IdentifiantTimer identifiant)
{
    const EntreeTimer *entree = chercher_timer(registre, identifiant, 0);
    if (entree != NULL && entree->rappel != NULL) {
        entree->rappel(entree->argument);
    }
}

/* Passage du rappel ROM à la tâche applicative --------------------------- */

typedef struct {
    uint32_t entete;
    IdentifiantTimer timer;
} MessageApiMi;

typedef struct {
    unsigned canal;
    uintptr_t file_evenements;
    uintptr_t file_messages;
} MessagerieMi;

extern void creer_file_messages_mi(uintptr_t *file, unsigned capacite,
                                   unsigned taille_native);
extern bool poster_message_mi(uintptr_t file, const MessageApiMi *message);
extern bool poster_reveil_mi(uintptr_t file, unsigned canal);
extern bool retirer_message_mi(uintptr_t file, MessageApiMi *message);
extern void signaler_echec_depot_mi(bool depot_message);
extern void signaler_canal_mi_inattendu(unsigned reel, unsigned attendu);
extern void signaler_echec_retrait_mi(void);

/* 0x0081E098. Vingt messages de huit octets dans la représentation native. */
void initialiser_messagerie_mi(MessagerieMi *messagerie, uint8_t canal,
                               uintptr_t file_evenements)
{
    messagerie->canal = canal;
    messagerie->file_evenements = file_evenements;
    creer_file_messages_mi(&messagerie->file_messages, 20, 8);
}

/* 0x0081E138. Le réveil de la tâche suit le dépôt du message. */
bool mettre_message_api_mi_en_file(const MessagerieMi *messagerie,
                                    const MessageApiMi *message)
{
    if (!poster_message_mi(messagerie->file_messages, message)) {
        signaler_echec_depot_mi(true);
        return false;
    }
    if (!poster_reveil_mi(messagerie->file_evenements, messagerie->canal)) {
        signaler_echec_depot_mi(false);
        return false;
    }
    return true;
}

/* 0x0081FFFC, rappel ROM référencé par le littéral à 0x00820274.
 * Un type de message nul précède l'identifiant du temporisateur.
 */
void signaler_expiration_timer_depuis_rom(const MessagerieMi *messagerie,
                                           IdentifiantTimer timer, uint32_t entete)
{
    const MessageApiMi message = { .entete = entete & 0xffff0000u, .timer = timer };
    mettre_message_api_mi_en_file(messagerie, &message);
}

/* 0x0081E0F8. Le rappel de l'application s'exécute à la réception. */
void traiter_reveil_api_mi(RegistreTimers *registre, const MessagerieMi *messagerie,
                           unsigned canal)
{
    if (canal != messagerie->canal) {
        signaler_canal_mi_inattendu(canal, messagerie->canal);
        return;
    }
    MessageApiMi message;
    if (!retirer_message_mi(messagerie->file_messages, &message)) {
        signaler_echec_retrait_mi();
        return;
    }
    if ((uint16_t)message.entete == 0) {
        distribuer_expiration_timer_ble(registre, message.timer);
    }
}

/* Ordonnanceur des demandes de balayage et de publicité ----------------- */

typedef enum {
    GAP_BALAYAGE = 0,
    GAP_PUBLICITE = 1,
    GAP_DONNEES_PUBLICITAIRES = 2
} TypeDemandeGap;

enum { OCTETS_PUBLICITE_MAX = 31, DELAI_OPERATION_GAP = 500 };

typedef struct DemandeGap {
    struct DemandeGap *suivante;
    TypeDemandeGap type;
    bool demarrer;
    bool option_balayage;
    uint16_t parametres_radio[3];
    uint8_t donnees[OCTETS_PUBLICITE_MAX];
    uint8_t reponse_balayage[OCTETS_PUBLICITE_MAX];
    size_t taille_donnees;
    size_t taille_reponse;
} DemandeGap;

typedef struct {
    DemandeGap *tete;
    DemandeGap *queue;
    size_t nombre;
} FileGap;

typedef struct {
    DemandeGap *active;
    IdentifiantTimer temporisateur;
    FileGap attente;
} EtatOrdonnanceurGap;

extern DemandeGap *allouer_demande_gap(void);
extern void liberer_demande_gap(DemandeGap *demande);
extern IdentifiantTimer creer_timer_operations_gap(void);
extern void programmer_timer_operations_gap(IdentifiantTimer timer, uint32_t delai);
extern void arreter_timer_operations_gap(IdentifiantTimer timer);
extern void configurer_balayage_gap(bool option, const uint16_t *parametres);
extern int lancer_balayage_gap(void);
extern int terminer_balayage_gap(void);
extern int lancer_publicite_gap(const uint16_t *parametres);
extern int terminer_publicite_gap(void);
extern void regler_donnees_publicite_gap(const uint8_t *donnees, size_t taille);
extern void regler_reponse_balayage_gap(const uint8_t *donnees, size_t taille);
extern int appliquer_donnees_publicite_gap(void);
extern void journaliser_allocation_gap_refusee(TypeDemandeGap type, bool demarrage);
extern void journaliser_echec_gap(TypeDemandeGap type, int resultat);
extern void journaliser_fin_gap(TypeDemandeGap type, bool demarrage);
extern void journaliser_expiration_gap(void);

/* 0x0081C6B8, branche avec une demande en cours. */
static void ajouter_demande_gap(FileGap *file, DemandeGap *demande)
{
    demande->suivante = NULL;
    if (file->nombre == 0) {
        file->tete = demande;
    } else {
        file->queue->suivante = demande;
    }
    file->queue = demande;
    ++file->nombre;
}

/* 0x00827A6E. La dernière sortie efface aussi le pointeur de queue. */
DemandeGap *retirer_demande_gap(FileGap *file)
{
    if (file->nombre == 0) {
        return NULL;
    }
    DemandeGap *demande = file->tete;
    file->tete = demande->suivante;
    --file->nombre;
    if (file->nombre == 0) {
        file->queue = NULL;
    }
    return demande;
}

static void liberer_demande_gap_active(EtatOrdonnanceurGap *etat)
{
    arreter_timer_operations_gap(etat->temporisateur);
    if (etat->active != NULL) {
        liberer_demande_gap(etat->active);
        etat->active = NULL;
    }
}

/* 0x0081C6B8 et continuation commune à 0x0081C570 / 0x0081C6CA / 0x0081C6E8.
 * L'acceptation par le contrôleur déclenche une attente bornée. La boucle
 * traite aussitôt l'élément suivant si le contrôleur refuse une demande.
 */
static void avancer_ordonnanceur_gap(EtatOrdonnanceurGap *etat, DemandeGap *demande)
{
    while (demande != NULL) {
        if (etat->temporisateur == 0) {
            etat->temporisateur = creer_timer_operations_gap();
        }
        etat->active = demande;

        int resultat;
        switch (demande->type) {
        case GAP_BALAYAGE:
            if (demande->demarrer) {
                configurer_balayage_gap(demande->option_balayage, demande->parametres_radio);
                resultat = lancer_balayage_gap();
            } else {
                resultat = terminer_balayage_gap();
            }
            break;
        case GAP_PUBLICITE:
            resultat = demande->demarrer ? lancer_publicite_gap(demande->parametres_radio)
                                         : terminer_publicite_gap();
            break;
        case GAP_DONNEES_PUBLICITAIRES:
            if (demande->taille_donnees != 0) {
                regler_donnees_publicite_gap(demande->donnees, demande->taille_donnees);
            }
            if (demande->taille_reponse != 0) {
                regler_reponse_balayage_gap(demande->reponse_balayage, demande->taille_reponse);
            }
            resultat = appliquer_donnees_publicite_gap();
            break;
        default:
            /* Le binaire revient après le stockage du pointeur actif. */
            return;
        }

        if (resultat == 0) {
            programmer_timer_operations_gap(etat->temporisateur, DELAI_OPERATION_GAP);
            return;
        }
        journaliser_echec_gap(demande->type, resultat);
        liberer_demande_gap_active(etat);
        demande = retirer_demande_gap(&etat->attente);
    }
}

/* 0x0081C6B8. Une seule demande est active à la fois. */
void soumettre_demande_gap(EtatOrdonnanceurGap *etat, DemandeGap *demande)
{
    if (etat->active != NULL) {
        ajouter_demande_gap(&etat->attente, demande);
        return;
    }
    avancer_ordonnanceur_gap(etat, demande);
}

/* 0x0081C570. Temporisation expirée, passage à la plus ancienne demande. */
void expirer_demande_gap(EtatOrdonnanceurGap *etat)
{
    journaliser_expiration_gap();
    liberer_demande_gap_active(etat);
    avancer_ordonnanceur_gap(etat, retirer_demande_gap(&etat->attente));
}

/* 0x0081C6CA. L'événement d'actualisation s'applique à la demande de type 2. */
void confirmer_donnees_publicitaires(EtatOrdonnanceurGap *etat)
{
    if (etat->active == NULL || etat->active->type != GAP_DONNEES_PUBLICITAIRES) {
        return;
    }
    journaliser_fin_gap(GAP_DONNEES_PUBLICITAIRES, false);
    liberer_demande_gap_active(etat);
    avancer_ordonnanceur_gap(etat, retirer_demande_gap(&etat->attente));
}

/* 0x0081C6E8. Deux champs de deux bits, avec la même paire d'états attendus. */
bool etat_controleur_confirme_demande_gap(TypeDemandeGap type, bool demarrage,
                                         uint8_t etat_controleur)
{
    unsigned sous_etat;
    if (type == GAP_PUBLICITE) {
        sous_etat = (etat_controleur >> 2) & 3u;
    } else if (type == GAP_BALAYAGE) {
        sous_etat = (etat_controleur >> 4) & 3u;
    } else {
        return false;
    }
    return sous_etat == (demarrage ? 2u : 0u);
}

void confirmer_etat_controleur_gap(EtatOrdonnanceurGap *etat, uint8_t etat_controleur)
{
    const DemandeGap *active = etat->active;
    if (active == NULL || !etat_controleur_confirme_demande_gap(
                              active->type, active->demarrer, etat_controleur)) {
        return;
    }
    journaliser_fin_gap(active->type, active->demarrer);
    liberer_demande_gap_active(etat);
    avancer_ordonnanceur_gap(etat, retirer_demande_gap(&etat->attente));
}

static DemandeGap *nouvelle_demande_gap(TypeDemandeGap type, bool demarrage)
{
    DemandeGap *demande = allouer_demande_gap();
    if (demande == NULL) {
        journaliser_allocation_gap_refusee(type, demarrage);
        return NULL;
    }
    demande->type = type;
    demande->demarrer = demarrage;
    return demande;
}

/* 0x0081C750. Les trois demi-mots reproduisent les six octets d'options. */
ResultatService demander_balayage_gap(EtatOrdonnanceurGap *etat, bool option,
                                      const uint16_t parametres[3])
{
    DemandeGap *demande = nouvelle_demande_gap(GAP_BALAYAGE, true);
    if (demande == NULL) {
        return SERVICE_PLEIN;
    }
    demande->option_balayage = option;
    memcpy(demande->parametres_radio, parametres, sizeof(demande->parametres_radio));
    soumettre_demande_gap(etat, demande);
    return SERVICE_OK;
}

/* 0x0081C7BA. La durée minimale, la maximale et les options sont conservées. */
ResultatService demander_publicite_gap(EtatOrdonnanceurGap *etat,
                                       const uint16_t parametres[3])
{
    DemandeGap *demande = nouvelle_demande_gap(GAP_PUBLICITE, true);
    if (demande == NULL) {
        return SERVICE_PLEIN;
    }
    memcpy(demande->parametres_radio, parametres, sizeof(demande->parametres_radio));
    soumettre_demande_gap(etat, demande);
    return SERVICE_OK;
}

/* 0x0081C7F2. Deux champs plafonnés indépendamment à 31 octets. */
ResultatService demander_donnees_publicitaires(EtatOrdonnanceurGap *etat,
                                                const uint8_t *donnees, size_t taille,
                                                const uint8_t *reponse, size_t taille_reponse)
{
    DemandeGap *demande = nouvelle_demande_gap(GAP_DONNEES_PUBLICITAIRES, false);
    if (demande == NULL) {
        return SERVICE_PLEIN;
    }
    demande->taille_donnees = taille > OCTETS_PUBLICITE_MAX ? OCTETS_PUBLICITE_MAX : taille;
    demande->taille_reponse = taille_reponse > OCTETS_PUBLICITE_MAX
                                  ? OCTETS_PUBLICITE_MAX : taille_reponse;
    if (demande->taille_donnees != 0) {
        memcpy(demande->donnees, donnees, demande->taille_donnees);
    }
    if (demande->taille_reponse != 0) {
        memcpy(demande->reponse_balayage, reponse, demande->taille_reponse);
    }
    soumettre_demande_gap(etat, demande);
    return SERVICE_OK;
}

/* 0x0081C85C. Une demande d'arrêt utilise le même ordonnanceur. */
ResultatService demander_arret_publicite_gap(EtatOrdonnanceurGap *etat)
{
    DemandeGap *demande = nouvelle_demande_gap(GAP_PUBLICITE, false);
    if (demande == NULL) {
        return SERVICE_PLEIN;
    }
    soumettre_demande_gap(etat, demande);
    return SERVICE_OK;
}

/* Événements GAP de connexion ------------------------------------------- */

typedef enum {
    LIAISON_ETABLIE = 0,
    LIAISON_FERMEE = 1,
    LIAISON_INTERVALLE_ACTUALISE = 2
} TypeEvenementLiaison;

typedef struct {
    uint16_t identifiant;
    uint16_t intervalle1;
    uint16_t intervalle2;
    uint8_t motif;
} EvenementLiaison;

typedef struct {
    uint16_t identifiant;
    void (*signaler_changement)(bool connectee);
    void (*signaler_liaison_etablie)(uint16_t identifiant);
    void (*signaler_liaison_fermee)(void);
} EtatLiaisonGap;

extern int proposer_intervalles_liaison_preferees(uint16_t identifiant);
extern void initialiser_couches_liaison_ble(uint16_t identifiant);
extern void transmettre_connexion_aux_services(uint16_t identifiant);
extern void terminer_couches_liaison_ble(void);
extern int transmettre_deconnexion_au_dfu(void);
extern void tracer_motif_deconnexion(uint8_t motif);
extern void tracer_intervalles_liaison(bool mise_a_jour, uint32_t premier, uint32_t second);
extern void tracer_echec_modification_liaison(int resultat);
extern void tracer_transition_dfu_apres_deconnexion(void);

/* 0x0082B838. Conversion du calcul à multiplicateur avec l'unité de 1,25 ms. */
uint32_t intervalle_liaison_en_ms(uint16_t intervalle)
{
    return (uint32_t)intervalle * 5u / 4u;
}

/* 0x0082B838. Les informations auxiliaires des notifications sont regroupées. */
void traiter_evenement_liaison_gap(EtatLiaisonGap *etat, TypeEvenementLiaison type,
                                   const EvenementLiaison *evenement)
{
    switch (type) {
    case LIAISON_FERMEE:
        etat->identifiant = UINT16_MAX;
        terminer_couches_liaison_ble();
        tracer_motif_deconnexion(evenement->motif);
        if (etat->signaler_changement != NULL) {
            etat->signaler_changement(false);
        }
        if (transmettre_deconnexion_au_dfu() == 0) {
            tracer_transition_dfu_apres_deconnexion();
        }
        if (etat->signaler_liaison_fermee != NULL) {
            etat->signaler_liaison_fermee();
        }
        break;
    case LIAISON_ETABLIE:
        if (evenement->intervalle2 >= 25) {
            int resultat = proposer_intervalles_liaison_preferees(evenement->identifiant);
            if (resultat != 0) {
                tracer_echec_modification_liaison(resultat);
            }
        }
        etat->identifiant = evenement->identifiant;
        tracer_intervalles_liaison(false, intervalle_liaison_en_ms(evenement->intervalle1),
                                    intervalle_liaison_en_ms(evenement->intervalle2));
        initialiser_couches_liaison_ble(etat->identifiant);
        if (etat->signaler_changement != NULL) {
            etat->signaler_changement(true);
        }
        transmettre_connexion_aux_services(etat->identifiant);
        if (etat->signaler_liaison_etablie != NULL) {
            etat->signaler_liaison_etablie(etat->identifiant);
        }
        break;
    case LIAISON_INTERVALLE_ACTUALISE:
        tracer_intervalles_liaison(true, intervalle_liaison_en_ms(evenement->intervalle1),
                                    intervalle_liaison_en_ms(evenement->intervalle2));
        break;
    }
}

/* Objets de propriétés Mi ------------------------------------------------ */

typedef enum {
    VALEUR_OCTET_01 = 0x01,
    VALEUR_MOT_FLOTTANT = 0x02,
    VALEUR_TEXTE = 0x03,
    VALEUR_OCTET_80 = 0x80,
    VALEUR_OCTET_81 = 0x81,
    VALEUR_DEUX_MOTS_86 = 0x86,
    VALEUR_DEUX_MOTS_87 = 0x87,
    VALEUR_NON_RENSEIGNEE = 0xff
} TypeValeurMi;

typedef struct {
    TypeValeurMi type;
    union {
        uint8_t octet;
        uint32_t mots[2];
        struct {
            char *donnees;
            size_t taille;
        } texte;
    } valeur;
} ValeurMi;

extern ValeurMi *allouer_objet_valeur_mi(void);
extern void liberer_objet_valeur_mi(ValeurMi *valeur);
extern char *allouer_texte_valeur_mi(size_t longueur);
extern void liberer_texte_valeur_mi(char *texte);

/* 0x0082FC00. Huit octets d'union, puis le type dans la représentation native. */
ValeurMi *creer_valeur_mi(void)
{
    ValeurMi *valeur = allouer_objet_valeur_mi();
    if (valeur != NULL) {
        *valeur = (ValeurMi){ .type = VALEUR_NON_RENSEIGNEE };
    }
    return valeur;
}

/* 0x0082FC1C. Le type texte possède un second bloc à libérer. */
void liberer_valeur_mi(ValeurMi *valeur)
{
    if (valeur == NULL) {
        return;
    }
    if (valeur->type == VALEUR_TEXTE && valeur->valeur.texte.donnees != NULL) {
        liberer_texte_valeur_mi(valeur->valeur.texte.donnees);
        valeur->valeur.texte.donnees = NULL;
    }
    liberer_objet_valeur_mi(valeur);
}

static ValeurMi *creer_valeur_mi_octet(TypeValeurMi type, uint8_t octet)
{
    ValeurMi *valeur = creer_valeur_mi();
    if (valeur != NULL) {
        valeur->valeur.octet = octet;
        valeur->type = type;
    }
    return valeur;
}

/* 0x0082FC54, 0x0082FEA8 et 0x0082FDA8. Le type différencie les objets. */
ValeurMi *creer_valeur_mi_01(uint8_t octet)
{
    return creer_valeur_mi_octet(VALEUR_OCTET_01, octet);
}

ValeurMi *creer_valeur_mi_80(uint8_t octet)
{
    return creer_valeur_mi_octet(VALEUR_OCTET_80, octet);
}

ValeurMi *creer_valeur_mi_81(uint8_t octet)
{
    return creer_valeur_mi_octet(VALEUR_OCTET_81, octet);
}

/* 0x0082FDBC. Les bits du flottant sont copiés sur le premier mot. */
ValeurMi *creer_valeur_mi_flottante(uint32_t bits)
{
    ValeurMi *valeur = creer_valeur_mi();
    if (valeur != NULL) {
        valeur->type = VALEUR_MOT_FLOTTANT;
        valeur->valeur.mots[0] = bits;
    }
    return valeur;
}

static ValeurMi *creer_valeur_mi_deux_mots(TypeValeurMi type,
                                         uint32_t premier, uint32_t second)
{
    ValeurMi *valeur = creer_valeur_mi();
    if (valeur != NULL) {
        valeur->type = type;
        valeur->valeur.mots[0] = premier;
        valeur->valeur.mots[1] = second;
    }
    return valeur;
}

/* 0x0082FEBC et 0x0082FE14. Deux tags reconstruits, ABI du type encore ouverte. */
ValeurMi *creer_valeur_mi_86(uint32_t premier, uint32_t second)
{
    return creer_valeur_mi_deux_mots(VALEUR_DEUX_MOTS_86, premier, second);
}

ValeurMi *creer_valeur_mi_87(uint32_t premier, uint32_t second)
{
    return creer_valeur_mi_deux_mots(VALEUR_DEUX_MOTS_87, premier, second);
}

/* 0x0082FE40. Le bloc contient exactement la longueur copiée. */
ValeurMi *creer_valeur_mi_texte_bornee(const char *texte, size_t limite)
{
    ValeurMi *valeur = creer_valeur_mi();
    if (valeur == NULL) {
        return NULL;
    }
    valeur->type = VALEUR_TEXTE;

    size_t taille = strlen(texte);
    if (taille > 1024) {
        taille = 1024;
    }
    if (limite != 0 && limite <= taille) {
        taille = limite;
    }

    char *donnees = allouer_texte_valeur_mi(taille);
    if (donnees == NULL) {
        liberer_objet_valeur_mi(valeur);
        return NULL;
    }
    memcpy(donnees, texte, taille);
    valeur->valeur.texte.donnees = donnees;
    valeur->valeur.texte.taille = taille;
    return valeur;
}

/* 0x0082FE38. Le chemin sans limite supplémentaire. */
ValeurMi *creer_valeur_mi_texte(const char *texte)
{
    return creer_valeur_mi_texte_bornee(texte, 0);
}

/* Utilitaires de lecture ------------------------------------------------- */

/* 0x008293D8. Représentation C du premier octet égal trouvé dans la plage. */
const uint8_t *chercher_octet_ble(const uint8_t *donnees, uint8_t cible, size_t taille)
{
    for (size_t i = 0; i < taille; ++i) {
        if (donnees[i] == cible) {
            return donnees + i;
        }
    }
    return NULL;
}

/* 0x0082936C. Recherche de la première occurrence d'une chaîne terminée. */
const char *chercher_sous_chaine_ble(const char *chaine, const char *motif)
{
    if (*motif == '\0') {
        return chaine;
    }
    for (const char *debut = chaine; *debut != '\0'; ++debut) {
        const char *s = debut;
        const char *m = motif;
        while (*m != '\0' && *s == *m) {
            ++s;
            ++m;
        }
        if (*m == '\0') {
            return debut;
        }
    }
    return NULL;
}
