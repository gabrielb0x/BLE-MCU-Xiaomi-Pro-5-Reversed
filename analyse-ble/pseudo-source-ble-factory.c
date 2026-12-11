#include <stdint.h>

/* Les deux octets sont lus dans le contexte de la tâche applicative. */
typedef struct {
    uint8_t courant;
    uint8_t demande;
} EtatsSysTaskBle;

typedef void (*JournalSysTaskBle)(const char *format, unsigned demande, unsigned courant);

static int journaliser_etats(const volatile EtatsSysTaskBle *etats,
                             JournalSysTaskBle journal, const char *format)
{
    const unsigned courant = etats->courant;
    const unsigned demande = etats->demande;
    journal(format, demande, courant);
    return 0;
}

/* 0x00819ECE, chaîne à 0x0081A14C. */
int ble_journaliser_entree_factory(const volatile EtatsSysTaskBle *etats, JournalSysTaskBle journal)
{
    return journaliser_etats(etats, journal,
                             "[I] : SysTask_FACTORY_Enter,NewSysState:%d ,CurSysState:%d \n");
}

/* 0x00819EF4, chaîne à 0x0081A1C8. */
int ble_journaliser_sortie_factory(const volatile EtatsSysTaskBle *etats, JournalSysTaskBle journal)
{
    return journaliser_etats(etats, journal,
                             "[I] : SysTask_FACTORY_Exit,NewSysState:%d ,CurSysState:%d \n");
}

/* 0x00819F60, chaîne à 0x0081A2F0. */
int ble_journaliser_traitement_factory(const volatile EtatsSysTaskBle *etats, JournalSysTaskBle journal)
{
    return journaliser_etats(etats, journal,
                             "[I] : SysTask_RT_FactoryTest,NewSysState:%d ,CurSysState:%d \n");
}

/* 0x00814688 et 0x0081484A. Le choix de la mesure dans le filtre et la
 * remise au transport appartiennent aux deux appelants. */
void ble_formater_lecture_controle_analogique(uint16_t mesure, uint8_t sortie[2])
{
    sortie[0] = (uint8_t)(mesure >> 8);
    sortie[1] = (uint8_t)mesure;
}
