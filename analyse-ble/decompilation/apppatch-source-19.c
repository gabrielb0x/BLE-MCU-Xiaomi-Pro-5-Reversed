/* Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015
 * AppPatch | 0x00833F38 à 0x00834C8A
 * Relevé de décompilation C en ordre d'adresse.
 * Les références externes et les types reconstruits demandent
 * les images et les observations de l'analyse pour interprétation.
 * Voir README.md, index-routines.tsv et ../pseudo-source-ble.c.
 */

#include <stdbool.h>
#include <stdint.h>

/* Entree 0x00833F38 | offset 0x25F38 | 530 octets identifies
 * FUN_00833f38
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint64_t FUN_00833f38(uint32_t *argument_1,uint32_t *argument_2,uint32_t *argument_3,int argument_4)
{
  uint64_t uVar1;
  uint64_t uVar2;
  uint64_t uVar3;
  int64_t *plVar4;
  uint32_t *puVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  uint32_t uVar8;
  uint32_t uVar9;
  uint32_t uVar10;

  puVar5 = argument_2;
  if (argument_4 == 8) {
    uVar6 = *argument_3;
    uVar7 = argument_3[1];
    uVar8 = argument_3[2];
    uVar9 = argument_3[3];
    uVar10 = *argument_2;
    *argument_1 = (int)((uint64_t)uVar6 * (uint64_t)uVar10);
    uVar1 = (uint64_t)uVar7 * (uint64_t)uVar10 + ((uint64_t)uVar6 * (uint64_t)uVar10 >> 0x20);
    uVar2 = (uint64_t)uVar8 * (uint64_t)uVar10 + (uVar1 >> 0x20);
    uVar3 = (uint64_t)uVar9 * (uint64_t)uVar10 + (uVar2 >> 0x20);
    uVar10 = argument_2[1];
    uVar1 = (uint64_t)uVar6 * (uint64_t)uVar10 + (uVar1 & 0xffffffff);
    argument_1[1] = (int)uVar1;
    uVar1 = (uint64_t)uVar7 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar2 & 0xffffffff);
    uVar2 = (uint64_t)uVar8 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar3 & 0xffffffff);
    uVar3 = (uint64_t)uVar9 * (uint64_t)uVar10 + (uVar2 >> 0x20) + (uVar3 >> 0x20);
    uVar10 = argument_2[2];
    uVar1 = (uint64_t)uVar6 * (uint64_t)uVar10 + (uVar1 & 0xffffffff);
    argument_1[2] = (int)uVar1;
    uVar1 = (uint64_t)uVar7 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar2 & 0xffffffff);
    uVar2 = (uint64_t)uVar8 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar3 & 0xffffffff);
    uVar3 = (uint64_t)uVar9 * (uint64_t)uVar10 + (uVar2 >> 0x20) + (uVar3 >> 0x20);
    uVar10 = argument_2[3];
    uVar1 = (uint64_t)uVar6 * (uint64_t)uVar10 + (uVar1 & 0xffffffff);
    argument_1[3] = (int)uVar1;
    uVar1 = (uint64_t)uVar7 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar2 & 0xffffffff);
    uVar2 = (uint64_t)uVar8 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar3 & 0xffffffff);
    uVar3 = (uint64_t)uVar9 * (uint64_t)uVar10 + (uVar2 >> 0x20) + (uVar3 >> 0x20);
    uVar10 = argument_2[4];
    uVar1 = (uint64_t)uVar6 * (uint64_t)uVar10 + (uVar1 & 0xffffffff);
    argument_1[4] = (int)uVar1;
    uVar1 = (uint64_t)uVar7 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar2 & 0xffffffff);
    uVar2 = (uint64_t)uVar8 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar3 & 0xffffffff);
    uVar3 = (uint64_t)uVar9 * (uint64_t)uVar10 + (uVar2 >> 0x20) + (uVar3 >> 0x20);
    uVar10 = argument_2[5];
    uVar1 = (uint64_t)uVar6 * (uint64_t)uVar10 + (uVar1 & 0xffffffff);
    argument_1[5] = (int)uVar1;
    uVar1 = (uint64_t)uVar7 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar2 & 0xffffffff);
    uVar2 = (uint64_t)uVar8 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar3 & 0xffffffff);
    uVar3 = (uint64_t)uVar9 * (uint64_t)uVar10 + (uVar2 >> 0x20) + (uVar3 >> 0x20);
    uVar10 = argument_2[6];
    uVar1 = (uint64_t)uVar6 * (uint64_t)uVar10 + (uVar1 & 0xffffffff);
    argument_1[6] = (int)uVar1;
    uVar1 = (uint64_t)uVar7 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar2 & 0xffffffff);
    uVar2 = (uint64_t)uVar8 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar3 & 0xffffffff);
    uVar3 = (uint64_t)uVar9 * (uint64_t)uVar10 + (uVar2 >> 0x20) + (uVar3 >> 0x20);
    puVar5 = argument_2 + 8;
    uVar10 = argument_2[7];
    uVar1 = (uint64_t)uVar6 * (uint64_t)uVar10 + (uVar1 & 0xffffffff);
    argument_1[7] = (int)uVar1;
    uVar1 = (uint64_t)uVar7 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar2 & 0xffffffff);
    uVar2 = (uint64_t)uVar8 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar3 & 0xffffffff);
    argument_1[8] = (int)uVar1;
    argument_1[9] = (int)uVar2;
    *(uint64_t *)(argument_1 + 10) =
         (uint64_t)uVar9 * (uint64_t)uVar10 + (uVar2 >> 0x20) + (uVar3 >> 0x20);
    uVar6 = argument_3[4];
    uVar7 = argument_3[5];
    uVar8 = argument_3[6];
    uVar9 = argument_3[7];
    uVar10 = *argument_2;
    uVar1 = (uint64_t)uVar6 * (uint64_t)uVar10 + (uint64_t)(uint32_t)argument_1[4];
    argument_1[4] = (uint32_t)uVar1;
    uVar1 = (uint64_t)uVar7 * (uint64_t)uVar10 + (uVar1 >> 0x20);
    uVar2 = (uint64_t)uVar8 * (uint64_t)uVar10 + (uVar1 >> 0x20);
    uVar3 = (uint64_t)uVar9 * (uint64_t)uVar10 + (uVar2 >> 0x20);
    uVar10 = argument_2[1];
    uVar1 = (uint64_t)uVar6 * (uint64_t)uVar10 + (uint64_t)(uint32_t)argument_1[5] +
            (uVar1 & 0xffffffff);
    argument_1[5] = (uint32_t)uVar1;
    uVar1 = (uint64_t)uVar7 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar2 & 0xffffffff);
    uVar2 = (uint64_t)uVar8 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar3 & 0xffffffff);
    uVar3 = (uint64_t)uVar9 * (uint64_t)uVar10 + (uVar2 >> 0x20) + (uVar3 >> 0x20);
    uVar10 = argument_2[2];
    uVar1 = (uint64_t)uVar6 * (uint64_t)uVar10 + (uint64_t)(uint32_t)argument_1[6] +
            (uVar1 & 0xffffffff);
    argument_1[6] = (uint32_t)uVar1;
    uVar1 = (uint64_t)uVar7 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar2 & 0xffffffff);
    uVar2 = (uint64_t)uVar8 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar3 & 0xffffffff);
    uVar3 = (uint64_t)uVar9 * (uint64_t)uVar10 + (uVar2 >> 0x20) + (uVar3 >> 0x20);
    uVar10 = argument_2[3];
    uVar1 = (uint64_t)uVar6 * (uint64_t)uVar10 + (uint64_t)(uint32_t)argument_1[7] +
            (uVar1 & 0xffffffff);
    argument_1[7] = (uint32_t)uVar1;
    uVar1 = (uint64_t)uVar7 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar2 & 0xffffffff);
    uVar2 = (uint64_t)uVar8 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar3 & 0xffffffff);
    uVar3 = (uint64_t)uVar9 * (uint64_t)uVar10 + (uVar2 >> 0x20) + (uVar3 >> 0x20);
    uVar10 = argument_2[4];
    uVar1 = (uint64_t)uVar6 * (uint64_t)uVar10 + (uint64_t)(uint32_t)argument_1[8] +
            (uVar1 & 0xffffffff);
    argument_1[8] = (uint32_t)uVar1;
    uVar1 = (uint64_t)uVar7 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar2 & 0xffffffff);
    uVar2 = (uint64_t)uVar8 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar3 & 0xffffffff);
    uVar3 = (uint64_t)uVar9 * (uint64_t)uVar10 + (uVar2 >> 0x20) + (uVar3 >> 0x20);
    uVar10 = argument_2[5];
    uVar1 = (uint64_t)uVar6 * (uint64_t)uVar10 + (uint64_t)(uint32_t)argument_1[9] +
            (uVar1 & 0xffffffff);
    argument_1[9] = (uint32_t)uVar1;
    uVar1 = (uint64_t)uVar7 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar2 & 0xffffffff);
    uVar2 = (uint64_t)uVar8 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar3 & 0xffffffff);
    uVar3 = (uint64_t)uVar9 * (uint64_t)uVar10 + (uVar2 >> 0x20) + (uVar3 >> 0x20);
    uVar10 = argument_2[6];
    uVar1 = (uint64_t)uVar6 * (uint64_t)uVar10 + (uint64_t)(uint32_t)argument_1[10] +
            (uVar1 & 0xffffffff);
    argument_1[10] = (uint32_t)uVar1;
    uVar1 = (uint64_t)uVar7 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar2 & 0xffffffff);
    uVar2 = (uint64_t)uVar8 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar3 & 0xffffffff);
    uVar3 = (uint64_t)uVar9 * (uint64_t)uVar10 + (uVar2 >> 0x20) + (uVar3 >> 0x20);
    uVar10 = argument_2[7];
    uVar1 = (uint64_t)uVar6 * (uint64_t)uVar10 + (uint64_t)(uint32_t)argument_1[0xb] +
            (uVar1 & 0xffffffff);
    argument_1[0xb] = (uint32_t)uVar1;
    uVar1 = (uint64_t)uVar7 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar2 & 0xffffffff);
    uVar2 = (uint64_t)uVar8 * (uint64_t)uVar10 + (uVar1 >> 0x20) + (uVar3 & 0xffffffff);
    argument_1[0xc] = (int)uVar1;
    plVar4 = (int64_t *)(argument_1 + 0xe);
    argument_1[0xd] = (int)uVar2;
    argument_1 = argument_1 + 0x10;
    *plVar4 = (uint64_t)uVar9 * (uint64_t)uVar10 + (uVar2 >> 0x20) + (uVar3 >> 0x20);
  }
  return CONCAT44(puVar5,argument_1);
}

/* Entree 0x0083414A | offset 0x2614A | 58 octets identifies
 * FUN_0083414a
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
int FUN_0083414a(int argument_1,int argument_2)
{
  char cVar1;
  short sVar2;
  uint32_t uVar3;

  do {
    cVar1 = (char)argument_2;
    argument_2 = (int)(char)(cVar1 + -1);
    if (argument_2 < 0) break;
  } while (*(int *)(argument_1 + argument_2 * 4) == 0);
  if (cVar1 != 0) {
    sVar2 = 0;
    for (uVar3 = *(uint32_t *)(argument_1 + (cVar1 + 0x3fffffff) * 4); uVar3 != 0; uVar3 = uVar3 >> 1) {
      sVar2 = sVar2 + 1;
    }
    return (int)(short)(sVar2 + (cVar1 + -1) * 0x20);
  }
  return 0;
}

/* Entree 0x00834184 | offset 0x26184 | 28 octets identifies
 * FUN_00834184
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
void FUN_00834184(uint32_t *argument_1,int argument_2)
{
  uint32_t *puVar1;
  uint32_t uVar2;
  uint32_t uVar3;

  puVar1 = argument_1 + argument_2;
  uVar3 = 0;
  while (argument_1 < puVar1) {
    uVar2 = puVar1[-1];
    puVar1 = puVar1 + -1;
    *puVar1 = uVar3 | uVar2 >> 1;
    uVar3 = uVar2 << 0x1f;
  }
  return;
}

/* Entree 0x008341A0 | offset 0x261A0 | 24 octets identifies
 * FUN_008341a0
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
void FUN_008341a0(int argument_1,int argument_2,int argument_3)
{
  int iVar1;

  for (iVar1 = 0; (char)iVar1 < argument_3; iVar1 = iVar1 + 1) {
    *(uint32_t *)(argument_1 + iVar1 * 4) = *(uint32_t *)(argument_2 + iVar1 * 4);
  }
  return;
}

/* Entree 0x008341B8 | offset 0x261B8 | 78 octets identifies
 * FUN_008341b8
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint64_t FUN_008341b8(int *argument_1,uint32_t *argument_2,uint32_t *argument_3)
{
  bool bVar1;
  bool bVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  uint32_t uVar6;

  uVar3 = *argument_2;
  uVar5 = *argument_3;
  *argument_1 = uVar3 - uVar5;
  uVar4 = argument_2[1];
  uVar6 = argument_3[1];
  bVar1 = uVar4 - uVar6 < (uint32_t)(uVar5 <= uVar3);
  argument_1[1] = (uVar4 - uVar6) - (uint32_t)(uVar5 > uVar3);
  uVar3 = argument_2[2];
  uVar5 = argument_3[2];
  bVar2 = uVar3 - uVar5 < (uint32_t)(uVar6 < uVar4 || bVar1);
  argument_1[2] = (uVar3 - uVar5) - (uint32_t)(uVar6 >= uVar4 && !bVar1);
  uVar4 = argument_2[3];
  uVar6 = argument_3[3];
  bVar1 = uVar4 - uVar6 < (uint32_t)(uVar5 < uVar3 || bVar2);
  argument_1[3] = (uVar4 - uVar6) - (uint32_t)(uVar5 >= uVar3 && !bVar2);
  uVar3 = argument_2[4];
  uVar5 = argument_3[4];
  bVar2 = uVar3 - uVar5 < (uint32_t)(uVar6 < uVar4 || bVar1);
  argument_1[4] = (uVar3 - uVar5) - (uint32_t)(uVar6 >= uVar4 && !bVar1);
  uVar4 = argument_2[5];
  uVar6 = argument_3[5];
  bVar1 = uVar4 - uVar6 < (uint32_t)(uVar5 < uVar3 || bVar2);
  argument_1[5] = (uVar4 - uVar6) - (uint32_t)(uVar5 >= uVar3 && !bVar2);
  uVar3 = argument_2[6];
  uVar5 = argument_3[6];
  bVar2 = uVar3 - uVar5 < (uint32_t)(uVar6 < uVar4 || bVar1);
  argument_1[6] = (uVar3 - uVar5) - (uint32_t)(uVar6 >= uVar4 && !bVar1);
  uVar4 = argument_2[7];
  uVar6 = argument_3[7];
  argument_1[7] = (uVar4 - uVar6) - (uint32_t)(uVar5 >= uVar3 && !bVar2);
  return CONCAT44(argument_2 + 8,
                  (uint32_t)(uVar4 <= uVar6 && (uint32_t)(uVar5 < uVar3 || bVar2) <= uVar4 - uVar6));
}

/* Entree 0x00834206 | offset 0x26206 | 20 octets identifies
 * FUN_00834206
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint32_t FUN_00834206(int argument_1,uint32_t argument_2)
{
  return *(uint32_t *)(argument_1 + ((int)argument_2 >> 5) * 4) & 1 << (argument_2 & 0x1f);
}

/* Entree 0x0083421C | offset 0x2621C | 400 octets identifies
 * FUN_0083421c
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
void FUN_0083421c(uint32_t argument_1,int argument_2)
{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int extraout_r1;
  uint32_t local_38;
  uint32_t local_34;
  uint32_t local_30;
  uint32_t local_2c;
  uint32_t local_28;
  uint32_t local_24;
  uint32_t local_20;
  uint32_t local_1c;

  FUN_008341a0(argument_1,argument_2,8);
  local_2c = *(uint32_t *)(extraout_r1 + 0x2c);
  local_28 = *(uint32_t *)(extraout_r1 + 0x30);
  local_24 = *(uint32_t *)(extraout_r1 + 0x34);
  local_20 = *(uint32_t *)(extraout_r1 + 0x38);
  local_1c = *(uint32_t *)(extraout_r1 + 0x3c);
  local_30 = 0;
  local_34 = 0;
  local_38 = 0;
  iVar2 = FUN_00833a04(&local_38,&local_38,&local_38);
  iVar3 = FUN_00833a04(argument_1,argument_1,&local_38);
  local_2c = *(uint32_t *)(argument_2 + 0x30);
  local_28 = *(uint32_t *)(argument_2 + 0x34);
  local_24 = *(uint32_t *)(argument_2 + 0x38);
  local_20 = *(uint32_t *)(argument_2 + 0x3c);
  local_1c = 0;
  iVar4 = FUN_00833a04(&local_38,&local_38,&local_38);
  iVar5 = FUN_00833a04(argument_1,argument_1,&local_38);
  local_38 = *(uint32_t *)(argument_2 + 0x20);
  local_34 = *(uint32_t *)(argument_2 + 0x24);
  local_30 = *(uint32_t *)(argument_2 + 0x28);
  local_20 = *(uint32_t *)(argument_2 + 0x38);
  local_1c = *(uint32_t *)(argument_2 + 0x3c);
  local_24 = 0;
  local_28 = 0;
  local_2c = 0;
  iVar6 = FUN_00833a04(argument_1,argument_1,&local_38);
  local_38 = *(uint32_t *)(argument_2 + 0x24);
  local_34 = *(uint32_t *)(argument_2 + 0x28);
  local_28 = *(uint32_t *)(argument_2 + 0x38);
  local_30 = *(uint32_t *)(argument_2 + 0x2c);
  local_2c = *(uint32_t *)(argument_2 + 0x34);
  local_24 = *(uint32_t *)(argument_2 + 0x3c);
  local_1c = *(uint32_t *)(argument_2 + 0x20);
  local_20 = local_2c;
  iVar7 = FUN_00833a04(argument_1,argument_1,&local_38);
  local_38 = *(uint32_t *)(argument_2 + 0x2c);
  local_34 = *(uint32_t *)(argument_2 + 0x30);
  local_30 = *(uint32_t *)(argument_2 + 0x34);
  local_20 = *(uint32_t *)(argument_2 + 0x20);
  local_1c = *(uint32_t *)(argument_2 + 0x28);
  local_24 = 0;
  local_28 = 0;
  local_2c = 0;
  iVar8 = FUN_008341b8(argument_1,argument_1,&local_38);
  local_38 = *(uint32_t *)(argument_2 + 0x30);
  local_34 = *(uint32_t *)(argument_2 + 0x34);
  local_30 = *(uint32_t *)(argument_2 + 0x38);
  local_2c = *(uint32_t *)(argument_2 + 0x3c);
  local_20 = *(uint32_t *)(argument_2 + 0x24);
  local_1c = *(uint32_t *)(argument_2 + 0x2c);
  local_24 = 0;
  local_28 = 0;
  iVar9 = FUN_008341b8(argument_1,argument_1,&local_38);
  local_38 = *(uint32_t *)(argument_2 + 0x34);
  local_34 = *(uint32_t *)(argument_2 + 0x38);
  local_30 = *(uint32_t *)(argument_2 + 0x3c);
  local_2c = *(uint32_t *)(argument_2 + 0x20);
  local_28 = *(uint32_t *)(argument_2 + 0x24);
  local_24 = *(uint32_t *)(argument_2 + 0x28);
  local_1c = *(uint32_t *)(argument_2 + 0x30);
  local_20 = 0;
  iVar10 = FUN_008341b8(argument_1,argument_1,&local_38);
  local_38 = *(uint32_t *)(argument_2 + 0x38);
  local_34 = *(uint32_t *)(argument_2 + 0x3c);
  local_2c = *(uint32_t *)(argument_2 + 0x24);
  local_28 = *(uint32_t *)(argument_2 + 0x28);
  local_24 = *(uint32_t *)(argument_2 + 0x2c);
  local_1c = *(uint32_t *)(argument_2 + 0x34);
  local_30 = 0;
  local_20 = 0;
  iVar11 = FUN_008341b8(argument_1,argument_1,&local_38);
  uVar1 = DAT_008343ac;
  iVar11 = ((((iVar2 + iVar3 + iVar4 + iVar5 + iVar6 + iVar7) - iVar8) - iVar9) - iVar10) - iVar11;
  if (iVar11 < 0) {
    do {
      iVar2 = FUN_00833a04(argument_1,argument_1,uVar1);
      iVar11 = iVar11 + iVar2;
    } while (iVar11 < 0);
  }
  else {
    while ((iVar11 != 0 || (iVar2 = FUN_00833a94(uVar1,argument_1,8), iVar2 != 1))) {
      iVar2 = FUN_008341b8(argument_1,argument_1,uVar1);
      iVar11 = iVar11 - iVar2;
    }
  }
  return;
}

/* Entree 0x008343B0 | offset 0x263B0 | 54 octets identifies
 * FUN_008343b0
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
void FUN_008343b0(uint32_t *argument_1,uint32_t argument_2,int argument_3)
{
  int iVar1;

  iVar1 = 0;
  if ((*argument_1 & 1) != 0) {
    iVar1 = FUN_00833a04(argument_1,argument_1,argument_2);
  }
  FUN_00834184(argument_1,argument_3);
  if (iVar1 != 0) {
    argument_1[argument_3 + 0x3fffffff] = argument_1[argument_3 + 0x3fffffff] | 0x80000000;
  }
  return;
}

/* Entree 0x008343E6 | offset 0x263E6 | 90 octets identifies
 * FUN_008343e6
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
void FUN_008343e6(uint32_t argument_1,uint32_t argument_2,char *argument_3)
{
  char cVar1;
  uint32_t local_38 [8];

  FUN_00829492(local_38,0,0x20);
  local_38[0] = 3;
  cVar1 = *argument_3;
  FUN_00833d72(argument_1,argument_2,argument_3);
  FUN_00833f1c(argument_1,argument_1,local_38,argument_3 + 4);
  FUN_00833d52(argument_1,argument_1,argument_2,argument_3);
  FUN_00833ada(argument_1,argument_1,argument_3 + 0x84,argument_3 + 4,(int)cVar1);
  return;
}

/* Entree 0x00834440 | offset 0x26440 | 228 octets identifies
 * FUN_00834440
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint64_t FUN_00834440(uint32_t argument_1,uint32_t argument_2)
{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  int iVar5;

  iVar5 = argument_1 << 1;
  uVar4 = argument_2 << 0xb;
  uVar2 = argument_1 << 0xb | argument_2 >> 0x15;
  uVar1 = (argument_1 & 0x7fffffff) >> 0x13;
  if (iVar5 != 0 || argument_2 != 0) {
    uVar1 = uVar1 + 0x7800;
  }
  uVar1 = (uint32_t)((argument_1 & 0x80000000) != 0) << 0x1f | uVar1 >> 1;
  if (iVar5 != 0 || argument_2 != 0) {
    uVar2 = uVar2 | 0x80000000;
  }
  if (iVar5 >> 0x15 != 0) {
    if (iVar5 >> 0x15 == -1) {
      uVar1 = uVar1 | 0x40000000;
    }
    return CONCAT44(uVar2,uVar1);
  }
  if ((uVar2 & 0x80000000) == 0) {
    return CONCAT44(uVar2,uVar1);
  }
  uVar3 = uVar2 & 0x7fffffff;
  if (uVar3 == 0) {
    if ((argument_2 & 0x1fffff) >> 5 == 0) {
      uVar4 = argument_2 << 0x1b;
      iVar5 = 0x10;
    }
    else {
      iVar5 = 0;
    }
    if (uVar4 >> 0x18 == 0) {
      uVar4 = uVar4 << 8;
      iVar5 = iVar5 + 8;
    }
    if (uVar4 >> 0x1c == 0) {
      uVar4 = uVar4 << 4;
      iVar5 = iVar5 + 4;
    }
    if (uVar4 >> 0x1e == 0) {
      uVar4 = uVar4 << 2;
      iVar5 = iVar5 + 2;
    }
    if (-1 < (int)uVar4) {
      uVar4 = uVar4 << 1;
      iVar5 = iVar5 + 1;
    }
    return CONCAT44(uVar4,(uVar1 - 0x1f) - iVar5);
  }
  if (uVar3 >> 0x10 == 0) {
    uVar3 = uVar2 << 0x10;
    iVar5 = 0x10;
  }
  else {
    iVar5 = 0;
  }
  if (uVar3 >> 0x18 == 0) {
    uVar3 = uVar3 << 8;
    iVar5 = iVar5 + 8;
  }
  if (uVar3 >> 0x1c == 0) {
    uVar3 = uVar3 << 4;
    iVar5 = iVar5 + 4;
  }
  if (uVar3 >> 0x1e == 0) {
    uVar3 = uVar3 << 2;
    iVar5 = iVar5 + 2;
  }
  if (-1 < (int)uVar3) {
    uVar3 = uVar3 << 1;
    iVar5 = iVar5 + 1;
  }
  return CONCAT44(uVar3 | uVar4 >> (0x20U - iVar5 & 0xff),(uVar1 - iVar5) + 1);
}

/* Entree 0x00834524 | offset 0x26524 | 696 octets identifies
 * FUN_00834524
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint64_t FUN_00834524(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  bool bVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  uint32_t uVar8;
  uint32_t unaff_r4;
  uint32_t unaff_r5;
  uint32_t uVar9;
  uint32_t uVar10;
  int iVar11;
  uint32_t uVar12;
  uint32_t uVar13;
  uint32_t uVar14;
  uint32_t uVar15;
  uint32_t uVar16;
  uint32_t uVar17;
  uint32_t uVar18;
  uint32_t uVar19;
  uint32_t uVar20;
  uint32_t uVar21;
  uint32_t uVar22;
  bool bVar23;
  bool bVar24;
  bool bVar25;
  bool bVar26;
  bool bVar27;

  argument_1 = argument_1 ^ argument_4;
  uVar2 = argument_1 & 0x80000000;
  uVar17 = unaff_r5 >> 0x10;
  uVar8 = unaff_r4 >> 0x10;
  uVar22 = unaff_r5 & ~(uVar17 << 0x10);
  uVar16 = unaff_r4 & ~(uVar8 << 0x10);
  uVar10 = (uint32_t)*(uint8_t *)((unaff_r4 >> 0x18) + 0x83475c);
  uVar3 = (uint32_t)((argument_2 & 1) != 0) << 0x1f | argument_3 >> 1;
  iVar11 = ((0x800000 - (uVar8 * uVar10 + uVar10)) * uVar10 >> 0x13) + 2;
  uVar18 = 0x20000000 - ((unaff_r4 >> 0xd) * iVar11 + iVar11);
  uVar10 = uVar18 >> 0x10;
  uVar10 = uVar10 * iVar11 + ((uVar18 & ~(uVar10 << 0x10)) * iVar11 >> 0x10) >> 6;
  if ((argument_3 & 1) == 0) {
    uVar2 = 0;
  }
  if ((argument_3 & 1) != 0) {
    uVar2 = 0x80000000;
  }
  uVar19 = uVar10 * (argument_2 >> 0x10) >> 0x10;
  uVar4 = uVar3 - uVar19 * uVar17;
  uVar18 = uVar19 * uVar22;
  bVar23 = uVar18 * 0x10000 <= uVar2;
  uVar2 = uVar2 + uVar18 * -0x10000;
  uVar18 = uVar18 >> 0x10;
  bVar1 = uVar4 - uVar18 < (uint32_t)bVar23;
  bVar24 = uVar18 < uVar4 || bVar1;
  uVar5 = (uVar4 - uVar18) - (uint32_t)!bVar23;
  uVar12 = uVar19 * uVar16;
  if (uVar18 < uVar4 || bVar1) {
    bVar24 = uVar12 * 0x10000 <= uVar5;
  }
  uVar5 = uVar5 + uVar12 * -0x10000;
  uVar18 = ((((argument_2 >> 1) - uVar8 * uVar19) - (uint32_t)(uVar3 < uVar19 * uVar17)) - (uVar12 >> 0x10)
           ) - (uint32_t)!bVar24;
  uVar20 = uVar10 * (uVar18 >> 2) >> 0x10;
  uVar3 = uVar20 * uVar17;
  bVar23 = uVar3 * 0x80000 <= uVar2;
  uVar2 = uVar2 + uVar3 * -0x80000;
  uVar3 = uVar3 >> 0xd;
  bVar1 = uVar5 - uVar3 < (uint32_t)bVar23;
  bVar24 = uVar3 < uVar5 || bVar1;
  uVar4 = (uVar5 - uVar3) - (uint32_t)!bVar23;
  uVar12 = uVar8 * uVar20;
  if (uVar3 < uVar5 || bVar1) {
    bVar24 = uVar12 * 0x80000 <= uVar4;
  }
  uVar4 = uVar4 + uVar12 * -0x80000;
  uVar5 = uVar20 * uVar22;
  bVar25 = uVar5 * 8 <= uVar2;
  uVar3 = uVar5 >> 0x1d;
  bVar1 = uVar4 - uVar3 < (uint32_t)bVar25;
  bVar23 = uVar3 < uVar4 || bVar1;
  uVar6 = (uVar4 - uVar3) - (uint32_t)!bVar25;
  uVar13 = uVar20 * uVar16;
  if (uVar3 < uVar4 || bVar1) {
    bVar23 = uVar13 * 8 <= uVar6;
  }
  uVar6 = uVar6 + uVar13 * -8;
  uVar3 = ((((uVar18 - (uVar12 >> 0xd)) - (uint32_t)!bVar24) - (uVar13 >> 0x1d)) - (uint32_t)!bVar23) *
          0x4000000 | uVar6 >> 6;
  uVar13 = uVar10 * (uVar3 >> 0xf);
  uVar18 = uVar6 * 0x4000000 | uVar2 + uVar5 * -8 >> 6;
  uVar5 = uVar5 * -0x20000000;
  uVar21 = uVar13 >> 0x10;
  uVar4 = uVar18 - uVar21 * uVar17;
  uVar2 = uVar21 * uVar22;
  bVar23 = uVar2 * 0x10000 <= uVar5;
  uVar5 = uVar5 + uVar2 * -0x10000;
  uVar2 = uVar2 >> 0x10;
  bVar1 = uVar4 - uVar2 < (uint32_t)bVar23;
  bVar24 = uVar2 < uVar4 || bVar1;
  uVar12 = (uVar4 - uVar2) - (uint32_t)!bVar23;
  uVar6 = uVar21 * uVar16;
  if (uVar2 < uVar4 || bVar1) {
    bVar24 = uVar6 * 0x10000 <= uVar12;
  }
  uVar12 = uVar12 + uVar6 * -0x10000;
  uVar3 = (((uVar3 - uVar8 * uVar21) - (uint32_t)(uVar18 < uVar21 * uVar17)) - (uVar6 >> 0x10)) -
          (uint32_t)!bVar24;
  uVar6 = uVar10 * (uVar3 >> 2) >> 0x10;
  uVar2 = uVar6 * uVar17;
  bVar23 = uVar2 * 0x80000 <= uVar5;
  uVar5 = uVar5 + uVar2 * -0x80000;
  uVar2 = uVar2 >> 0xd;
  bVar1 = uVar12 - uVar2 < (uint32_t)bVar23;
  bVar24 = uVar2 < uVar12 || bVar1;
  uVar18 = (uVar12 - uVar2) - (uint32_t)!bVar23;
  uVar4 = uVar8 * uVar6;
  if (uVar2 < uVar12 || bVar1) {
    bVar24 = uVar4 * 0x80000 <= uVar18;
  }
  uVar18 = uVar18 + uVar4 * -0x80000;
  uVar12 = uVar6 * uVar22;
  bVar25 = uVar12 * 8 <= uVar5;
  uVar2 = uVar12 >> 0x1d;
  bVar1 = uVar18 - uVar2 < (uint32_t)bVar25;
  bVar23 = uVar2 < uVar18 || bVar1;
  uVar7 = (uVar18 - uVar2) - (uint32_t)!bVar25;
  uVar14 = uVar6 * uVar16;
  if (uVar2 < uVar18 || bVar1) {
    bVar23 = uVar14 * 8 <= uVar7;
  }
  uVar7 = uVar7 + uVar14 * -8;
  uVar9 = uVar21 * 0x400000 + uVar6 * 0x200;
  uVar18 = ((((uVar3 - (uVar4 >> 0xd)) - (uint32_t)!bVar24) - (uVar14 >> 0x1d)) - (uint32_t)!bVar23) *
           0x4000000 | uVar7 >> 6;
  uVar4 = uVar7 * 0x4000000 | uVar5 + uVar12 * -8 >> 6;
  uVar10 = uVar10 * (uVar18 >> 0xf);
  uVar12 = uVar12 * -0x20000000;
  uVar14 = uVar10 >> 0x10;
  uVar5 = uVar4 - uVar14 * uVar17;
  uVar3 = uVar14 * uVar22;
  bVar23 = uVar3 * 0x10000 <= uVar12;
  uVar2 = uVar3 >> 0x10;
  bVar1 = uVar5 - uVar2 < (uint32_t)bVar23;
  bVar24 = uVar2 < uVar5 || bVar1;
  uVar7 = (uVar5 - uVar2) - (uint32_t)!bVar23;
  uVar15 = uVar14 * uVar16;
  if (uVar2 < uVar5 || bVar1) {
    bVar24 = uVar15 * 0x10000 <= uVar7;
  }
  uVar7 = uVar7 + uVar15 * -0x10000;
  uVar10 = uVar10 >> 0x14;
  uVar5 = uVar9 + uVar10;
  uVar4 = ((((uVar18 - uVar8 * uVar14) - (uint32_t)(uVar4 < uVar14 * uVar17)) - (uVar15 >> 0x10)) -
          (uint32_t)!bVar24) * 0x4000 | uVar7 >> 0x12;
  uVar2 = uVar7 * 0x4000 | uVar12 + uVar3 * -0x10000 >> 0x12;
  uVar18 = uVar3 * -0x40000000;
  uVar14 = uVar14 << 0x1c;
  uVar16 = uVar16 | uVar8 << 0x10;
  uVar22 = uVar22 | uVar17 << 0x10;
  bVar1 = uVar4 - uVar16 < (uint32_t)(uVar22 <= uVar2);
  uVar8 = uVar4;
  if (uVar16 < uVar4 || bVar1) {
    uVar8 = (uVar4 - uVar16) - (uint32_t)(uVar22 > uVar2);
    uVar2 = uVar2 - uVar22;
  }
  uVar3 = uVar3 * -0x80000000;
  bVar23 = CARRY4(uVar2,uVar2) || CARRY4(uVar2 * 2,(uint32_t)CARRY4(uVar18,uVar18));
  uVar2 = uVar2 * 2 + (uint32_t)CARRY4(uVar18,uVar18);
  bVar24 = CARRY4(uVar8 * 2,(uint32_t)bVar23);
  bVar25 = CARRY4(uVar8,uVar8) || bVar24;
  uVar17 = uVar8 * 2 + (uint32_t)bVar23;
  bVar23 = bVar25 < (uVar16 < uVar17 || uVar17 - uVar16 < (uint32_t)(uVar22 <= uVar2));
  if ((CARRY4(uVar8,uVar8) || bVar24) || bVar23) {
    uVar17 = (uVar17 - uVar16) - (uint32_t)(uVar22 > uVar2);
    uVar2 = uVar2 - uVar22;
  }
  bVar26 = CARRY4(uVar2,uVar2) || CARRY4(uVar2 * 2,(uint32_t)CARRY4(uVar3,uVar3));
  uVar2 = uVar2 * 2 + (uint32_t)CARRY4(uVar3,uVar3);
  bVar24 = CARRY4(uVar17 * 2,(uint32_t)bVar26);
  bVar27 = CARRY4(uVar17,uVar17) || bVar24;
  uVar3 = uVar17 * 2 + (uint32_t)bVar26;
  bVar26 = bVar27 < (uVar16 < uVar3 || uVar3 - uVar16 < (uint32_t)(uVar22 <= uVar2));
  if ((CARRY4(uVar17,uVar17) || bVar24) || bVar26) {
    uVar3 = (uVar3 - uVar16) - (uint32_t)(uVar22 > uVar2);
    uVar2 = uVar2 - uVar22;
  }
  if (uVar3 != 0 || uVar2 != 0) {
    uVar14 = uVar14 | 1;
  }
  uVar2 = (((uint32_t)(uVar16 < uVar4 || bVar1) * 2 + (uint32_t)(bVar25 || bVar23)) * 2 +
          (uint32_t)(bVar27 || bVar26)) * 0x10000000;
  uVar3 = uVar5 + CARRY4(uVar14,uVar2);
  iVar11 = uVar19 * 0x10000 + uVar20 * 8 + (uVar13 >> 0x1a) +
           (uint32_t)CARRY4(uVar21 * 0x400000,uVar6 * 0x200) + (uint32_t)CARRY4(uVar9,uVar10) +
           (uint32_t)CARRY4(uVar5,(uint32_t)CARRY4(uVar14,uVar2));
  if (-1 < iVar11) {
    return CONCAT44(iVar11 * 2 +
                    (uint32_t)(CARRY4(uVar3,uVar3) ||
                          CARRY4(uVar3 * 2,(uint32_t)CARRY4(uVar14 + uVar2,uVar14 + uVar2))),argument_1) &
           0xffffffff80000000;
  }
  return CONCAT44(iVar11,argument_1) & 0xffffffff80000000;
}

/* Entree 0x0083485C | offset 0x2685C | 220 octets identifies
 * FUN_0083485c
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint64_t FUN_0083485c(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  uint32_t unaff_r6;
  int unaff_r10;
  int unaff_r11;
  bool bVar6;

  uVar4 = argument_4;
  if ((int)argument_4 < 0) {
    unaff_r6 = (unaff_r6 | unaff_r6 << 0x10) >> 0x10;
    if ((int)argument_4 < -0x3f) {
      unaff_r6 = (unaff_r6 | argument_3 | (unaff_r6 | argument_3) << 0x10) >> 0x10 | argument_2;
      if ((int)argument_4 < -0x40) {
        unaff_r6 = (unaff_r6 | unaff_r6 << 0x10) >> 0x10;
      }
      uVar4 = 0;
      argument_3 = 0;
      argument_2 = 0;
    }
    else {
      uVar5 = argument_4;
      if ((int)argument_4 < -0x1f) {
        unaff_r6 = unaff_r6 | argument_3;
        uVar5 = argument_4 + 0x20;
        argument_2 = 0;
        argument_3 = argument_2;
      }
      uVar1 = -uVar5;
      uVar4 = 0;
      if (uVar1 != 0) {
        unaff_r6 = (unaff_r6 | unaff_r6 << 0x10) >> 0x10 | argument_3 << (uVar5 + 0x20 & 0xff);
        uVar5 = argument_2 << (uVar5 + 0x20 & 0xff);
        argument_2 = argument_2 >> (uVar1 & 0xff);
        uVar4 = 0;
        argument_3 = argument_3 >> (uVar1 & 0xff) | uVar5;
      }
    }
  }
  if (((unaff_r6 & 0x7fffffff) != 0) || ((unaff_r6 & 0x80000000) != 0)) {
    uVar2 = 0x10;
    uVar3 = 0x10;
    if ((unaff_r10 != 0) && ((int)argument_4 < 1)) {
      uVar2 = 0x18;
      uVar3 = 0x18;
    }
    FUN_00836054(uVar2,uVar3);
    bVar6 = unaff_r11 != -1 && 0xfffffffe < argument_3;
    if (unaff_r11 != -1 && 0xfffffffe < argument_3) {
      bVar6 = 0xfffffffe < argument_2;
      argument_2 = argument_2 + 1;
    }
    if (bVar6 != false) {
      argument_2 = 0x80000000;
    }
    uVar4 = uVar4 + bVar6;
  }
  return CONCAT44(argument_2,uVar4 | argument_1 & 0x80000000);
}

/* Entree 0x00834938 | offset 0x26938 | 42 octets identifies
 * FUN_00834938
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
void FUN_00834938(int *argument_1,int *argument_2)
{
  if ((argument_1[1] & ~(*argument_1 << 1)) < 0 && (argument_2[1] & ~(*argument_2 << 1)) < 0) {
    FUN_00834524(*argument_1,argument_1[1],argument_1[2]);
    FUN_0083485c();
  }
  return;
}

/* Entree 0x00834962 | offset 0x26962 | 42 octets identifies
 * FUN_00834962
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
void FUN_00834962(uint32_t *argument_1,uint32_t *argument_2)
{
  if ((*argument_1 & 0x40000000) == 0 && (*argument_2 & 0x40000000) == 0) {
    FUN_0083498c(*argument_1,argument_1[1],argument_1[2]);
    FUN_0083485c();
  }
  return;
}

/* Entree 0x0083498C | offset 0x2698C | 580 octets identifies
 * FUN_0083498c
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint64_t FUN_0083498c(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t unaff_r4;
  uint32_t unaff_r5;
  uint32_t uVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  int iVar8;
  uint32_t uVar9;
  uint32_t uVar10;
  uint32_t uVar11;
  uint32_t uVar12;
  uint32_t uVar13;
  uint32_t uVar14;
  uint32_t uVar15;
  uint32_t uVar16;
  uint32_t uVar17;
  bool bVar18;
  bool bVar19;

  argument_1 = argument_1 ^ argument_4;
  if (argument_3 == 0) {
    if (unaff_r5 == 0) {
      uVar5 = unaff_r4 >> 0x10;
      uVar6 = argument_2 >> 0x10;
      uVar14 = unaff_r4 & ~(uVar5 << 0x10);
      argument_2 = argument_2 & ~(uVar6 << 0x10);
      uVar7 = uVar14 * uVar6;
      uVar14 = argument_2 * uVar14;
      argument_2 = uVar5 * argument_2;
      uVar3 = uVar7 * 0x10000;
      uVar1 = uVar14 + uVar3;
      uVar2 = argument_2 * 0x10000;
      uVar4 = uVar1 + uVar2;
      iVar8 = uVar5 * uVar6 + (uVar7 >> 0x10) + (uint32_t)CARRY4(uVar14,uVar3) +
              (argument_2 >> 0x10) + (uint32_t)CARRY4(uVar1,uVar2);
      if (-1 < iVar8) {
        return CONCAT44(iVar8 * 2 + (uint32_t)CARRY4(uVar4,uVar4),argument_1) & 0xffffffff80000000;
      }
      return CONCAT44(iVar8,argument_1) & 0xffffffff80000000;
    }
    uVar4 = argument_2 >> 0x10;
    uVar12 = unaff_r4 >> 0x10;
    argument_2 = argument_2 & ~(uVar4 << 0x10);
    uVar15 = unaff_r4 & ~(uVar12 << 0x10);
    uVar5 = uVar15 * argument_2;
    uVar15 = uVar4 * uVar15;
    uVar3 = argument_2 * uVar12 * 0x10000;
    uVar6 = uVar5 + uVar3;
    uVar13 = unaff_r5 >> 0x10;
    uVar2 = uVar15 * 0x10000;
    uVar7 = uVar6 + uVar2;
    uVar16 = unaff_r5 & ~(uVar13 << 0x10);
    uVar9 = uVar16 * argument_2;
    uVar16 = uVar4 * uVar16;
    uVar14 = argument_2 * uVar13 * 0x10000;
    uVar10 = uVar9 + uVar14;
    uVar1 = uVar16 * 0x10000;
    uVar11 = uVar10 + uVar1;
    uVar14 = uVar4 * uVar13 + (argument_2 * uVar13 >> 0x10) + (uint32_t)CARRY4(uVar9,uVar14) +
             (uVar16 >> 0x10) + (uint32_t)CARRY4(uVar10,uVar1);
    uVar1 = uVar14 + uVar7;
    iVar8 = uVar4 * uVar12 + (argument_2 * uVar12 >> 0x10) + (uint32_t)CARRY4(uVar5,uVar3) +
            (uVar15 >> 0x10) + (uint32_t)CARRY4(uVar6,uVar2) + (uint32_t)CARRY4(uVar14,uVar7);
    if (-1 < iVar8) {
      return CONCAT44(iVar8 * 2 +
                      (uint32_t)(CARRY4(uVar1,uVar1) || CARRY4(uVar1 * 2,(uint32_t)CARRY4(uVar11,uVar11))),
                      argument_1) & 0xffffffff80000000;
    }
    return CONCAT44(iVar8,argument_1) & 0xffffffff80000000;
  }
  if (unaff_r5 == 0) {
    uVar7 = unaff_r4 >> 0x10;
    uVar13 = argument_2 >> 0x10;
    uVar9 = unaff_r4 & ~(uVar7 << 0x10);
    argument_2 = argument_2 & ~(uVar13 << 0x10);
    uVar4 = argument_2 * uVar9;
    argument_2 = uVar7 * argument_2;
    uVar3 = uVar9 * uVar13 * 0x10000;
    uVar5 = uVar4 + uVar3;
    uVar15 = argument_3 >> 0x10;
    uVar2 = argument_2 * 0x10000;
    uVar6 = uVar5 + uVar2;
    argument_3 = argument_3 & ~(uVar15 << 0x10);
    uVar10 = argument_3 * uVar9;
    argument_3 = uVar7 * argument_3;
    uVar14 = uVar9 * uVar15 * 0x10000;
    uVar11 = uVar10 + uVar14;
    uVar1 = argument_3 * 0x10000;
    uVar12 = uVar11 + uVar1;
    uVar1 = uVar7 * uVar15 + (uVar9 * uVar15 >> 0x10) + (uint32_t)CARRY4(uVar10,uVar14) +
            (argument_3 >> 0x10) + (uint32_t)CARRY4(uVar11,uVar1);
    uVar14 = uVar1 + uVar6;
    iVar8 = uVar7 * uVar13 + (uVar9 * uVar13 >> 0x10) + (uint32_t)CARRY4(uVar4,uVar3) +
            (argument_2 >> 0x10) + (uint32_t)CARRY4(uVar5,uVar2) + (uint32_t)CARRY4(uVar1,uVar6);
    if (-1 < iVar8) {
      return CONCAT44(iVar8 * 2 +
                      (uint32_t)(CARRY4(uVar14,uVar14) || CARRY4(uVar14 * 2,(uint32_t)CARRY4(uVar12,uVar12))
                            ),argument_1) & 0xffffffff80000000;
    }
    return CONCAT44(iVar8,argument_1) & 0xffffffff80000000;
  }
  uVar1 = argument_2 >> 0x10;
  uVar4 = unaff_r4 >> 0x10;
  uVar11 = argument_2 & ~(uVar1 << 0x10);
  uVar9 = unaff_r4 & ~(uVar4 << 0x10);
  uVar5 = uVar11 * uVar4;
  uVar11 = uVar9 * uVar11;
  uVar9 = uVar1 * uVar9;
  uVar3 = uVar5 * 0x10000;
  uVar12 = uVar11 + uVar3;
  uVar15 = argument_3 >> 0x10;
  uVar2 = uVar9 * 0x10000;
  uVar13 = uVar12 + uVar2;
  uVar6 = unaff_r5 >> 0x10;
  uVar16 = argument_3 & ~(uVar15 << 0x10);
  uVar10 = unaff_r5 & ~(uVar6 << 0x10);
  uVar7 = uVar16 * uVar6;
  uVar16 = uVar10 * uVar16;
  uVar10 = uVar15 * uVar10;
  uVar14 = uVar7 * 0x10000;
  uVar17 = uVar16 + uVar14;
  uVar7 = uVar15 * uVar6 + (uVar7 >> 0x10) + (uint32_t)CARRY4(uVar16,uVar14);
  iVar8 = 0;
  uVar14 = uVar10 * 0x10000;
  uVar15 = uVar17 + uVar14;
  uVar6 = uVar7 + (uVar10 >> 0x10) + (uint32_t)CARRY4(uVar17,uVar14);
  uVar14 = uVar13 + uVar6;
  uVar2 = uVar1 * uVar4 + (uVar5 >> 0x10) + (uint32_t)CARRY4(uVar11,uVar3) +
          (uVar9 >> 0x10) + (uint32_t)CARRY4(uVar12,uVar2) + (uint32_t)CARRY4(uVar13,uVar6);
  uVar4 = uVar14 + uVar15;
  uVar1 = uVar14 + uVar2 + CARRY4(uVar14,uVar15);
  bVar19 = argument_3 <= argument_2;
  argument_2 = argument_2 - argument_3;
  bVar18 = argument_2 == 0;
  uVar3 = 0;
  if (!bVar19) {
    uVar3 = 0xffffffff;
    iVar8 = unaff_r4 - unaff_r5;
  }
  if (!bVar18) {
    bVar19 = unaff_r4 <= unaff_r5;
    uVar7 = unaff_r5 - unaff_r4;
    bVar18 = uVar7 == 0;
  }
  if (bVar18) {
    uVar3 = 0;
  }
  if (!bVar19) {
    uVar3 = ~uVar3;
    iVar8 = iVar8 - argument_2;
  }
  uVar9 = argument_2 >> 0x10;
  argument_2 = argument_2 & ~(uVar9 << 0x10);
  uVar12 = uVar7 >> 0x10;
  uVar7 = uVar7 & ~(uVar12 << 0x10);
  uVar13 = argument_2 * uVar12;
  argument_2 = uVar7 * argument_2;
  uVar7 = uVar9 * uVar7;
  uVar5 = uVar13 * 0x10000;
  uVar10 = argument_2 + uVar5;
  uVar6 = uVar7 * 0x10000;
  uVar11 = uVar10 + uVar6;
  uVar5 = uVar9 * uVar12 + iVar8 + (uVar13 >> 0x10) + (uint32_t)CARRY4(argument_2,uVar5) +
          (uVar7 >> 0x10) + (uint32_t)CARRY4(uVar10,uVar6);
  uVar6 = uVar1 + uVar5 + CARRY4(uVar4,uVar11);
  iVar8 = uVar3 + uVar2 + (CARRY4(uVar14,uVar2) ||
                          CARRY4(uVar14 + uVar2,(uint32_t)CARRY4(uVar14,uVar15))) +
          (uint32_t)(CARRY4(uVar1,uVar5) || CARRY4(uVar1 + uVar5,(uint32_t)CARRY4(uVar4,uVar11)));
  uVar3 = uVar4 + uVar11 | (uVar15 | uVar15 * 4) >> 2;
  if (-1 < iVar8) {
    return CONCAT44(iVar8 * 2 +
                    (uint32_t)(CARRY4(uVar6,uVar6) || CARRY4(uVar6 * 2,(uint32_t)CARRY4(uVar3,uVar3))),
                    argument_1) & 0xffffffff80000000;
  }
  return CONCAT44(iVar8,argument_1) & 0xffffffff80000000;
}

/* Entree 0x00834BD8 | offset 0x26BD8 | 48 octets identifies
 * FUN_00834bd8
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint32_t FUN_00834bd8(int argument_1,uint32_t argument_2)
{
  uint32_t uVar1;

  uVar1 = 0;
  if (argument_1 != 0 || (argument_2 & 0xfffff) != 0) {
    uVar1 = 4;
  }
  if ((argument_2 & 0x7fffffff) >> 0x14 != 0) {
    uVar1 = uVar1 | 1;
  }
  if ((argument_2 & 0x7fffffff) >> 0x14 == 0x7ff) {
    uVar1 = uVar1 | 2;
  }
  if (uVar1 == 1) {
    uVar1 = 5;
  }
  return uVar1;
}

/* Entree 0x00834C08 | offset 0x26C08 | 14 octets identifies
 * FUN_00834c08
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint32_t FUN_00834c08(int argument_1)
{
  if (argument_1 - 0x30U < 10) {
    return 1;
  }
  return 0;
}

/* Entree 0x00834C18 | offset 0x26C18 | 62 octets identifies
 * FUN_00834c18
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint32_t FUN_00834c18(uint8_t argument_1)
{
  bool bVar1;
  int iVar2;
  uint32_t uVar3;

  if ((*DAT_00834c58 == 0) ||
     (iVar2 = func_0x000268d4(*DAT_00834c58,0xffffffff), uVar3 = 0, iVar2 != 0)) {
    *DAT_00834c5c = argument_1;
    if ((DAT_00200350 & 7) == 0) {
      disableIRQinterrupts();
    }
    else {
      uVar3 = 0;
      bVar1 = (bool)isCurrentModePrivileged();
      if (bVar1) {
        uVar3 = getBasePriority();
      }
      bVar1 = (bool)isCurrentModePrivileged();
      if (bVar1) {
        setBasePriority((DAT_00200350 & 7) << 5);
      }
      *DAT_00834c60 = uVar3;
    }
    uVar3 = 1;
  }
  return uVar3;
}

/* Entree 0x00834C8A | offset 0x26C8A | 42 octets identifies
 * FUN_00834c8a
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
bool FUN_00834c8a(uint32_t argument_1,uint32_t argument_2)
{
  int iVar1;
  bool bVar2;

  iVar1 = FUN_00834c18(7);
  bVar2 = false;
  if (iVar1 != 0) {
    iVar1 = FUN_00834cb4(argument_1,argument_2);
    bVar2 = iVar1 == 1;
    FUN_00834d68(7);
  }
  return bVar2;
}
