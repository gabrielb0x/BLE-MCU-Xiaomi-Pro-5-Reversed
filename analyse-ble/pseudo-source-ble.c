/*
 * Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015
 *
 * Reconstruction en C des chemins relus dans le binaire. Les noms, les types
 * et la disposition des structures sont des annotations. Les interfaces
 * externes représentent les appels ROM, les pilotes et les portions non
 * restituées. Les adresses permettent de refaire la comparaison.
 *
 * Les repères RomPatch sont des offsets du fichier original. Les adresses
 * AppPatch se rapportent à l'image décompressée, chargée à 0x0080E000.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* RomPatch Realtek ------------------------------------------------------- */

typedef enum {
    IMAGE_SECURE_BOOT = 0x2791,
    IMAGE_APP_PATCH = 0x2793,
    IMAGE_APP_DATA_2 = 0x2795
} TypeImageRealtek;

typedef struct EtatRomPatch EtatRomPatch;
typedef struct DescriptionFlash DescriptionFlash;

extern void demarrer_services_rom(EtatRomPatch *etat);
extern void memoriser_cause_demarrage(EtatRomPatch *etat);
extern void initialiser_configuration_rom(EtatRomPatch *etat);
extern void installer_correctifs_et_initialiser_flash(EtatRomPatch *etat);
extern bool mode_image_temporaire_actif(const EtatRomPatch *etat);
extern bool image_temporaire_utilisable(TypeImageRealtek type);
extern void activer_mode_image_temporaire(EtatRomPatch *etat);
extern TypeImageRealtek type_image_dans_configuration(void);
extern void memoriser_type_image(EtatRomPatch *etat, TypeImageRealtek type);
extern void signaler_image_temporaire_absente(void);
extern void continuer_demarrage_rom(EtatRomPatch *etat);
extern void installer_callback_demarrage(void (*demarrer)(EtatRomPatch *));
extern void installer_callback_secondaire(uintptr_t adresse);
extern uintptr_t entree_application_realtek(TypeImageRealtek type);
extern void effacer_etat_dfu_rom(EtatRomPatch *etat);
extern bool redemarrage_dfu_rom_demande(void);
extern void preparer_redemarrage_dfu_rom(void);
extern void signaler_fin_dfu_rom(EtatRomPatch *etat);

extern uint32_t lire_identifiant_flash(void);
extern const DescriptionFlash *chercher_description_flash(uint32_t identifiant);
extern void journaliser_identifiant_flash(uint32_t identifiant);
extern void copier_description_flash(const DescriptionFlash *description);

/* 0x27D6. Les appels ROM d'initialisation sont regroupés. */
void initialiser_correctif_rom(EtatRomPatch *etat)
{
    demarrer_services_rom(etat);
    memoriser_cause_demarrage(etat);
    initialiser_configuration_rom(etat);
    installer_correctifs_et_initialiser_flash(etat);

    if (mode_image_temporaire_actif(etat)) {
        memoriser_type_image(etat, type_image_dans_configuration());
    } else {
        TypeImageRealtek type = IMAGE_SECURE_BOOT;
        bool disponible = image_temporaire_utilisable(type);
        if (!disponible) {
            type = IMAGE_APP_PATCH;
            disponible = image_temporaire_utilisable(type);
        }
        if (disponible) {
            activer_mode_image_temporaire(etat);
            memoriser_type_image(etat, type);
        } else {
            signaler_image_temporaire_absente();
        }
    }

    continuer_demarrage_rom(etat);
}

/* 0x0400. L'interface de lecture de l'entrée regroupe alias flash et Thumb. */
void enregistrer_correctifs_rom(void)
{
    installer_callback_demarrage(initialiser_correctif_rom);
    installer_callback_secondaire(entree_application_realtek(IMAGE_APP_DATA_2));
}

/* 0x2388. Fin d'une opération DFU locale à la radio. */
bool terminer_dfu_rom(EtatRomPatch *etat)
{
    effacer_etat_dfu_rom(etat);
    if (redemarrage_dfu_rom_demande()) {
        preparer_redemarrage_dfu_rom();
    }
    signaler_fin_dfu_rom(etat);
    return true;
}

/* 0x66EE / VA 0x002186F2. Identifiant flash sur 24 bits. */
bool identifier_modele_flash_rom(void)
{
    const uint32_t identifiant = lire_identifiant_flash();
    const DescriptionFlash *description =
        chercher_description_flash(identifiant & 0x00ffffffu);

    if (description == NULL) {
        return false;
    }

    journaliser_identifiant_flash(identifiant);
    copier_description_flash(description);
    return true;
}

/* Démarrage de l'AppPatch et enregistrement GATT ------------------------- */

extern bool demander_initialisation_application_a_la_rom(void);
extern bool configuration_application_a_installer(void);
extern void installer_callbacks_et_configuration_application(void);

/* 0x0080E400 (stub) → 0x0080E63A. Le corps effectue des écritures groupées. */
void demarrer_application_ble(void)
{
    if (demander_initialisation_application_a_la_rom() &&
        configuration_application_a_installer()) {
        installer_callbacks_et_configuration_application();
    }
}

/* Publicité radio -------------------------------------------------------- */

extern uint8_t options_publicite_en_cours(void);
extern void memoriser_intervalle_publicite_ms(uint16_t millisecondes);
extern void preparer_modification_intervalle_publicite(void);
extern int appliquer_parametres_publicite(uint16_t intervalle_min,
                                           uint16_t intervalle_max, uint16_t mode);
extern int publier_nom_radio(bool option, const uint8_t *champ, size_t longueur);
extern void journaliser_echec_publicite(void);

/* 0x0082B224 → 0x0082B16C. Le calcul binaire par multiplication est
 * équivalent à cette division sur tout l'intervalle autorisé.
 */
int regler_intervalle_publicite(unsigned millisecondes)
{
    if (millisecondes < 100 || millisecondes > 1000) {
        return 6;
    }

    const uint8_t options = options_publicite_en_cours();
    memoriser_intervalle_publicite_ms((uint16_t)millisecondes);
    preparer_modification_intervalle_publicite();
    const uint16_t intervalle = (uint16_t)(millisecondes * 1000u / 625u);
    const uint16_t mode = (options & 1u) != 0 ? 2u : 0u;
    return appliquer_parametres_publicite(intervalle, intervalle, mode);
}

/* 0x0082B1B4. La taille encodée inclut le type, puis vient le nom tronqué. */
void configurer_nom_radio(bool option, const char *nom, size_t longueur)
{
    enum { LONGUEUR_NOM_MAX = 29, TYPE_NOM = 9 };
    uint8_t champ[LONGUEUR_NOM_MAX + 2];
    if (longueur > LONGUEUR_NOM_MAX) {
        longueur = LONGUEUR_NOM_MAX;
    }

    champ[0] = (uint8_t)(longueur + 1);
    champ[1] = TYPE_NOM;
    for (size_t i = 0; i < longueur; ++i) {
        champ[i + 2] = (uint8_t)nom[i];
    }

    if (publier_nom_radio(option, champ, longueur + 2) != 0) {
        journaliser_echec_publicite();
    }
}

/* Tables de services GATT ------------------------------------------------ */

typedef struct {
    bool descripteur_drapeau_4;
    bool descripteur_drapeau_0;
    bool descripteur_optionnel[3];
} CaracteristiqueGatt;

typedef struct {
    const CaracteristiqueGatt *caracteristiques;
    size_t nombre_caracteristiques;
} DescriptionServiceGatt;

typedef struct EmplacementGatt EmplacementGatt;
typedef struct TableAttributsGatt TableAttributsGatt;

typedef enum {
    INSCRIPTION_GATT_OK = 0,
    INSCRIPTION_GATT_ECHEC = 4
} ResultatInscriptionGatt;

extern size_t compter_emplacements_gatt_libres(void);
extern EmplacementGatt *premier_emplacement_gatt_libre(void);
extern TableAttributsGatt *allouer_table_gatt(size_t octets);
extern void initialiser_table_et_enregistrer_emplacement(
    EmplacementGatt *emplacement, TableAttributsGatt *table, size_t attributs,
    const DescriptionServiceGatt *service);
extern bool inscrire_au_serveur_gatt(EmplacementGatt *emplacement);
extern void distribuer_identifiants_attributs(EmplacementGatt *emplacement);
extern void publier_fin_inscription_gatt(const DescriptionServiceGatt *services);

/* 0x0081ECE0. Un attribut de service puis des attributs par caractéristique. */
size_t compter_attributs_gatt(const DescriptionServiceGatt *service)
{
    size_t nombre = 1;
    for (size_t i = 0; i < service->nombre_caracteristiques; ++i) {
        const CaracteristiqueGatt *caracteristique = &service->caracteristiques[i];
        nombre += 2;
        nombre += caracteristique->descripteur_drapeau_4;
        nombre += caracteristique->descripteur_drapeau_0;
        for (size_t j = 0; j < 3; ++j) {
            nombre += caracteristique->descripteur_optionnel[j];
        }
    }
    return nombre;
}

/* 0x0081E656. Capacité observée de quatre emplacements. */
ResultatInscriptionGatt enregistrer_services_application(
    const DescriptionServiceGatt *services, size_t nombre_services)
{
    if (nombre_services > compter_emplacements_gatt_libres()) {
        return INSCRIPTION_GATT_ECHEC;
    }
    for (size_t i = 0; i < nombre_services; ++i) {
        EmplacementGatt *emplacement = premier_emplacement_gatt_libre();
        if (emplacement == NULL) {
            return INSCRIPTION_GATT_ECHEC;
        }

        const size_t attributs = compter_attributs_gatt(&services[i]);
        TableAttributsGatt *table = allouer_table_gatt(attributs * 28);
        if (table == NULL) {
            return INSCRIPTION_GATT_ECHEC;
        }

        initialiser_table_et_enregistrer_emplacement(
            emplacement, table, attributs, &services[i]);
        if (!inscrire_au_serveur_gatt(emplacement)) {
            return INSCRIPTION_GATT_ECHEC;
        }
        distribuer_identifiants_attributs(emplacement);
    }

    publier_fin_inscription_gatt(services);
    return INSCRIPTION_GATT_OK;
}

typedef enum {
    ECRITURE_DFU,
    ECRITURE_SERVICES_MI,
    AUTRE_EVENEMENT_GATT
} FamilleEcritureGatt;

typedef struct {
    const uint8_t *donnees;
    size_t longueur;
    uint16_t identifiant_attribut;
} EcritureGatt;

typedef struct ReceptionFragmentee ReceptionFragmentee;

extern unsigned classe_session_gatt(void);
extern bool est_attribut_controle_dfu(uint16_t identifiant);
extern bool est_attribut_donnees_dfu(uint16_t identifiant);
extern void notifier_rejet_controle_dfu(uint16_t identifiant);
extern void notifier_acceptation_controle_dfu(const EcritureGatt *ecriture);
extern void dispatcher_controle_dfu_valide(const EcritureGatt *ecriture);
extern void traiter_ecriture_services_mi(const EcritureGatt *ecriture);
extern void traiter_reception_fragmentee(ReceptionFragmentee *reception,
                                          const uint8_t *donnees, size_t longueur);

/* 0x00823372. Prédicat d'entrée avant traitement du contrôle DFU. */
bool trame_controle_dfu_valide(const uint8_t *donnees, size_t longueur)
{
    return donnees != NULL && longueur >= 3 && longueur == (size_t)donnees[2] + 3;
}

/* 0x0082C2AC. Le binaire sépare la famille DFU de la famille Services Mi. */
void traiter_evenement_gatt(FamilleEcritureGatt famille, const EcritureGatt *ecriture,
                             ReceptionFragmentee *reception)
{
    if (famille == ECRITURE_SERVICES_MI) {
        traiter_ecriture_services_mi(ecriture);
        return;
    }
    if (famille != ECRITURE_DFU) {
        return;
    }

    const uint16_t identifiant = ecriture->identifiant_attribut;
    if (est_attribut_controle_dfu(identifiant)) {
        if (classe_session_gatt() != 1) {
            notifier_rejet_controle_dfu(identifiant);
            return;
        }
        notifier_acceptation_controle_dfu(ecriture);
        if (trame_controle_dfu_valide(ecriture->donnees, ecriture->longueur)) {
            dispatcher_controle_dfu_valide(ecriture);
        }
        return;
    }
    if (est_attribut_donnees_dfu(identifiant) && classe_session_gatt() == 1) {
        /* 0x00823762 → 0x00830E54. Le récepteur traite d'abord le tampon.
         * Les callbacks de transfert MCU avancent par appels séparés.
         */
        traiter_reception_fragmentee(reception, ecriture->donnees, ecriture->longueur);
    }
}

/* UART et état du transfert MCU ------------------------------------------ */

extern bool poster_message_uart(const void *message);
extern bool poster_evenement_uart(void);
extern void signaler_echec_file_messages_uart(void);
extern void signaler_echec_file_evenements_uart(void);
extern void attendre_uart_tx_disponible(void);
extern void uart_tx_octet(uint8_t octet);

/* 0x0082665C. Le premier dépôt précède le signalement à la tâche UART. */
bool mettre_message_uart_en_file(const void *message)
{
    if (!poster_message_uart(message)) {
        signaler_echec_file_messages_uart();
        return false;
    }
    if (!poster_evenement_uart()) {
        signaler_echec_file_evenements_uart();
        return false;
    }
    return true;
}

/* 0x0082130C. Même attente devant un reste de taille zéro. */
void transmettre_octets_uart(const uint8_t *octets, uint16_t taille)
{
    const size_t bloc_uart = 16;
    while (taille >= bloc_uart) {
        attendre_uart_tx_disponible();
        for (size_t i = 0; i < bloc_uart; ++i) {
            uart_tx_octet(*octets++);
        }
        taille -= bloc_uart;
    }

    attendre_uart_tx_disponible();
    for (size_t i = 0; i < taille; ++i) {
        uart_tx_octet(*octets++);
    }
}

/* 0x00831FD0. CRC32 réfléchi. Le paramètre précédent est déjà complémenté. */
uint32_t crc32_fragment(const uint8_t *octets, size_t taille, uint32_t precedent)
{
    uint32_t crc = ~precedent;
    for (size_t i = 0; i < taille; ++i) {
        crc ^= octets[i];
        for (unsigned bit = 0; bit < 8; ++bit) {
            const bool bit_sortant = (crc & 1u) != 0;
            crc >>= 1;
            if (bit_sortant) {
                crc ^= 0xedb88320u;
            }
        }
    }
    return ~crc;
}

typedef struct {
    uint16_t dernier_index;
    uint32_t crc32;
    uint32_t octets_recus;
} ProgressionMcu;

typedef struct {
    uint16_t index;
    const uint8_t *octets;
    uint16_t taille;
} FragmentMcu;

/* Restitution du premier mot des retours Ghidra sur les états légaux. */
typedef enum {
    DFU_EN_ATTENTE = 0,
    DFU_ECHEC = 2,
    DFU_TRAITEMENT_TERMINE = 3
} ResultatDfu;

typedef enum {
    MCU_ATTENTE_REPONSE,
    MCU_REPONSE_EN_ERREUR,
    MCU_ACQUITTEMENT
} ReponseMcu;

/* Noms d'analyse des continuations. Leur codage n'est pas celui du binaire. */
typedef enum {
    DEBUT_OPERATION,
    ATTENTE_ACQUITTEMENT,
    ATTENTE_TRANSFERT
} EtapeDialogueMcu;

typedef enum {
    FRAGMENT_A_TRANSFERER,
    PROGRESSION_A_ENREGISTRER
} EtapeFragmentMcu;

typedef enum {
    ETAT_DFU_INACTIF = 0,
    ETAT_DFU_APRES_ACTIVATION = 1,
    ETAT_DFU_RADIO_VERIFIE = 4,
    ETAT_DFU_ECHEC = 5,
    ETAT_DFU_APRES_VALIDATION = 9,
    ETAT_DFU_APRES_LECTURE_REPRISE = 10
} EtatDfu;

typedef struct {
    EtatDfu etat;
    unsigned essais_restants;
    ProgressionMcu progression;
    EtapeFragmentMcu etape_fragment;
    EtapeDialogueMcu dialogue_transfert;
    EtapeDialogueMcu dialogue_lecture;
    EtapeDialogueMcu dialogue_persistance;
    EtapeDialogueMcu dialogue_validation;
    EtapeDialogueMcu dialogue_activation;
} SessionDfuMcu;

typedef enum {
    REQUETE_LIRE_PROGRESSION,
    REQUETE_ENREGISTRER_PROGRESSION,
    REQUETE_VALIDER_IMAGE,
    REQUETE_ACTIVER_IMAGE
} OperationMcu;

typedef enum {
    PHASE_LECTURE_REPRISE,
    PHASE_TRANSFERT,
    PHASE_VERIFICATION,
    PHASE_ACTIVATION
} PhaseDfu;

extern bool demander_operation_mcu(OperationMcu operation, ProgressionMcu *progression);
extern ReponseMcu consulter_operation_mcu(OperationMcu operation, ProgressionMcu *progression);
extern bool demander_preparation_fragment(const FragmentMcu *fragment);
extern ReponseMcu consulter_preparation_fragment(void);
extern bool lancer_transfert_xmodem(const FragmentMcu *fragment);
extern ReponseMcu consulter_transfert_xmodem(void);
extern void journaliser_nouvel_essai(PhaseDfu phase, unsigned essais_restants);
extern void notifier_echec_lecture_reprise(void);
extern void notifier_erreur_persistance_progression(void);
extern void notifier_echec_verification_mcu(void);
extern void signaler_validation_mcu_reussie(void);
extern void signaler_debut_tentative_activation(void);
extern void notifier_resultat_activation_mcu(bool acquittee);

/* 0x0082080A, 0x00820850, 0x00820892, 0x008208D6.
 * Le retour série "encore en attente" conserve la continuation. Une réponse
 * finale remet le dialogue à son début, pour une éventuelle nouvelle tentative.
 */
static ResultatDfu terminer_dialogue_mcu(EtapeDialogueMcu *etape, ReponseMcu reponse)
{
    if (reponse == MCU_ATTENTE_REPONSE) {
        return DFU_EN_ATTENTE;
    }
    *etape = DEBUT_OPERATION;
    return reponse == MCU_ACQUITTEMENT ? DFU_TRAITEMENT_TERMINE : DFU_ECHEC;
}

/* Réessais de lecture, transfert, validation et activation.
 * Appelé avec un compteur non nul par les phases de transfert observées.
 */
static bool reste_un_essai(SessionDfuMcu *session, PhaseDfu phase)
{
    --session->essais_restants;
    if (session->essais_restants == 0) {
        session->etat = ETAT_DFU_ECHEC;
        return false;
    }
    journaliser_nouvel_essai(phase, session->essais_restants);
    return true;
}

/* 0x008237FC, avec dialogue interne à 0x0082080A. */
ResultatDfu lire_progression_mcu(SessionDfuMcu *session)
{
    EtapeDialogueMcu *dialogue = &session->dialogue_lecture;
    ResultatDfu resultat = DFU_ECHEC;

    if (*dialogue == ATTENTE_ACQUITTEMENT ||
        demander_operation_mcu(REQUETE_LIRE_PROGRESSION, &session->progression)) {
        *dialogue = ATTENTE_ACQUITTEMENT;
        resultat = terminer_dialogue_mcu(
            dialogue, consulter_operation_mcu(REQUETE_LIRE_PROGRESSION, &session->progression));
    }

    if (resultat == DFU_TRAITEMENT_TERMINE) {
        session->essais_restants = 3;
        session->etat = ETAT_DFU_APRES_LECTURE_REPRISE;
    } else if (resultat == DFU_ECHEC) {
        if (reste_un_essai(session, PHASE_LECTURE_REPRISE)) {
            return DFU_EN_ATTENTE;
        }
        notifier_echec_lecture_reprise();
    }
    return resultat;
}

/* 0x00820A0A. La préparation acceptée donne accès à un dialogue distinct. */
static ResultatDfu transferer_fragment_mcu(EtapeDialogueMcu *etape,
                                          const FragmentMcu *fragment)
{
    if (*etape == DEBUT_OPERATION) {
        if (!demander_preparation_fragment(fragment)) {
            return DFU_ECHEC;
        }
        *etape = ATTENTE_ACQUITTEMENT;
    }

    if (*etape == ATTENTE_ACQUITTEMENT) {
        const ReponseMcu preparation = consulter_preparation_fragment();
        if (preparation == MCU_ATTENTE_REPONSE) {
            return DFU_EN_ATTENTE;
        }
        if (preparation != MCU_ACQUITTEMENT || !lancer_transfert_xmodem(fragment)) {
            *etape = DEBUT_OPERATION;
            return DFU_ECHEC;
        }
        *etape = ATTENTE_TRANSFERT;
    }

    return terminer_dialogue_mcu(etape, consulter_transfert_xmodem());
}

/* 0x0082388E. Comptabilité réellement exécutée après confirmation du transport. */
void enregistrer_fragment_confirme(ProgressionMcu *progression, const FragmentMcu *fragment)
{
    const uint32_t crc_precedent = fragment->index == 1 ? 0 : progression->crc32;
    const uint32_t crc = crc32_fragment(fragment->octets, fragment->taille, crc_precedent);
    if (fragment->index == 1) {
        progression->octets_recus = fragment->taille;
    } else if (fragment->index > progression->dernier_index) {
        progression->octets_recus += fragment->taille;
    }

    progression->dernier_index = fragment->index;
    progression->crc32 = crc;
}

/* 0x00820850. L'écriture du relevé de progression a son propre acquittement. */
static ResultatDfu enregistrer_progression_mcu(SessionDfuMcu *session)
{
    EtapeDialogueMcu *dialogue = &session->dialogue_persistance;
    if (*dialogue != ATTENTE_ACQUITTEMENT) {
        if (!demander_operation_mcu(REQUETE_ENREGISTRER_PROGRESSION,
                                    &session->progression)) {
            return DFU_ECHEC;
        }
        *dialogue = ATTENTE_ACQUITTEMENT;
    }
    return terminer_dialogue_mcu(
        dialogue, consulter_operation_mcu(REQUETE_ENREGISTRER_PROGRESSION,
                                         &session->progression));
}

/* 0x0082388E. Les appels d'une même étape conservent le fragment courant.
 * Un échec d'écriture du relevé est journalisé et l'étape se termine.
 */
ResultatDfu traiter_fragment_mcu(SessionDfuMcu *session, const FragmentMcu *fragment)
{
    if (session->etape_fragment == FRAGMENT_A_TRANSFERER) {
        const ResultatDfu transfert =
            transferer_fragment_mcu(&session->dialogue_transfert, fragment);
        if (transfert == DFU_EN_ATTENTE) {
            return DFU_EN_ATTENTE;
        }
        if (transfert == DFU_ECHEC) {
            return reste_un_essai(session, PHASE_TRANSFERT) ? DFU_EN_ATTENTE : DFU_ECHEC;
        }
        session->essais_restants = 3;
        enregistrer_fragment_confirme(&session->progression, fragment);
        session->dialogue_persistance = DEBUT_OPERATION;
        session->etape_fragment = PROGRESSION_A_ENREGISTRER;
    }

    const ResultatDfu persistance = enregistrer_progression_mcu(session);
    if (persistance == DFU_EN_ATTENTE) {
        return DFU_EN_ATTENTE;
    }
    if (persistance == DFU_ECHEC) {
        notifier_erreur_persistance_progression();
    }
    session->etape_fragment = FRAGMENT_A_TRANSFERER;
    return DFU_TRAITEMENT_TERMINE;
}

/* Validation et activation du MCU ---------------------------------------- */

typedef struct PreuveAuthentification PreuveAuthentification;

/* Le chargeur ci-dessous regroupe l'extraction des métadonnées, le contrôle
 * version et sujet, l'extraction de la signature et la finalisation du condensat.
 */
extern const PreuveAuthentification *charger_et_preparer_authentification_mcu(void);
extern bool valider_certificat_serveur(const PreuveAuthentification *preuve);
extern bool valider_certificat_developpeur(const PreuveAuthentification *preuve);
extern bool valider_signature_paquet(const PreuveAuthentification *preuve);

/* 0x0082492C. 0x0082438A prépare l'authentification, puis trois contrôles suivent. */
bool valider_paquet_mcu_localement(void)
{
    const PreuveAuthentification *preuve = charger_et_preparer_authentification_mcu();
    return preuve != NULL &&
        valider_certificat_serveur(preuve) &&
        valider_certificat_developpeur(preuve) &&
        valider_signature_paquet(preuve);
}

/* 0x008208D6. Le premier passage valide le paquet, puis prépare la requête. */
static ResultatDfu verifier_mcu_apres_validation_ble(EtapeDialogueMcu *dialogue)
{
    if (*dialogue == DEBUT_OPERATION) {
        if (!valider_paquet_mcu_localement() ||
            !demander_operation_mcu(REQUETE_VALIDER_IMAGE, NULL)) {
            return DFU_ECHEC;
        }
        *dialogue = ATTENTE_ACQUITTEMENT;
    }
    return terminer_dialogue_mcu(dialogue, consulter_operation_mcu(REQUETE_VALIDER_IMAGE, NULL));
}

/* 0x00823996. L'acquittement et l'épuisement des essais ont des sorties distinctes. */
ResultatDfu traiter_verification_mcu(SessionDfuMcu *session)
{
    const ResultatDfu resultat = verifier_mcu_apres_validation_ble(&session->dialogue_validation);
    if (resultat == DFU_TRAITEMENT_TERMINE) {
        session->essais_restants = 3;
        session->etat = ETAT_DFU_APRES_VALIDATION;
        signaler_validation_mcu_reussie();
    } else if (resultat == DFU_ECHEC) {
        if (reste_un_essai(session, PHASE_VERIFICATION)) {
            return DFU_EN_ATTENTE;
        }
        notifier_echec_verification_mcu();
    }
    return resultat;
}

/* 0x00820892. Dialogue utilisé par le callback d'activation. */
static ResultatDfu demander_activation_mcu(EtapeDialogueMcu *dialogue)
{
    if (*dialogue == DEBUT_OPERATION) {
        if (!demander_operation_mcu(REQUETE_ACTIVER_IMAGE, NULL)) {
            return DFU_ECHEC;
        }
        *dialogue = ATTENTE_ACQUITTEMENT;
    }
    return terminer_dialogue_mcu(dialogue, consulter_operation_mcu(REQUETE_ACTIVER_IMAGE, NULL));
}

/* 0x00823A34. Le retour décrit la fin du callback. La notification indique
 * séparément si le MCU a acquitté la demande.
 */
ResultatDfu traiter_activation_mcu(SessionDfuMcu *session)
{
    if (session->dialogue_activation == DEBUT_OPERATION) {
        signaler_debut_tentative_activation();
    }
    const ResultatDfu resultat = demander_activation_mcu(&session->dialogue_activation);
    if (resultat == DFU_EN_ATTENTE) {
        return DFU_EN_ATTENTE;
    }

    const bool acquittee = resultat == DFU_TRAITEMENT_TERMINE;
    if (acquittee) {
        session->essais_restants = 3;
        session->etat = ETAT_DFU_APRES_ACTIVATION;
    } else if (reste_un_essai(session, PHASE_ACTIVATION)) {
        return DFU_EN_ATTENTE;
    }

    notifier_resultat_activation_mcu(acquittee);
    return DFU_TRAITEMENT_TERMINE;
}

typedef enum {
    DECONNEXION_RADIO_VERIFIEE = 0,
    DECONNEXION_DFU_INTERROMPU = 2,
    DECONNEXION_DFU_INACTIF = 17
} ResultatDeconnexionDfu;

/* 0x0082B838 → 0x00823774. Les appels de la pile GAP sont laissés externes.
 * L'état 4 est produit par la vérification du parcours radio à 0x00822E28.
 */
ResultatDeconnexionDfu signaler_deconnexion_dfu(EtatDfu *etat, bool *connexion_active)
{
    if (*etat == ETAT_DFU_RADIO_VERIFIE) {
        *connexion_active = false;
        return DECONNEXION_RADIO_VERIFIEE;
    }
    if (*etat == ETAT_DFU_INACTIF) {
        return DECONNEXION_DFU_INACTIF;
    }
    *etat = ETAT_DFU_ECHEC;
    return DECONNEXION_DFU_INTERROMPU;
}

typedef struct {
    bool attendre_file_evenements;
    uintptr_t temporisateur;
} FermetureDfu;

extern bool traitement_subordonne_dfu_termine(void);
extern bool connexion_dfu_active(void);
extern bool file_evenements_dfu_non_vide(void);
extern void desactiver_session_dfu(void);
extern void signaler_fin_session_dfu(void);
extern void arreter_temporisateur_dfu(uintptr_t temporisateur);
extern void liberer_temporisateur_dfu(uintptr_t temporisateur);

/* 0x00823F30 → 0x0082EEF4. Deux conditions de progression avant fermeture. */
ResultatDfu terminer_session_dfu(FermetureDfu *fermeture)
{
    if (!fermeture->attendre_file_evenements) {
        if (!traitement_subordonne_dfu_termine()) {
            return DFU_EN_ATTENTE;
        }
        fermeture->attendre_file_evenements = true;
    }
    if (connexion_dfu_active() && file_evenements_dfu_non_vide()) {
        return DFU_EN_ATTENTE;
    }

    desactiver_session_dfu();
    signaler_fin_session_dfu();
    arreter_temporisateur_dfu(fermeture->temporisateur);
    liberer_temporisateur_dfu(fermeture->temporisateur);
    fermeture->temporisateur = 0;
    fermeture->attendre_file_evenements = false;
    return DFU_TRAITEMENT_TERMINE;
}

/* Propriétés applicatives et persistance --------------------------------- */

typedef struct {
    bool publication_vitesse_active;
    bool vitesse_deja_publiee;
    int32_t derniere_vitesse_publiee;
} SuiviVitesse;

extern void notifier_vitesse_a_application(float vitesse);

/* 0x0081CD0C, branche speed. Le masque est configuré à 0x0081AD08.
 * Le cache de publication est mis à jour après l'appel de notification.
 */
void publier_vitesse_si_necessaire(SuiviVitesse *suivi, int32_t vitesse)
{
    if (!suivi->publication_vitesse_active ||
        (suivi->vitesse_deja_publiee && vitesse == suivi->derniere_vitesse_publiee)) {
        return;
    }
    suivi->vitesse_deja_publiee = true;
    notifier_vitesse_a_application((float)vitesse);
    suivi->derniere_vitesse_publiee = vitesse;
}

extern bool lire_verrou_actuel(void);
extern int lire_etat_verrou_persistant(uint32_t *verrou);
extern int ecrire_etat_verrou_persistant(uint32_t verrou);
extern void signaler_erreur_sauvegarde_verrou(void);
extern void signaler_erreur_lecture_verrou(void);

/* 0x008182A4 / 0x008182D6. Le booléen renvoyé indique une erreur. */
bool echec_sauvegarde_verrou_application(void)
{
    const uint32_t verrou = lire_verrou_actuel() ? 1u : 0u;
    const int resultat = ecrire_etat_verrou_persistant(verrou);
    if (resultat != 0) {
        signaler_erreur_sauvegarde_verrou();
    }
    return resultat != 0;
}

bool echec_relecture_verrou_application(uint32_t *verrou)
{
    const int resultat = lire_etat_verrou_persistant(verrou);
    if (resultat != 0) {
        signaler_erreur_lecture_verrou();
    }
    return resultat != 0;
}
