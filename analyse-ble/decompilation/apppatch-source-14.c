/* Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015
 * AppPatch | 0x008282AA à 0x00829500
 * Relevé de décompilation C en ordre d'adresse.
 * Les références externes et les types reconstruits demandent
 * les images et les observations de l'analyse pour interprétation.
 * Voir README.md, index-routines.tsv et ../pseudo-source-ble.c.
 */

#include <stdbool.h>
#include <stdint.h>

/* Entree 0x008282AA | offset 0x1A2AA | 336 octets identifies
 * FUN_008282aa
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint32_t FUN_008282aa(char *argument_1)
{
  int iVar1;
  char cVar2;
  int iVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  uint16_t extraout_r2;
  uint8_t extraout_r3;
  uint64_t uVar6;
  uint8_t local_38;
  uint8_t local_37;
  uint8_t local_36;
  char local_35;
  char local_34;
  char local_33;
  char local_32;
  uint8_t local_31;
  uint8_t auStack_30 [36];

  func_0x0005a060(&local_38,0x2c);
  local_38 = 0x13;
  cVar2 = *argument_1;
  if (cVar2 == '\x02') {
    local_37 = 1;
    local_36 = 0;
    cVar2 = '\x03';
  }
  else {
    if (cVar2 == '\x01') {
      local_37 = 1;
    }
    else {
      if (cVar2 != '\0') {
        return 3;
      }
      local_37 = 0;
    }
    if (argument_1[7] == '\x02') {
      iVar3 = FUN_0082829e(argument_1[8]);
      if (iVar3 == 0) {
        return 3;
      }
      local_36 = local_36 | 1;
      local_35 = argument_1[8];
    }
    if (argument_1[1] == '\x01') {
      iVar3 = FUN_0082829e(argument_1[2]);
      if (iVar3 == 0) {
        return 3;
      }
      local_36 = local_36 | 4;
      local_34 = argument_1[2];
    }
    if (argument_1[5] == '\x01') {
      iVar3 = FUN_0082829e(argument_1[6]);
      if (iVar3 == 0) {
        return 3;
      }
      local_36 = local_36 | 8;
      local_33 = argument_1[6];
    }
    if (argument_1[3] == '\x01') {
      iVar3 = FUN_0082829e(argument_1[4]);
      if (iVar3 == 0) {
        return 3;
      }
      local_36 = local_36 | 0x10;
      local_32 = argument_1[4];
    }
    cVar2 = '\a';
    if (argument_1[7] == '\x01') {
      if (10 < (uint8_t)argument_1[9] - 1) {
        return 3;
      }
      local_36 = local_36 | 2;
      local_31 = argument_1[9];
      uVar5 = 0;
      while (uVar5 < local_31) {
        iVar3 = *DAT_008284e0 + (uint32_t)(uint8_t)argument_1[uVar5 * 2 + 10] * 0x30;
        if (*(char *)(iVar3 + 1) != '\x02') {
          return 2;
        }
        uVar6 = FUN_0082829e(argument_1[uVar5 * 2 + 0xb],uVar5,*(uint16_t *)(iVar3 + 0x10));
        iVar3 = (int)((uint64_t)uVar6 >> 0x20);
        if ((int)uVar6 == 0) {
          return 3;
        }
        iVar1 = iVar3 * 3;
        auStack_30[iVar1] = (char)extraout_r2;
        auStack_30[iVar1 + 1] = (char)((uint16_t)extraout_r2 >> 8);
        auStack_30[iVar1 + 2] = extraout_r3;
        uVar5 = iVar3 + 1U & 0xff;
      }
      cVar2 = local_31 * '\x03' + '\b';
    }
  }
  iVar3 = func_0x000214ec(0xfd80,cVar2,&local_38);
  if (iVar3 == 0) {
    uVar4 = 7;
  }
  else {
    uVar4 = 0;
  }
  return uVar4;
}

/* Entree 0x00828522 | offset 0x1A522 | 42 octets identifies
 * FUN_00828522
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
void FUN_00828522(int argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  uint32_t local_10;

  local_10 = argument_4;
  if (argument_1 == 0) {
    *DAT_008288ec = *DAT_008288ec & 0xf1;
    func_0x0004cec2(0xfc);
  }
  if ((code *)*DAT_008288f0 != (code *)0x0) {
    local_10 = CONCAT22(local_10._2_2_,(short)argument_1);
    (*(code *)*DAT_008288f0)(0xa5,&local_10);
  }
  return;
}

/* Entree 0x00828670 | offset 0x1A670 | 116 octets identifies
 * FUN_00828670
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 1 appels directs, 0 retours.
 */

/* Entree 0x008286E4 | offset 0x1A6E4 | 24 octets identifies
 * FUN_008286e4
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 0 repères de boucle, 1 appels directs, 1 retours.
 */

/* Entree 0x008286FC | offset 0x1A6FC | 22 octets identifies
 * FUN_008286fc
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 1 appels directs, 0 retours.
 */

/* Entree 0x00828760 | offset 0x1A760 | 132 octets identifies
 * FUN_00828760
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint32_t FUN_00828760(char *argument_1,int argument_2,uint32_t argument_3,uint32_t argument_4)
{
  uint16_t uVar1;
  uint16_t *puVar2;
  uint16_t *puVar3;
  uint16_t *puVar4;
  int iVar5;

  puVar2 = DAT_0082891c;
  if (argument_1 != (char *)0x0) {
    if (*argument_1 == '\x01') {
      if ((int)(uint32_t)(uint8_t)argument_1[1] <= (int)(*DAT_00828920 - 1)) {
        uVar1 = *DAT_0082891c;
        func_0x0005a01c(argument_2);
        puVar4 = DAT_00828928;
        puVar3 = DAT_00828924;
        for (iVar5 = 0; iVar5 < (int)(uint32_t)(uVar1 >> 2); iVar5 = iVar5 + 1) {
          func_0x00051028(argument_2 + iVar5 * 4,(uint32_t)*puVar4 + (uint32_t)*puVar3 + iVar5 * 4 & 0xffff,
                          *puVar2,4,argument_1[1]);
        }
        return 1;
      }
      iVar5 = DAT_00828918 + 0x20;
    }
    else {
      iVar5 = DAT_00828918 + 0x48;
    }
    func_0x00007a5e(DAT_008288f4 + -2,iVar5,0,DAT_008288f4 + -2,argument_4);
  }
  return 0;
}

/* Entree 0x008287E4 | offset 0x1A7E4 | 264 octets identifies
 * FUN_008287e4
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint32_t FUN_008287e4(char *argument_1)
{
  uint8_t bVar1;
  uint16_t uVar2;
  int iVar3;
  uint32_t uVar4;
  uint8_t auStack_98 [16];
  uint32_t local_88;
  uint16_t local_84;
  char local_82;
  char local_81;
  char local_80 [32];
  char local_60 [32];
  uint8_t auStack_40 [21];
  char local_2b;
  uint8_t auStack_28 [21];
  char local_13;

  if (argument_1 == (char *)0x0) {
    return 0;
  }
  iVar3 = func_0x000511d0(argument_1 + 8,argument_1[1]);
  if ((iVar3 == 0) && (bVar1 = argument_1[0xf], (bVar1 & 1) != 0)) {
    *argument_1 = '\x01';
    uVar2 = *(uint16_t *)(argument_1 + 2);
    *(uint16_t *)(argument_1 + 2) = uVar2 | 1;
    if ((int)((uint32_t)bVar1 << 0x1e) < 0) {
      *(uint16_t *)(argument_1 + 2) = uVar2 | 0x81;
    }
    if ((int)((uint32_t)bVar1 << 0x1d) < 0) {
      argument_1[4] = '\x01';
    }
  }
  else if (*argument_1 != '\x01') {
    return 1;
  }
  iVar3 = func_0x00051254(local_80,argument_1[1]);
  if ((iVar3 == 0) && (local_80[0] != '\0')) {
    *(uint16_t *)(argument_1 + 2) = *(uint16_t *)(argument_1 + 2) | 2;
  }
  iVar3 = func_0x000512e6(local_60,argument_1[1]);
  if ((iVar3 == 0) && (local_60[0] != '\0')) {
    *(uint16_t *)(argument_1 + 2) = *(uint16_t *)(argument_1 + 2) | 4;
  }
  iVar3 = func_0x000513c2(auStack_98,argument_1[1]);
  if ((iVar3 == 0) && (local_81 != '\0')) {
    *(uint32_t *)(argument_1 + 0x10) = local_88;
    *(uint16_t *)(argument_1 + 0x14) = local_84;
    argument_1[0x16] = local_82;
    *(uint16_t *)(argument_1 + 2) = *(uint16_t *)(argument_1 + 2) | 8;
  }
  iVar3 = func_0x00051554(auStack_40,argument_1[1]);
  if ((iVar3 == 0) && (local_2b != '\0')) {
    *(uint16_t *)(argument_1 + 2) = *(uint16_t *)(argument_1 + 2) | 0x10;
  }
  iVar3 = func_0x0005162e(auStack_28,argument_1[1]);
  if ((iVar3 == 0) && (local_13 != '\0')) {
    *(uint16_t *)(argument_1 + 2) = *(uint16_t *)(argument_1 + 2) | 0x20;
  }
  iVar3 = func_0x00051718(argument_1[1]);
  if (iVar3 != 0) {
    *(uint16_t *)(argument_1 + 2) = *(uint16_t *)(argument_1 + 2) | 0x40;
  }
  uVar4 = func_0x00007dd8(DAT_00828910,argument_1 + 8);
  func_0x00007a5e(DAT_008288f4,DAT_00828918 + 0x7c,5,argument_1[1],uVar4,argument_1[0xe],
                  *(uint16_t *)(argument_1 + 2),argument_1[4]);
  return 1;
}

/* Entree 0x0082892C | offset 0x1A92C | 214 octets identifies
 * FUN_0082892c
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint64_t FUN_0082892c(uint32_t argument_1,uint32_t *argument_2,uint8_t *argument_3,uint32_t argument_4)
{
  uint16_t uVar1;
  uint16_t *puVar2;
  uint32_t uVar3;
  uint8_t uVar4;
  int iVar5;
  int iVar6;
  bool bVar7;
  uint32_t *local_28;
  uint8_t *local_24;
  uint32_t local_20;

  puVar2 = DAT_00828b58;
  *argument_3 = 0;
  uVar3 = DAT_00828b5c;
  iVar6 = DAT_00828b60;
  local_28 = argument_2;
  local_24 = argument_3;
  local_20 = argument_4;
  if (argument_1 == *puVar2) {
    local_24 = (uint8_t *)*argument_2;
    local_20._2_1_ = (uint8_t)((uint32_t)argument_2[1] >> 0x10);
    uVar4 = local_20._2_1_;
    local_20 = argument_2[1];
    iVar6 = func_0x0005018e(&local_24,uVar4);
    if (iVar6 == 0) {
      iVar6 = func_0x0005084e(&local_24,local_20._2_1_);
      if (iVar6 == 0) {
        bVar7 = (int)((local_20 >> 0x18) << 0x1d) < 0;
        iVar6 = func_0x000502c0(&local_24,local_20._2_1_,bVar7);
        if (iVar6 == 0) {
          iVar6 = func_0x000507a0();
          if (iVar6 != 0) {
            func_0x0004c16c(*(uint8_t *)(iVar6 + 1));
            iVar6 = func_0x000502c0(&local_24,local_20._2_1_,bVar7);
            if (iVar6 != 0) goto LAB_008289ba;
          }
          iVar6 = DAT_00828b60 + 0xa4;
        }
        else {
LAB_008289ba:
          local_28 = (uint32_t *)(uint32_t)*(uint8_t *)(iVar6 + 1);
          uVar1 = *puVar2;
          iVar5 = func_0x00050fe8(argument_2,*DAT_00828b64 + *DAT_00828b68,uVar1,(char)uVar1);
          if (iVar5 == 0) {
            func_0x00050e1a(1,*(uint8_t *)(iVar6 + 1));
            FUN_008287e4(iVar6);
            goto LAB_008289e4;
          }
          iVar6 = DAT_00828b60 + 100;
        }
        goto LAB_008289dc;
      }
    }
    iVar5 = DAT_00828b60;
    *argument_3 = 1;
    func_0x00007a5e(uVar3,iVar5 + 0x34,0);
  }
  else {
LAB_008289dc:
    func_0x00007a5e(uVar3,iVar6,0);
    iVar6 = 0;
  }
LAB_008289e4:
  return CONCAT44(local_28,iVar6);
}

/* Entree 0x00828A02 | offset 0x1AA02 | 28 octets identifies
 * FUN_00828a02
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
void FUN_00828a02(uint16_t argument_1)
{
  uint16_t local_48 [2];
  uint16_t local_44;

  local_48[0] = 0x1d0;
  local_44 = argument_1;
  func_0x000213f2(local_48,1);
  return;
}

/* Entree 0x00828A1E | offset 0x1AA1E | 46 octets identifies
 * FUN_00828a1e
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint32_t FUN_00828a1e(int argument_1)
{
  int iVar1;

  iVar1 = func_0x0004da18(DAT_00828b6c,argument_1);
  if (iVar1 == 0) {
    return 4;
  }
  iVar1 = FUN_00828a02(*(uint16_t *)(*DAT_00828b70 + argument_1 * 0x30 + 0x10));
  if (iVar1 != 0) {
    return 0;
  }
  return 7;
}

/* Entree 0x00828A4C | offset 0x1AA4C | 66 octets identifies
 * FUN_00828a4c
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint64_t
FUN_00828a4c(uint16_t *argument_1,uint32_t argument_2,uint32_t argument_3,uint8_t *argument_4)
{
  int *piVar1;
  int iVar2;
  uint8_t local_20;
  uint8_t uStack_1f;
  uint16_t local_1e;
  uint8_t local_1c;
  uint8_t uStack_1b;
  uint16_t local_1a;
  uint32_t local_18;
  uint8_t *local_14;

  piVar1 = DAT_00828b74;
  local_1c = (uint8_t)argument_2;
  uStack_1b = (uint8_t)((uint32_t)argument_2 >> 8);
  local_1a = (uint16_t)((uint32_t)argument_2 >> 0x10);
  local_20 = SUB41(argument_1,0);
  uStack_1f = (uint8_t)((uint32_t)argument_1 >> 8);
  local_1e = (uint16_t)((uint32_t)argument_1 >> 0x10);
  if ((*DAT_00828b74 != 0) &&
     (local_18 = argument_3, local_14 = argument_4, iVar2 = func_0x0004d8f4(argument_1[1]), iVar2 != 0)) {
    local_20 = *(uint8_t *)(iVar2 + 3);
    local_1e = *argument_1;
    local_1c = *(uint8_t *)(argument_1 + 2);
    local_1a = argument_1[3];
    local_18 = CONCAT22(local_18._2_2_,argument_1[4]);
    local_14 = &local_20;
    (*(code *)*piVar1)(0x1b,&local_14);
  }
  return CONCAT26(local_1a,CONCAT15(uStack_1b,
                                    CONCAT14(local_1c,CONCAT22(local_1e,CONCAT11(uStack_1f,local_20)
                                                              ))));
}

/* Entree 0x00828A8E | offset 0x1AA8E | 28 octets identifies
 * FUN_00828a8e
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
bool FUN_00828a8e(int argument_1)
{
  bool bVar1;

  bVar1 = *(short *)(argument_1 + 2) == 0x1d1;
  if (bVar1) {
    FUN_00828a4c(argument_1 + 4);
  }
  return bVar1;
}

/* Entree 0x00828B78 | offset 0x1AB78 | 10 octets identifies
 * FUN_00828b78
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
int FUN_00828b78(void)
{
  int iVar1;

  iVar1 = FUN_008296ac();
  return iVar1 + 4;
}

/* Entree 0x00828B88 | offset 0x1AB88 | 38 octets identifies
 * FUN_00828b88
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint64_t FUN_00828b88(uint32_t argument_1,int argument_2,uint32_t argument_3)
{
  if ((int)(argument_3 - 0x20) < 0) {
    return CONCAT44(argument_2 >> (argument_3 & 0xff),
                    argument_1 >> (argument_3 & 0xff) | argument_2 << (0x20 - argument_3 & 0xff));
  }
  return CONCAT44(argument_2 >> 0x1f,argument_2 >> (argument_3 - 0x20 & 0xff));
}

/* Entree 0x00828BB0 | offset 0x1ABB0 | 32 octets identifies
 * FUN_00828bb0
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint32_t FUN_00828bb0(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  uint32_t uVar1;
  uint32_t local_10;
  uint32_t uStack_c;

  local_10 = argument_1;
  uStack_c = argument_4;
  uVar1 = FUN_00829e92(argument_2,&local_10,argument_3,DAT_00828bd0 + 0x828bba);
  FUN_00829eb8(0,&local_10);
  return uVar1;
}

/* Entree 0x00828BD4 | offset 0x1ABD4 | 38 octets identifies
 * FUN_00828bd4
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint32_t FUN_00828bd4(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  uint32_t uVar1;
  uint32_t local_20;
  uint32_t uStack_1c;
  uint32_t uStack_8;
  uint32_t uStack_4;

  local_20 = argument_1;
  uStack_1c = argument_4;
  uStack_8 = argument_3;
  uStack_4 = argument_4;
  uVar1 = FUN_00829e92(argument_2,&local_20,&uStack_8,DAT_00828bfc + 0x828be0);
  FUN_00829eb8(0,&local_20);
  return uVar1;
}

/* Entree 0x00828C00 | offset 0x1AC00 | 44 octets identifies
 * FUN_00828c00
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
void FUN_00828c00(uint32_t *argument_1)
{
  uint32_t uVar1;
  uint32_t uVar2;

  uVar1 = argument_1[6];
  if ((int)(*argument_1 << 0x1b) < 0) {
    uVar2 = 0x30;
  }
  else {
    uVar2 = 0x20;
  }
  if ((*argument_1 & 1) != 0) {
    return;
  }
  while (uVar1 = uVar1 - 1, -1 < (int)uVar1) {
    (*(code *)argument_1[1])(uVar2,argument_1[2]);
    argument_1[8] = argument_1[8] + 1;
  }
  return;
}

/* Entree 0x00828C2C | offset 0x1AC2C | 34 octets identifies
 * FUN_00828c2c
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
void FUN_00828c2c(uint8_t *argument_1)
{
  int iVar1;

  iVar1 = *(int *)(argument_1 + 0x18);
  if ((*argument_1 & 1) == 0) {
    return;
  }
  while (iVar1 = iVar1 + -1, -1 < iVar1) {
    (**(code **)(argument_1 + 4))(0x20,*(uint32_t *)(argument_1 + 8));
    *(int *)(argument_1 + 0x20) = *(int *)(argument_1 + 0x20) + 1;
  }
  return;
}

/* Entree 0x00828C4E | offset 0x1AC4E | 18 octets identifies
 * FUN_00828c4e
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
int FUN_00828c4e(int argument_1,int *argument_2)
{
  if (*argument_2 << 0x15 < 0) {
    argument_1 = (int)(char)argument_1;
  }
  else if (*argument_2 << 0x17 < 0) {
    return (int)(short)argument_1;
  }
  return argument_1;
}

/* Entree 0x00828C60 | offset 0x1AC60 | 18 octets identifies
 * FUN_00828c60
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint32_t FUN_00828c60(uint32_t argument_1,int *argument_2)
{
  if (*argument_2 << 0x15 < 0) {
    argument_1 = argument_1 & 0xff;
  }
  else if (*argument_2 << 0x17 < 0) {
    return argument_1 & 0xffff;
  }
  return argument_1;
}

/* Entree 0x00828C72 | offset 0x1AC72 | 82 octets identifies
 * FUN_00828c72
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
void FUN_00828c72(uint8_t *argument_1,uint8_t *argument_2,uint32_t argument_3)
{
  uint32_t uVar1;
  uint8_t *puVar2;

  if (argument_3 == 1) {
    uVar1 = 1;
  }
  else {
    if ((int)((uint32_t)*argument_1 << 0x1a) < 0) {
      argument_3 = *(uint32_t *)(argument_1 + 0x1c);
    }
    for (uVar1 = 0; (uVar1 < argument_3 && (argument_2[uVar1] != '\0')); uVar1 = uVar1 + 1) {
    }
  }
  puVar2 = argument_2 + uVar1;
  *(uint32_t *)(argument_1 + 0x18) = *(int *)(argument_1 + 0x18) - uVar1;
  *(uint32_t *)(argument_1 + 0x20) = *(int *)(argument_1 + 0x20) + uVar1;
  FUN_00828c00(argument_1);
  for (; argument_2 < puVar2; argument_2 = argument_2 + 1) {
    (**(code **)(argument_1 + 4))(*argument_2,*(uint32_t *)(argument_1 + 8));
  }
  FUN_00828c2c(argument_1);
  return;
}

/* Entree 0x00828D64 | offset 0x1AD64 | 182 octets identifies
 * FUN_00828d64
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint64_t FUN_00828d64(uint8_t *argument_1,int argument_2,int argument_3,uint32_t argument_4)
{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  int iVar5;
  int iVar6;
  uint32_t *puVar7;
  uint32_t local_38;
  uint32_t uStack_34;
  int local_30;
  uint32_t uStack_2c;

  iVar2 = DAT_00828e1c;
  puVar7 = (uint32_t *)(DAT_00828e1c + 0x828d76);
  iVar6 = 0;
  local_38 = *puVar7;
  uStack_34 = *(uint32_t *)(DAT_00828e1c + 0x828d7a);
  iVar5 = 0;
  local_30 = argument_3;
  uStack_2c = argument_4;
  do {
    if ((((int)((uint32_t)*argument_1 << 0x1a) < 0) && (*(int *)(argument_1 + 0x1c) <= iVar6)) ||
       ((argument_3 <= iVar5 && (*(short *)(argument_2 + iVar5 * 2) == 0)))) goto LAB_00828dbc;
    iVar1 = FUN_0082a090(&local_30,*(uint16_t *)(argument_2 + iVar5 * 2),&local_38);
    if (iVar1 != -1) {
      if (((int)((uint32_t)*argument_1 << 0x1a) < 0) && (*(uint32_t *)(argument_1 + 0x1c) < (uint32_t)(iVar6 + iVar1))
         ) {
LAB_00828dbc:
        *(int *)(argument_1 + 0x18) = *(int *)(argument_1 + 0x18) - iVar6;
        FUN_00828c00(argument_1);
        local_38 = *puVar7;
        uStack_34 = *(uint32_t *)(iVar2 + 0x828d7a);
        for (iVar2 = 0; iVar2 < iVar5; iVar2 = iVar2 + 1) {
          uVar3 = FUN_0082a090(&local_30,*(uint16_t *)(argument_2 + iVar2 * 2),&local_38);
          if (uVar3 != 0xffffffff) {
            for (uVar4 = 0; uVar4 < uVar3; uVar4 = uVar4 + 1) {
              (**(code **)(argument_1 + 4))
                        (*(uint8_t *)((int)&local_30 + uVar4),*(uint32_t *)(argument_1 + 8));
            }
          }
        }
        *(int *)(argument_1 + 0x20) = *(int *)(argument_1 + 0x20) + iVar6;
        FUN_00828c2c(argument_1);
        return CONCAT44(uStack_34,local_38);
      }
      iVar6 = iVar6 + iVar1;
    }
    iVar5 = iVar5 + 1;
  } while( true );
}

/* Entree 0x00828F24 | offset 0x1AF24 | 388 octets identifies
 * FUN_00828f24
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint32_t FUN_00828f24(uint32_t *argument_1,uint32_t *argument_2)
{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  int iVar4;
  uint32_t uVar5;
  int iVar6;
  uint32_t *puVar7;

  iVar1 = DAT_008290a8;
  argument_1[8] = 0;
  while (uVar2 = (*(code *)argument_1[3])(argument_1), uVar2 != 0) {
    if (uVar2 == 0x25) {
      uVar5 = 0;
      while (((uVar2 = (*(code *)argument_1[3])(argument_1), 0x1f < (int)uVar2 && (uVar2 < 0x31)) &&
             (uVar3 = (uint32_t)*(uint8_t *)(iVar1 + uVar2 + 0x828f18), uVar3 != 0))) {
        uVar5 = uVar5 | uVar3;
      }
      if ((int)(uVar5 << 0x1e) < 0) {
        uVar5 = uVar5 & 0xfffffffb;
      }
      argument_1[7] = 0;
      iVar6 = 0;
      argument_1[6] = 0;
      puVar7 = argument_2;
      do {
        if (uVar2 == 0x2a) {
          argument_2 = puVar7 + 1;
          argument_1[iVar6 + 6] = *puVar7;
          uVar2 = (*(code *)argument_1[3])(argument_1);
          if (iVar6 == 1) {
            if ((int)argument_1[7] < 0) {
              uVar5 = uVar5 & 0xffffffdf;
            }
            break;
          }
        }
        else {
          iVar4 = FUN_00834c08(uVar2);
          if (iVar4 != 0) {
            argument_1[iVar6 + 6] = uVar2 - 0x30;
            while( true ) {
              uVar2 = (*(code *)argument_1[3])(argument_1);
              iVar4 = FUN_00834c08();
              if (iVar4 == 0) break;
              argument_1[iVar6 + 6] = (uVar2 + argument_1[iVar6 + 6] * 10) - 0x30;
            }
          }
          argument_2 = puVar7;
          if (iVar6 == 1) break;
        }
        if (uVar2 != 0x2e) break;
        uVar2 = (*(code *)argument_1[3])(argument_1);
        iVar6 = iVar6 + 1;
        uVar5 = uVar5 | 0x20;
        puVar7 = argument_2;
      } while (iVar6 < 2);
      if ((int)argument_1[6] < 0) {
        uVar5 = uVar5 | 1;
        argument_1[6] = -argument_1[6];
      }
      if ((uVar5 & 1) != 0) {
        uVar5 = uVar5 & 0xffffffef;
      }
      if ((uVar2 == 0x6c) || (uVar2 == 0x68)) {
        uVar3 = (*(code *)argument_1[3])(argument_1);
        if (uVar3 == uVar2) {
          if (uVar2 == 0x6c) goto LAB_00829090;
          uVar2 = 0x400;
          goto LAB_00829046;
        }
        if (uVar2 == 0x6c) {
          uVar2 = 0x40;
        }
        else {
          uVar2 = 0x100;
        }
        uVar5 = uVar5 | uVar2;
        uVar2 = uVar3;
      }
      else {
        if (uVar2 != 0x4c) {
          if (uVar2 == 0x6a) {
LAB_00829090:
            uVar2 = 0x80;
            goto LAB_00829046;
          }
          if ((uVar2 != 0x74) && (uVar2 != 0x7a)) goto LAB_0082905c;
        }
        uVar2 = 0;
LAB_00829046:
        uVar5 = uVar5 | uVar2;
        uVar2 = (*(code *)argument_1[3])(argument_1);
      }
LAB_0082905c:
      if (uVar2 == 0) break;
      if (uVar2 - 0x41 < 0x1a) {
        uVar2 = uVar2 + 0x20;
        uVar5 = uVar5 | 0x800;
      }
      *argument_1 = uVar5;
      iVar6 = FUN_0080e410(argument_1,uVar2,argument_2);
      if (iVar6 == 0) goto LAB_00828f48;
      if (iVar6 == 1) {
        argument_2 = argument_2 + 1;
      }
      else {
        argument_2 = (uint32_t *)(((int)argument_2 + 7U & 0xfffffff8) + 8);
      }
    }
    else {
LAB_00828f48:
      (*(code *)argument_1[1])(uVar2,argument_1[2]);
      argument_1[8] = argument_1[8] + 1;
    }
  }
  return argument_1[8];
}

/* Entree 0x008290AC | offset 0x1B0AC | 52 octets identifies
 * FUN_008290ac
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
void FUN_008290ac(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  uint32_t *local_48 [6];
  int local_30;
  int local_2c;
  uint32_t local_24;
  uint32_t local_20;
  uint32_t local_1c;
  uint32_t local_18;
  uint32_t uStack_8;
  uint32_t uStack_4;

  local_48[0] = &uStack_8;
  local_20 = 0xffffffff;
  local_18 = 0;
  local_30 = DAT_008290e0 + 0x8290ca;
  local_2c = DAT_008290e4 + 0x8290d0;
  local_24 = argument_1;
  local_1c = argument_1;
  uStack_8 = argument_3;
  uStack_4 = argument_4;
  FUN_00829fc0(&local_24,argument_2,local_48);
  return;
}

/* Entree 0x008290E8 | offset 0x1B0E8 | 332 octets identifies
 * FUN_008290e8
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
int FUN_008290e8(uint32_t argument_1,uint32_t argument_2,int argument_3,uint32_t *argument_4)
{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t *puVar4;
  int *piVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;

  iVar11 = 0;
  uVar6 = argument_4[1];
  iVar8 = argument_4[2];
  iVar10 = -1;
  do {
    iVar9 = iVar10;
    iVar10 = iVar9 + 1;
    iVar1 = (*(code *)argument_4[6])(argument_2);
    iVar2 = (*(code *)argument_4[8])();
  } while (iVar2 != 0);
  if (iVar1 == -1) {
    return -1;
  }
  uVar7 = uVar6 & 0xfffff9ff;
  iVar2 = iVar8;
  iVar3 = iVar10;
  if (0 < iVar8) {
    if ((int)(uVar6 << 0x19) < 0) {
      if (iVar1 != 0x2b) {
        if (iVar1 != 0x2d) goto LAB_0082914c;
        uVar7 = uVar7 | 0x400;
      }
      iVar10 = iVar9 + 2;
      iVar1 = (*(code *)argument_4[6])(argument_2);
      iVar8 = iVar8 + -1;
      iVar2 = iVar8;
      iVar3 = iVar10;
      if (iVar8 < 1) goto LAB_00829152;
    }
LAB_0082914c:
    iVar2 = iVar8;
    iVar3 = iVar10;
    if (iVar1 == 0x30) {
      iVar2 = iVar8 + -1;
      iVar3 = iVar10 + 1;
      uVar6 = uVar7 | 0x200;
      iVar1 = (*(code *)argument_4[6])(argument_2);
      if ((iVar2 < 1) || ((iVar1 != 0x78 && (iVar1 != 0x58)))) {
        if (argument_3 == 0) {
          argument_3 = 8;
        }
      }
      else if ((argument_3 == 0) || (argument_3 == 0x10)) {
        iVar2 = iVar8 + -2;
        iVar3 = iVar10 + 2;
        iVar1 = (*(code *)argument_4[6])(argument_2);
        argument_3 = 0x10;
        uVar6 = uVar7;
      }
      goto LAB_008291c0;
    }
  }
LAB_00829152:
  uVar6 = uVar7;
  if (argument_3 == 0) {
    argument_3 = 10;
  }
LAB_008291c0:
  while ((0 < iVar2 && (iVar10 = FUN_00829f98(iVar1,argument_3), -1 < iVar10))) {
    iVar11 = iVar11 * argument_3 + iVar10;
    iVar2 = iVar2 + -1;
    iVar3 = iVar3 + 1;
    iVar1 = (*(code *)argument_4[6])(argument_2);
    uVar6 = uVar6 | 0x200;
  }
  (*(code *)argument_4[7])(argument_2);
  if ((int)(uVar6 << 0x16) < 0) {
    if ((uVar6 & 1) == 0) {
      if ((int)(uVar6 << 0x19) < 0) {
        if ((int)(uVar6 << 0x15) < 0) {
          iVar11 = -iVar11;
        }
        puVar4 = (uint32_t *)*argument_4;
        *argument_4 = puVar4 + 1;
        piVar5 = (int *)*puVar4;
        if ((int)(uVar6 << 0x14) < 0) {
          *(char *)piVar5 = (char)iVar11;
        }
        else if ((int)(uVar6 << 0x1c) < 0) {
          *(short *)piVar5 = (short)iVar11;
        }
        else {
          *piVar5 = iVar11;
        }
      }
      else {
        puVar4 = (uint32_t *)*argument_4;
        *argument_4 = puVar4 + 1;
        piVar5 = (int *)*puVar4;
        if ((int)(uVar6 << 0x14) < 0) {
          *(char *)piVar5 = (char)iVar11;
        }
        else if ((int)(uVar6 << 0x1c) < 0) {
          *(short *)piVar5 = (short)iVar11;
        }
        else {
          *piVar5 = iVar11;
        }
      }
    }
  }
  else {
    iVar3 = -2;
  }
  return iVar3;
}

/* Entree 0x00829234 | offset 0x1B234 | 224 octets identifies
 * FUN_00829234
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
int FUN_00829234(uint32_t argument_1,uint32_t argument_2,uint32_t *argument_3,int argument_4,int argument_5)
{
  int iVar1;
  uint32_t *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint8_t *puVar6;
  uint8_t *puVar7;
  uint32_t uVar8;

  puVar6 = (uint8_t *)0x0;
  iVar4 = 0;
  uVar8 = argument_3[1];
  iVar5 = argument_3[2];
  iVar1 = (*(code *)argument_3[6])(argument_2);
  if (argument_4 == 0 && argument_5 == 0) {
    while (iVar3 = (*(code *)argument_3[8])(iVar1), iVar3 != 0) {
      iVar4 = iVar4 + 1;
      iVar1 = (*(code *)argument_3[6])(argument_2);
    }
  }
  if (iVar1 == -1) {
    iVar4 = -1;
  }
  else {
    if ((uVar8 & 1) == 0) {
      puVar2 = (uint32_t *)*argument_3;
      *argument_3 = puVar2 + 1;
      puVar6 = (uint8_t *)*puVar2;
    }
    while ((0 < iVar5 && (iVar1 != -1))) {
      if (argument_4 == 0) {
        if ((argument_5 == 0) && (iVar3 = (*(code *)argument_3[8])(iVar1), iVar3 != 0)) break;
      }
      else if ((*(uint32_t *)(argument_4 + ((int)(iVar1 + ((uint32_t)(iVar1 >> 0x1f) >> 0x1b)) >> 5) * 4) &
               1 << (iVar1 % 0x20 & 0xffU)) == 0) break;
      puVar7 = puVar6;
      if ((uVar8 & 1) == 0) {
        puVar7 = puVar6 + 1;
        *puVar6 = (char)iVar1;
      }
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + -1;
      iVar1 = (*(code *)argument_3[6])(argument_2);
      puVar6 = puVar7;
    }
    (*(code *)argument_3[7])(argument_2);
    if (((argument_5 == 0) && (0 < iVar4)) && ((uVar8 & 1) == 0)) {
      *puVar6 = 0;
    }
    if (((int)argument_3[2] <= iVar5) || ((argument_5 != 0 && (iVar5 != 0)))) {
      iVar4 = -2;
    }
  }
  return iVar4;
}

/* Entree 0x00829314 | offset 0x1B314 | 26 octets identifies
 * FUN_00829314
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
void FUN_00829314(uint32_t argument_1)
{
  uint32_t *puVar1;
  uint32_t uVar2;

  puVar1 = (uint32_t *)FUN_008296b4();
  uVar2 = *puVar1;
  FUN_0082a020(argument_1,0,10);
  *puVar1 = uVar2;
  return;
}

/* Entree 0x00829330 | offset 0x1B330 | 42 octets identifies
 * FUN_00829330
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
void FUN_00829330(uint32_t argument_1)
{
  int iVar1;
  int iVar2;
  int iVar3;

  iVar1 = DAT_00829364;
  iVar2 = DAT_00829360;
  iVar3 = DAT_00829360 + -0x7c;
  *(int *)(DAT_00829360 + 0x60) = DAT_00829360;
  *(int *)(iVar2 + 100) = iVar3;
  iVar2 = 0x37;
  while (0 < iVar2) {
    *(uint32_t *)(iVar3 + (iVar2 + -1) * 4) = argument_1 + (argument_1 >> 0x10);
    argument_1 = argument_1 * DAT_00829368 + iVar1;
    iVar2 = iVar2 + -1;
  }
  return;
}

/* Entree 0x0082935A | offset 0x1B35A | 4 octets identifies
 * FUN_0082935a
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
void FUN_0082935a(void)
{
  FUN_00829330(1);
  return;
}

/* Entree 0x0082936C | offset 0x1B36C | 36 octets identifies
 * FUN_0082936c
 * Contexte de lecture : Recherche de sous-chaîne en mémoire.
 */
char * FUN_0082936c(char *argument_1,char *argument_2)
{
  char cVar1;
  char cVar2;
  char *pcVar3;
  char *pcVar4;

  pcVar3 = argument_2;
  pcVar4 = argument_1;
LAB_00829374:
  cVar1 = *pcVar3;
  cVar2 = *argument_1;
  if (cVar2 != '\0') goto code_r0x0082937e;
  goto LAB_00829382;
code_r0x0082937e:
  argument_1 = argument_1 + 1;
  pcVar3 = pcVar3 + 1;
  if (cVar2 != cVar1) {
LAB_00829382:
    pcVar3 = pcVar4;
    if ((cVar1 == '\0') || (pcVar3 = (char *)0x0, cVar2 == '\0')) {
      return pcVar3;
    }
    argument_1 = pcVar4 + 1;
    pcVar3 = argument_2;
    pcVar4 = argument_1;
  }
  goto LAB_00829374;
}

/* Entree 0x00829390 | offset 0x1B390 | 72 octets identifies
 * FUN_00829390
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
void FUN_00829390(uint32_t *argument_1,uint32_t *argument_2)
{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  uint32_t uVar4;

  if ((((uint32_t)argument_1 | (uint32_t)argument_2) & 3) == 0) {
    while( true ) {
      uVar4 = *argument_2;
      argument_2 = argument_2 + 1;
      if ((uVar4 + 0xfefefeff & ~uVar4 & 0x80808080) != 0) break;
      *argument_1 = uVar4;
      argument_1 = argument_1 + 1;
    }
    while( true ) {
      *(char *)argument_1 = (char)uVar4;
      if ((uVar4 & 0xff) == 0) break;
      uVar4 = uVar4 >> 8;
      argument_1 = (uint32_t *)((int)argument_1 + 1);
    }
  }
  else {
    do {
      pcVar2 = (char *)((int)argument_2 + 1);
      uVar4 = *argument_2;
      pcVar3 = (char *)((int)argument_1 + 1);
      *(char *)argument_1 = (char)uVar4;
      if ((char)uVar4 == '\0') {
        return;
      }
      argument_2 = (uint32_t *)((int)argument_2 + 2);
      cVar1 = *pcVar2;
      argument_1 = (uint32_t *)((int)argument_1 + 2);
      *pcVar3 = cVar1;
    } while (cVar1 != '\0');
  }
  return;
}

/* Entree 0x008293D8 | offset 0x1B3D8 | 20 octets identifies
 * FUN_008293d8
 * Contexte de lecture : Recherche d'une valeur d'octet dans une plage.
 */
char * FUN_008293d8(char *argument_1,char argument_2,int argument_3)
{
  while( true ) {
    if (argument_3 == 0) {
      return (char *)0x0;
    }
    if (argument_2 == *argument_1) break;
    argument_1 = argument_1 + 1;
    argument_3 = argument_3 + -1;
  }
  return argument_1;
}

/* Entree 0x008293EC | offset 0x1B3EC | 150 octets identifies
 * FUN_008293ec
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
int FUN_008293ec(uint32_t *argument_1,uint32_t *argument_2,uint32_t argument_3)
{
  int iVar1;
  uint8_t *pbVar2;
  uint8_t *pbVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  uint32_t uVar6;

  if ((((uint32_t)argument_1 | (uint32_t)argument_2) & 3) == 0) {
    while (3 < argument_3) {
      uVar4 = *argument_1;
      argument_1 = argument_1 + 1;
      uVar5 = *argument_2;
      argument_2 = argument_2 + 1;
      uVar6 = uVar4 + 0xfefefeff & ~uVar4;
      argument_3 = argument_3 - 4;
      if ((uVar6 & 0x80808080) != 0) {
        iVar1 = (uVar4 & 0xff) - (uVar5 & 0xff);
        if (((iVar1 == 0 && (uVar6 & 0x80) == 0) &&
            (iVar1 = (uVar4 & 0xffff) - (uVar5 & 0xffff), iVar1 == 0 && (uVar6 & 0x8080) == 0)) &&
           (iVar1 = (uVar4 & 0xffffff) - (uVar5 & 0xffffff), iVar1 == 0 && (uVar6 & 0x808080) == 0))
        {
          iVar1 = (uVar4 >> 0x18) - (uVar5 >> 0x18);
        }
        return iVar1;
      }
      if (uVar4 != uVar5) {
        if ((uVar4 << 0x18 | (uVar4 >> 8 & 0xff) << 0x10 | (uVar4 >> 0x10 & 0xff) << 8 |
            uVar4 >> 0x18) <=
            (uVar5 << 0x18 | (uVar5 >> 8 & 0xff) << 0x10 | (uVar5 >> 0x10 & 0xff) << 8 |
            uVar5 >> 0x18)) {
          return -1;
        }
        return 1;
      }
    }
  }
  if (argument_3 == 0) {
    return 0;
  }
  while( true ) {
    pbVar2 = (uint8_t *)((int)argument_1 + 1);
    uVar4 = (uint32_t)(uint8_t)*argument_1;
    pbVar3 = (uint8_t *)((int)argument_2 + 1);
    uVar5 = (uint32_t)(uint8_t)*argument_2;
    if (((uVar4 == 0) || (uVar4 != uVar5)) || (argument_3 == 1)) break;
    argument_1 = (uint32_t *)((int)argument_1 + 2);
    uVar4 = (uint32_t)*pbVar2;
    argument_2 = (uint32_t *)((int)argument_2 + 2);
    uVar5 = (uint32_t)*pbVar3;
    if (((uVar4 == 0) || (uVar4 != uVar5)) || (argument_3 = argument_3 - 2, argument_3 == 0)) break;
  }
  return uVar4 - uVar5;
}

/* Entree 0x00829482 | offset 0x1B482 | 8 octets identifies
 * FUN_00829482
 * Contexte de lecture : Relais de copie en mémoire.
 */
uint32_t FUN_00829482(uint32_t argument_1)
{
  func_0x00059e9a();
  return argument_1;
}

/* Entree 0x0082948A | offset 0x1B48A | 8 octets identifies
 * FUN_0082948a
 * Contexte de lecture : Relais de déplacement en mémoire.
 */
uint32_t FUN_0082948a(uint32_t argument_1)
{
  FUN_0082a0d0();
  return argument_1;
}

/* Entree 0x00829492 | offset 0x1B492 | 22 octets identifies
 * FUN_00829492
 * Contexte de lecture : Remplissage d'une plage en mémoire.
 */
uint32_t FUN_00829492(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3)
{
  uint32_t uVar1;

  uVar1 = argument_2 & 0xff | (argument_2 & 0xff) << 8;
  func_0x0005a020(argument_1,argument_3,uVar1 | uVar1 << 0x10);
  return argument_1;
}

/* Entree 0x008294A8 | offset 0x1B4A8 | 86 octets identifies
 * FUN_008294a8
 * Contexte de lecture : Copie d'une plage en mémoire.
 */
uint32_t * FUN_008294a8(uint32_t *argument_1,uint32_t *argument_2,int argument_3)
{
  uint32_t *puVar1;
  uint32_t *puVar2;
  int iVar3;
  uint32_t uVar4;

  puVar1 = argument_1;
  if (((uint32_t)argument_1 & 3) == 0 && ((uint32_t)argument_2 & 3) == 0) {
    while (3 < argument_3) {
      uVar4 = *argument_2;
      if ((uVar4 + 0xfefefeff & ~uVar4 & 0x80808080) != 0) break;
      *puVar1 = uVar4;
      puVar1 = puVar1 + 1;
      argument_2 = argument_2 + 1;
      argument_3 = argument_3 + -4;
    }
  }
  do {
    iVar3 = argument_3 + -1;
    if (argument_3 < 1) {
      return argument_1;
    }
    uVar4 = *argument_2;
    puVar2 = (uint32_t *)((int)puVar1 + 1);
    *(char *)puVar1 = (char)uVar4;
    puVar1 = puVar2;
    argument_2 = (uint32_t *)((int)argument_2 + 1);
    argument_3 = iVar3;
  } while ((char)uVar4 != '\0');
  func_0x0005a01c(puVar2,iVar3);
  return argument_1;
}

/* Entree 0x00829500 | offset 0x1B500 | 62 octets identifies
 * FUN_00829500
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
int FUN_00829500(uint32_t *argument_1,uint32_t argument_2,int argument_3)
{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  int iVar4;

  iVar4 = ((int)*argument_1 >> 0x10) + ((int)argument_2 >> 0x10);
  iVar2 = (argument_2 & 0xffff) + (*argument_1 & 0xffff) + (iVar4 - argument_3 * (iVar4 / argument_3)) * 0x10000
  ;
  iVar3 = iVar2 / argument_3;
  for (uVar1 = iVar2 - argument_3 * (iVar2 / argument_3); (int)uVar1 < 0; uVar1 = uVar1 + argument_3) {
    iVar3 = iVar3 + -1;
  }
  *argument_1 = uVar1;
  return iVar3 + (iVar4 / argument_3) * 0x10000;
}
