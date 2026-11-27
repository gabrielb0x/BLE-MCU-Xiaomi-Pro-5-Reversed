/* Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015
 * AppPatch | 0x0082BEE4 à 0x0082E224
 * Relevé de décompilation C en ordre d'adresse.
 * Les références externes et les types reconstruits demandent
 * les images et les observations de l'analyse pour interprétation.
 * Voir README.md, index-routines.tsv et ../pseudo-source-ble.c.
 */

#include <stdbool.h>
#include <stdint.h>

/* Entree 0x0082BEE4 | offset 0x1DEE4 | 524 octets identifies
 * FUN_0082bee4
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 13 tests, 4 repères de boucle, 24 appels directs, 3 retours.
 */

/* Entree 0x0082C118 | offset 0x1E118 | 368 octets identifies
 * FUN_0082c118
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 8 tests, 4 repères de boucle, 21 appels directs, 3 retours.
 */

/* Entree 0x0082C2AC | offset 0x1E2AC | 534 octets identifies
 * FUN_0082c2ac
 * Repere : Aiguillage GATT et contrôle de session OTA
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : traiter_evenement_gatt.
 */

/* Entree 0x0082C4E0 | offset 0x1E4E0 | 6 octets identifies
 * FUN_0082c4e0
 * Repere : Lecture de la classe de session
 * Classe de session.
 * Lit le champ de classe de session utilisé par le dispatcher GATT.
 */

/* Entree 0x0082C4EC | offset 0x1E4EC | 46 octets identifies
 * FUN_0082c4ec
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C520 | offset 0x1E520 | 10 octets identifies
 * FUN_0082c520
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C530 | offset 0x1E530 | 64 octets identifies
 * FUN_0082c530
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C570 | offset 0x1E570 | 4 octets identifies
 * thunk_FUN_00825c4c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C574 | offset 0x1E574 | 4 octets identifies
 * thunk_FUN_00825c16
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C578 | offset 0x1E578 | 4 octets identifies
 * thunk_FUN_00824d06
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C57C | offset 0x1E57C | 30 octets identifies
 * FUN_0082c57c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C59C | offset 0x1E59C | 32 octets identifies
 * FUN_0082c59c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C5BC | offset 0x1E5BC | 32 octets identifies
 * FUN_0082c5bc
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C5DC | offset 0x1E5DC | 32 octets identifies
 * FUN_0082c5dc
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C5FC | offset 0x1E5FC | 26 octets identifies
 * FUN_0082c5fc
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C61C | offset 0x1E61C | 4 octets identifies
 * thunk_FUN_0082ed60
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C620 | offset 0x1E620 | 20 octets identifies
 * FUN_0082c620
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C634 | offset 0x1E634 | 38 octets identifies
 * FUN_0082c634
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C660 | offset 0x1E660 | 4 octets identifies
 * thunk_FUN_0082f0b8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C664 | offset 0x1E664 | 54 octets identifies
 * FUN_0082c664
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C670 | offset 0x1E670 | 62 octets identifies
 * FUN_0082c670
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C67C | offset 0x1E67C | 12 octets identifies
 * FUN_0082c67c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C688 | offset 0x1E688 | 64 octets identifies
 * FUN_0082c688
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C6D4 | offset 0x1E6D4 | 80 octets identifies
 * FUN_0082c6d4
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C730 | offset 0x1E730 | 64 octets identifies
 * FUN_0082c730
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C774 | offset 0x1E774 | 130 octets identifies
 * FUN_0082c774
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C828 | offset 0x1E828 | 280 octets identifies
 * FUN_0082c828
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082C994 | offset 0x1E994 | 100 octets identifies
 * FUN_0082c994
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082CA08 | offset 0x1EA08 | 10 octets identifies
 * FUN_0082ca08
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082CA18 | offset 0x1EA18 | 6 octets identifies
 * FUN_0082ca18
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082CA24 | offset 0x1EA24 | 80 octets identifies
 * FUN_0082ca24
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082CA88 | offset 0x1EA88 | 510 octets identifies
 * FUN_0082ca88
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082CCB8 | offset 0x1ECB8 | 184 octets identifies
 * FUN_0082ccb8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082CD7C | offset 0x1ED7C | 204 octets identifies
 * FUN_0082cd7c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082CE54 | offset 0x1EE54 | 48 octets identifies
 * FUN_0082ce54
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082CE94 | offset 0x1EE94 | 14 octets identifies
 * FUN_0082ce94
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082CEA8 | offset 0x1EEA8 | 38 octets identifies
 * FUN_0082cea8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082CED4 | offset 0x1EED4 | 450 octets identifies
 * FUN_0082ced4
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082D0B4 | offset 0x1F0B4 | 556 octets identifies
 * FUN_0082d0b4
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082D2FC | offset 0x1F2FC | 260 octets identifies
 * FUN_0082d2fc
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082D458 | offset 0x1F458 | 72 octets identifies
 * FUN_0082d458
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082D4A8 | offset 0x1F4A8 | 20 octets identifies
 * FUN_0082d4a8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082D4C0 | offset 0x1F4C0 | 562 octets identifies
 * FUN_0082d4c0
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082D738 | offset 0x1F738 | 1004 octets identifies
 * FUN_0082d738
 * Repere : Analyse d’un bloc d’authentification de mise à jour locale
 * Métadonnées de mise à jour BLE.
 * Construit la représentation du paquet requis par la vérification de l'image radio.
 */

/* Entree 0x0082DB90 | offset 0x1FB90 | 42 octets identifies
 * FUN_0082db90
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082DBCC | offset 0x1FBCC | 58 octets identifies
 * FUN_0082dbcc
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082DBFC | offset 0x1FBFC | 220 octets identifies
 * FUN_0082dbfc
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082DC2C | offset 0x1FC2C | 4 octets identifies
 * thunk_EXT_FUN_00025e76
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082DC30 | offset 0x1FC30 | 100 octets identifies
 * FUN_0082dc30
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082DCD0 | offset 0x1FCD0 | 330 octets identifies
 * FUN_0082dcd0
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082DE70 | offset 0x1FE70 | 246 octets identifies
 * FUN_0082de70
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082DF80 | offset 0x1FF80 | 286 octets identifies
 * FUN_0082df80
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082E0C0 | offset 0x200C0 | 320 octets identifies
 * FUN_0082e0c0
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082E224 | offset 0x20224 | 16 octets identifies
 * FUN_0082e224
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */
