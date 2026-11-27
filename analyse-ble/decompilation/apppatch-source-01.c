/* Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015
 * AppPatch | 0x0080E400 à 0x0080FB3A
 * Relevé de décompilation C en ordre d'adresse.
 * Les références externes et les types reconstruits demandent
 * les images et les observations de l'analyse pour interprétation.
 * Voir README.md, index-routines.tsv et ../pseudo-source-ble.c.
 */

#include <stdbool.h>
#include <stdint.h>

/* Entree 0x0080E400 | offset 0x00400 | 4 octets identifies
 * _app_entry
 * Repere : Entrée AppPatch (stub Thumb)
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : demarrer_application_ble.
 */

/* Entree 0x0080E410 | offset 0x00410 | 2292 octets identifies
 * FUN_0080e410
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 96 tests, 19 repères de boucle, 25 appels directs, 9 retours.
 */

/* Entree 0x0080E4A0 | offset 0x004A0 | 40 octets identifies
 * FUN_0080e4a0
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 5 appels directs, 1 retours.
 */

/* Entree 0x0080E4C8 | offset 0x004C8 | 20 octets identifies
 * FUN_0080e4c8
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 6 appels directs, 0 retours.
 */

/* Entree 0x0080E4DC | offset 0x004DC | 62 octets identifies
 * FUN_0080e4dc
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 2 appels directs, 0 retours.
 */

/* Entree 0x0080E51A | offset 0x0051A | 92 octets identifies
 * FUN_0080e51a
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 2 repères de boucle, 6 appels directs, 1 retours.
 */

/* Entree 0x0080E576 | offset 0x00576 | 132 octets identifies
 * FUN_0080e576
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 2 tests, 0 repères de boucle, 5 appels directs, 0 retours.
 */

/* Entree 0x0080E5D4 | offset 0x005D4 | 102 octets identifies
 * FUN_0080e5d4
 * Contexte de lecture : Initialisation applicative reconnue.
 */
void FUN_0080e5d4(void)
{
  uint32_t uVar1;

  disableIRQinterrupts();
  FUN_0080e576();
  FUN_0080e4dc();
  FUN_0080e51a();
  FUN_0080fd28(0);
  FUN_0080e92c(0x16);
  FUN_0080e92c(0x17);
  func_0x00059df4(0x1f,&DAT_0080e734);
  func_0x00007e6a(0x21400000,"Fri Mar 20 17:12:50 2020");
  uVar1 = func_0x00007e6a(0x21400000,"1.2.1.248");
  func_0x00007a5e(DAT_0080e72c + -2,DAT_0080e730 + 0x7c,2,uVar1);
  FUN_0080e942();
  if ((code *)*DAT_0080e760 != (code *)0x0) {
    (*(code *)*DAT_0080e760)();
  }
  FUN_0080fe78();
  return;
}

/* Entree 0x0080E63A | offset 0x0063A | 162 octets identifies
 * _app_startup
 * Repere : Initialisation AppPatch
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : demarrer_application_ble.
 */

/* Entree 0x0080E774 | offset 0x00774 | 48 octets identifies
 * FUN_0080e774
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 2 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080E7F8 | offset 0x007F8 | 82 octets identifies
 * FUN_0080e7f8
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 98 tests, 19 repères de boucle, 31 appels directs, 9 retours.
 */

/* Entree 0x0080E868 | offset 0x00868 | 12 octets identifies
 * FUN_0080e868
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 1 appels directs, 1 retours.
 */

/* Entree 0x0080E874 | offset 0x00874 | 10 octets identifies
 * FUN_0080e874
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 0 retours.
 */

/* Entree 0x0080E87E | offset 0x0087E | 48 octets identifies
 * FUN_0080e87e
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 0 repères de boucle, 1 appels directs, 1 retours.
 */

/* Entree 0x0080E8AE | offset 0x008AE | 14 octets identifies
 * FUN_0080e8ae
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 0 retours.
 */

/* Entree 0x0080E8BC | offset 0x008BC | 16 octets identifies
 * FUN_0080e8bc
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 0 retours.
 */

/* Entree 0x0080E8EA | offset 0x008EA | 4 octets identifies
 * thunk_EXT_FUN_00025e76
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 0 retours.
 */

/* Entree 0x0080E910 | offset 0x00910 | 20 octets identifies
 * FUN_0080e910
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 1 appels directs, 1 retours.
 */

/* Entree 0x0080E92C | offset 0x0092C | 22 octets identifies
 * FUN_0080e92c
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080E942 | offset 0x00942 | 184 octets identifies
 * FUN_0080e942
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 3 tests, 1 repères de boucle, 6 appels directs, 1 retours.
 */

/* Entree 0x0080EA64 | offset 0x00A64 | 194 octets identifies
 * FUN_0080ea64
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 3 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080EB26 | offset 0x00B26 | 48 octets identifies
 * FUN_0080eb26
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 3 tests, 0 repères de boucle, 1 appels directs, 2 retours.
 */

/* Entree 0x0080EB56 | offset 0x00B56 | 46 octets identifies
 * FUN_0080eb56
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080EB84 | offset 0x00B84 | 2 octets identifies
 * thunk_FUN_0080eb8c
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 1 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080EB8C | offset 0x00B8C | 14 octets identifies
 * FUN_0080eb8c
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 1 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080EBA4 | offset 0x00BA4 | 86 octets identifies
 * FUN_0080eba4
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 4 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080EBFA | offset 0x00BFA | 28 octets identifies
 * FUN_0080ebfa
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 3 tests, 0 repères de boucle, 0 appels directs, 3 retours.
 */

/* Entree 0x0080EC9C | offset 0x00C9C | 190 octets identifies
 * FUN_0080ec9c
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 7 tests, 0 repères de boucle, 0 appels directs, 3 retours.
 */

/* Entree 0x0080ED5A | offset 0x00D5A | 26 octets identifies
 * FUN_0080ed5a
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080ED74 | offset 0x00D74 | 18 octets identifies
 * FUN_0080ed74
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080ED86 | offset 0x00D86 | 6 octets identifies
 * FUN_0080ed86
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080ED8C | offset 0x00D8C | 18 octets identifies
 * FUN_0080ed8c
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080ED9E | offset 0x00D9E | 42 octets identifies
 * FUN_0080ed9e
 * Contexte de lecture : Calcul ou mouvement local, sans cible externe identifiée.
 */
int FUN_0080ed9e(uint32_t argument_1)
{
  if (0x1e < argument_1) {
    if (argument_1 - 0x20 < 4) {
      argument_1 = argument_1 - 4;
    }
    else {
      if (((argument_1 != 0x24) && (argument_1 != 0x25)) && (argument_1 != 0x26)) {
        return 0xff;
      }
      argument_1 = argument_1 - 0xb;
    }
  }
  return 1 << (argument_1 & 0xff);
}

/* Entree 0x0080EE14 | offset 0x00E14 | 290 octets identifies
 * FUN_0080ee14
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 8 tests, 0 repères de boucle, 0 appels directs, 3 retours.
 */

/* Entree 0x0080F178 | offset 0x01178 | 520 octets identifies
 * FUN_0080f178
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 8 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080F380 | offset 0x01380 | 68 octets identifies
 * FUN_0080f380
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080F3EA | offset 0x013EA | 134 octets identifies
 * FUN_0080f3ea
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 11 tests, 0 repères de boucle, 0 appels directs, 2 retours.
 */

/* Entree 0x0080F4B4 | offset 0x014B4 | 34 octets identifies
 * FUN_0080f4b4
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 2 tests, 0 repères de boucle, 1 appels directs, 2 retours.
 */

/* Entree 0x0080F4D6 | offset 0x014D6 | 388 octets identifies
 * FUN_0080f4d6
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 6 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080F65A | offset 0x0165A | 38 octets identifies
 * FUN_0080f65a
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080F680 | offset 0x01680 | 20 octets identifies
 * FUN_0080f680
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080F694 | offset 0x01694 | 66 octets identifies
 * FUN_0080f694
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 7 tests, 0 repères de boucle, 0 appels directs, 7 retours.
 */

/* Entree 0x0080F6D6 | offset 0x016D6 | 88 octets identifies
 * FUN_0080f6d6
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 5 tests, 3 repères de boucle, 2 appels directs, 4 retours.
 */

/* Entree 0x0080F72E | offset 0x0172E | 132 octets identifies
 * FUN_0080f72e
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 7 tests, 5 repères de boucle, 2 appels directs, 5 retours.
 */

/* Entree 0x0080F87A | offset 0x0187A | 20 octets identifies
 * FUN_0080f87a
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080F88E | offset 0x0188E | 92 octets identifies
 * FUN_0080f88e
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 12 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080F914 | offset 0x01914 | 206 octets identifies
 * FUN_0080f914
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 2 repères de boucle, 2 appels directs, 1 retours.
 */

/* Entree 0x0080F9E2 | offset 0x019E2 | 94 octets identifies
 * FUN_0080f9e2
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080FA4C | offset 0x01A4C | 16 octets identifies
 * FUN_0080fa4c
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080FA5C | offset 0x01A5C | 22 octets identifies
 * FUN_0080fa5c
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 0 repères de boucle, 0 appels directs, 2 retours.
 */

/* Entree 0x0080FA72 | offset 0x01A72 | 94 octets identifies
 * FUN_0080fa72
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 2 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080FAFA | offset 0x01AFA | 22 octets identifies
 * FUN_0080fafa
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0080FB10 | offset 0x01B10 | 42 octets identifies
 * FUN_0080fb10
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 0 repères de boucle, 1 appels directs, 1 retours.
 */

/* Entree 0x0080FB3A | offset 0x01B3A | 40 octets identifies
 * FUN_0080fb3a
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 0 repères de boucle, 2 appels directs, 0 retours.
 */
