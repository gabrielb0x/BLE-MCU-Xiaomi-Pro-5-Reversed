#include <stdint.h>

/* Une étape du modèle Cortex pour les cinq gestionnaires sans effet RAM.
   Une exception qui attend donne son propre PC à chaque étape. */
uint32_t moteur_pc_exception(uint32_t gestionnaire, uint32_t adresse_retour)
{
    switch (gestionnaire) {
    case 0x45DC: /* NMI */
    case 0x4754: /* SVC */
        return adresse_retour & ~UINT32_C(1);
    case 0x00DA: /* HardFault */
    case 0x00DE: /* PendSV */
    case 0x00E2: /* Gestionnaire par défaut */
        return gestionnaire;
    default:
        return UINT32_MAX;
    }
}

/* 0x838C. La structure RAM de l’horloge est fournie au modèle. */
uint32_t moteur_lire_mot_horloge(const uint32_t horloge[2])
{
    return horloge[1];
}
