/* Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015
 * AppPatch | 0x0082077C à 0x00823F30
 * Relevé de décompilation C en ordre d'adresse.
 * Les références externes et les types reconstruits demandent
 * les images et les observations de l'analyse pour interprétation.
 * Voir README.md, index-routines.tsv et ../pseudo-source-ble.c.
 */

#include <stdbool.h>
#include <stdint.h>

/* Entree 0x0082077C | offset 0x1277C | 142 octets identifies
 * FUN_0082077c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082080A | offset 0x1280A | 70 octets identifies
 * FUN_0082080a
 * Repere : Lecture des informations DFU du MCU
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : lire_progression_mcu.
 */

/* Entree 0x00820850 | offset 0x12850 | 66 octets identifies
 * FUN_00820850
 * Repere : Écriture des informations DFU du MCU
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : enregistrer_progression_mcu.
 */

/* Entree 0x00820892 | offset 0x12892 | 68 octets identifies
 * FUN_00820892
 * Repere : Transport de demande d’activation MCU
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : demander_activation_mcu.
 */

/* Entree 0x008208D6 | offset 0x128D6 | 80 octets identifies
 * FUN_008208d6
 * Repere : Vérification locale avant requête MCU
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : verifier_mcu_apres_validation_ble.
 */

/* Entree 0x00820926 | offset 0x12926 | 74 octets identifies
 * FUN_00820926
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00820970 | offset 0x12970 | 74 octets identifies
 * FUN_00820970
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008209BA | offset 0x129BA | 80 octets identifies
 * FUN_008209ba
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00820A0A | offset 0x12A0A | 136 octets identifies
 * FUN_00820a0a
 * Repere : Dialogue puis transfert de fragment MCU
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : transferer_fragment_mcu.
 */

/* Entree 0x00820D70 | offset 0x12D70 | 274 octets identifies
 * FUN_00820d70
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00820E82 | offset 0x12E82 | 82 octets identifies
 * FUN_00820e82
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00820FAC | offset 0x12FAC | 74 octets identifies
 * FUN_00820fac
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00820FF6 | offset 0x12FF6 | 134 octets identifies
 * FUN_00820ff6
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00821030 | offset 0x13030 | 46 octets identifies
 * FUN_00821030
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082105E | offset 0x1305E | 98 octets identifies
 * FUN_0082105e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008210C0 | offset 0x130C0 | 138 octets identifies
 * FUN_008210c0
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082114A | offset 0x1314A | 38 octets identifies
 * FUN_0082114a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082130C | offset 0x1330C | 74 octets identifies
 * FUN_0082130c
 * Repere : Écriture brute des octets UART
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : transmettre_octets_uart.
 */

/* Entree 0x0082136C | offset 0x1336C | 48 octets identifies
 * FUN_0082136c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082139C | offset 0x1339C | 178 octets identifies
 * FUN_0082139c
 * Repere : Lecture de réponse UART avec échéance
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082144E | offset 0x1344E | 580 octets identifies
 * FUN_0082144e
 * Repere : Émission des requêtes DFU MCU
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082169C | offset 0x1369C | 598 octets identifies
 * FUN_0082169c
 * Repere : Interprétation des réponses DFU MCU
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00822064 | offset 0x14064 | 54 octets identifies
 * FUN_00822064
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082209A | offset 0x1409A | 34 octets identifies
 * FUN_0082209a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008220BC | offset 0x140BC | 44 octets identifies
 * FUN_008220bc
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008220D2 | offset 0x140D2 | 458 octets identifies
 * FUN_008220d2
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082229C | offset 0x1429C | 40 octets identifies
 * FUN_0082229c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008222C4 | offset 0x142C4 | 1302 octets identifies
 * FUN_008222c4
 * Repere : Transport XMODEM
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00822944 | offset 0x14944 | 28 octets identifies
 * FUN_00822944
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00822B38 | offset 0x14B38 | 58 octets identifies
 * FUN_00822b38
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00822B72 | offset 0x14B72 | 304 octets identifies
 * FUN_00822b72
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00822CA2 | offset 0x14CA2 | 224 octets identifies
 * FUN_00822ca2
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00822D82 | offset 0x14D82 | 166 octets identifies
 * FUN_00822d82
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00822E28 | offset 0x14E28 | 466 octets identifies
 * FUN_00822e28
 * Repere : Vérification des certificats et de la signature pour l’OTA BLE
 * Vérification pour la carte BLE.
 * Attend les résultats de vérification puis signale une réussite ou un échec.
 */

/* Entree 0x008231F2 | offset 0x151F2 | 156 octets identifies
 * FUN_008231f2
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082329A | offset 0x1529A | 34 octets identifies
 * FUN_0082329a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008232BC | offset 0x152BC | 182 octets identifies
 * FUN_008232bc
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00823372 | offset 0x15372 | 686 octets identifies
 * FUN_00823372
 * Repere : Validation de taille et répartition du contrôle DFU
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : trame_controle_dfu_valide.
 */

/* Entree 0x00823762 | offset 0x15762 | 18 octets identifies
 * FUN_00823762
 * Repere : Réception différée des données DFU
 * Réception DFU.
 * Transmet le tampon de données au récepteur fragmenté.
 */

/* Entree 0x00823774 | offset 0x15774 | 34 octets identifies
 * FUN_00823774
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : signaler_deconnexion_dfu.
 */

/* Entree 0x00823796 | offset 0x15796 | 18 octets identifies
 * FUN_00823796
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008237A8 | offset 0x157A8 | 44 octets identifies
 * FUN_008237a8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008237FC | offset 0x157FC | 146 octets identifies
 * FUN_008237fc
 * Repere : Reprise côté MCU
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : lire_progression_mcu.
 */

/* Entree 0x0082388E | offset 0x1588E | 264 octets identifies
 * FUN_0082388e
 * Repere : Fragment confirmé, CRC32 et état de reprise
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : traiter_fragment_mcu.
 */

/* Entree 0x00823996 | offset 0x15996 | 158 octets identifies
 * FUN_00823996
 * Repere : Étape de vérification MCU et essais
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : traiter_verification_mcu.
 */

/* Entree 0x00823A34 | offset 0x15A34 | 158 octets identifies
 * FUN_00823a34
 * Repere : Étape d’activation MCU et essais
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : traiter_activation_mcu.
 */

/* Entree 0x00823C8E | offset 0x15C8E | 150 octets identifies
 * FUN_00823c8e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00823D24 | offset 0x15D24 | 154 octets identifies
 * FUN_00823d24
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00823DBE | offset 0x15DBE | 194 octets identifies
 * FUN_00823dbe
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00823E80 | offset 0x15E80 | 36 octets identifies
 * FUN_00823e80
 * Repere : Installation des callbacks DFU MCU
 * Enregistrement des rappels.
 * Installe dans le contexte les rappels de reprise, transfert, vérification et activation.
 */

/* Entree 0x00823EA4 | offset 0x15EA4 | 14 octets identifies
 * FUN_00823ea4
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00823EB2 | offset 0x15EB2 | 92 octets identifies
 * FUN_00823eb2
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00823F0E | offset 0x15F0E | 34 octets identifies
 * FUN_00823f0e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00823F30 | offset 0x15F30 | 112 octets identifies
 * FUN_00823f30
 * Repere : Nettoyage différé du DFU
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : terminer_session_dfu.
 */
