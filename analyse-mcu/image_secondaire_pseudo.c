/*
 * Xiaomi Electric Scooter 5 Pro, paquet MCU 0007.
 * Image secondaire SZMC-ES-ZM-0283M, désassemblée à partir de 0.
 * Offset dans le fichier d'origine = adresse de code + 0x19880.
 *
 * Les structures regroupent les champs selon leur rôle. Elles représentent
 * des états logiques et les fonctions externes représentent des opérations
 * observées. Les adresses en commentaire permettent de revenir aux preuves.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* Amorçage et initialisation RAM (0x09A8, 0x09CC, 0x83D4). */

typedef struct {
    uint32_t adresse_source;
    uint32_t adresse_ram;
    uint32_t taille;
    uint32_t adresse_routine;
} DescripteurRam;

/* Le parcours à 0x09A8 passe à Thumb avant d'appeler chaque routine. */
const DescripteurRam descripteurs_secondaires[2] = {
    {0x0000AB34, 0x20000000, 0x0838, 0x000009CC},
    {0x0000AE90, 0x20000838, 0x1370, 0x000083D4},
};

/*
 * 0x09CC. Chaque enregistrement contient des littéraux puis des zéros ou
 * une copie depuis la sortie déjà produite. La copie avance octet par octet,
 * y compris lorsque la source et la destination se chevauchent.
 * Les bornes et la longueur consommée appartiennent au modèle hors cible.
 */
bool decomprimer_initialisation_ram(const uint8_t *compacte, size_t taille_compacte,
                                    uint8_t *ram, size_t taille_ram,
                                    size_t *taille_consommee)
{
    size_t entree = 0;
    size_t sortie = 0;

    while (sortie < taille_ram) {
        if (entree == taille_compacte) {
            return false;
        }
        const uint8_t tag = compacte[entree++];
        size_t litteraux_codes = tag & 7u;
        size_t repetitions = tag >> 4;

        if (litteraux_codes == 0) {
            if (entree == taille_compacte) {
                return false;
            }
            litteraux_codes = compacte[entree++];
            if (litteraux_codes == 0) {
                return false;
            }
        }
        if (repetitions == 0) {
            if (entree == taille_compacte) {
                return false;
            }
            repetitions = compacte[entree++];
        }

        const size_t litteraux = litteraux_codes - 1;
        if (litteraux > taille_compacte - entree || litteraux > taille_ram - sortie) {
            return false;
        }
        memcpy(ram + sortie, compacte + entree, litteraux);
        entree += litteraux;
        sortie += litteraux;

        if (tag & 8u) {
            if (entree == taille_compacte) {
                return false;
            }
            const size_t distance = compacte[entree++];
            repetitions += 2;
            if (distance == 0 || distance > sortie || repetitions > taille_ram - sortie) {
                return false;
            }
            for (size_t i = 0; i < repetitions; ++i, ++sortie) {
                ram[sortie] = ram[sortie - distance];
            }
        } else {
            if (repetitions > taille_ram - sortie) {
                return false;
            }
            memset(ram + sortie, 0, repetitions);
            sortie += repetitions;
        }
    }

    *taille_consommee = entree;
    return true;
}

/* 0x9C00 et boucle 0x9C46. Les compteurs sont avancés par l'IRQ de mesures. */
typedef struct {
    volatile uint8_t expiration_active;
    volatile uint8_t etat_application;
    volatile uint16_t compteur_redemarrage;
    volatile uint64_t compteur_expiration;
} EtatApplicationSecondaire;

typedef struct EtatPersistanceSecondaire EtatPersistanceSecondaire;

typedef enum {
    SERIE_IRQ29,
    SERIE_IRQ30,
} VoieSerieSecondaire;

extern void initialiser_blocs_peripheriques(void);     /* 0x4A78 */
extern void configurer_systick(uint32_t rechargement, uint8_t priorite);
extern void initialiser_serie_irq29(uint32_t debit);    /* 0x5E34 */
extern void initialiser_serie_irq30(uint32_t debit);    /* 0x7F84 */
extern void initialiser_chaine_mesure(void);           /* 0x26C8 */
extern void configurer_etat_initial_gpio_adc(void);    /* 0x9C2E */
extern void declencher_acquisition(void);              /* 0x0D44 */
void actualiser_enregistrements_secondaires(EtatPersistanceSecondaire *etat);
extern void effacer_zone_marqueur(void);               /* Appel de 0x8924 */
extern void consigner_marqueur_de_redemarrage(void);    /* Appel de 0x8966 */
extern _Noreturn void demander_reset_coeur(void);        /* 0x4B24 */

void initialiser_image_secondaire(void)
{
    initialiser_blocs_peripheriques();
    configurer_systick(71999, 0xC0);
    initialiser_serie_irq29(19200);
    initialiser_serie_irq30(19200);
    initialiser_chaine_mesure();
    configurer_etat_initial_gpio_adc();
    declencher_acquisition();
}

void executer_iteration_secondaire(EtatApplicationSecondaire *etat,
                                    EtatPersistanceSecondaire *persistance)
{
    actualiser_enregistrements_secondaires(persistance);

    /* L'expiration a priorité sur la demande de redémarrage. */
    if (etat->expiration_active == 1 && etat->compteur_expiration > 48000) {
        etat->expiration_active = 0;
        etat->etat_application = 0;
        etat->compteur_expiration = 0;
        return;
    }

    if (etat->etat_application == 4 && etat->compteur_redemarrage > 800) {
        /* Les valeurs de retour de ces deux appels sont ignorées à 0x9C80. */
        effacer_zone_marqueur();
        consigner_marqueur_de_redemarrage();
        demander_reset_coeur();
    }
}

/* 0x8188. Enregistrements de paramètres, indépendants du marqueur. */

struct EtatPersistanceSecondaire {
    uint8_t bloc_a_mettre_a_jour;
    uint8_t parametres[61];
    uint8_t drapeau_optionnel;
    uint8_t copie_drapeau;
    uint16_t valeurs[2];
    uint16_t copies[2];
};

extern bool sorties_temporisateur_actives(void);       /* Bit 15 à 0x40012C54 */
extern void effacer_enregistrement_parametres(void);
extern void ecrire_mot_parametre(unsigned index, uint32_t mot);
extern bool effacer_enregistrement_deux_valeurs(void); /* true si succès */
extern bool ecrire_valeur_persistante(unsigned index, uint16_t valeur);

/* 0x819C–0x821E. Un octet d'entrée occupe le poids faible d'un mot flash. */
static void sauvegarder_bloc_parametres(EtatPersistanceSecondaire *etat)
{
    effacer_enregistrement_parametres();
    for (unsigned i = 0; i < 45; ++i) {
        ecrire_mot_parametre(i, etat->parametres[i]);
    }
    if (etat->drapeau_optionnel == 1) {
        ecrire_mot_parametre(45, 1);
        etat->copie_drapeau = etat->drapeau_optionnel;
    }
    for (unsigned i = 45; i < 61; ++i) {
        ecrire_mot_parametre(i + 1, etat->parametres[i]);
    }
    etat->bloc_a_mettre_a_jour = 0;
}

void actualiser_enregistrements_secondaires(EtatPersistanceSecondaire *etat)
{
    if (etat->bloc_a_mettre_a_jour == 1 && !sorties_temporisateur_actives()) {
        sauvegarder_bloc_parametres(etat);
    }

    const bool changees = etat->valeurs[0] != etat->copies[0] ||
                          etat->valeurs[1] != etat->copies[1];
    if (changees && !sorties_temporisateur_actives()) {
        while (!effacer_enregistrement_deux_valeurs()) {
        }
        while (!ecrire_valeur_persistante(0, etat->valeurs[0])) {
        }
        while (!ecrire_valeur_persistante(1, etat->valeurs[1])) {
        }
        etat->copies[0] = etat->valeurs[0];
        etat->copies[1] = etat->valeurs[1];
    }
}

/* Interruptions d'acquisition (IRQ 9, 12 et 13). */

typedef struct {
    uint32_t accumulateur;
    int16_t sortie;
} FiltreMesure;

enum {
    PHASE_PREPARATION_REFERENCE = 0,
    PHASE_MOYENNE_REFERENCE = 1,
    PHASE_MOYENNE_VOIES = 3,
    PHASE_REGIME_NORMAL = 5,
    NOMBRE_ECHANTILLONS_MOYENNE = 1024,
};

typedef struct {
    uint8_t phase;
    uint8_t procedure_initiale;
    uint16_t nombre_echantillons;
    uint32_t somme_reference;
    uint32_t somme_voies[3];
    uint16_t reference;
    uint16_t moyenne_voies[3];
    uint16_t mesure_tampon;
    FiltreMesure reference_centree;
    FiltreMesure mesure_lente;
} EtatAcquisitionSecondaire;

typedef struct {
    uint32_t reference;
    uint32_t voies[3];
    uint16_t mesure_tampon;
    int16_t mesure_lente;
} EchantillonsSecondaires;

typedef struct {
    uint16_t bas;
    uint16_t haut;
    uint8_t synchronisation_demandee;   /* 0x200003C0 */
} CompteurAcquisition;

typedef struct {
    uint16_t compteur_acquisition;    /* 0x20000222 */
    uint64_t ticks_acquisition;        /* 0x200001E0 */
    uint64_t ticks_auxiliaires;        /* 0x20000360 */
    uint16_t age_reception[2];
    uint16_t age_etats_annexes[2];
} TemporisationsSecondaires;

extern void acquitter_irq9(void);
extern void acquitter_irq12(void);
extern void lancer_comparaisons_initiales(void);          /* 0x1014 */
extern void synchroniser_acquisition(void);               /* 0x4A18 */
extern void couper_sorties_temporisateur(void);
extern void preparer_traitement_normal(void);             /* 0x26A4 à 0x229C */
extern void publier_mesures_et_traiter_commande(void);     /* Fin de phase 5 */
extern void preparer_sortie_auxiliaire(void);               /* 0x3B50 */
extern void emettre_octet_serie_29_si_pret(void);           /* 0x5D80 */
extern void emettre_octet_serie_30_si_pret(void);           /* 0x7E64 */

void irq9_secondaire(CompteurAcquisition *compteur)
{
    const uint16_t precedent = compteur->bas;
    compteur->bas = (uint16_t)(precedent + 1);
    if (precedent == UINT16_MAX) {
        ++compteur->haut;
    }
    compteur->synchronisation_demandee = 1;
    acquitter_irq9();
}

/* 0x0C22–0x0C94. Les additions de 64 bits conservent la retenue. */
static void avancer_temps_acquisition(TemporisationsSecondaires *temps,
                                      EtatApplicationSecondaire *application)
{
    ++temps->compteur_acquisition;
    ++temps->ticks_acquisition;
    ++application->compteur_expiration;
    ++temps->ticks_auxiliaires;

    for (unsigned i = 0; i < 2; ++i) {
        if (temps->age_reception[i] < 16000) {
            ++temps->age_reception[i];
        }
        if (temps->age_etats_annexes[i] < 64000) {
            ++temps->age_etats_annexes[i];
        }
    }
    if (application->compteur_redemarrage < 16000) {
        ++application->compteur_redemarrage;
    }
}

/* Modélise une troncature UXTH puis l'interprétation signée de SXTH. */
static int16_t entier_signe_16(uint32_t valeur)
{
    const uint32_t bas = valeur & UINT16_MAX;
    if (bas <= INT16_MAX) {
        return (int16_t)bas;
    }
    return (int16_t)((int32_t)bas - 65536);
}

/* Valeurs de decalage observées dans les appels publics : 3, 5 et 8. */
static void actualiser_filtre(FiltreMesure *filtre, int16_t mesure, unsigned decalage)
{
    const int32_t difference = (int32_t)mesure - filtre->sortie;
    filtre->accumulateur += (uint32_t)difference;

    uint32_t valeur = filtre->accumulateur >> decalage;
    if (filtre->accumulateur & UINT32_C(0x80000000)) {
        valeur |= UINT32_MAX << (32 - decalage);
    }
    filtre->sortie = entier_signe_16(valeur);
}

/* 0x0AC4–0x0C20. Les mesures proviennent du bloc ADC et de son tampon RAM. */
static void traiter_phase_acquisition(EtatAcquisitionSecondaire *etat,
                                      const EchantillonsSecondaires *mesures)
{
    switch (etat->phase) {
    case PHASE_PREPARATION_REFERENCE:
        etat->mesure_tampon = mesures->mesure_tampon;
        etat->nombre_echantillons = 0;
        etat->somme_reference = 0;
        break;
    case PHASE_MOYENNE_REFERENCE:
        etat->somme_reference += mesures->reference;
        etat->mesure_tampon = mesures->mesure_tampon;
        if (++etat->nombre_echantillons == NOMBRE_ECHANTILLONS_MOYENNE) {
            etat->nombre_echantillons = 0;
            etat->reference = (uint16_t)(etat->somme_reference >> 10);
            etat->phase = 2;
        }
        break;
    case PHASE_MOYENNE_VOIES:
        for (unsigned i = 0; i < 3; ++i) {
            etat->somme_voies[i] += mesures->voies[i];
        }
        if (++etat->nombre_echantillons == NOMBRE_ECHANTILLONS_MOYENNE) {
            etat->nombre_echantillons = 0;
            couper_sorties_temporisateur();
            for (unsigned i = 0; i < 3; ++i) {
                etat->moyenne_voies[i] = (uint16_t)(etat->somme_voies[i] >> 10);
            }
            etat->phase = 4;
        }
        break;
    case PHASE_REGIME_NORMAL:
        preparer_traitement_normal();
        actualiser_filtre(&etat->reference_centree,
                          entier_signe_16(mesures->reference - etat->reference), 3);
        actualiser_filtre(&etat->mesure_lente, mesures->mesure_lente, 8);
        etat->mesure_tampon = mesures->mesure_tampon;
        publier_mesures_et_traiter_commande();
        break;
    }
}

void irq12_secondaire(EtatAcquisitionSecondaire *etat, CompteurAcquisition *irq9,
                      const EchantillonsSecondaires *mesures,
                      TemporisationsSecondaires *temps, EtatApplicationSecondaire *application)
{
    acquitter_irq12();
    if (etat->procedure_initiale == 1) {
        lancer_comparaisons_initiales();
    } else {
        if (irq9->synchronisation_demandee == 1) {
            irq9->synchronisation_demandee = 0;
            synchroniser_acquisition();
        }
        traiter_phase_acquisition(etat, mesures);
    }

    /* Le chemin commun exécute aussi les deux transmissions série. */
    avancer_temps_acquisition(temps, application);
    preparer_sortie_auxiliaire();
    emettre_octet_serie_29_si_pret();
    emettre_octet_serie_30_si_pret();
    declencher_acquisition();
}

typedef struct {
    uint8_t sortie_en_cours;
    uint8_t arret_signale;
    uint8_t phase_observee;
    uint8_t defauts_latches;
} EtatDefautSecondaire;

extern void acquitter_irq_temporisateur(void);

void irq13_secondaire(EtatDefautSecondaire *etat, EtatAcquisitionSecondaire *acquisition,
                      uint16_t *etat_global, uint32_t statut)
{
    if ((statut & (1u << 7)) == 0) {
        return;
    }

    couper_sorties_temporisateur();
    etat->sortie_en_cours = 0;
    acquitter_irq_temporisateur();
    etat->arret_signale = 1;
    acquisition->procedure_initiale = 0;

    if (etat->phase_observee == 0) {
        etat->defauts_latches |= 1u;
        *etat_global |= 0x0008u;
    } else if (etat->phase_observee == 2) {
        etat->defauts_latches |= 2u;
        *etat_global |= 0x2000u;
    }
}

/* Réception série et validation d'une famille de trames. */

extern uint32_t lire_statut_serie(VoieSerieSecondaire voie);
extern void acquitter_drapeau_serie(VoieSerieSecondaire voie, uint32_t drapeau);
extern uint8_t lire_octet_serie(VoieSerieSecondaire voie);
extern void reinitialiser_compteur_de_reception(VoieSerieSecondaire voie);
extern void traiter_octet_selon_etat(VoieSerieSecondaire voie, uint8_t octet);

/* 0x4C00 et 0x4DD8. Les vérifications relisent le registre de statut. */
void irq_reception_secondaire(VoieSerieSecondaire voie)
{
    if ((lire_statut_serie(voie) & 0x001u) || (lire_statut_serie(voie) & 0x010u) ||
        (lire_statut_serie(voie) & 0x100u)) {
        acquitter_drapeau_serie(voie, 0x001u);
        acquitter_drapeau_serie(voie, 0x010u);
        acquitter_drapeau_serie(voie, 0x100u);
    }
    if ((lire_statut_serie(voie) & 0x1000u) || (lire_statut_serie(voie) & 0x800u)) {
        acquitter_drapeau_serie(voie, 0x400u);
        acquitter_drapeau_serie(voie, 0x1000u);
        acquitter_drapeau_serie(voie, 0x800u);
        return;
    }
    if (lire_statut_serie(voie) & 0x400u) {
        acquitter_drapeau_serie(voie, 0x400u);
        const uint8_t octet = lire_octet_serie(voie);
        reinitialiser_compteur_de_reception(voie);
        traiter_octet_selon_etat(voie, octet);
    }
}

/*
 * 0x5E9C. Le moteur de trames appelle séparément les étapes de comparaison.
 * La vue ci-dessous reçoit les champs déjà découpés par le parseur.
 */
bool controler_somme_de_trame_secondaire(const uint8_t *octets, size_t longueur,
                                        uint8_t controle, uint8_t complement)
{
    uint8_t somme = 0;
    for (size_t i = 0; i < longueur; ++i) {
        somme = (uint8_t)(somme + octets[i]);
    }
    return controle == somme && complement == (uint8_t)(255 - somme);
}

/* Traitement du calendrier et tâches SysTick (0x4758, 0x7FEC). */

typedef struct {
    uint16_t ticks;
    uint8_t secondes;
    uint8_t minutes;
    uint8_t heures;
    uint8_t mode_24_heures;
    uint8_t demi_journee;
    uint8_t jour;
    uint8_t jour_semaine;
    uint8_t mois;
    uint16_t annee;
} HorlogeLogicielle;

static uint8_t compter_jours_du_mois(uint8_t mois, uint16_t annee)
{
    if (mois == 2) {
        const bool bissextile = annee % 4 == 0 && (annee % 100 != 0 || annee % 400 == 0);
        return bissextile ? 29 : 28;
    }
    return mois == 4 || mois == 6 || mois == 9 || mois == 11 ? 30 : 31;
}

void actualiser_horloge_secondaire(HorlogeLogicielle *horloge)
{
    if (horloge->ticks < 1000) {
        return;
    }
    horloge->ticks = 0;
    if (++horloge->secondes < 60) {
        return;
    }
    horloge->secondes = 0;
    if (++horloge->minutes < 60) {
        return;
    }
    horloge->minutes = 0;

    const bool mode_24_heures = horloge->mode_24_heures == 1;
    if (++horloge->heures < (mode_24_heures ? 24 : 12)) {
        return;
    }
    horloge->heures = 0;
    if (!mode_24_heures) {
        horloge->demi_journee = (horloge->demi_journee + 1u) & 1u;
    }
    if (mode_24_heures || horloge->demi_journee == 0) {
        ++horloge->jour;
        if (++horloge->jour_semaine > 7) {
            horloge->jour_semaine = 1;
        }
    }
    if (horloge->jour > compter_jours_du_mois(horloge->mois, horloge->annee)) {
        horloge->jour = 1;
        ++horloge->mois;
    }
    if (horloge->mois >= 13) {
        horloge->mois = 1;
        ++horloge->annee;
    }
}

typedef struct {
    uint8_t etat_reception[2];
    HorlogeLogicielle horloge;
    FiltreMesure mesures_filtrees[3];
    uint16_t attente_indicateur;
    uint8_t indicateur_pret;
    uint8_t indicateur;
    uint32_t compteur_sortie;
    uint8_t condition_etat_global[2];
    uint8_t demande_sortie_gpio;
} EtatSystickSecondaire;

extern void superviser_etats_peripheriques(void);        /* 0x1DFC */
extern void consommer_trame_serie_29(void);               /* 0x5160 */
extern void preparer_trame_sortante_serie_29(void);       /* 0x594C */
extern void consommer_trame_serie_30(void);               /* 0x5E9C */
extern void preparer_trame_sortante_serie_30(void);       /* 0x7978 */
extern void actualiser_bit_sortie_gpio(bool actif);

/* 0x47B6–0x4814. L'unité de la valeur dérivée reste à identifier. */
static void actualiser_indicateur_derive(EtatSystickSecondaire *etat,
                                         uint64_t ticks_acquisition, int16_t valeur)
{
    if (etat->attente_indicateur < 30000) {
        ++etat->attente_indicateur;
        if (etat->indicateur_pret != 1 && ticks_acquisition >= 1600) {
            return;
        }
    } else {
        etat->indicateur_pret = 1;
    }
    if (valeur >= 535) {
        etat->indicateur = 100;
    } else if (valeur >= 416) {
        etat->indicateur = (uint8_t)(((valeur - 415) * 100) / 120);
    } else {
        etat->indicateur = 0;
    }
}

static void appliquer_delai_reception(uint8_t *etat_reception, uint16_t *age)
{
    if (*etat_reception == 0) {
        *age = 0;
    } else if (*age > 1600) {
        *etat_reception = 0;
    }
}

/* Fin de 0x4758. Cet état global est aussi utilisé par l'IRQ 13. */
static void actualiser_sortie_et_drapeaux_periodiques(EtatSystickSecondaire *etat,
                                                       uint16_t *etat_global)
{
    if (etat->compteur_sortie < 120010) {
        ++etat->compteur_sortie;
    }
    if (etat->compteur_sortie >= 1000) {
        if (etat->condition_etat_global[0] == 1 && etat->condition_etat_global[1] == 1) {
            *etat_global &= (uint16_t)~0x20u;
        } else {
            *etat_global |= 0x20u;
        }
    }
    if (etat->compteur_sortie >= 120000) {
        etat->demande_sortie_gpio = 0;
    }
    actualiser_bit_sortie_gpio(etat->demande_sortie_gpio != 0);
}

void systick_image_secondaire(EtatSystickSecondaire *etat, TemporisationsSecondaires *temps,
                               const int16_t mesures[3], int16_t mesure_indicateur,
                               uint16_t *etat_global)
{
    superviser_etats_peripheriques();
    ++etat->horloge.ticks;
    actualiser_horloge_secondaire(&etat->horloge);

    for (unsigned i = 0; i < 3; ++i) {
        actualiser_filtre(&etat->mesures_filtrees[i], mesures[i], 5);
    }
    actualiser_indicateur_derive(etat, temps->ticks_acquisition, mesure_indicateur);

    appliquer_delai_reception(&etat->etat_reception[SERIE_IRQ29], &temps->age_reception[SERIE_IRQ29]);
    consommer_trame_serie_29();
    preparer_trame_sortante_serie_29();

    appliquer_delai_reception(&etat->etat_reception[SERIE_IRQ30], &temps->age_reception[SERIE_IRQ30]);
    consommer_trame_serie_30();
    preparer_trame_sortante_serie_30();

    actualiser_sortie_et_drapeaux_periodiques(etat, etat_global);
}

