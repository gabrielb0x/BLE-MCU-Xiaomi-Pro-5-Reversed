/* Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015
 * AppPatch | 0x00831524 à 0x00833F1C
 * Relevé de décompilation C en ordre d'adresse.
 * Les références externes et les types reconstruits demandent
 * les images et les observations de l'analyse pour interprétation.
 * Voir README.md, index-routines.tsv et ../pseudo-source-ble.c.
 */

#include <stdbool.h>
#include <stdint.h>

/* Entree 0x00831524 | offset 0x23524 | 140 octets identifies
 * FUN_00831524
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008315B8 | offset 0x235B8 | 136 octets identifies
 * FUN_008315b8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00831648 | offset 0x23648 | 498 octets identifies
 * FUN_00831648
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 22 tests, 2 repères de boucle, 9 appels directs, 10 retours.
 */

/* Entree 0x00831878 | offset 0x23878 | 58 octets identifies
 * FUN_00831878
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 0 repères de boucle, 4 appels directs, 2 retours.
 */

/* Entree 0x008318C4 | offset 0x238C4 | 58 octets identifies
 * FUN_008318c4
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 0 repères de boucle, 4 appels directs, 2 retours.
 */

/* Entree 0x00831910 | offset 0x23910 | 8 octets identifies
 * FUN_00831910
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x0083191C | offset 0x2391C | 1490 octets identifies
 * FUN_0083191c
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 70 tests, 0 repères de boucle, 49 appels directs, 2 retours.
 */

/* Entree 0x00831FD0 | offset 0x23FD0 | 58 octets identifies
 * FUN_00831fd0
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : crc32_fragment.
 */

/* Entree 0x00832010 | offset 0x24010 | 298 octets identifies
 * FUN_00832010
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 8 tests, 0 repères de boucle, 17 appels directs, 5 retours.
 */

/* Entree 0x00832168 | offset 0x24168 | 64 octets identifies
 * FUN_00832168
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 0 repères de boucle, 5 appels directs, 1 retours.
 */

/* Entree 0x008321B0 | offset 0x241B0 | 134 octets identifies
 * FUN_008321b0
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 4 tests, 2 repères de boucle, 11 appels directs, 1 retours.
 */

/* Entree 0x00832258 | offset 0x24258 | 296 octets identifies
 * FUN_00832258
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 8 tests, 0 repères de boucle, 18 appels directs, 3 retours.
 */

/* Entree 0x008323E0 | offset 0x243E0 | 3282 octets identifies
 * FUN_008323e0
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 2 tests, 0 repères de boucle, 1 appels directs, 2 retours.
 */

/* Entree 0x00833278 | offset 0x25278 | 70 octets identifies
 * FUN_00833278
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
int FUN_00833278(uint32_t argument_1,uint32_t argument_2)
{
  int iVar1;

  if (*(short *)(DAT_008332c0 + 2) == -1) {
    return 0xd;
  }
  iVar1 = FUN_0081eb6a(*(short *)(DAT_008332c0 + 2),*(uint16_t *)(DAT_008332c0 + 4),
                       *(uint16_t *)(DAT_008332c0 + 0x16),0,argument_1,argument_2,1);
  if (iVar1 == 0) {
    return 0;
  }
  FUN_0081e0b4(DAT_008332c4,iVar1);
  return iVar1;
}

/* Entree 0x008332C8 | offset 0x252C8 | 78 octets identifies
 * FUN_008332c8
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint32_t FUN_008332c8(uint8_t *argument_1,int argument_2,uint32_t argument_3,uint32_t *argument_4)
{
  uint8_t *pbVar1;
  uint8_t bVar2;
  uint32_t uVar3;

  if ((argument_1 == (uint8_t *)0x0) || (argument_4 == (uint32_t *)0x0)) {
    return 0xffffffff;
  }
  bVar2 = *argument_1;
  while (bVar2 != argument_3) {
    if (argument_2 < 3) {
      return 0xfffffffe;
    }
    pbVar1 = argument_1 + 1;
    argument_1 = argument_1 + (uint8_t)(*pbVar1 + 2);
    argument_2 = argument_2 - (uint32_t)(uint8_t)(*pbVar1 + 2);
    bVar2 = *argument_1;
  }
  if (argument_2 < 3) {
    return 0xfffffffe;
  }
  if ((int)(argument_1[1] + 1) < argument_2) {
    *argument_4 = argument_1;
    uVar3 = 0;
  }
  else {
    uVar3 = 0xfffffffd;
  }
  return uVar3;
}

/* Entree 0x00833318 | offset 0x25318 | 68 octets identifies
 * FUN_00833318
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
bool FUN_00833318(uint32_t argument_1,uint32_t argument_2,int argument_3,uint32_t argument_4)
{
  int iVar1;
  int iVar2;

  iVar2 = (int)(char)((*(short *)(argument_3 + 2) + 0x1f) / 0x20);
  iVar1 = FUN_00833abc(argument_1,iVar2,0x20,argument_4,argument_4);
  if ((iVar1 == 0) && (iVar1 = FUN_00833a64(argument_3 + 0x24,argument_1,iVar2), iVar1 == 1)) {
    iVar1 = FUN_0082a92a(argument_2,argument_1,argument_3);
    return iVar1 != 0;
  }
  return false;
}

/* Entree 0x0083335C | offset 0x2535C | 116 octets identifies
 * FUN_0083335c
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint32_t FUN_0083335c(int argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  int *piVar1;
  short sVar2;
  int iVar3;
  int extraout_r2;
  uint32_t *puVar4;
  int iVar5;

  piVar1 = DAT_008333d0;
  sVar2 = FUN_0083414a(argument_2,argument_3,argument_3,argument_4,argument_4);
  if (*piVar1 != 0) {
    puVar4 = (uint32_t *)(extraout_r2 * 4 + argument_1 + -4);
    iVar5 = 0x40;
    do {
      iVar3 = (*(code *)*piVar1)(argument_1,(short)extraout_r2 * 4);
      if (iVar3 == 0) {
        return 0;
      }
      *puVar4 = *puVar4 & 0xffffffffU >> ((int)(short)((short)extraout_r2 * 0x20 - sVar2) & 0xffU);
      iVar3 = FUN_00833abc(argument_1,argument_3);
      if ((iVar3 == 0) && (iVar3 = FUN_00833a64(argument_2,argument_1,argument_3), iVar3 == 1)) {
        return 1;
      }
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  return 0;
}

/* Entree 0x008333D4 | offset 0x253D4 | 70 octets identifies
 * FUN_008333d4
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint32_t FUN_008333d4(uint32_t argument_1,uint32_t argument_2,int argument_3)
{
  int iVar1;
  int iVar2;

  iVar2 = 0x40;
  while( true ) {
    iVar1 = FUN_0083335c(argument_2,argument_3 + 0x24,(int)(char)((*(short *)(argument_3 + 2) + 0x1f) / 0x20)
                        );
    if (iVar1 == 0) {
      return 0;
    }
    iVar1 = FUN_0082a92a(argument_1,argument_2,argument_3);
    if (iVar1 != 0) break;
    iVar2 = iVar2 + -1;
    if (iVar2 == 0) {
      return 0;
    }
  }
  return 1;
}

/* Entree 0x0083341C | offset 0x2541C | 4 octets identifies
 * FUN_0083341c
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint32_t FUN_0083341c(void)
{
  return DAT_00833420;
}

/* Entree 0x00833430 | offset 0x25430 | 158 octets identifies
 * FUN_00833430
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
bool FUN_00833430(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,char *argument_4)
{
  char cVar1;
  int iVar2;
  int iVar3;
  uint8_t *puVar4;
  int iVar5;
  uint8_t *local_a8 [2];
  uint8_t auStack_a0 [32];
  uint8_t auStack_80 [32];
  uint8_t auStack_60 [64];

  iVar5 = (int)argument_4[1];
  cVar1 = *argument_4;
  local_a8[0] = auStack_a0;
  local_a8[1] = auStack_80;
  appel_protege_abstrait();
  appel_protege_abstrait();
  iVar2 = appel_protege_abstrait();
  puVar4 = (uint8_t *)0x0;
  if (*DAT_008334d0 != 0) {
    puVar4 = local_a8[iVar2];
    iVar3 = FUN_0083335c(puVar4,argument_4 + 4,(int)cVar1);
    if (iVar3 == 0) {
      return false;
    }
  }
  FUN_0082a97e(auStack_60,auStack_60,local_a8[iVar2 == 0],puVar4,
               (int)(short)(*(short *)(argument_4 + 2) + 1),argument_4);
  appel_protege_abstrait();
  iVar2 = FUN_00833abc(auStack_60,(int)(char)(*argument_4 << 1));
  return iVar2 == 0;
}

/* Entree 0x008334D4 | offset 0x254D4 | 86 octets identifies
 * FUN_008334d4
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint32_t
FUN_008334d4(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4,int argument_5
            )
{
  int iVar1;
  int iVar2;
  uint8_t auStack_48 [36];

  iVar2 = 0x40;
  while( true ) {
    iVar1 = FUN_0083335c(auStack_48,argument_5 + 0x24,
                         (int)(char)((*(short *)(argument_5 + 2) + 0x1f) / 0x20));
    if (iVar1 == 0) {
      return 0;
    }
    iVar1 = FUN_0083352c(argument_1,argument_2,argument_3,auStack_48,argument_4,argument_5);
    if (iVar1 != 0) break;
    iVar2 = iVar2 + -1;
    if (iVar2 == 0) {
      return 0;
    }
  }
  return 1;
}

/* Entree 0x0083352C | offset 0x2552C | 362 octets identifies
 * FUN_0083352c
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
/* WARNING: Type propagation algorithm not settling */

uint32_t
FUN_0083352c(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4,int argument_5
            ,char *argument_6)
{
  short sVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  uint32_t ******ppppppuVar5;
  int iVar6;
  uint32_t ******local_70 [10];
  uint32_t auStack_48 [9];

  ppppppuVar5 = local_70 + 2;
  iVar6 = (int)*argument_6;
  local_70[0] = ppppppuVar5;
  local_70[1] = (uint32_t ******)auStack_48;
  iVar2 = FUN_00833abc(argument_4,iVar6);
  if (iVar2 == 0) {
    sVar1 = *(short *)(argument_6 + 2);
    pcVar4 = argument_6 + 0x24;
    iVar3 = (int)(char)((sVar1 + 0x1f) / 0x20);
    iVar2 = FUN_00833a64(pcVar4,argument_4,iVar3);
    if (iVar2 == 1) {
      iVar2 = appel_protege_abstrait();
      FUN_0082a97e(argument_5,argument_6 + 0x44,local_70[iVar2 == 0],0,(int)(short)(sVar1 + 1),argument_6);
      iVar2 = FUN_00833abc(argument_5,iVar6);
      if (iVar2 == 0) {
        if (*DAT_00833698 == 0) {
          FUN_00833a4e(ppppppuVar5,iVar3);
          local_70[2] = (uint32_t ******)0x1;
        }
        else {
          iVar2 = FUN_0083335c(ppppppuVar5,pcVar4,iVar3);
          if (iVar2 == 0) {
            return 0;
          }
        }
        FUN_00833c0a(argument_4,argument_4,local_70 + 2,pcVar4,iVar3);
        FUN_00833b08(argument_4,argument_4,pcVar4,iVar3);
        FUN_00833c0a(argument_4,argument_4,local_70 + 2,pcVar4,iVar3);
        appel_protege_abstrait();
        auStack_48[iVar3 + -1] = 0;
        FUN_008341a0(auStack_48,argument_5,iVar6);
        FUN_00833c0a(auStack_48,local_70 + 2,auStack_48,pcVar4,iVar3);
        appel_protege_abstrait();
        FUN_00833ada(auStack_48,local_70 + 2,auStack_48,pcVar4,iVar3);
        FUN_00833c0a(auStack_48,auStack_48,argument_4,pcVar4,iVar3);
        iVar2 = FUN_0083414a(auStack_48,iVar3);
        if (iVar2 <= argument_6[1] * 8) {
          appel_protege_abstrait();
          return 1;
        }
      }
    }
  }
  return 0;
}

/* Entree 0x00833726 | offset 0x25726 | 734 octets identifies
 * FUN_00833726
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
bool FUN_00833726(int argument_1,uint32_t argument_2,uint32_t argument_3,int argument_4,char *argument_5)
{
  char cVar1;
  short sVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  uint32_t uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint8_t *puVar11;
  char *pcVar12;
  uint32_t local_1d0;
  int local_1b8;
  char *local_1b4;
  int local_1b0;
  uint8_t *local_1ac;
  uint32_t auStack_1a8 [8];
  uint8_t auStack_188 [32];
  uint32_t local_168 [8];
  uint32_t auStack_148 [8];
  uint8_t auStack_128 [32];
  uint8_t auStack_108 [32];
  uint8_t auStack_e8 [32];
  uint8_t auStack_c8 [32];
  uint32_t auStack_a8 [8];
  uint32_t auStack_88 [8];
  uint8_t auStack_68 [68];

  iVar8 = (int)*argument_5;
  iVar10 = (int)(char)((*(short *)(argument_5 + 2) + 0x1f) / 0x20);
  iVar9 = iVar10 + -1;
  auStack_148[iVar9] = 0;
  cVar1 = argument_5[1];
  auStack_a8[iVar9] = 0;
  auStack_88[iVar9] = 0;
  appel_protege_abstrait();
  appel_protege_abstrait();
  iVar4 = FUN_00833abc(auStack_a8,iVar8);
  if (iVar4 == 0) {
    iVar4 = FUN_00833abc(auStack_88,iVar8);
    if (iVar4 == 0) {
      pcVar6 = argument_5 + 0x24;
      iVar5 = FUN_00833a94(pcVar6,auStack_a8,iVar10);
      if ((iVar5 == 1) && (iVar5 = FUN_00833a94(pcVar6,auStack_88,iVar10), iVar5 == 1)) {
        FUN_00833b08(local_168,auStack_88,pcVar6,iVar10);
        auStack_1a8[iVar9] = 0;
        appel_protege_abstrait();
        FUN_00833c0a(auStack_1a8,auStack_1a8,local_168,pcVar6,iVar10);
        FUN_00833c0a(auStack_188,auStack_a8,local_168,pcVar6,iVar10);
        FUN_008341a0(auStack_68,argument_1,iVar8);
        puVar11 = auStack_68 + iVar8 * 4;
        pcVar12 = argument_5 + 0x44;
        FUN_008341a0(puVar11,argument_1 + iVar8 * 4,iVar8);
        FUN_008341a0(auStack_108,pcVar12,iVar8);
        FUN_008341a0(auStack_e8,pcVar12 + iVar8 * 4,iVar8);
        FUN_00833f1c(local_168,auStack_68,auStack_108);
        FUN_0082ab1c(auStack_108,auStack_e8,auStack_68,puVar11,argument_5);
        FUN_00833b08(local_168,local_168,argument_5 + 4,iVar8);
        FUN_0082b25c(auStack_68,puVar11,local_168,argument_5);
        local_1b8 = iVar4;
        local_1b4 = pcVar12;
        local_1b0 = argument_1;
        local_1ac = auStack_68;
        iVar4 = FUN_0083414a(auStack_1a8,iVar10);
        iVar9 = FUN_0083414a(auStack_188,iVar10);
        if (iVar4 < iVar9) {
          iVar4 = iVar9;
        }
        iVar5 = (int)(short)((short)iVar4 + -1);
        iVar9 = FUN_00834206(auStack_1a8,iVar5);
        iVar5 = FUN_00834206(auStack_188,iVar5);
        if (iVar5 == 0) {
          uVar7 = 0;
        }
        else {
          uVar7 = 2;
        }
        iVar9 = (&local_1b8)[iVar9 != 0 | uVar7];
        FUN_008341a0(auStack_148,iVar9,iVar8);
        FUN_008341a0(auStack_128,iVar9 + iVar8 * 4,iVar8);
        FUN_00833a4e(local_168,iVar8);
        local_168[0] = 1;
        for (sVar2 = (short)iVar4 + -2; iVar4 = (int)sVar2, -1 < iVar4; sVar2 = sVar2 + -1) {
          (**(code **)(argument_5 + 0xa4))(auStack_148,auStack_128,local_168,argument_5);
          iVar9 = FUN_00834206(auStack_1a8,iVar4);
          iVar4 = FUN_00834206(auStack_188,iVar4);
          if (iVar4 == 0) {
            uVar7 = 0;
          }
          else {
            uVar7 = 2;
          }
          iVar4 = (&local_1b8)[uVar7 | iVar9 != 0];
          if (iVar4 != 0) {
            FUN_008341a0(auStack_108,iVar4,iVar8);
            FUN_008341a0(auStack_e8,iVar4 + iVar8 * 4,iVar8);
            FUN_0082b25c(auStack_108,auStack_e8,local_168,argument_5);
            FUN_00833f1c(auStack_c8,auStack_148,auStack_108,argument_5 + 4);
            FUN_0082ab1c(auStack_108,auStack_e8,auStack_148,auStack_128,argument_5);
            FUN_00833d52(local_168,local_168,auStack_c8,argument_5);
          }
        }
        FUN_00833b08(local_168,local_168,argument_5 + 4,iVar8);
        FUN_0082b25c(auStack_148,auStack_128,local_168,argument_5);
        iVar4 = FUN_00833a94(pcVar6,auStack_148,iVar10);
        local_1d0 = 0;
        if (iVar4 != 1) {
          FUN_008341b8(auStack_148,auStack_148,pcVar6);
        }
        while( true ) {
          cVar1 = (char)iVar8 + -1;
          iVar8 = (int)cVar1;
          if (iVar8 < 0) break;
          local_1d0 = local_1d0 | auStack_148[(short)cVar1] ^ auStack_a8[(short)cVar1];
        }
        bVar3 = local_1d0 == 0;
      }
      else {
        bVar3 = false;
      }
    }
    else {
      bVar3 = false;
    }
  }
  else {
    bVar3 = false;
  }
  return bVar3;
}

/* Entree 0x00833A04 | offset 0x25A04 | 74 octets identifies
 * FUN_00833a04
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint64_t FUN_00833a04(int *argument_1,uint32_t *argument_2,uint32_t *argument_3)
{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  bool bVar5;
  bool bVar6;

  uVar1 = *argument_2;
  uVar3 = *argument_3;
  *argument_1 = uVar1 + uVar3;
  uVar2 = argument_2[1];
  uVar4 = argument_3[1];
  bVar5 = CARRY4(uVar2,uVar4) || CARRY4(uVar2 + uVar4,(uint32_t)CARRY4(uVar1,uVar3));
  argument_1[1] = uVar2 + uVar4 + (uint32_t)CARRY4(uVar1,uVar3);
  uVar1 = argument_2[2];
  uVar2 = argument_3[2];
  bVar6 = CARRY4(uVar1,uVar2) || CARRY4(uVar1 + uVar2,(uint32_t)bVar5);
  argument_1[2] = uVar1 + uVar2 + (uint32_t)bVar5;
  uVar1 = argument_2[3];
  uVar2 = argument_3[3];
  bVar5 = CARRY4(uVar1,uVar2) || CARRY4(uVar1 + uVar2,(uint32_t)bVar6);
  argument_1[3] = uVar1 + uVar2 + (uint32_t)bVar6;
  uVar1 = argument_2[4];
  uVar2 = argument_3[4];
  bVar6 = CARRY4(uVar1,uVar2) || CARRY4(uVar1 + uVar2,(uint32_t)bVar5);
  argument_1[4] = uVar1 + uVar2 + (uint32_t)bVar5;
  uVar1 = argument_2[5];
  uVar2 = argument_3[5];
  bVar5 = CARRY4(uVar1,uVar2) || CARRY4(uVar1 + uVar2,(uint32_t)bVar6);
  argument_1[5] = uVar1 + uVar2 + (uint32_t)bVar6;
  uVar1 = argument_2[6];
  uVar2 = argument_3[6];
  bVar6 = CARRY4(uVar1,uVar2) || CARRY4(uVar1 + uVar2,(uint32_t)bVar5);
  argument_1[6] = uVar1 + uVar2 + (uint32_t)bVar5;
  uVar1 = argument_2[7];
  uVar2 = argument_3[7];
  argument_1[7] = uVar1 + uVar2 + (uint32_t)bVar6;
  return CONCAT44(argument_2 + 8,(uint32_t)(CARRY4(uVar1,uVar2) || CARRY4(uVar1 + uVar2,(uint32_t)bVar6)));
}

/* Entree 0x00833A4E | offset 0x25A4E | 22 octets identifies
 * FUN_00833a4e
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
void FUN_00833a4e(int argument_1,int argument_2)
{
  int iVar1;

  for (iVar1 = 0; (char)iVar1 < argument_2; iVar1 = iVar1 + 1) {
    *(uint32_t *)(argument_1 + iVar1 * 4) = 0;
  }
  return;
}

/* Entree 0x00833A64 | offset 0x25A64 | 48 octets identifies
 * FUN_00833a64
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
int FUN_00833a64(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3)
{
  int iVar1;
  int iVar2;
  uint8_t auStack_30 [36];

  iVar1 = FUN_008341b8(auStack_30,argument_1,argument_2);
  iVar2 = FUN_00833abc(auStack_30,argument_3);
  if (iVar2 == 0) {
    iVar1 = (uint32_t)(iVar1 != 0) * -2 + 1;
  }
  else {
    iVar1 = (uint32_t)(iVar1 != 0) * -2;
  }
  return iVar1;
}

/* Entree 0x00833A94 | offset 0x25A94 | 40 octets identifies
 * FUN_00833a94
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint32_t FUN_00833a94(int argument_1,int argument_2,int argument_3)
{
  char cVar1;
  int iVar2;
  uint32_t uVar3;
  uint32_t uVar4;

  while( true ) {
    cVar1 = (char)argument_3 + -1;
    argument_3 = (int)cVar1;
    if (argument_3 < 0) {
      return 0;
    }
    iVar2 = (int)(short)cVar1;
    uVar4 = *(uint32_t *)(argument_1 + iVar2 * 4);
    uVar3 = *(uint32_t *)(argument_2 + iVar2 * 4);
    if (uVar3 < uVar4) break;
    if (uVar4 < uVar3) {
      return 0xffffffff;
    }
  }
  return 1;
}

/* Entree 0x00833ABC | offset 0x25ABC | 30 octets identifies
 * FUN_00833abc
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
bool FUN_00833abc(int argument_1,int argument_2)
{
  uint32_t uVar1;
  int iVar2;

  uVar1 = 0;
  for (iVar2 = 0; (char)iVar2 < argument_2; iVar2 = iVar2 + 1) {
    uVar1 = uVar1 | *(uint32_t *)(argument_1 + iVar2 * 4);
  }
  return uVar1 == 0;
}

/* Entree 0x00833ADA | offset 0x25ADA | 46 octets identifies
 * FUN_00833ada
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
void FUN_00833ada(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4,
                 char argument_5)
{
  int iVar1;

  iVar1 = FUN_00833a04();
  if ((iVar1 == 0) && (iVar1 = FUN_00833a94(argument_4,argument_1,(int)argument_5), iVar1 == 1)) {
    return;
  }
  FUN_008341b8(argument_1,argument_1,argument_4);
  return;
}

/* Entree 0x00833B08 | offset 0x25B08 | 258 octets identifies
 * FUN_00833b08
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
void FUN_00833b08(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  int iVar1;
  uint32_t *puVar2;
  int local_98 [8];
  int local_78 [8];
  uint32_t local_58 [8];
  uint32_t auStack_38 [9];

  iVar1 = FUN_00833abc(argument_2,argument_4);
  if (iVar1 == 0) {
    FUN_008341a0(local_98,argument_2,argument_4);
    FUN_008341a0(local_78,argument_3,argument_4);
    FUN_00833a4e(local_58,argument_4);
    local_58[0] = 1;
    FUN_00833a4e(auStack_38,argument_4);
    while (iVar1 = FUN_00833a94(local_98,local_78,argument_4), iVar1 != 0) {
      if (local_98[0] << 0x1f < 0) {
        if (local_78[0] << 0x1f < 0) {
          if (0 < iVar1) {
            FUN_008341b8(local_98,local_98,local_78);
            FUN_00834184(local_98,argument_4);
            iVar1 = FUN_00833a94(local_58,auStack_38,argument_4);
            if (iVar1 < 0) {
              FUN_00833a04(local_58,local_58,argument_3);
            }
            FUN_008341b8(local_58,local_58,auStack_38);
            goto LAB_00833b78;
          }
          FUN_008341b8(local_78,local_78,local_98);
          FUN_00834184(local_78,argument_4);
          iVar1 = FUN_00833a94(auStack_38,local_58,argument_4);
          if (iVar1 < 0) {
            FUN_00833a04(auStack_38,auStack_38,argument_3);
          }
          FUN_008341b8(auStack_38,auStack_38,local_58);
        }
        else {
          FUN_00834184(local_78,argument_4);
        }
        puVar2 = auStack_38;
      }
      else {
        FUN_00834184(local_98,argument_4);
LAB_00833b78:
        puVar2 = local_58;
      }
      FUN_008343b0(puVar2,argument_3,argument_4);
    }
    FUN_008341a0(argument_1,local_58,argument_4);
  }
  else {
    FUN_00833a4e(argument_1,argument_4);
  }
  return;
}

/* Entree 0x00833C0A | offset 0x25C0A | 328 octets identifies
 * FUN_00833c0a
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
void FUN_00833c0a(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,int argument_4,char argument_5)
{
  short sVar1;
  int iVar2;
  char cVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  uint32_t uVar8;
  uint32_t uVar9;
  uint32_t auStack_2a8 [110];
  uint8_t *local_f0 [2];
  uint8_t local_e8 [64];
  uint32_t auStack_a8 [16];
  uint8_t local_68 [68];

  uVar6 = (uint32_t)argument_5;
  FUN_00833f38(local_e8,argument_2,argument_3,uVar6);
  local_f0[0] = local_68;
  local_f0[1] = local_e8;
  sVar1 = FUN_0083414a(argument_4,uVar6);
  uVar7 = (uint32_t)(short)(argument_5 * 0x40 - sVar1);
  cVar3 = (char)((int)uVar7 / 0x20);
  uVar8 = uVar7 & 0x1f;
  if (-1 < (int)-uVar7) {
    uVar8 = -(-uVar7 & 0x1f);
  }
  FUN_00833a4e(auStack_a8,(int)cVar3);
  iVar2 = (int)(short)cVar3;
  if ((int)uVar8 < 1) {
    FUN_008341a0(auStack_a8 + iVar2,argument_4,uVar6);
  }
  else {
    uVar4 = 0;
    for (uVar5 = 0; uVar5 < uVar6; uVar5 = uVar5 + 1) {
      uVar9 = *(uint32_t *)(argument_4 + uVar5 * 4);
      auStack_a8[iVar2 + uVar5] = uVar4 | uVar9 << (uVar8 & 0xff);
      uVar4 = uVar9 >> (0x20 - uVar8 & 0xff);
    }
  }
  uVar8 = 1;
  for (; -1 < (int)uVar7; uVar7 = (uint32_t)(short)((short)uVar7 + -1)) {
    uVar4 = 0;
    for (cVar3 = '\0'; (int)cVar3 < (int)(short)argument_5 << 1; cVar3 = cVar3 + '\x01') {
      uVar9 = *(uint32_t *)(local_f0[uVar8] + (short)cVar3 * 4);
      uVar5 = (uVar9 - auStack_a8[cVar3]) - uVar4;
      if (uVar9 != uVar5) {
        if (uVar9 < uVar5) {
          uVar4 = 1;
        }
        else {
          uVar4 = 0;
        }
      }
      *(uint32_t *)(local_f0[1 - uVar8] + (short)cVar3 * 4) = uVar5;
    }
    uVar8 = (uint32_t)(uVar8 == uVar4);
    FUN_00834184(auStack_a8,uVar6);
    auStack_a8[uVar6 - 1] = auStack_a8[uVar6 - 1] | auStack_a8[uVar6] << 0x1f;
    FUN_00834184(auStack_a8 + (short)argument_5,uVar6);
  }
  FUN_008341a0(argument_1,local_f0[uVar8],uVar6);
  return;
}

/* Entree 0x00833D52 | offset 0x25D52 | 32 octets identifies
 * FUN_00833d52
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
void FUN_00833d52(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,char *argument_4)
{
  uint8_t auStack_50 [68];

  FUN_00833f38(auStack_50,argument_2,argument_3,(int)*argument_4);
  (**(code **)(argument_4 + 0xac))(argument_1,auStack_50);
  return;
}

/* Entree 0x00833D72 | offset 0x25D72 | 426 octets identifies
 * FUN_00833d72
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
void FUN_00833d72(uint32_t argument_1,uint32_t *argument_2,char *argument_3)
{
  uint64_t uVar1;
  uint64_t uVar2;
  uint64_t uVar3;
  int64_t lVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  uint32_t uVar8;
  uint32_t uVar9;
  uint32_t uVar10;
  uint32_t uVar11;
  uint32_t uVar12;
  uint32_t uVar13;
  uint32_t uVar14;
  uint32_t uVar15;
  uint32_t uVar16;
  uint32_t uVar17;
  uint32_t uVar18;
  bool bVar19;
  bool bVar20;
  bool bVar21;
  bool bVar22;
  uint32_t local_68;
  int iStack_64;
  int local_60;
  int iStack_5c;
  uint32_t local_58;
  int iStack_54;
  uint32_t local_50;
  int iStack_4c;
  uint32_t local_48;
  int iStack_44;
  int local_40;
  int iStack_3c;
  int local_38;
  int iStack_34;
  int local_30;
  int iStack_2c;

  if (*argument_3 == 8) {
    uVar14 = *argument_2;
    uVar15 = argument_2[1];
    uVar17 = argument_2[2];
    uVar18 = argument_2[3];
    uVar6 = (uint32_t)((uint64_t)uVar15 * (uint64_t)uVar14);
    uVar1 = (uint64_t)uVar17 * (uint64_t)uVar14 + ((uint64_t)uVar15 * (uint64_t)uVar14 >> 0x20);
    uVar8 = (uint32_t)uVar1;
    uVar1 = (uint64_t)uVar18 * (uint64_t)uVar14 + (uVar1 >> 0x20);
    uVar2 = (uint64_t)uVar17 * (uint64_t)uVar15 + (uVar1 & 0xffffffff);
    uVar10 = (uint32_t)uVar2;
    uVar5 = uVar6 * 2;
    bVar19 = CARRY4(uVar8,uVar8) || CARRY4(uVar8 * 2,(uint32_t)CARRY4(uVar6,uVar6));
    uVar6 = uVar8 * 2 + (uint32_t)CARRY4(uVar6,uVar6);
    bVar20 = CARRY4(uVar10,uVar10) || CARRY4(uVar10 * 2,(uint32_t)bVar19);
    uVar8 = uVar10 * 2 + (uint32_t)bVar19;
    local_68 = (uint32_t)((uint64_t)uVar14 * (uint64_t)uVar14);
    uVar11 = (uint32_t)((uint64_t)uVar14 * (uint64_t)uVar14 >> 0x20);
    iStack_64 = uVar11 + uVar5;
    uVar10 = (uint32_t)((uint64_t)uVar15 * (uint64_t)uVar15);
    uVar12 = (uint32_t)((uint64_t)uVar15 * (uint64_t)uVar15 >> 0x20);
    bVar19 = CARRY4(uVar10,uVar6) || CARRY4(uVar10 + uVar6,(uint32_t)CARRY4(uVar11,uVar5));
    local_60 = uVar10 + uVar6 + CARRY4(uVar11,uVar5);
    iStack_5c = uVar12 + uVar8 + bVar19;
    uVar7 = argument_2[4];
    uVar9 = argument_2[5];
    uVar2 = (uint64_t)uVar7 * (uint64_t)uVar14 + (uVar2 >> 0x20) + (uVar1 >> 0x20);
    uVar1 = (uint64_t)uVar9 * (uint64_t)uVar14 + (uVar2 >> 0x20);
    uVar2 = (uint64_t)uVar18 * (uint64_t)uVar15 + (uVar2 & 0xffffffff);
    uVar10 = (uint32_t)uVar2;
    uVar2 = (uint64_t)uVar7 * (uint64_t)uVar15 + (uVar2 >> 0x20) + (uVar1 & 0xffffffff);
    uVar3 = (uint64_t)uVar18 * (uint64_t)uVar17 + (uVar2 & 0xffffffff);
    uVar5 = (uint32_t)uVar3;
    bVar21 = CARRY4(uVar10,uVar10) || CARRY4(uVar10 * 2,(uint32_t)bVar20);
    bVar22 = CARRY4(uVar5,uVar5) || CARRY4(uVar5 * 2,(uint32_t)bVar21);
    uVar6 = uVar5 * 2 + (uint32_t)bVar21;
    lVar4 = (uint64_t)uVar17 * (uint64_t)uVar17 +
            (uint64_t)(CARRY4(uVar12,uVar8) || CARRY4(uVar12 + uVar8,(uint32_t)bVar19)) +
            (uint64_t)(uVar10 * 2 + (uint32_t)bVar20);
    local_58 = (uint32_t)lVar4;
    uVar8 = (uint32_t)((uint64_t)lVar4 >> 0x20);
    iStack_54 = uVar8 + uVar6;
    uVar13 = argument_2[6];
    uVar11 = argument_2[7];
    uVar2 = (uint64_t)uVar13 * (uint64_t)uVar14 + (uVar2 >> 0x20) + (uVar1 >> 0x20);
    uVar1 = (uint64_t)uVar11 * (uint64_t)uVar14 + (uVar2 >> 0x20);
    uVar2 = (uint64_t)uVar9 * (uint64_t)uVar15 + (uVar3 >> 0x20) + (uVar2 & 0xffffffff);
    uVar3 = (uint64_t)uVar13 * (uint64_t)uVar15 + (uVar2 >> 0x20) + (uVar1 & 0xffffffff);
    uVar1 = (uint64_t)uVar11 * (uint64_t)uVar15 + (uVar3 >> 0x20) + (uVar1 >> 0x20);
    uVar2 = (uint64_t)uVar7 * (uint64_t)uVar17 + (uVar2 & 0xffffffff);
    uVar10 = (uint32_t)uVar2;
    uVar2 = (uint64_t)uVar9 * (uint64_t)uVar17 + (uVar2 >> 0x20) + (uVar3 & 0xffffffff);
    uVar3 = (uint64_t)uVar13 * (uint64_t)uVar17 + (uVar2 >> 0x20) + (uVar1 & 0xffffffff);
    uVar1 = (uint64_t)uVar11 * (uint64_t)uVar17 + (uVar3 >> 0x20) + (uVar1 >> 0x20);
    uVar2 = (uint64_t)uVar7 * (uint64_t)uVar18 + (uVar2 & 0xffffffff);
    uVar5 = (uint32_t)uVar2;
    uVar2 = (uint64_t)uVar9 * (uint64_t)uVar18 + (uVar2 >> 0x20) + (uVar3 & 0xffffffff);
    uVar12 = (uint32_t)uVar2;
    uVar2 = (uint64_t)uVar13 * (uint64_t)uVar18 + (uVar2 >> 0x20) + (uVar1 & 0xffffffff);
    uVar1 = (uint64_t)uVar11 * (uint64_t)uVar18 + (uVar2 >> 0x20) + (uVar1 >> 0x20);
    bVar19 = CARRY4(uVar10,uVar10) || CARRY4(uVar10 * 2,(uint32_t)bVar22);
    bVar20 = CARRY4(uVar5,uVar5) || CARRY4(uVar5 * 2,(uint32_t)bVar19);
    uVar5 = uVar5 * 2 + (uint32_t)bVar19;
    lVar4 = (uint64_t)uVar18 * (uint64_t)uVar18 + (uint64_t)CARRY4(uVar8,uVar6) +
            (uint64_t)(uVar10 * 2 + (uint32_t)bVar22);
    local_50 = (uint32_t)lVar4;
    uVar16 = (uint32_t)((uint64_t)lVar4 >> 0x20);
    iStack_4c = uVar16 + uVar5;
    uVar2 = (uint64_t)uVar9 * (uint64_t)uVar7 + (uVar2 & 0xffffffff);
    uVar6 = (uint32_t)uVar2;
    uVar2 = (uint64_t)uVar13 * (uint64_t)uVar7 + (uVar2 >> 0x20) + (uVar1 & 0xffffffff);
    uVar8 = (uint32_t)uVar2;
    uVar1 = (uint64_t)uVar11 * (uint64_t)uVar7 + (uVar2 >> 0x20) + (uVar1 >> 0x20);
    uVar2 = (uint64_t)uVar13 * (uint64_t)uVar9 + (uVar1 & 0xffffffff);
    uVar15 = (uint32_t)uVar2;
    uVar1 = (uint64_t)uVar11 * (uint64_t)uVar9 + (uVar2 >> 0x20) + (uVar1 >> 0x20);
    uVar10 = (uint32_t)uVar1;
    lVar4 = (uint64_t)uVar11 * (uint64_t)uVar13 + (uVar1 >> 0x20);
    uVar18 = (uint32_t)lVar4;
    uVar17 = (uint32_t)((uint64_t)lVar4 >> 0x20);
    bVar19 = CARRY4(uVar12,uVar12) || CARRY4(uVar12 * 2,(uint32_t)bVar20);
    bVar21 = CARRY4(uVar6,uVar6) || CARRY4(uVar6 * 2,(uint32_t)bVar19);
    uVar6 = uVar6 * 2 + (uint32_t)bVar19;
    bVar19 = CARRY4(uVar8,uVar8) || CARRY4(uVar8 * 2,(uint32_t)bVar21);
    uVar14 = uVar8 * 2 + (uint32_t)bVar21;
    bVar21 = CARRY4(uVar15,uVar15) || CARRY4(uVar15 * 2,(uint32_t)bVar19);
    uVar8 = uVar15 * 2 + (uint32_t)bVar19;
    bVar19 = CARRY4(uVar10,uVar10) || CARRY4(uVar10 * 2,(uint32_t)bVar21);
    uVar15 = uVar10 * 2 + (uint32_t)bVar21;
    bVar21 = CARRY4(uVar18,uVar18) || CARRY4(uVar18 * 2,(uint32_t)bVar19);
    uVar10 = uVar18 * 2 + (uint32_t)bVar19;
    uVar18 = uVar17 * 2 + (uint32_t)bVar21;
    lVar4 = (uint64_t)uVar7 * (uint64_t)uVar7 + (uint64_t)(uVar12 * 2 + (uint32_t)bVar20) +
            (uint64_t)CARRY4(uVar16,uVar5);
    local_48 = (uint32_t)lVar4;
    uVar7 = (uint32_t)((uint64_t)lVar4 >> 0x20);
    iStack_44 = uVar7 + uVar6;
    uVar5 = (uint32_t)((uint64_t)uVar9 * (uint64_t)uVar9);
    uVar9 = (uint32_t)((uint64_t)uVar9 * (uint64_t)uVar9 >> 0x20);
    bVar19 = CARRY4(uVar5,uVar14) || CARRY4(uVar5 + uVar14,(uint32_t)CARRY4(uVar7,uVar6));
    local_40 = uVar5 + uVar14 + (uint32_t)CARRY4(uVar7,uVar6);
    bVar20 = CARRY4(uVar9,uVar8) || CARRY4(uVar9 + uVar8,(uint32_t)bVar19);
    iStack_3c = uVar9 + uVar8 + bVar19;
    uVar5 = (uint32_t)((uint64_t)uVar13 * (uint64_t)uVar13);
    uVar6 = (uint32_t)((uint64_t)uVar13 * (uint64_t)uVar13 >> 0x20);
    bVar19 = CARRY4(uVar5,uVar15) || CARRY4(uVar5 + uVar15,(uint32_t)bVar20);
    local_38 = uVar5 + uVar15 + (uint32_t)bVar20;
    bVar20 = CARRY4(uVar6,uVar10) || CARRY4(uVar6 + uVar10,(uint32_t)bVar19);
    iStack_34 = uVar6 + uVar10 + bVar19;
    uVar5 = (uint32_t)((uint64_t)uVar11 * (uint64_t)uVar11);
    local_30 = uVar5 + uVar18 + (uint32_t)bVar20;
    iStack_2c = (int)((uint64_t)uVar11 * (uint64_t)uVar11 >> 0x20) +
                (uint32_t)(CARRY4(uVar17,uVar17) || CARRY4(uVar17 * 2,(uint32_t)bVar21)) +
                (uint32_t)(CARRY4(uVar5,uVar18) || CARRY4(uVar5 + uVar18,(uint32_t)bVar20));
  }
  (**(code **)(argument_3 + 0xac))(argument_1,&local_68,(int)*argument_3);
  return;
}

/* Entree 0x00833F1C | offset 0x25F1C | 28 octets identifies
 * FUN_00833f1c
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
void FUN_00833f1c(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  int iVar1;

  iVar1 = FUN_008341b8();
  if (iVar1 != 0) {
    FUN_00833a04(argument_1,argument_1,argument_4,argument_4);
    return;
  }
  return;
}
