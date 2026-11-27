#include <stddef.h>
#include <stdint.h>

#include "trajectoires.h"

typedef enum { ARCHIVE_CUMUL, ARCHIVE_TRAJET, ARCHIVE_RATIO } DonneeArchiveBle;
typedef enum { LECTURE_ECHOUEE, ECRITURE_ECHOUEE, DISTANCE_JOURNALISEE } EvenementArchiveBle;

/* Le stockage est injecté par l'observateur. Les familles et index sont logiques. */
typedef struct {
    void *contexte;
    uint32_t (*lire)(void *, DonneeArchiveBle, unsigned, uint8_t *, size_t);
    uint32_t (*ecrire)(void *, DonneeArchiveBle, unsigned, const uint8_t *, size_t);
    void (*journaliser)(void *, EvenementArchiveBle, DonneeArchiveBle, unsigned);
} StockageArchivesBle;

typedef struct {
    uint8_t cumul[12];
    uint8_t trajets[10][12];
    uint8_t ratios[10][4];
    uint16_t ratios_en_ordre[10];
    uint16_t ratio_moyen;
    uint16_t ratio_lisse;
    uint16_t ratio_publie;
    LigneHistoriqueBle vue[10];
    float prochain_trajet;
    float cumul_km;
} ArchivesTrajetBle;

static uint16_t lire_u16(const uint8_t *octets)
{
    return (uint16_t)(octets[0] | ((unsigned)octets[1] << 8));
}

static void ecrire_u16(uint8_t *octets, uint16_t valeur)
{
    octets[0] = (uint8_t)valeur;
    octets[1] = (uint8_t)(valeur >> 8);
}

static uint32_t lire_archive(const StockageArchivesBle *stockage, DonneeArchiveBle donnee,
                            unsigned index, uint8_t *octets, size_t taille)
{
    const uint32_t erreur = stockage->lire(stockage->contexte, donnee, index, octets, taille) != 0;
    if (erreur) {
        stockage->journaliser(stockage->contexte, LECTURE_ECHOUEE, donnee, index);
    }
    return erreur;
}

static uint32_t ecrire_archive(const StockageArchivesBle *stockage, DonneeArchiveBle donnee,
                              unsigned index, const uint8_t *octets, size_t taille)
{
    const uint32_t erreur = stockage->ecrire(stockage->contexte, donnee, index, octets, taille) != 0;
    if (erreur) {
        stockage->journaliser(stockage->contexte, ECRITURE_ECHOUEE, donnee, index);
    }
    return erreur;
}

/* 0x008188F4. Le mot des dixièmes fournit aussi le dernier demi-mot de la fiche. */
uint32_t ble_archiver_trajet(const StockageArchivesBle *stockage, unsigned index, uint16_t duree,
                            uint16_t km, uint32_t dixiemes, uint16_t vitesse, uint16_t maxspeed)
{
    uint8_t fiche[12];
    ecrire_u16(fiche, duree);
    ecrire_u16(fiche + 2, km);
    ecrire_u16(fiche + 4, (uint16_t)dixiemes);
    ecrire_u16(fiche + 6, vitesse);
    ecrire_u16(fiche + 8, maxspeed);
    ecrire_u16(fiche + 10, (uint16_t)(dixiemes >> 16));
    return ecrire_archive(stockage, ARCHIVE_TRAJET, index, fiche, sizeof(fiche));
}

/* 0x00818936. La projection a également lieu après un retour d'erreur. */
uint32_t ble_relire_trajet(const StockageArchivesBle *stockage, ArchivesTrajetBle *archives,
                          unsigned index)
{
    uint8_t *fiche = archives->trajets[index];
    const uint32_t erreur = lire_archive(stockage, ARCHIVE_TRAJET, index, fiche, 12);
    const EnregistrementTrajetBle trajet = {
        lire_u16(fiche), lire_u16(fiche + 2), lire_u16(fiche + 4), lire_u16(fiche + 6),
        lire_u16(fiche + 8), lire_u16(fiche + 10)
    };
    ble_convertir_enregistrement_trajet(&archives->vue[index], &trajet);
    return erreur;
}

/* 0x00818970 et 0x00818AC2. */
uint32_t ble_relire_cumul(const StockageArchivesBle *stockage, ArchivesTrajetBle *archives)
{
    return lire_archive(stockage, ARCHIVE_CUMUL, 0, archives->cumul, sizeof(archives->cumul));
}

uint32_t ble_relire_ratio(const StockageArchivesBle *stockage, ArchivesTrajetBle *archives,
                         unsigned index)
{
    return lire_archive(stockage, ARCHIVE_RATIO, index, archives->ratios[index], 4);
}

static uint32_t archiver_cumul(const StockageArchivesBle *stockage, uint16_t centaines,
                              uint16_t km, uint16_t dixiemes, uint16_t nombre,
                              uint16_t dixiemes_courants)
{
    uint8_t fiche[12] = {0};
    ecrire_u16(fiche + 2, centaines);
    ecrire_u16(fiche + 4, km);
    ecrire_u16(fiche + 6, dixiemes);
    ecrire_u16(fiche + 8, nombre);
    const uint32_t erreur = ecrire_archive(stockage, ARCHIVE_CUMUL, 0, fiche, sizeof(fiche));
    stockage->journaliser(stockage->contexte, DISTANCE_JOURNALISEE, ARCHIVE_CUMUL, dixiemes_courants);
    return erreur;
}

/* 0x00818994. Retenues sur le cumul augmenté du trajet. */
uint32_t ble_ajouter_au_cumul(const StockageArchivesBle *stockage, const ArchivesTrajetBle *archives,
                             uint32_t km, uint32_t dixiemes, uint16_t dixiemes_courants)
{
    uint16_t centaines = lire_u16(archives->cumul + 2);
    const uint16_t nombre = lire_u16(archives->cumul + 8);
    dixiemes += lire_u16(archives->cumul + 6);
    km += lire_u16(archives->cumul + 4);
    km += dixiemes / 10;
    dixiemes %= 10;
    centaines = (uint16_t)(centaines + km / 100);
    km %= 100;
    return archiver_cumul(stockage, centaines, (uint16_t)km, (uint16_t)dixiemes,
                          nombre < 10 ? (uint16_t)(nombre + 1) : 10, dixiemes_courants);
}

/* 0x00818A20. Cette variante tronque les km après la première retenue. */
uint32_t ble_archiver_cumul_initial(const StockageArchivesBle *stockage, uint16_t centaines,
                                   uint32_t km, uint32_t dixiemes, uint16_t dixiemes_courants)
{
    if (dixiemes >= 10) {
        km = (uint16_t)(km + dixiemes / 10);
        dixiemes %= 10;
    }
    centaines = (uint16_t)(centaines + km / 100);
    km %= 100;
    return archiver_cumul(stockage, centaines, (uint16_t)km, (uint16_t)dixiemes,
                          0, dixiemes_courants);
}

/* 0x00818A94. */
uint32_t ble_archiver_ratio(const StockageArchivesBle *stockage, unsigned index, uint16_t ratio)
{
    uint8_t fiche[4] = {0};
    ecrire_u16(fiche, ratio);
    return ecrire_archive(stockage, ARCHIVE_RATIO, index, fiche, sizeof(fiche));
}

/* 0x00817752. La longueur attestée chez l'appelant est dix. */
void ble_trier_demi_mots(uint16_t *valeurs, size_t nombre)
{
    for (size_t fin = nombre; fin > 1; --fin) {
        for (size_t i = 1; i < fin; ++i) {
            const uint16_t precedente = valeurs[i - 1];
            if (valeurs[i] < precedente) {
                valeurs[i - 1] = valeurs[i];
                valeurs[i] = precedente;
            }
        }
    }
}

/* 0x008177B8. Conserve les ratios en ordre d'archive et trie une copie. */
void ble_initialiser_ratio_archive(ArchivesTrajetBle *archives)
{
    uint16_t tries[10];
    for (unsigned i = 0; i < 10; ++i) {
        tries[i] = lire_u16(archives->ratios[i]);
        archives->ratios_en_ordre[i] = tries[i];
    }
    ble_trier_demi_mots(tries, 10);
    uint16_t somme = 0;
    unsigned retenus = 0;
    for (unsigned i = 1; i < 9; ++i) {
        if (tries[i]) {
            somme = (uint16_t)(somme + tries[i]);
            ++retenus;
        }
    }
    uint16_t moyenne = retenus ? (uint16_t)(somme / retenus) : 0;
    if (!moyenne) {
        moyenne = 160;
    }
    archives->ratio_moyen = moyenne;
    archives->ratio_lisse = moyenne;
    archives->ratio_publie = moyenne;
}

/* 0x0081906C. Recopie les entrées 1 à 9 vers les emplacements 0 à 8. */
void ble_faire_tourner_archives(const StockageArchivesBle *stockage, ArchivesTrajetBle *archives)
{
    if (lire_u16(archives->cumul + 8) < 10) {
        return;
    }
    archives->prochain_trajet = 9.0f;
    for (unsigned i = 0; i < 9; ++i) {
        const uint8_t *fiche = archives->trajets[i + 1];
        ble_archiver_trajet(stockage, i, lire_u16(fiche), lire_u16(fiche + 2),
                            lire_u16(fiche + 4), lire_u16(fiche + 6), lire_u16(fiche + 8));
        ble_archiver_ratio(stockage, i, archives->ratios_en_ordre[i + 1]);
    }
}

/* 0x008190BC. Relit la totalité des fiches même si certaines lectures échouent. */
void ble_hydrater_archives(const StockageArchivesBle *stockage, ArchivesTrajetBle *archives,
                          uint16_t km_courants, uint16_t dixiemes_courants)
{
    ble_relire_cumul(stockage, archives);
    for (unsigned i = 0; i < 10; ++i) {
        ble_relire_trajet(stockage, archives, i);
        ble_relire_ratio(stockage, archives, i);
    }
    ble_initialiser_ratio_archive(archives);
    const uint16_t nombre = lire_u16(archives->cumul + 8);
    archives->prochain_trajet = nombre < 10 ? (float)nombre : 9.0f;
    const unsigned km = 100u * lire_u16(archives->cumul + 2) + lire_u16(archives->cumul + 4)
                        + km_courants;
    const unsigned dixiemes = lire_u16(archives->cumul + 6) + dixiemes_courants;
    archives->cumul_km = (float)(km + dixiemes * 0.1);
}

typedef struct {
    uint8_t fin_demandee;
    uint8_t attente_reprise;
    uint8_t reprise_demandee;
    uint8_t attente_lecture;
    uint8_t lecture_demandee;
    uint8_t champ_reinitialise;
} EtatArchivesChargeBle;

typedef enum {
    CHARGE_CLORE_TRAJET,
    CHARGE_REPRENDRE_CUMUL,
    CHARGE_RELIRE_ARCHIVES
} EtapeArchivesChargeBle;

typedef void (*ObserverArchivesChargeBle)(EtapeArchivesChargeBle, unsigned journal,
                                          const EtatArchivesChargeBle *);

/* 0x008137BA. L'écran réinitialise cette séquence hors de la branche de charge. */
void ble_reinitialiser_archives_charge(EtatArchivesChargeBle *etat)
{
    *etat = (EtatArchivesChargeBle){0};
}

/* 0x008137CC. Chaque action est observée avant les écritures RAM et sa
 * journalisation après. L'appel de répartition est un effet externe. */
void ble_servir_archives_charge(EtatArchivesChargeBle *etat, ObserverArchivesChargeBle observer)
{
    if (etat->fin_demandee == 0) {
        observer(CHARGE_CLORE_TRAJET, 0, etat);
        etat->attente_reprise = 0;
        etat->fin_demandee = 1;
        etat->reprise_demandee = 0;
        etat->attente_lecture = 0;
        observer(CHARGE_CLORE_TRAJET, 1, etat);
    }
    if (etat->fin_demandee == 1 && etat->reprise_demandee == 0) {
        if (++etat->attente_reprise < 5) {
            return;
        }
        observer(CHARGE_REPRENDRE_CUMUL, 0, etat);
        etat->attente_reprise = 0;
        etat->reprise_demandee = 1;
        etat->attente_lecture = 0;
        etat->lecture_demandee = 0;
        etat->champ_reinitialise = 0;
        observer(CHARGE_REPRENDRE_CUMUL, 1, etat);
    }
    if (etat->reprise_demandee == 1 && etat->lecture_demandee == 0 &&
        ++etat->attente_lecture >= 5) {
        observer(CHARGE_RELIRE_ARCHIVES, 0, etat);
        etat->attente_lecture = 0;
        etat->lecture_demandee = 1;
        observer(CHARGE_RELIRE_ARCHIVES, 1, etat);
    }
}
