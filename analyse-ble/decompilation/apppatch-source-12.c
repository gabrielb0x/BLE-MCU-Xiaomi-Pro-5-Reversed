/* Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015
 * AppPatch | 0x00824100 à 0x0082641C
 * Relevé de décompilation C en ordre d'adresse.
 * Les références externes et les types reconstruits demandent
 * les images et les observations de l'analyse pour interprétation.
 * Voir README.md, index-routines.tsv et ../pseudo-source-ble.c.
 */

#include <stdbool.h>
#include <stdint.h>

/* Entree 0x00824100 | offset 0x16100 | 178 octets identifies
 * FUN_00824100
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008241B2 | offset 0x161B2 | 148 octets identifies
 * FUN_008241b2
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00824246 | offset 0x16246 | 30 octets identifies
 * FUN_00824246
 * Repere : Initialisation de l’empreinte MCU
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00824264 | offset 0x16264 | 294 octets identifies
 * FUN_00824264
 * Repere : Mise à jour et finalisation de l’empreinte MCU
 * Empreinte du paquet.
 * Alimente et finalise le condensat utilisé par la vérification.
 */

/* Entree 0x0082438A | offset 0x1638A | 582 octets identifies
 * FUN_0082438a
 * Repere : Lecture du bloc d’authentification, build et modèle
 * Préparation de la preuve d'authenticité.
 * Interprète les métadonnées et prépare la vérification du paquet à partir du modèle et de la version.
 */

/* Entree 0x0082492C | offset 0x1692C | 264 octets identifies
 * FUN_0082492c
 * Repere : Validation des certificats et de la signature pour le paquet MCU
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : valider_paquet_mcu_localement.
 */

/* Entree 0x00824C80 | offset 0x16C80 | 58 octets identifies
 * FUN_00824c80
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00824CBA | offset 0x16CBA | 76 octets identifies
 * FUN_00824cba
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00824D06 | offset 0x16D06 | 840 octets identifies
 * FUN_00824d06
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082504E | offset 0x1704E | 78 octets identifies
 * FUN_0082504e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082509C | offset 0x1709C | 168 octets identifies
 * FUN_0082509c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825144 | offset 0x17144 | 280 octets identifies
 * FUN_00825144
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825200 | offset 0x17200 | 156 octets identifies
 * FUN_00825200
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082529C | offset 0x1729C | 152 octets identifies
 * FUN_0082529c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008253D8 | offset 0x173D8 | 12 octets identifies
 * FUN_008253d8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082552C | offset 0x1752C | 98 octets identifies
 * FUN_0082552c
 * Repere : Routine de vérification appelée par la chaîne MCU
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082558E | offset 0x1758E | 44 octets identifies
 * FUN_0082558e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008255C0 | offset 0x175C0 | 20 octets identifies
 * FUN_008255c0
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008255D4 | offset 0x175D4 | 32 octets identifies
 * FUN_008255d4
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008255F4 | offset 0x175F4 | 158 octets identifies
 * FUN_008255f4
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825692 | offset 0x17692 | 38 octets identifies
 * FUN_00825692
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008256B8 | offset 0x176B8 | 50 octets identifies
 * FUN_008256b8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008256EA | offset 0x176EA | 76 octets identifies
 * FUN_008256ea
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825736 | offset 0x17736 | 78 octets identifies
 * FUN_00825736
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825784 | offset 0x17784 | 44 octets identifies
 * FUN_00825784
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008257B0 | offset 0x177B0 | 122 octets identifies
 * FUN_008257b0
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082582A | offset 0x1782A | 138 octets identifies
 * FUN_0082582a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008258DC | offset 0x178DC | 32 octets identifies
 * FUN_008258dc
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825940 | offset 0x17940 | 14 octets identifies
 * FUN_00825940
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082594E | offset 0x1794E | 712 octets identifies
 * FUN_0082594e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825C16 | offset 0x17C16 | 54 octets identifies
 * FUN_00825c16
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825C4C | offset 0x17C4C | 106 octets identifies
 * FUN_00825c4c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825CB6 | offset 0x17CB6 | 70 octets identifies
 * FUN_00825cb6
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825CC0 | offset 0x17CC0 | 192 octets identifies
 * FUN_00825cc0
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825D80 | offset 0x17D80 | 92 octets identifies
 * FUN_00825d80
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825E34 | offset 0x17E34 | 22 octets identifies
 * FUN_00825e34
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825E4A | offset 0x17E4A | 18 octets identifies
 * FUN_00825e4a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825E70 | offset 0x17E70 | 24 octets identifies
 * FUN_00825e70
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825E88 | offset 0x17E88 | 190 octets identifies
 * FUN_00825e88
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825F46 | offset 0x17F46 | 26 octets identifies
 * FUN_00825f46
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825F60 | offset 0x17F60 | 102 octets identifies
 * FUN_00825f60
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00825FC6 | offset 0x17FC6 | 108 octets identifies
 * FUN_00825fc6
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082605C | offset 0x1805C | 6 octets identifies
 * FUN_0082605c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00826062 | offset 0x18062 | 20 octets identifies
 * FUN_00826062
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082607C | offset 0x1807C | 78 octets identifies
 * FUN_0082607c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008260CA | offset 0x180CA | 2 octets identifies
 * thunk_FUN_0082607c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008260CC | offset 0x180CC | 264 octets identifies
 * FUN_008260cc
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008261D6 | offset 0x181D6 | 118 octets identifies
 * FUN_008261d6
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082624C | offset 0x1824C | 2 octets identifies
 * thunk_FUN_008261d6
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082624E | offset 0x1824E | 322 octets identifies
 * FUN_0082624e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00826390 | offset 0x18390 | 2 octets identifies
 * thunk_FUN_0082624e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00826392 | offset 0x18392 | 66 octets identifies
 * FUN_00826392
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008263D4 | offset 0x183D4 | 2 octets identifies
 * thunk_FUN_00826392
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082641C | offset 0x1841C | 272 octets identifies
 * FUN_0082641c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */
