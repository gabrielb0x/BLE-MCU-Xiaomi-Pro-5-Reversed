/* DEPRD5C, extrait classé par adresse Thumb.
 * Adresses de 0x08002000 à 0x08003FFF.
 * Les déclarations, types et avertissements du décompilateur restent visibles.
 * Voir README.md pour la cartographie et les liens vers le pseudo-C annoté.
 */

/* 0x08003148 | fichier +0x01148 | 8 octets | Runtime_Entry_Stub */

void Runtime_Entry_Stub(void)

{
  FUN_080034c4();
  (*DAT_08003154)();
  return;
}


/* 0x08003150 | fichier +0x01150 | 4 octets | Runtime_Entry */

void Runtime_Entry(void)

{
  (*DAT_08003154)();
  return;
}


/* 0x0800315C | fichier +0x0115C | 8 octets | Reset_Handler */

void Reset_Handler(void)

{
  (*DAT_08003178)();
                    /* WARNING: Could not recover jumptable at 0x08003162. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_0800317c)();
  return;
}


/* 0x08003172 | fichier +0x01172 | 2 octets | PendSV_Handler */

void PendSV_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* 0x08003176 | fichier +0x01176 | 2 octets | Default_Handler */

void Default_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* 0x08003180 | fichier +0x01180 | 20 octets | FUN_08003180 */

uint FUN_08003180(void)

{
  uint uVar1;
  
  uVar1 = DAT_080031a0 * *DAT_0800319c + 0x3039;
  *DAT_0800319c = uVar1;
  return uVar1 >> 1;
}


/* 0x080031A4 | fichier +0x011A4 | 36 octets | FUN_080031a4 */

void FUN_080031a4(undefined4 *param_1,undefined4 *param_2,uint param_3)

{
  undefined4 uVar1;
  bool bVar2;
  
  if ((((uint)param_1 | (uint)param_2) & 3) == 0) {
    for (; 3 < param_3; param_3 = param_3 - 4) {
      uVar1 = *param_2;
      param_2 = param_2 + 1;
      *param_1 = uVar1;
      param_1 = param_1 + 1;
    }
  }
  while (bVar2 = param_3 != 0, param_3 = param_3 - 1, bVar2) {
    *(undefined1 *)param_1 = *(undefined1 *)param_2;
    param_1 = (undefined4 *)((int)param_1 + 1);
    param_2 = (undefined4 *)((int)param_2 + 1);
  }
  return;
}


/* 0x080031C8 | fichier +0x011C8 | 14 octets | FUN_080031c8 */

void FUN_080031c8(undefined1 *param_1,int param_2,undefined1 param_3)

{
  bool bVar1;
  
  while (bVar1 = param_2 != 0, param_2 = param_2 + -1, bVar1) {
    *param_1 = param_3;
    param_1 = param_1 + 1;
  }
  return;
}


/* 0x080031D6 | fichier +0x011D6 | 4 octets | FUN_080031d6 */

void FUN_080031d6(undefined4 param_1,undefined4 param_2)

{
  FUN_080031c8(param_1,param_2,0);
  return;
}


/* 0x080031DA | fichier +0x011DA | 18 octets | FUN_080031da */

undefined4 FUN_080031da(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  FUN_080031c8(param_1,param_3,param_2);
  return param_1;
}


/* 0x080031EC | fichier +0x011EC | 14 octets | FUN_080031ec */

int FUN_080031ec(char *param_1)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  
  pcVar3 = param_1;
  do {
    pcVar2 = pcVar3 + 1;
    cVar1 = *pcVar3;
    pcVar3 = pcVar2;
  } while (cVar1 != '\0');
  return (int)pcVar2 - (int)(param_1 + 1);
}


/* 0x080031FA | fichier +0x011FA | 30 octets | FUN_080031fa */

void FUN_080031fa(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  
  for (uVar1 = 0;
      ((uVar1 < param_3 && (*(char *)(param_1 + uVar1) == *(char *)(param_2 + uVar1))) &&
      (*(char *)(param_1 + uVar1) != '\0')); uVar1 = uVar1 + 1) {
  }
  return;
}


/* 0x08003218 | fichier +0x01218 | 34 octets | FUN_08003218 */

void FUN_08003218(uint param_1)

{
  uint uVar1;
  
  uVar1 = (int)param_1 >> 0x1f;
  FUN_080032aa((param_1 ^ uVar1) - uVar1,0,0,0,0,uVar1 * -0x80000000,0x433);
  return;
}


/* 0x0800323A | fichier +0x0123A | 50 octets | FUN_0800323a */

int FUN_0800323a(int param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = (param_2 & 0x7fffffff) >> 0x14;
  if (uVar2 < 0x3ff) {
    return 0;
  }
  if (uVar2 < 0x434) {
    iVar1 = FUN_0800326c(param_1,param_2 & 0xfffff | 0x100000,-(uVar2 - 0x433));
    return iVar1;
  }
  return param_1 << (uVar2 - 0x433 & 0xff);
}


/* 0x0800326C | fichier +0x0126C | 32 octets | FUN_0800326c */

ulonglong FUN_0800326c(uint param_1,uint param_2,uint param_3)

{
  if (0x1f < (int)param_3) {
    return (ulonglong)(param_2 >> (param_3 - 0x20 & 0xff));
  }
  return CONCAT44(param_2 >> (param_3 & 0xff),
                  param_1 >> (param_3 & 0xff) | param_2 << (0x20 - param_3 & 0xff));
}


/* 0x080032AA | fichier +0x012AA | 186 octets | FUN_080032aa */

ulonglong FUN_080032aa(undefined4 param_1,int param_2,int param_3,int param_4,uint param_5,
                      int param_6,int param_7)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  bool bVar4;
  ulonglong uVar5;
  undefined8 uVar6;
  longlong lVar7;
  
  if (param_2 == 0) {
    iVar2 = LZCOUNT(param_1) + 0x20;
  }
  else {
    iVar2 = LZCOUNT(param_2);
  }
  uVar5 = FUN_080034e8();
  uVar3 = (uint)(uVar5 >> 0x20);
  if (((uint)uVar5 != 0 || param_3 != 0) || (uVar3 != 0 || param_4 != 0)) {
    if (param_3 != 0 || param_4 != 0) {
      uVar6 = FUN_0800326c(param_3,param_4,0x40 - iVar2);
      lVar7 = FUN_080034e8(param_3,param_4,iVar2);
      uVar5 = CONCAT44(uVar3 | (uint)((ulonglong)uVar6 >> 0x20),
                       (uint)uVar5 | (uint)uVar6 | (uint)(lVar7 != 0));
    }
    uVar3 = (uint)(uVar5 >> 0xb);
    iVar2 = (param_7 - iVar2) + 10;
    if (-1 < iVar2) {
      uVar1 = uVar3 + param_5;
      iVar2 = iVar2 * 0x100000 + (int)((uVar5 >> 0xb) >> 0x20) + param_6 +
              (uint)CARRY4(uVar3,param_5);
      if ((int)uVar5 * 0x200000 < 0) {
        bVar4 = 0xfffffffe < uVar1;
        uVar1 = uVar1 + 1;
        iVar2 = iVar2 + (uint)bVar4;
        if ((uVar5 & 0x3ff) == 0) {
          uVar1 = uVar1 & 0xfffffffe;
        }
      }
      return CONCAT44(iVar2,uVar1);
    }
    uVar5 = 0;
  }
  return uVar5;
}


/* 0x08003346 | fichier +0x01346 | 322 octets | FUN_08003346 */

uint FUN_08003346(uint param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  bool bVar10;
  ulonglong uVar11;
  longlong lVar12;
  
  iVar1 = (int)(param_2 ^ param_4) >> 0x1f;
  iVar2 = -iVar1;
  uVar7 = param_3;
  uVar9 = param_4;
  if ((param_2 & 0x7fffffff) <= (param_4 & 0x7fffffff) &&
      (uint)(param_3 <= param_1) <= (param_2 & 0x7fffffff) - (param_4 & 0x7fffffff)) {
    uVar7 = param_1;
    uVar9 = param_2;
    param_2 = param_4;
    param_1 = param_3;
  }
  if ((uVar9 & 0x7fffffff) != 0 || uVar7 != 0) {
    uVar8 = param_2 >> 0x14;
    uVar3 = uVar8 & 0x7ff;
    iVar4 = uVar3 - ((uVar9 & 0x7fffffff) >> 0x14);
    if (iVar4 < 0x40) {
      uVar9 = uVar9 & 0xfffff | 0x100000;
      if (iVar2 != 0) {
        bVar10 = uVar7 != 0;
        uVar7 = -uVar7;
        uVar9 = -(uint)bVar10 - uVar9;
      }
      uVar11 = FUN_080034e8(uVar7,uVar9,0x40 - iVar4);
      uVar6 = (uint)(uVar11 >> 0x20);
      uVar5 = (uint)uVar11;
      lVar12 = FUN_08003506(uVar7,uVar9,iVar4);
      lVar12 = lVar12 + CONCAT44(param_2,param_1);
      param_1 = (uint)lVar12;
      uVar7 = (uint)((ulonglong)lVar12 >> 0x20);
      if ((param_2 ^ uVar7) >> 0x14 != 0) {
        if (iVar2 == 0) {
          uVar11 = CONCAT44(uVar6 >> 1 | param_1 * -0x80000000,
                            (uint)((uVar11 & 0x100000000) != 0) << 0x1f | uVar5 >> 1);
          param_1 = (uint)((uVar7 + 0x100000 & 1) != 0) << 0x1f | param_1 >> 1;
        }
        else {
          if (iVar4 < 2) {
            uVar7 = FUN_080032aa(param_1,uVar7 + uVar8 * -0x100000 + 0x100000,uVar5,uVar6,0,
                                 (uVar8 & 0x800) << 0x14,uVar3);
            return uVar7;
          }
          param_1 = param_1 * 2 | uVar6 >> 0x1f;
          uVar11 = CONCAT44(uVar6 * 2 + (uint)CARRY4(uVar5,uVar5),uVar5 * 2);
        }
      }
    }
    else {
      uVar11 = CONCAT44(-(uint)(1 < (uint)(iVar1 * -2)),iVar1 * 2 + 1);
      param_1 = param_1 + iVar1;
    }
    if (((longlong)uVar11 < 0) &&
       (param_1 = param_1 + 1,
       (uVar11 & 0x7fffffff) == 0 &&
       (int)(uVar11 >> 0x20) * 2 + (uint)CARRY4((uint)uVar11,(uint)uVar11) == 0)) {
      param_1 = param_1 & 0xfffffffe;
    }
    return param_1;
  }
  return param_1;
}


/* 0x0800348E | fichier +0x0148E | 6 octets | FUN_0800348e */

void FUN_0800348e(undefined4 param_1,uint param_2)

{
  FUN_08003346(param_1,param_2 ^ 0x80000000);
  return;
}


/* 0x08003494 | fichier +0x01494 | 48 octets | FUN_08003494 */

int FUN_08003494(int param_1,int param_2)

{
  if (-1 < param_2) {
    param_1 = -param_1;
  }
  return param_1;
}


/* 0x080034C4 | fichier +0x014C4 | 36 octets | FUN_080034c4 */

longlong FUN_080034c4(void)

{
  undefined4 *puVar1;
  uint uVar2;
  uint extraout_r2;
  undefined4 *puVar3;
  
  puVar1 = puRam080034e4;
  for (puVar3 = puRam080034e0; puVar3 < puVar1; puVar3 = puVar3 + 4) {
    (*(code *)puVar3[3])(*puVar3,puVar3[1],puVar3[2]);
  }
  uVar2 = Runtime_Entry();
  if (0x1f < (int)extraout_r2) {
    return (ulonglong)(uVar2 << (extraout_r2 - 0x20 & 0xff)) << 0x20;
  }
  return CONCAT44(0 << (extraout_r2 & 0xff) | uVar2 >> (0x20 - extraout_r2 & 0xff),
                  uVar2 << (extraout_r2 & 0xff));
}


/* 0x080034E8 | fichier +0x014E8 | 30 octets | FUN_080034e8 */

longlong FUN_080034e8(uint param_1,int param_2,uint param_3)

{
  if (0x1f < (int)param_3) {
    return (ulonglong)(param_1 << (param_3 - 0x20 & 0xff)) << 0x20;
  }
  return CONCAT44(param_2 << (param_3 & 0xff) | param_1 >> (0x20 - param_3 & 0xff),
                  param_1 << (param_3 & 0xff));
}


/* 0x08003506 | fichier +0x01506 | 36 octets | FUN_08003506 */

undefined8 FUN_08003506(uint param_1,uint param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  
  if ((int)param_3 < 0x20) {
    iVar2 = (int)param_2 >> (param_3 & 0xff);
    uVar1 = param_1 >> (param_3 & 0xff) | param_2 << (0x20 - param_3 & 0xff);
  }
  else {
    uVar1 = (int)param_2 >> (param_3 - 0x20 & 0xff);
    iVar2 = (int)(param_2 | uVar1) >> 0x1f;
  }
  return CONCAT44(iVar2,uVar1);
}


/* 0x0800352A | fichier +0x0152A | 86 octets | FUN_0800352a */

undefined4 FUN_0800352a(byte *param_1,byte *param_2,int param_3)

{
  byte *pbVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  byte *pbVar5;
  uint uVar6;
  
  pbVar5 = param_2 + param_3;
  do {
    uVar6 = (uint)*param_1;
    uVar4 = uVar6 & 7;
    pbVar1 = param_1 + 1;
    if ((*param_1 & 7) == 0) {
      pbVar1 = param_1 + 2;
      uVar4 = (uint)param_1[1];
    }
    uVar2 = (int)uVar6 >> 4;
    if (uVar2 == 0) {
      uVar2 = (uint)*pbVar1;
      pbVar1 = pbVar1 + 1;
    }
    while (uVar4 = uVar4 - 1, uVar4 != 0) {
      *param_2 = *pbVar1;
      pbVar1 = pbVar1 + 1;
      param_2 = param_2 + 1;
    }
    if ((int)(uVar6 << 0x1c) < 0) {
      param_1 = pbVar1 + 1;
      iVar3 = uVar2 + 2;
      pbVar1 = param_2 + -(uint)*pbVar1;
      while (iVar3 = iVar3 + -1, -1 < iVar3) {
        *param_2 = *pbVar1;
        param_2 = param_2 + 1;
        pbVar1 = pbVar1 + 1;
      }
    }
    else {
      while (uVar2 = uVar2 - 1, param_1 = pbVar1, -1 < (int)uVar2) {
        *param_2 = 0;
        param_2 = param_2 + 1;
      }
    }
  } while (param_2 < pbVar5);
  return 0;
}


/* 0x08003580 | fichier +0x01580 | 42 octets | FUN_08003580 */

void FUN_08003580(int param_1,undefined4 param_2)

{
  if (param_1 == 0) {
    FUN_0800e490(0x100,0);
    FUN_0800e478(param_2);
  }
  else {
    FUN_0800e490(param_2,1);
    FUN_0800e478(0);
  }
  return;
}


/* 0x080035AA | fichier +0x015AA | 198 octets | FUN_080035aa */

void FUN_080035aa(int param_1,int param_2,int param_3,uint param_4)

{
  if (param_2 == 0x12) {
    *(uint *)(param_1 + 0x5c) = *(uint *)(param_1 + 0x5c) & 0xfffffff8 | param_4;
  }
  if (param_2 < 10) {
    *(uint *)(param_1 + 0x10) =
         *(uint *)(param_1 + 0x10) & ~(7 << (param_2 * 3 & 0xffU)) |
         param_4 << (param_2 * 3 & 0xffU);
  }
  else {
    *(uint *)(param_1 + 0xc) =
         *(uint *)(param_1 + 0xc) & ~(7 << ((param_2 + -10) * 3 & 0xffU)) |
         param_4 << ((param_2 + -10) * 3 & 0xffU);
  }
  if (param_3 < 7) {
    *(uint *)(param_1 + 0x34) =
         *(uint *)(param_1 + 0x34) & ~(0x1f << ((param_3 + -1) * 5 & 0xffU)) |
         param_2 << ((param_3 + -1) * 5 & 0xffU);
  }
  else if (param_3 < 0xd) {
    *(uint *)(param_1 + 0x30) =
         *(uint *)(param_1 + 0x30) & ~(0x1f << ((param_3 + -7) * 5 & 0xffU)) |
         param_2 << ((param_3 + -7) * 5 & 0xffU);
  }
  else {
    *(uint *)(param_1 + 0x2c) =
         *(uint *)(param_1 + 0x2c) & ~(0x1f << ((param_3 + -0xd) * 5 & 0xffU)) |
         param_2 << ((param_3 + -0xd) * 5 & 0xffU);
  }
  return;
}


/* 0x08003670 | fichier +0x01670 | 86 octets | FUN_08003670 */

void FUN_08003670(void)

{
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  FUN_08006e50(DAT_080036c8);
  local_30 = DAT_080036cc;
  local_2c = DAT_080036d0;
  local_28 = 0;
  local_24 = 2;
  local_20 = 0;
  local_1c = 0x80;
  local_18 = 0x100;
  local_14 = 0x400;
  local_10 = 0x20;
  local_c = 0;
  local_8 = 0;
  FUN_08006f70(DAT_080036c8,&local_30);
  FUN_08006fac(0,DAT_080036c8 + -0x30,DAT_080036c8,1);
  FUN_08006f38(DAT_080036c8,1);
  return;
}


/* 0x080036D4 | fichier +0x016D4 | 42 octets | FUN_080036d4 */

undefined4 FUN_080036d4(void)

{
  byte bVar1;
  
  FUN_08003940();
  FUN_080037f4(DAT_08003700);
  for (bVar1 = 0; bVar1 < 2; bVar1 = bVar1 + 1) {
    FUN_08006e50(DAT_08003704);
  }
  *DAT_08003708 = 0;
  return 1;
}


/* 0x0800370C | fichier +0x0170C | 68 octets | FUN_0800370c */

undefined2 FUN_0800370c(int param_1)

{
  undefined2 *puVar1;
  undefined2 uVar2;
  uint uVar3;
  
  if (param_1 < 2) {
    for (uVar3 = 0; uVar3 < 7; uVar3 = uVar3 + 1 & 0xff) {
      *(undefined2 *)(DAT_08003758 + uVar3 * 2) = *(undefined2 *)(DAT_08003754 + param_1 * 2);
    }
    FUN_0800706a(DAT_08003758,5);
    uVar2 = FUN_08007044(DAT_08003758,2,3);
    puVar1 = DAT_08003750;
    *DAT_08003750 = uVar2;
    uVar2 = *puVar1;
  }
  else {
    uVar2 = *DAT_08003750;
  }
  return uVar2;
}


/* 0x0800375C | fichier +0x0175C | 42 octets | FUN_0800375c */

void FUN_0800375c(void)

{
  byte bVar1;
  
  FUN_08003940();
  for (bVar1 = 0; bVar1 < 2; bVar1 = bVar1 + 1) {
    FUN_08003858(bVar1);
    FUN_08003670();
    FUN_080038fc(bVar1);
  }
  *DAT_08003788 = 1;
  return;
}


/* 0x0800378C | fichier +0x0178C | 98 octets | FUN_0800378c */

undefined4 FUN_0800378c(void)

{
  ushort uVar1;
  int iVar2;
  
  uVar1 = 0;
  FUN_0800382a(DAT_080037f0,1);
  FUN_08003814(DAT_080037f0,1);
  do {
    iVar2 = FUN_0800389e(DAT_080037f0,0x20);
    if (iVar2 != 0) {
      FUN_08003974(DAT_080037f0);
      do {
        iVar2 = FUN_08003884(DAT_080037f0);
        if (iVar2 == 0) {
          FUN_08003840(DAT_080037f0,1);
          return 1;
        }
        uVar1 = uVar1 + 1;
      } while (uVar1 < 0x3e9);
      return 0;
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 < 0x1389);
  return 0;
}


/* 0x080037F4 | fichier +0x017F4 | 28 octets | FUN_080037f4 */

void FUN_080037f4(int param_1)

{
  if (param_1 == DAT_08003810) {
    FUN_0800e644(DAT_08003810 >> 0x12,1);
    FUN_0800e644(param_1 >> 0x12,0);
  }
  return;
}


/* 0x08003814 | fichier +0x01814 | 22 octets | FUN_08003814 */

void FUN_08003814(int param_1,int param_2)

{
  if (param_2 == 0) {
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) & 0xfffffffe;
  }
  else {
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 1;
  }
  return;
}


/* 0x0800382A | fichier +0x0182A | 22 octets | FUN_0800382a */

void FUN_0800382a(int param_1,int param_2)

{
  if (param_2 == 0) {
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) & 0xfffffeff;
  }
  else {
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 0x100;
  }
  return;
}


/* 0x08003840 | fichier +0x01840 | 22 octets | FUN_08003840 */

void FUN_08003840(int param_1,int param_2)

{
  if (param_2 == 0) {
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) & 0xffafffff;
  }
  else {
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 0x500000;
  }
  return;
}


/* 0x08003858 | fichier +0x01858 | 40 octets | FUN_08003858 */

undefined8 FUN_08003858(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 local_18;
  undefined2 uStack_16;
  undefined4 uStack_14;
  undefined4 local_10;
  undefined4 uStack_c;
  
  local_18 = (undefined2)param_1;
  uStack_16 = (undefined2)((uint)param_1 >> 0x10);
  uStack_14 = param_2;
  local_10 = param_3;
  uStack_c = param_4;
  FUN_0800a7b0(&local_18);
  local_18 = *(undefined2 *)(DAT_08003880 + param_1 * 8 + 4);
  local_10 = 3;
  FUN_0800a5c8(*(undefined4 *)(DAT_08003880 + param_1 * 8),&local_18);
  return CONCAT44(uStack_14,CONCAT22(uStack_16,local_18));
}


/* 0x08003884 | fichier +0x01884 | 26 octets | FUN_08003884 */

bool FUN_08003884(int param_1)

{
  return *(int *)(param_1 + 0x54) == 0 && (*(uint *)(param_1 + 8) & 4) != 0;
}


/* 0x0800389E | fichier +0x0189E | 18 octets | FUN_0800389e */

bool FUN_0800389e(int param_1,uint param_2)

{
  return (*(uint *)(param_1 + 0x58) & param_2) != 0;
}


/* 0x080038B0 | fichier +0x018B0 | 66 octets | FUN_080038b0 */

void FUN_080038b0(int param_1,byte *param_2)

{
  *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & DAT_080038f4 | (uint)*param_2 << 8;
  *(uint *)(param_1 + 8) =
       *(uint *)(param_1 + 8) & DAT_080038f8 |
       *(uint *)(param_2 + 8) | *(uint *)(param_2 + 4) | (uint)param_2[1] << 1;
  *(uint *)(param_1 + 0x2c) =
       *(uint *)(param_1 + 0x2c) & 0xff0fffff | (param_2[0xc] - 1 & 0xff) << 0x14;
  return;
}


/* 0x080038FC | fichier +0x018FC | 60 octets | FUN_080038fc */

undefined8 FUN_080038fc(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 local_18;
  undefined1 local_17;
  undefined2 uStack_16;
  undefined4 local_14;
  undefined4 local_10;
  undefined1 local_c;
  undefined3 uStack_b;
  
  uStack_16 = (undefined2)((uint)param_1 >> 0x10);
  local_18 = 1;
  local_17 = 1;
  local_14 = 0xe0000;
  local_10 = 0;
  _local_c = CONCAT31((int3)((uint)param_4 >> 8),2);
  FUN_080038b0(DAT_08003938,&local_18);
  FUN_080035aa(DAT_08003938,*(undefined1 *)(DAT_0800393c + param_1 * 8 + 6),param_1 + 1U & 0xff,7);
  return CONCAT44(local_14,CONCAT22(uStack_16,CONCAT11(local_17,local_18)));
}


/* 0x08003940 | fichier +0x01940 | 52 octets | FUN_08003940 */

void FUN_08003940(void)

{
  FUN_0800e624(1);
  FUN_0800e6a4(4,1);
  FUN_0800e6a4(8,1);
  FUN_0800e6a4(1);
  FUN_0800e624(0x1000);
  FUN_08003580(0,2);
  return;
}


/* 0x08003974 | fichier +0x01974 | 14 octets | FUN_08003974 */

void FUN_08003974(int param_1)

{
  if (*(int *)(param_1 + 0x54) == 0) {
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 4;
  }
  return;
}


/* 0x08003984 | fichier +0x01984 | 102 octets | FUN_08003984 */

void FUN_08003984(void)

{
  byte *pbVar1;
  int iVar2;
  
  iVar2 = FUN_0800a7ec();
  pbVar1 = DAT_080039ec;
  if (iVar2 == 0) {
    *DAT_080039ec = 0;
    *DAT_080039f0 = (*DAT_080039f0 & 0xf7) + 8;
  }
  else if ((int)((uint)*DAT_080039f0 << 0x1c) < 0) {
    *DAT_080039ec = *DAT_080039ec + 1;
    if (2 < *pbVar1) {
      *pbVar1 = 0;
      *DAT_080039f0 = *DAT_080039f0 & 0xf7;
    }
  }
  else {
    *DAT_080039ec = 0;
  }
  if (-1 < (int)((uint)*DAT_080039f0 << 0x1c)) {
    FUN_0800ab58();
    FUN_0800ab10();
  }
  return;
}


/* 0x080039F4 | fichier +0x019F4 | 100 octets | FUN_080039f4 */

void FUN_080039f4(void)

{
  byte *pbVar1;
  
  pbVar1 = DAT_08003a60;
  if ((int)((uint)*(byte *)(DAT_08003a58 + 0xc) << 0x1e) < 0) {
    if ((int)((uint)*(byte *)(DAT_08003a5c + 0x11) << 0x1d) < 0) {
      *DAT_08003a60 = 0;
    }
    else {
      *DAT_08003a60 = *DAT_08003a60 + 1;
      if (*(byte *)(DAT_08003a64 + 0xd) <= *pbVar1) {
        *(byte *)(DAT_08003a58 + 0xc) = *(byte *)(DAT_08003a58 + 0xc) & 0xfd;
        *DAT_08003a60 = 0;
      }
    }
  }
  if (((*(byte *)(DAT_08003a58 + 0x17) & 1) != 0) &&
     (-1 < (int)((uint)*(byte *)(DAT_08003a5c + 3) << 0x1c))) {
    *(byte *)(DAT_08003a58 + 0x17) = *(byte *)(DAT_08003a58 + 0x17) & 0xfe;
  }
  return;
}


/* 0x08003A68 | fichier +0x01A68 | 70 octets | FUN_08003a68 */

void FUN_08003a68(void)

{
  byte *pbVar1;
  
  pbVar1 = DAT_08003ab8;
  if ((int)((uint)*(byte *)(DAT_08003ab0 + 0xc) << 0x1b) < 0) {
    if (*(ushort *)(DAT_08003ab0 + 6) < *(ushort *)(DAT_08003ab4 + 0x18)) {
      *DAT_08003ab8 = 0;
    }
    else {
      *DAT_08003ab8 = *DAT_08003ab8 + 1;
      if (*(byte *)(DAT_08003ab4 + 0x1b) <= *pbVar1) {
        *(byte *)(DAT_08003ab0 + 0xc) = *(byte *)(DAT_08003ab0 + 0xc) & 0xef;
        *DAT_08003ab8 = 0;
      }
    }
  }
  return;
}


/* 0x08003ABC | fichier +0x01ABC | 12 octets | FUN_08003abc */

void FUN_08003abc(void)

{
  FUN_08003a68();
  FUN_080039f4();
  return;
}


/* 0x08003AC8 | fichier +0x01AC8 | 268 octets | FUN_08003ac8 */

void FUN_08003ac8(undefined1 *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar4 = 0;
  uVar2 = FUN_08005b42(param_1,param_2,param_3,param_4,0);
  for (uVar3 = 0; (int)uVar3 < param_2; uVar3 = uVar3 + 1 & 0xff) {
    uVar4 = (byte)param_1[uVar3] + uVar4 & 0xffff;
  }
  uVar2 = uVar2 ^ uVar4;
  for (uVar3 = 0; (int)uVar3 < param_2; uVar3 = uVar3 + 1 & 0xff) {
    param_1[uVar3] = param_1[uVar3] ^ *(byte *)(DAT_08003bd4 + uVar3);
  }
  for (uVar3 = 0; (int)uVar3 < param_2; uVar3 = uVar3 + 1 & 0xff) {
    param_1[uVar3] =
         *(char *)(DAT_08003bd8 + (uVar2 & 3) * 0x10 + ((byte)param_1[uVar3] & 0xf)) +
         *(char *)(DAT_08003bd8 + (uVar2 & 0x30) + (uint)((byte)param_1[uVar3] >> 4)) * '\x10';
  }
  uVar3 = (int)uVar2 >> 8;
  for (uVar4 = uVar3 >> 6; uVar4 != 0; uVar4 = uVar4 - 1 & 0xff) {
    uVar1 = *param_1;
    *param_1 = param_1[1];
    param_1[1] = param_1[2];
    param_1[2] = param_1[3];
    param_1[3] = uVar1;
  }
  for (uVar4 = (uVar3 & 0x3f) >> 4; uVar4 != 0; uVar4 = uVar4 - 1 & 0xff) {
    uVar1 = param_1[4];
    param_1[4] = param_1[5];
    param_1[5] = param_1[6];
    param_1[6] = param_1[7];
    param_1[7] = uVar1;
  }
  for (uVar3 = (uVar3 & 0xf) >> 2; uVar3 != 0; uVar3 = uVar3 - 1 & 0xff) {
    uVar1 = param_1[8];
    param_1[8] = param_1[9];
    param_1[9] = param_1[10];
    param_1[10] = param_1[0xb];
    param_1[0xb] = uVar1;
  }
  for (uVar2 = (uVar2 & 0x3ff) >> 8; uVar2 != 0; uVar2 = uVar2 - 1 & 0xff) {
    uVar1 = param_1[0xc];
    param_1[0xc] = param_1[0xd];
    param_1[0xd] = param_1[0xe];
    param_1[0xe] = param_1[0xf];
    param_1[0xf] = uVar1;
  }
  return;
}


/* 0x08003BDC | fichier +0x01BDC | 64 octets | FUN_08003bdc */

undefined4 FUN_08003bdc(ushort param_1)

{
  int iVar1;
  undefined4 uVar2;
  bool bVar3;
  uint local_c;
  
  local_c = (uint)param_1;
  iVar1 = FUN_08003e72(8,0x3e,1,&local_c,2);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    iVar1 = 1000;
    do {
      bVar3 = iVar1 != 0;
      iVar1 = iVar1 + -1;
    } while (bVar3);
    uVar2 = 1;
  }
  return uVar2;
}


/* 0x08003C1C | fichier +0x01C1C | 64 octets | FUN_08003c1c */

undefined4 FUN_08003c1c(ushort param_1)

{
  int iVar1;
  undefined4 uVar2;
  bool bVar3;
  uint local_c;
  
  local_c = (uint)param_1;
  iVar1 = FUN_0800b0a0(DAT_08003c5c,8,0x3e,&local_c,2);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    iVar1 = 1000;
    do {
      bVar3 = iVar1 != 0;
      iVar1 = iVar1 + -1;
    } while (bVar3);
    uVar2 = 1;
  }
  return uVar2;
}


/* 0x08003C60 | fichier +0x01C60 | 26 octets | FUN_08003c60 */

void FUN_08003c60(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  FUN_08003e52(param_1,param_2,1,param_3,param_4);
  return;
}


/* 0x08003C7A | fichier +0x01C7A | 112 octets | FUN_08003c7a */

undefined4 FUN_08003c7a(undefined4 param_1,ushort param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  bool bVar3;
  uint local_1c;
  
  local_1c = (uint)param_2;
  iVar1 = FUN_08003e72(param_1,0x3e,1,&local_1c,2);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    iVar1 = 1000;
    do {
      bVar3 = iVar1 != 0;
      iVar1 = iVar1 + -1;
    } while (bVar3);
    iVar1 = FUN_08003e52(param_1,0x40,1,param_3,param_4);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      iVar1 = 1000;
      do {
        bVar3 = iVar1 != 0;
        iVar1 = iVar1 + -1;
      } while (bVar3);
      uVar2 = 1;
    }
  }
  return uVar2;
}


/* 0x08003CEA | fichier +0x01CEA | 12 octets | FUN_08003cea */

void FUN_08003cea(void)

{
  FUN_08003fe0();
  FUN_080040d8();
  return;
}


/* 0x08003CF6 | fichier +0x01CF6 | 128 octets | FUN_08003cf6 */

void FUN_08003cf6(void)

{
  int iVar1;
  bool bVar2;
  undefined4 local_8;
  
  FUN_08013c5e();
  local_8 = 1000;
  do {
    bVar2 = local_8 != 0;
    local_8 = local_8 + -1;
  } while (bVar2);
  FUN_08005b20();
  local_8 = 10000;
  do {
    bVar2 = local_8 != 0;
    local_8 = local_8 + -1;
  } while (bVar2);
  iVar1 = FUN_0800e138();
  if (iVar1 == 0) {
    FUN_0800e200();
    local_8 = 10000;
    do {
      bVar2 = local_8 != 0;
      local_8 = local_8 + -1;
    } while (bVar2);
    FUN_0800e158();
    local_8 = 5000;
    do {
      bVar2 = local_8 != 0;
      local_8 = local_8 + -1;
    } while (bVar2);
    FUN_08007ee0();
    local_8 = 1000;
    do {
      bVar2 = local_8 != 0;
      local_8 = local_8 + -1;
    } while (bVar2);
    FUN_08003d78();
  }
  return;
}


/* 0x08003D78 | fichier +0x01D78 | 112 octets | FUN_08003d78 */

void FUN_08003d78(void)

{
  ushort *puVar1;
  byte bVar2;
  int iVar3;
  undefined4 local_10;
  
  local_10 = 0;
  iVar3 = FUN_08003c7a(8,5,&local_10,2);
  puVar1 = DAT_08003de8;
  if (iVar3 == 0) {
    for (bVar2 = 0; bVar2 < 3; bVar2 = bVar2 + 1) {
      iVar3 = FUN_08003c7a(8,5,&local_10,2);
      puVar1 = DAT_08003de8;
      if (iVar3 != 0) {
        *DAT_08003de8 = (ushort)local_10._1_1_ << 8;
        *DAT_08003de8 = (ushort)(byte)local_10 | *puVar1;
        return;
      }
      *DAT_08003de8 = 0;
    }
  }
  else {
    *DAT_08003de8 = (ushort)local_10._1_1_ << 8;
    *DAT_08003de8 = (ushort)(byte)local_10 | *puVar1;
  }
  return;
}


/* 0x08003DEC | fichier +0x01DEC | 8 octets | FUN_08003dec */

void FUN_08003dec(void)

{
  FUN_080049e8();
  return;
}


/* 0x08003DF4 | fichier +0x01DF4 | 64 octets | FUN_08003df4 */

void FUN_08003df4(void)

{
  FUN_080071d8();
  FUN_08015c5c();
  FUN_0800a2b8();
  FUN_0801530c();
  FUN_08010ddc();
  FUN_0800e420();
  FUN_080163b0();
  FUN_0800f00c();
  FUN_0800e368();
  FUN_080159fc();
  FUN_08003cf6();
  FUN_08005b2a();
  FUN_0800bb08();
  FUN_08010f78();
  FUN_080128d8();
  return;
}


/* 0x08003E34 | fichier +0x01E34 | 30 octets | FUN_08003e34 */

char FUN_08003e34(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  
  cVar1 = '\0';
  for (iVar2 = 0; iVar2 < param_2; iVar2 = iVar2 + 1) {
    cVar1 = *(char *)(param_1 + iVar2) + cVar1;
  }
  return cVar1;
}


/* 0x08003E52 | fichier +0x01E52 | 32 octets | FUN_08003e52 */

void FUN_08003e52(undefined4 param_1,undefined1 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  FUN_0800414c(0,param_1,param_2,param_4,param_5);
  return;
}


/* 0x08003E72 | fichier +0x01E72 | 32 octets | FUN_08003e72 */

void FUN_08003e72(undefined4 param_1,undefined1 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  FUN_08004730(0,param_1,param_2,param_4,param_5);
  return;
}


/* 0x08003E94 | fichier +0x01E94 | 324 octets | FUN_08003e94 */

uint * FUN_08003e94(void)

{
  uint *puVar1;
  undefined4 local_c;
  
  puVar1 = DAT_08003fdc;
  local_c = (uint)(*(char *)(DAT_08003fd8 + 2) < '\0');
  if ((int)((uint)*(byte *)(DAT_08003fd8 + 2) << 0x1a) < 0) {
    local_c = local_c | 2;
  }
  if ((int)((uint)*(byte *)(DAT_08003fd8 + 2) << 0x19) < 0) {
    local_c = local_c | 4;
  }
  if (*(char *)(DAT_08003fd8 + 7) < '\0') {
    local_c = (uint)CONCAT11(0x20,(undefined1)local_c);
  }
  if ((int)((uint)*(byte *)(DAT_08003fd8 + 2) << 0x1b) < 0) {
    local_c = local_c | 8;
  }
  if ((int)((uint)*(byte *)(DAT_08003fd8 + 2) << 0x1c) < 0) {
    local_c = local_c | 0x10;
  }
  if ((int)((uint)*(byte *)(DAT_08003fd8 + 2) << 0x1d) < 0) {
    local_c = local_c | 0x20;
  }
  if ((int)((uint)*(byte *)(DAT_08003fd8 + 4) << 0x1a) < 0) {
    local_c = local_c | 0x100;
  }
  if ((int)((uint)*(byte *)(DAT_08003fd8 + 4) << 0x1e) < 0) {
    local_c = local_c | 0x800;
  }
  if ((int)((uint)*(byte *)(DAT_08003fd8 + 4) << 0x1b) < 0) {
    local_c = local_c | 0x200;
  }
  if ((*(byte *)(DAT_08003fd8 + 4) & 1) != 0) {
    local_c = local_c | 0x1000;
  }
  if (*(char *)(DAT_08003fd8 + 4) < '\0') {
    local_c = local_c | 0x40;
  }
  *DAT_08003fdc = local_c;
  puVar1[1] = 0;
  return puVar1 + 2;
}


/* 0x08003FE0 | fichier +0x01FE0 | 200 octets | FUN_08003fe0 */

void FUN_08003fe0(void)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  bool bVar4;
  int local_8;
  
  iVar3 = FUN_080049d4();
  pbVar2 = DAT_080040a8;
  if (iVar3 == 0) {
    *DAT_080040bc = 0;
    *DAT_080040b0 = '\0';
    *(byte *)(DAT_080040b4 + 3) = *(byte *)(DAT_080040b4 + 3) & 0xfb;
    *DAT_080040a8 = 0;
  }
  else {
    bVar1 = *DAT_080040a8;
    *DAT_080040a8 = bVar1 + 1;
    if ((byte)(bVar1 + 1) < 5) {
      if ((*DAT_080040b0 == '\x01') && (2 < *DAT_080040a8)) {
        *DAT_080040b8 = 2;
        local_8 = 500;
        do {
          bVar4 = local_8 != 0;
          local_8 = local_8 + -1;
        } while (bVar4);
        DAT_080040b8[4] = 2;
        if (*DAT_080040bc < 3) {
          FUN_08004a5c();
        }
        else if (3 < *DAT_080040bc) {
          *DAT_080040c0 = 1;
          *DAT_080040bc = 0;
        }
        *DAT_080040bc = *DAT_080040bc + 1;
      }
    }
    else {
      *pbVar2 = 0;
      FUN_0800cf94(DAT_080040ac);
      local_8 = 500;
      do {
        bVar4 = local_8 != 0;
        local_8 = local_8 + -1;
      } while (bVar4);
      *DAT_080040b0 = '\x01';
      *(byte *)(DAT_080040b4 + 3) = (*(byte *)(DAT_080040b4 + 3) & 0xfb) + 4;
    }
  }
  return;
}
