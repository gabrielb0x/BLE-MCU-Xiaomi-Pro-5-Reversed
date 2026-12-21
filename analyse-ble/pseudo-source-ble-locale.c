#include <stddef.h>
#include <stdint.h>

/* Ces valeurs représentent des adresses de l'AppPatch émulé. */
uint32_t ble_adresse_bloc_caracteres(void) /* 0x008296AC */
{
    return UINT32_C(0x0020AF5C);
}

uint32_t ble_adresse_pointeur_classes(void) /* 0x00828B78 */
{
    return ble_adresse_bloc_caracteres() + 4;
}

uint32_t ble_adresse_mot_erreur(void) /* 0x008296B4 */
{
    return UINT32_C(0x0020AF70);
}

/* Le comparateur en ROM traite les chaînes comme des séquences d'octets
   terminées par zéro. Ces chemins ne consultent que l'égalité avec "C". */
static uint32_t selectionner_descriptor(const uint8_t *nom, uint32_t adresse)
{
    if (nom == NULL || nom[0] == 0 || (nom[0] == 'C' && nom[1] == 0)) {
        return adresse;
    }
    return 0;
}

uint32_t ble_descriptor_classes(const uint8_t *nom) /* 0x00834DA0 */
{
    return selectionner_descriptor(nom, UINT32_C(0x00839DE0));
}

uint32_t ble_descriptor_locale(const uint8_t *nom) /* 0x00834DCC */
{
    return selectionner_descriptor(nom, UINT32_C(0x00839EF0));
}

/* Partie locale de l'initialisation 0x0080E4A0. Les deux autres
   auxiliaires de démarrage sont indépendants de ces pointeurs. */
void ble_initialiser_locale(uint32_t *classes, uint32_t *numerique)
{
    *classes = ble_descriptor_classes(NULL) + 1;
    *numerique = ble_descriptor_locale(NULL);
}
