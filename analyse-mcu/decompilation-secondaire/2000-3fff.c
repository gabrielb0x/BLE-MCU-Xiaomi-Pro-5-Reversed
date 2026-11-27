/* MCU secondaire SZMC-ES-ZM-0283M, reconstruction Ghidra ARM Thumb.
 * Adresse de code + 0x19880 = offset dans le fichier original.
 * Voir README.md et ../image_secondaire_pseudo.c pour le contexte.
 */

/* 0x229C FUN_0000229c */
/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0000235e) */
/* WARNING (jumptable): Removing unreachable block (ram,0x0000234e) */
/* WARNING (jumptable): Removing unreachable block (ram,0x00002494) */
/* WARNING: Removing unreachable block (ram,0x0000235e) */
/* WARNING: Removing unreachable block (ram,0x0000234e) */
/* WARNING: Removing unreachable block (ram,0x00002494) */

void FUN_0000229c(undefined2 *param_1)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  char *pcVar4;
  undefined1 *puVar5;
  undefined4 *puVar6;
  short sVar7;
  uint uVar8;
  short sVar9;
  
  puVar5 = DAT_000024d0;
  if ((ushort)param_1[6] < 2000) {
    param_1[6] = param_1[6] + 1;
    *puVar5 = 1;
  }
  else {
    *DAT_000024d0 = 0;
  }
  pcVar4 = DAT_000024d4;
  if (*(ushort *)(DAT_000024d4 + 0x32) < 8000) {
    *(ushort *)(DAT_000024d4 + 0x32) = *(ushort *)(DAT_000024d4 + 0x32) + 1;
  }
  else {
    pcVar4[0x34] = '\0';
    pcVar4[0x35] = '\0';
    pcVar4[0x32] = '\0';
    pcVar4[0x33] = '\0';
  }
  bVar1 = *(byte *)(param_1 + 10);
  bVar2 = *DAT_000024d8;
  uVar8 = (uint)bVar2;
  if (bVar1 != uVar8) {
    *(short *)(pcVar4 + 0x34) = *(short *)(pcVar4 + 0x34) + 1;
    puVar5 = DAT_000024e0;
    if (*(byte *)(DAT_000024dc + (uint)bVar1) == uVar8) {
      *(undefined1 *)(param_1 + 5) = 1;
      *puVar5 = 1;
    }
    else {
      *(undefined1 *)(param_1 + 5) = 0;
      *puVar5 = 0;
    }
    pcVar4 = DAT_000024d4;
    *(byte *)(param_1 + 10) = bVar2;
    *(undefined2 *)(pcVar4 + uVar8 * 2 + 0x44) = param_1[6];
    *(int *)(param_1 + 2) =
         (int)*(short *)(pcVar4 + 0x46) + (int)*(short *)(pcVar4 + 0x48) +
         (int)*(short *)(pcVar4 + 0x4a) + (int)*(short *)(pcVar4 + 0x4c) +
         (int)*(short *)(pcVar4 + 0x4e) + (int)*(short *)(pcVar4 + 0x50);
    puVar6 = DAT_000024e4;
    DAT_000024e4[4] = DAT_000024e4[4] | 1;
    *puVar6 = DAT_000024e8;
    puVar6[1] = *(undefined4 *)(param_1 + 2);
    param_1[4] = (short)puVar6[2];
    param_1[6] = 0;
    if (*(char *)(param_1 + 5) != '\0') {
                    /* WARNING: Could not recover jumptable at 0x0000234e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      if (DAT_00002352 <= uVar8) {
        uVar8 = (uint)DAT_00002352;
      }
      (*(code *)((uint)*(byte *)(uVar8 + 0x2353) * 2 + 0x2353))();
      return;
    }
                    /* WARNING: Could not recover jumptable at 0x0000235e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    if (DAT_00002362 <= uVar8) {
      uVar8 = (uint)DAT_00002362;
    }
    (*(code *)((uint)*(byte *)(uVar8 + 0x2363) * 2 + 0x2363))();
    return;
  }
  if (*(char *)(param_1 + 5) == '\0') {
    sVar7 = param_1[7] + param_1[4];
    param_1[7] = sVar7;
    if (((uVar8 == 3) && (-1 < sVar7)) || (sVar9 = param_1[8], sVar7 <= sVar9)) goto LAB_0000243c;
  }
  else {
    sVar7 = param_1[7] - param_1[4];
    param_1[7] = sVar7;
    if (((uVar8 == 3) && (sVar7 < 1)) || (sVar9 = param_1[8], sVar9 <= sVar7)) goto LAB_0000243c;
  }
  param_1[7] = sVar9;
LAB_0000243c:
  sVar7 = *(short *)(pcVar4 + 0x1e);
  *(short *)(pcVar4 + 0x20) = sVar7;
  sVar9 = *(short *)(pcVar4 + 0x1a) - *(short *)(pcVar4 + 0x1c);
  *(short *)(pcVar4 + 0x1e) = sVar9;
  sVar9 = *(short *)(pcVar4 + 0x22) *
          (short)((int)sVar9 - (int)sVar7 >> (*(ushort *)(pcVar4 + 0x24) & 0xff)) +
          *(short *)(pcVar4 + 0x26) * (short)((int)sVar9 >> (*(ushort *)(pcVar4 + 0x28) & 0xff));
  *(short *)(pcVar4 + 0x2c) = sVar9;
  sVar7 = *(short *)(pcVar4 + 0x2e);
  if ((int)sVar7 < (int)sVar9) {
    *(short *)(pcVar4 + 0x2c) = sVar7;
  }
  iVar3 = -(int)sVar7;
  if (*(short *)(pcVar4 + 0x2c) < iVar3) {
    *(short *)(pcVar4 + 0x2c) = (short)iVar3;
  }
  sVar7 = *(short *)(pcVar4 + 0x2a);
  *(short *)(pcVar4 + 0x2a) = sVar7 + *(short *)(pcVar4 + 0x2c);
  if ((*pcVar4 != '\0') && ((byte)pcVar4[2] < 5)) {
                    /* WARNING: Could not recover jumptable at 0x00002494. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    if (DAT_00002498 <= uVar8) {
      uVar8 = (uint)DAT_00002498;
    }
    (*(code *)((uint)*(byte *)(uVar8 + 0x2499) * 2 + 0x2499))();
    return;
  }
  *(short *)(pcVar4 + 0x1c) =
       param_1[4] + *(short *)(pcVar4 + 0x1c) + sVar7 + *(short *)(pcVar4 + 0x2c);
  *(undefined2 *)(pcVar4 + 0x1a) = param_1[7];
  *param_1 = *(undefined2 *)(pcVar4 + 0x1c);
  return;
}

/* 0x2508 FUN_00002508 */
void FUN_00002508(int param_1,short *param_2)

{
  int iVar1;
  undefined2 uVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = DAT_00002580;
  if (*(int *)(DAT_00002580 + 0x14) << 0x10 < 0) {
    iVar3 = DAT_00002588 * param_2[1];
    iVar4 = (iVar3 - DAT_00002584 * *param_2) / 2;
    if ((iVar3 + DAT_00002584 * *param_2) / 2 < 0) {
      if (iVar4 < 0) {
        uVar2 = 5;
      }
      else if (iVar3 < 1) {
        uVar2 = 4;
      }
      else {
        uVar2 = 3;
      }
    }
    else if (iVar4 < 0) {
      if (iVar3 < 1) {
        uVar2 = 6;
      }
      else {
        uVar2 = 1;
      }
    }
    else {
      uVar2 = 2;
    }
    *(undefined2 *)(param_1 + 2) = uVar2;
    *(uint *)(DAT_00002580 + -0x10) = *(uint *)(DAT_00002580 + -0x10) & DAT_0000258c;
    *(uint *)(iVar1 + 4) = (uint)*DAT_00002590;
    *(uint *)(iVar1 + 8) = (uint)*DAT_00002594;
    *(uint *)(iVar1 + 0xc) = (uint)*DAT_00002598;
  }
  return;
}

/* 0x259C FUN_0000259c */
/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000025ac) */
/* WARNING: Removing unreachable block (ram,0x000025ac) */

void FUN_0000259c(int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  piVar2 = DAT_00002654;
  if (*(int *)(DAT_0000264c + 0x14) << 0x10 < 0) {
    uVar4 = (uint)*(ushort *)(param_1 + 2);
                    /* WARNING: Could not recover jumptable at 0x000025ac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    if (DAT_000025b0 <= uVar4) {
      uVar4 = (uint)DAT_000025b0;
    }
    (*(code *)((uint)*(byte *)(uVar4 + 0x25b1) * 2 + 0x25b1))(param_1,DAT_00002650);
    return;
  }
  iVar5 = *(int *)(param_1 + 0xc);
  *DAT_00002654 = iVar5;
  iVar6 = *(int *)(param_1 + 0x10);
  piVar2[1] = iVar6;
  iVar3 = DAT_00002658;
  iVar7 = *(int *)(param_1 + 0x14);
  piVar2[2] = iVar7;
  iVar1 = -iVar3;
  if (iVar5 < iVar3) {
    *piVar2 = iVar3;
  }
  else if (iVar1 < iVar5) {
    *piVar2 = iVar1;
  }
  if (iVar6 < iVar3) {
    piVar2[1] = iVar3;
  }
  else if (iVar1 < iVar6) {
    piVar2[1] = iVar1;
  }
  if (iVar7 < iVar3) {
    piVar2[2] = iVar3;
  }
  else if (iVar1 < iVar7) {
    piVar2[2] = iVar1;
    return;
  }
  return;
}

/* 0x265C FUN_0000265c */
void FUN_0000265c(int param_1)

{
  undefined4 uVar1;
  undefined4 local_18;
  undefined4 local_14;
  
  uVar1 = DAT_000026a0;
  local_18 = 0;
  local_14 = 0;
  FUN_00008780(DAT_000026a0,0x40,&local_18);
  FUN_00008780(uVar1,0x80,&local_18);
  FUN_00008780(uVar1,0x100,&local_18);
  *(undefined1 *)(param_1 + 0x14) = 7;
  return;
}

/* 0x26A4 FUN_000026a4 */
uint FUN_000026a4(void)

{
  return (*DAT_000026c4 & 0x7f) >> 6 | ((*DAT_000026c4 & 0xff) >> 7) << 1 |
         ((*DAT_000026c4 & 0x1ff) >> 8) << 2;
}

/* 0x26C8 FUN_000026c8 */
void FUN_000026c8(undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  undefined4 local_18;
  uint local_14;
  
  local_18 = param_3;
  local_14 = param_4;
  FUN_00003dc0();
  FUN_00002830();
  FUN_0000292c();
  FUN_0000265c(DAT_00002718);
  iVar1 = DAT_0000271c;
  local_18 = 1;
  local_14 = local_14 & 0xff000000;
  *(uint *)(DAT_0000271c + 4) = *(uint *)(DAT_0000271c + 4) & 0xfffffffd;
  FUN_00008780(iVar1,2,&local_18);
  *(uint *)(iVar1 + 4) = *(uint *)(iVar1 + 4) & 0xfffffffd;
  FUN_00008780(iVar1,1,&local_18);
  return;
}

/* 0x2720 FUN_00002720 */
void FUN_00002720(int param_1,int param_2)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined1 local_18;
  undefined1 local_17 [2];
  undefined1 local_15;
  
  uVar2 = 0;
  do {
    iVar3 = uVar2 * 4;
    *(undefined1 *)(param_1 + iVar3) = *(undefined1 *)(param_2 + iVar3);
    iVar4 = iVar3 + param_2;
    iVar3 = iVar3 + param_1;
    *(undefined1 *)(iVar3 + 1) = *(undefined1 *)(iVar4 + 1);
    *(undefined1 *)(iVar3 + 2) = *(undefined1 *)(iVar4 + 2);
    uVar2 = uVar2 + 1;
    *(undefined1 *)(iVar3 + 3) = *(undefined1 *)(iVar4 + 3);
  } while (uVar2 < 4);
  uVar2 = 4;
  do {
    iVar3 = uVar2 * 4;
    bVar1 = *(byte *)(param_1 + iVar3 + -4);
    iVar4 = param_1 + iVar3 + -4;
    _local_18 = CONCAT13(*(byte *)(iVar4 + 3),
                         CONCAT12(*(byte *)(iVar4 + 2),CONCAT11(*(byte *)(iVar4 + 1),bVar1)));
    if ((uVar2 & 3) == 0) {
      _local_18 = CONCAT31(CONCAT12(*(undefined1 *)(DAT_000027b8 + (uint)bVar1),
                                    CONCAT11(*(undefined1 *)
                                              (DAT_000027b8 + (uint)*(byte *)(iVar4 + 3)),
                                             *(undefined1 *)
                                              (DAT_000027b8 + (uint)*(byte *)(iVar4 + 2)))),
                           *(byte *)(DAT_000027b8 + (uint)*(byte *)(iVar4 + 1)) ^
                           *(byte *)(DAT_000027bc + (uVar2 >> 2)));
    }
    iVar4 = param_1 + iVar3 + -0x10;
    *(byte *)(param_1 + iVar3) = *(byte *)(param_1 + iVar3 + -0x10) ^ local_18;
    iVar3 = param_1 + iVar3;
    *(byte *)(iVar3 + 1) = *(byte *)(iVar4 + 1) ^ local_17[0];
    uVar2 = uVar2 + 1;
    *(byte *)(iVar3 + 2) = *(byte *)(iVar4 + 2) ^ local_17[1];
    *(byte *)(iVar3 + 3) = *(byte *)(iVar4 + 3) ^ local_15;
  } while (uVar2 < 0x2c);
  return;
}

/* 0x27C0 FUN_000027c0 */
void FUN_000027c0(uint param_1)

{
  int iVar1;
  
  iVar1 = DAT_00002814;
  if (*(char *)(DAT_00002814 + 0xd) != '\0') {
    if ((param_1 < DAT_00002818) && (*DAT_0000281c == '\x01')) {
      *(uint *)(DAT_00002820 + 4) = *(uint *)(DAT_00002820 + 4) & 0xfffffffd;
      *(uint *)(DAT_00002824 + 0x14) = *(uint *)(DAT_00002824 + 0x14) & 0xffff7fff;
      *DAT_00002828 = 0;
      *DAT_0000282c = *DAT_0000282c | 0x100;
    }
    return;
  }
  if (*(ushort *)(DAT_00002814 + 0x34) < 1000) {
    *(ushort *)(DAT_00002814 + 0x34) = *(ushort *)(DAT_00002814 + 0x34) + 1;
    return;
  }
  *(undefined2 *)(DAT_00002814 + 0x34) = 0;
  *(undefined1 *)(iVar1 + 0xd) = 1;
  return;
}

/* 0x2830 FUN_00002830 */
void FUN_00002830(void)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  uint *local_78;
  undefined1 local_74;
  undefined1 local_73;
  undefined1 local_70;
  undefined1 local_6e;
  undefined1 local_6d;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  
  FUN_0000021a(&local_78,0x50);
  puVar1 = DAT_00002920;
  local_78 = DAT_00002920;
  local_74 = 0;
  local_73 = 0;
  local_70 = 0;
  local_6e = 3;
  local_6d = 3;
  FUN_00008738();
  FUN_00008428(&local_78);
  local_20 = 0;
  local_1c = 3;
  local_28 = 0x10c;
  local_24 = 4;
  FUN_00008598(&local_78,&local_28);
  local_28._0_2_ = 0x20b;
  local_24 = 4;
  FUN_00008598(&local_78,&local_28);
  local_28._0_2_ = 0x30a;
  local_24 = 4;
  FUN_00008598(&local_78,&local_28);
  local_28 = CONCAT22(local_28._2_2_,0x40f);
  local_24 = 4;
  FUN_00008598(&local_78,&local_28);
  puVar1[8] = puVar1[8] | DAT_00002924;
  uVar3 = DAT_00002924 + 1;
  puVar1[9] = puVar1[9] | uVar3;
  puVar1[10] = puVar1[10] | uVar3;
  puVar1[0xb] = puVar1[0xb] | uVar3;
  puVar2 = DAT_00002920;
  DAT_00002920[0x10] = DAT_00002920[0x10] | DAT_00002928;
  puVar2[0x11] = puVar2[0x11] | 9;
  puVar1[7] = puVar1[7] | 1;
  puVar2[0x15] = puVar2[0x15] | 0x40;
  *puVar1 = *puVar1 | 0x40;
  FUN_00009cc4(0xc,1);
  FUN_000083f4(&local_78,0x20);
  FUN_000083f4(&local_78,4);
  local_78[6] = local_78[6] | 1;
  return;
}

/* 0x292C FUN_0000292c */
void FUN_0000292c(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = DAT_00002998;
  *(undefined4 *)(DAT_00002998 + 4) = 1;
  iVar2 = DAT_0000299c;
  while (iVar3 = DAT_000029a0, *(int *)(iVar1 + 0x100) != iVar2) {
    *(int *)(iVar1 + 0x100) = iVar2;
  }
  while (*(int *)(iVar1 + 0x104) != iVar3) {
    *(int *)(iVar1 + 0x104) = iVar3;
  }
  FUN_00009d1c(iVar1,0,DAT_000029a4);
  *(undefined4 *)(iVar1 + 0x28) = 1;
  *(undefined4 *)(iVar1 + 0x14) = 1;
  *(undefined4 *)(iVar1 + 0x70) = 0x19;
  *(uint *)(iVar1 + 0x50) = *(uint *)(iVar1 + 0x50) | 1;
  *(uint *)(DAT_000029a8 + 8) = *(uint *)(DAT_000029a8 + 8) | 1;
  *DAT_000029ac = 0x200;
  *DAT_000029b0 = *DAT_000029b0 & 0xffff00ff;
  return;
}

/* 0x2ACC FUN_00002acc */
void FUN_00002acc(void)

{
  char cVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  ushort uVar5;
  ushort uVar6;
  short sVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined4 uVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  undefined *puVar16;
  undefined1 uVar17;
  uint uVar18;
  int *piVar19;
  
  puVar9 = PTR_DAT_00002ec8;
  uVar11 = DAT_00002ec4;
  if (*PTR_DAT_00002ebc == '\0') {
    uVar11 = 0x2a8;
  }
  *(undefined4 *)(PTR_DAT_00002ec0 + 0x4c) = uVar11;
  puVar16 = PTR_DAT_00002ec0;
  sVar7 = *(short *)(puVar9 + 8);
  iVar12 = (int)sVar7;
  iVar13 = FUN_00000114(iVar12 * 0xf0,*(undefined4 *)(PTR_DAT_00002ec0 + 0x4c));
  puVar9 = PTR_DAT_00002ec8;
  *(int *)(puVar16 + 0x50) = iVar13;
  iVar13 = FUN_00000114(iVar13 * 0xfff0,(int)*(short *)(puVar9 + 0x38));
  puVar9 = PTR_DAT_00002ecc;
  *(int *)PTR_DAT_00002ecc = iVar13;
  if (iVar13 < 0) {
    *(undefined4 *)puVar9 = 0;
  }
  else if (DAT_00002ed0 < iVar13) {
    *(int *)puVar9 = DAT_00002ed0;
  }
  puVar9 = PTR_DAT_00002ec8;
  uVar5 = *(ushort *)PTR_DAT_00002ed8;
  cVar1 = *PTR_DAT_00002edc;
  piVar19 = (int *)(PTR_DAT_00002ec8 + -0xc);
  uVar18 = *(uint *)PTR_DAT_00002ee0;
  iVar13 = *(int *)(PTR_DAT_00002ee0 + 4);
  if (*PTR_DAT_00002ed4 == '\x01') {
    *(undefined2 *)PTR_DAT_00002eec = 0;
    *(undefined2 *)PTR_DAT_00002ef0 = 0;
    *piVar19 = DAT_00002ed0;
LAB_00002c88:
    puVar16 = PTR_DAT_00002ec0;
    PTR_DAT_00002ec0[7] = 1;
LAB_00002ca8:
    puVar16[6] = 0;
  }
  else {
    iVar14 = FUN_000000e8((uint)(byte)*PTR_DAT_00002ee4 << 0xf,100);
    uVar15 = (uint)(iVar14 * 0x2d0) >> 0x10;
    *(short *)PTR_DAT_00002ee8 = (short)((uint)(iVar14 * 0x2d0) >> 0x10);
    puVar16 = PTR_DAT_00002eec;
    iVar14 = DAT_00002ed0;
    uVar6 = *(ushort *)PTR_DAT_00002eec;
    if (PTR_DAT_00002ec0[5] == '\0') {
      *piVar19 = 0;
      puVar16 = PTR_DAT_00002ec0;
      if (uVar15 < 0x1f) {
        if ((uint)(uVar18 - *(uint *)(PTR_DAT_00002ec0 + 0x98) < 0x641) <=
            -((iVar13 - *(int *)(PTR_DAT_00002ec0 + 0x9c)) -
             (uint)(uVar18 < *(uint *)(PTR_DAT_00002ec0 + 0x98)))) {
          *(uint *)(PTR_DAT_00002ec0 + 0x98) = uVar18;
          *(int *)(puVar16 + 0x9c) = iVar13;
          *(ushort *)PTR_DAT_00002eec = uVar6 & 0xfffd;
          PTR_DAT_00002ec0[5] = 1;
        }
      }
      else {
        *(uint *)(PTR_DAT_00002ec0 + 0x98) = uVar18;
        *(int *)(puVar16 + 0x9c) = iVar13;
        *(ushort *)PTR_DAT_00002eec = uVar6 | 2;
        PTR_DAT_00002ec0[5] = 0;
      }
    }
    else if (PTR_DAT_00002ec0[5] == '\x01') {
      if ((*PTR_DAT_00002ef4 == '\x01') || (32000 < *(ushort *)PTR_DAT_00002ef8)) {
        *(ushort *)PTR_DAT_00002eec = *(ushort *)PTR_DAT_00002eec | 1;
      }
      else {
        cVar2 = *PTR_DAT_00002efc;
        if (((((int)((uint)uVar5 << 0x1d) < 0) || (cVar1 == '\x01')) || (uVar6 != 0)) ||
           (cVar2 == '\x01')) {
          if (uVar15 < 0x1e) {
            if ((int)((uint)uVar6 << 0x17) < 0) {
              *(ushort *)PTR_DAT_00002eec = uVar6 & 0xfeff;
            }
            uVar6 = *(ushort *)puVar16;
            if ((uVar6 & 1) != 0) {
              *(ushort *)puVar16 = uVar6 & 0xfffe;
            }
            if (cVar2 == '\x01') {
              *PTR_DAT_00002efc = 0;
            }
          }
        }
        else {
          if (0x1d < uVar15) {
            if (uVar15 < 0x14a) {
              iVar14 = DAT_00002f00 * (uVar15 - 0x1e);
              *(undefined2 *)PTR_DAT_00002eec = 0;
              iVar14 = FUN_000000e8(iVar14,300);
              iVar14 = iVar14 + 1000;
            }
            else {
              if (0x185 < uVar15) {
                *(undefined2 *)PTR_DAT_00002eec = 1;
                goto LAB_00002c3a;
              }
              *(undefined2 *)PTR_DAT_00002eec = 0;
            }
            *piVar19 = iVar14;
            goto LAB_00002c6c;
          }
          *(undefined2 *)PTR_DAT_00002eec = 0;
        }
      }
LAB_00002c3a:
      *piVar19 = 0;
    }
LAB_00002c6c:
    puVar16 = PTR_DAT_00002ec0;
    if (*PTR_DAT_00002f04 == '\0') goto LAB_00002c88;
    if (PTR_DAT_00002ec0[6] == '\0') {
      PTR_DAT_00002ec0[7] = 0;
      if (*piVar19 == 0) {
        if ((0x67 < iVar12) && (*PTR_DAT_00002f08 == '\x01')) goto LAB_00002cba;
        goto LAB_00002cbc;
      }
      goto LAB_00002ca8;
    }
    if (PTR_DAT_00002ec0[6] == '\x01') {
      if (iVar12 < 0x3e) {
        PTR_DAT_00002ec0[7] = 0;
        goto LAB_00002ca8;
      }
      PTR_DAT_00002ec0[7] = 1;
LAB_00002cba:
      puVar16[6] = 1;
    }
  }
LAB_00002cbc:
  puVar10 = PTR_DAT_00002f24;
  puVar16 = PTR_DAT_00002ef0;
  cVar2 = *PTR_DAT_00002f0c;
  if (cVar2 == '\x01') {
    cVar3 = *PTR_DAT_00002f1c;
    cVar4 = *PTR_DAT_00002f20;
    if (*PTR_DAT_00002f10 == '\0') {
      iVar14 = *piVar19;
      if (iVar14 == 0) {
        *PTR_DAT_00002f14 = 0;
        *PTR_DAT_00002f18 = 0;
        puVar16 = PTR_DAT_00002ec0;
        *(undefined4 *)(PTR_DAT_00002ec0 + 0x48) = 0;
        *(short *)(puVar16 + 0x22) = sVar7;
        *puVar10 = cVar4;
        *(uint *)(puVar16 + 0xa0) = uVar18;
        *(int *)(puVar16 + 0xa4) = iVar13;
        *(uint *)(puVar16 + 0xa8) = uVar18;
        *(int *)(puVar16 + 0xac) = iVar13;
        *(uint *)(puVar16 + 0xb0) = uVar18;
        *(int *)(puVar16 + 0xb4) = iVar13;
      }
      else if ((uint)(uVar18 - *(uint *)(PTR_DAT_00002ec0 + 0xa0) < 0xfa1) <=
               -((iVar13 - *(int *)(PTR_DAT_00002ec0 + 0xa4)) -
                (uint)(uVar18 < *(uint *)(PTR_DAT_00002ec0 + 0xa0)))) {
        if (((uint)((iVar14 - *(int *)(PTR_DAT_00002ec0 + 0x48)) + DAT_00002f28) < DAT_00002f2c) &&
           (*(int *)(DAT_00002f30 + 0x14) << 0x10 < 0)) {
          if ((uint)(uVar18 - *(uint *)(PTR_DAT_00002ec0 + 0xa8) <= DAT_00002f34) <=
              -((iVar13 - *(int *)(PTR_DAT_00002ec0 + 0xac)) -
               (uint)(uVar18 < *(uint *)(PTR_DAT_00002ec0 + 0xa8)))) {
            *PTR_DAT_00002f14 = 1;
          }
        }
        else {
          *PTR_DAT_00002f14 = 0;
          puVar16 = PTR_DAT_00002ec0;
          *(uint *)(PTR_DAT_00002ec0 + 0xa8) = uVar18;
          *(int *)(puVar16 + 0xac) = iVar13;
        }
        if ((((int)*(short *)(PTR_DAT_00002ec8 + 0x10) - (int)*(short *)(PTR_DAT_00002ec0 + 0x22)) +
             5U < 0xb) && (*(int *)(DAT_00002f30 + 0x14) << 0x10 < 0)) {
          if ((uint)(uVar18 - *(uint *)(PTR_DAT_00002ec0 + 0xb0) <= DAT_00002f38) <=
              -((iVar13 - *(int *)(PTR_DAT_00002ec0 + 0xb4)) -
               (uint)(uVar18 < *(uint *)(PTR_DAT_00002ec0 + 0xb0)))) {
            *PTR_DAT_00002f18 = 1;
          }
        }
        else {
          *PTR_DAT_00002f18 = 0;
          puVar16 = PTR_DAT_00002ec0;
          *(uint *)(PTR_DAT_00002ec0 + 0xb0) = uVar18;
          *(int *)(puVar16 + 0xb4) = iVar13;
        }
        puVar16 = PTR_DAT_00002ec0;
        *(int *)(PTR_DAT_00002ec0 + 0x48) = iVar14;
        *(short *)(puVar16 + 0x22) = sVar7;
        *(uint *)(puVar16 + 0xa0) = uVar18;
        *(int *)(puVar16 + 0xa4) = iVar13;
      }
    }
    else {
      *PTR_DAT_00002f14 = 0;
      *PTR_DAT_00002f18 = 0;
      puVar8 = PTR_DAT_00002ec0;
      *(uint *)(PTR_DAT_00002ec0 + 0xa0) = uVar18;
      *(int *)(puVar8 + 0xa4) = iVar13;
      *(uint *)(puVar8 + 0xa8) = uVar18;
      *(int *)(puVar8 + 0xac) = iVar13;
      *(uint *)(puVar8 + 0xb0) = uVar18;
      *(int *)(puVar8 + 0xb4) = iVar13;
      if ((((((*(short *)PTR_DAT_00002eec != 0 || *(short *)puVar16 != 0) || (cVar3 == '\x01')) ||
            (*PTR_DAT_00002f3c == '\x01')) ||
           ((((int)((uint)uVar5 << 0x1d) < 0 || (cVar1 == '\x01')) ||
            ((*puVar10 != cVar4 ||
             ((PTR_DAT_00002ec0[7] == '\0' || (*(short *)PTR_DAT_00002f40 < -0x27)))))))) ||
          (0x6e < *(short *)PTR_DAT_00002f40)) || (0x78 < *(short *)PTR_DAT_00002f44)) {
        *puVar10 = cVar4;
        *PTR_DAT_00002f10 = 0;
        PTR_DAT_00002ec0[8] = 0;
      }
    }
    puVar16 = PTR_DAT_00002ec0;
    cVar1 = PTR_DAT_00002ec0[8];
    if (cVar1 == '\0') {
      if ((((*PTR_DAT_00002f14 != '\x01') || (*PTR_DAT_00002f18 != '\x01')) || (iVar12 < 0x53)) ||
         (cVar3 != '\0')) goto LAB_00002ea4;
      uVar17 = 1;
      *PTR_DAT_00002f10 = 1;
LAB_00002e9a:
      puVar16[8] = uVar17;
      goto LAB_00002ea4;
    }
    if (cVar1 == '\x01') {
      if (*piVar19 - *(int *)(PTR_DAT_00002ec0 + 0x48) <= DAT_00002f28 + 1) {
        if (*piVar19 != 0) goto LAB_00002ea4;
        *PTR_DAT_00002f10 = 1;
        uVar17 = 2;
        goto LAB_00002e9a;
      }
    }
    else if ((cVar1 != '\x02') || (*piVar19 < 1)) goto LAB_00002ea4;
    *PTR_DAT_00002f10 = 0;
  }
  else {
    *PTR_DAT_00002f10 = 0;
    *PTR_DAT_00002f14 = 0;
    *PTR_DAT_00002f18 = 0;
    puVar16 = PTR_DAT_00002ec0;
  }
  puVar16[8] = 0;
LAB_00002ea4:
  puVar16 = PTR_DAT_00002ec0;
  if (PTR_DAT_00002ec0[7] == '\x01') {
    if ((cVar2 == '\0') || (*DAT_00002fa8 != '\x01')) {
      *(int *)(puVar9 + -8) = *piVar19;
    }
  }
  else {
    *(undefined4 *)(puVar9 + -8) = 0;
  }
  puVar10 = PTR_DAT_00002f48;
  if (*PTR_DAT_00002f48 == '\0') {
    if ((*(int *)(DAT_00002fac + 0x14) << 0x10 < 0) && (0 < *(int *)(puVar9 + -8))) {
      if (32000 < *(ushort *)PTR_DAT_00002fb0) {
        *(ushort *)PTR_DAT_00002fb4 = *(ushort *)PTR_DAT_00002fb4 | 1;
        *puVar10 = 1;
      }
    }
    else {
      *(undefined2 *)PTR_DAT_00002fb0 = 0;
    }
  }
  else if ((*PTR_DAT_00002f48 == '\x01') && (*(undefined4 *)(puVar9 + -8) = 0, *piVar19 == 0)) {
    *(ushort *)PTR_DAT_00002fb4 = *(ushort *)PTR_DAT_00002fb4 & 0xfffe;
    *puVar10 = 0;
  }
  puVar16[0x10] = 2;
  return;
}

/* 0x35B8 FUN_000035b8 */
/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0000360e) */
/* WARNING: Removing unreachable block (ram,0x0000360e) */

void FUN_000035b8(void)

{
  int iVar1;
  undefined1 *puVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = DAT_000037d0;
  puVar2 = DAT_000037cc;
  iVar1 = DAT_000037c8;
  if (*DAT_000037c4 == '\0') {
    if (*(short *)(DAT_000037d4 + 8) < 0x68) {
      *DAT_000037c4 = '\x01';
      return;
    }
    *DAT_000037c4 = '\0';
    *DAT_000037d8 = 1;
  }
  else {
    if (*DAT_000037c4 == '\x01') {
      uVar4 = (uint)*DAT_000037e0;
      if (*(byte *)(DAT_000037dc + 10) != uVar4) {
                    /* WARNING: Could not recover jumptable at 0x0000360e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        if (DAT_00003612 <= uVar4) {
          uVar4 = (uint)DAT_00003612;
        }
        (*(code *)((uint)*(byte *)(uVar4 + 0x3613) * 2 + 0x3613))();
        return;
      }
      if (*(int *)(DAT_000037d0 + 0x14) << 0x10 < 0) {
        uVar4 = DAT_000037f4;
        if (*DAT_000037e8 < *DAT_000037ec) {
          uVar4 = DAT_000037f0;
        }
        if (*(ushort *)(DAT_000037c8 + 0xc) < uVar4) {
          *(ushort *)(DAT_000037c8 + 0xc) = *(ushort *)(DAT_000037c8 + 0xc) + 1;
          *(undefined1 *)(iVar1 + 0xe) = 0;
        }
        else {
          *(short *)(DAT_000037c8 + 0xc) = (short)uVar4;
          *(undefined1 *)(iVar1 + 0xe) = 1;
        }
        if (*(short *)(iVar1 + 8) != 0) {
          if (*(char *)(iVar1 + 0xe) != '\x01') {
            return;
          }
          *(undefined2 *)(iVar1 + 0xc) = 0;
          *(undefined1 *)(iVar1 + 0xe) = 0;
          *(undefined2 *)(iVar1 + 6) = 0;
          *(undefined2 *)(iVar1 + 4) = 0;
          *(undefined2 *)(iVar1 + 8) = 0;
          *puVar2 = 0;
          *(uint *)(iVar3 + 0x14) = *(uint *)(iVar3 + 0x14) & 0xffff7fff;
          return;
        }
        *puVar2 = 0;
        *(uint *)(iVar3 + 0x14) = *(uint *)(iVar3 + 0x14) & 0xffff7fff;
        return;
      }
      if (*(short *)(DAT_000037c8 + 8) != 0) {
        *DAT_000037cc = 1;
        *(uint *)(iVar3 + 0x14) = *(uint *)(iVar3 + 0x14) | 0x8000;
      }
      goto LAB_00003764;
    }
    *DAT_000037c4 = '\0';
    iVar3 = DAT_000037d0;
    *puVar2 = 0;
    *(uint *)(iVar3 + 0x14) = *(uint *)(iVar3 + 0x14) & 0xffff7fff;
  }
  *(undefined2 *)(iVar1 + 8) = 0;
  *(undefined2 *)(iVar1 + 6) = 0;
  *(undefined2 *)(iVar1 + 4) = 0;
LAB_00003764:
  *(undefined1 *)(iVar1 + 0xe) = 0;
  *(undefined2 *)(iVar1 + 0xc) = 0;
  return;
}

/* 0x3AB0 FUN_00003ab0 */
void FUN_00003ab0(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  undefined *puVar4;
  undefined *puVar5;
  ushort uVar6;
  int iVar7;
  ushort uVar8;
  
  puVar5 = PTR_DAT_00003b44;
  puVar4 = PTR_DAT_00003b40;
  uVar2 = *(ushort *)(PTR_DAT_00003b40 + 0xc);
  uVar8 = 2;
  uVar1 = *(ushort *)PTR_DAT_00003b44;
  uVar6 = uVar1;
  if (uVar2 < 0x245) {
    uVar6 = uVar1 & 0xfffd;
    *(ushort *)PTR_DAT_00003b44 = uVar6;
    if (299 < uVar2) {
      sVar3 = *(short *)(PTR_DAT_00003b40 + 10);
      if (uVar2 < 400) {
        sVar3 = sVar3 + -100;
        *(short *)(puVar4 + 10) = sVar3;
        if (sVar3 < 1) {
          *(undefined2 *)(puVar4 + 10) = 0;
          *(ushort *)puVar5 = uVar6 | 4;
        }
      }
      else if (0x1ae < uVar2) {
        *(ushort *)puVar5 = uVar1 & 0xfff9;
        iVar7 = sVar3 + 1000;
        if (iVar7 < DAT_00003b48) {
          *(short *)(puVar4 + 10) = (short)iVar7;
        }
        else {
          *(short *)(puVar4 + 10) = (short)DAT_00003b48;
        }
      }
      goto LAB_00003b22;
    }
    uVar8 = 4;
  }
  *(ushort *)puVar5 = uVar6 | uVar8;
  *(undefined2 *)(puVar4 + 10) = 0;
LAB_00003b22:
  if (DAT_00003b48 < *(short *)(puVar4 + 10)) {
    *(short *)(puVar4 + 10) = (short)DAT_00003b48;
  }
  else if (*(short *)(puVar4 + 10) < 0) {
    *(undefined2 *)(puVar4 + 10) = 0;
  }
  *(undefined1 *)(DAT_00003b4c + 0x10) = 4;
  return;
}

/* 0x3B50 FUN_00003b50 */
void FUN_00003b50(void)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  undefined1 uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  
  iVar5 = DAT_00003da0;
  cVar1 = *DAT_00003d9c;
  uVar6 = *DAT_00003da4;
  uVar3 = DAT_00003da4[1];
  if (cVar1 != *(char *)(DAT_00003da0 + 0xf)) {
    *(char *)(DAT_00003da0 + 0xf) = cVar1;
    *(uint *)(iVar5 + 0xe0) = uVar6;
    *(uint *)(iVar5 + 0xe4) = uVar3;
  }
  iVar2 = DAT_00003da8;
  iVar5 = DAT_00003da0;
  uVar7 = uVar3 - *(int *)(DAT_00003da0 + 0xe4);
  uVar9 = (uint)(uVar6 < *(uint *)(DAT_00003da0 + 0xe0));
  if (uVar7 == uVar9 && (uint)(7999 < uVar6 - *(uint *)(DAT_00003da0 + 0xe0)) <= uVar7 - uVar9) {
    *(undefined1 *)(DAT_00003da0 + 0xe) = 1;
    if (cVar1 == '\x01') {
      uVar9 = *(uint *)(iVar5 + 0xd0);
      uVar8 = uVar6 - uVar9;
      uVar7 = uVar3 - *(int *)(iVar5 + 0xd4);
      uVar9 = (uint)(uVar6 < uVar9);
      if (uVar7 == uVar9 && (uint)(7 < uVar8) <= uVar7 - uVar9) goto LAB_00003d46;
      if (uVar7 == uVar9 && (uint)(0x1d < uVar8) <= uVar7 - uVar9) goto LAB_00003d5c;
    }
LAB_00003d66:
    *(uint *)(iVar2 + 4) = *(uint *)(iVar2 + 4) & 0xfffffffd;
    *DAT_00003dbc = 0;
LAB_00003c98:
    iVar5 = DAT_00003da0;
    *(uint *)(DAT_00003da0 + 0xd0) = uVar6;
    *(uint *)(iVar5 + 0xd4) = uVar3;
    iVar5 = DAT_00003da0;
    goto LAB_00003c62;
  }
  *(undefined1 *)(DAT_00003da0 + 0xe) = 0;
  if (cVar1 == '\x01') {
    if (*DAT_00003dac != '\x01') {
      if (*DAT_00003db4 == '\x01') {
        uVar8 = uVar6 - *(uint *)(DAT_00003da0 + 0xd0);
        uVar7 = uVar3 - *(int *)(DAT_00003da0 + 0xd4);
        uVar9 = (uint)(uVar6 < *(uint *)(DAT_00003da0 + 0xd0));
        if (uVar7 != uVar9 || uVar7 - uVar9 < (uint)(7 < uVar8)) {
          if (uVar7 == uVar9 && (uint)(0x1d < uVar8) <= uVar7 - uVar9) goto LAB_00003d5c;
LAB_00003c8c:
          *(uint *)(iVar2 + 4) = *(uint *)(iVar2 + 4) & 0xfffffffd;
          *DAT_00003dbc = 0;
          goto LAB_00003c98;
        }
LAB_00003d46:
        *(uint *)(iVar2 + 4) = *(uint *)(iVar2 + 4) | 2;
        uVar4 = 1;
      }
      else {
        if (*DAT_00003db8 == '\v') goto LAB_00003cb0;
        uVar8 = uVar6 - *(uint *)(DAT_00003da0 + 0xd0);
        uVar7 = uVar3 - *(int *)(DAT_00003da0 + 0xd4);
        uVar9 = (uint)(uVar6 < *(uint *)(DAT_00003da0 + 0xd0));
        if (uVar7 == uVar9 && (uint)(7 < uVar8) <= uVar7 - uVar9) goto LAB_00003d46;
        if (uVar7 != uVar9 || uVar7 - uVar9 < (uint)(0x1d < uVar8)) goto LAB_00003c8c;
LAB_00003d5c:
        *(uint *)(iVar2 + 4) = *(uint *)(iVar2 + 4) & 0xfffffffd;
        uVar4 = 0;
      }
      *DAT_00003dbc = uVar4;
      iVar5 = DAT_00003da0;
      goto LAB_00003c62;
    }
LAB_00003d22:
    if (*DAT_00003db0 == '\x01') {
      uVar9 = uVar6 - *(uint *)(DAT_00003da0 + 0xd8);
      uVar7 = (uVar3 - *(int *)(DAT_00003da0 + 0xdc)) -
              (uint)(uVar6 < *(uint *)(DAT_00003da0 + 0xd8));
      if (uVar7 == 0 && (0x63f < uVar9) <= uVar7) goto LAB_00003ccc;
      uVar8 = 0xc80;
LAB_00003d04:
      if (uVar7 != 0 || uVar7 < (uVar8 <= uVar9)) {
        *(uint *)(iVar2 + 4) = *(uint *)(iVar2 + 4) & 0xfffffffd;
        *DAT_00003dbc = 0;
        iVar5 = DAT_00003da0;
        *(uint *)(DAT_00003da0 + 0xd8) = uVar6;
        *(uint *)(iVar5 + 0xdc) = uVar3;
        goto LAB_00003d1c;
      }
LAB_00003d0c:
      *(uint *)(iVar2 + 4) = *(uint *)(iVar2 + 4) & 0xfffffffd;
      *DAT_00003dbc = 0;
      iVar5 = DAT_00003da0;
LAB_00003d1c:
      *(uint *)(iVar5 + 0xd0) = uVar6;
      *(uint *)(iVar5 + 0xd4) = uVar3;
      return;
    }
    *(uint *)(iVar2 + 4) = *(uint *)(iVar2 + 4) | 2;
    uVar4 = 1;
  }
  else {
    if (*DAT_00003dac == '\x01') goto LAB_00003d22;
    if (*DAT_00003db8 == '\v') {
      if (*DAT_00003db4 == '\x01') {
        uVar8 = uVar6 - *(uint *)(DAT_00003da0 + 0xd0);
        uVar7 = uVar3 - *(int *)(DAT_00003da0 + 0xd4);
        uVar9 = (uint)(uVar6 < *(uint *)(DAT_00003da0 + 0xd0));
        if (uVar7 == uVar9 && (uint)(7 < uVar8) <= uVar7 - uVar9) goto LAB_00003d46;
        if (uVar7 == uVar9 && (uint)(0x1d < uVar8) <= uVar7 - uVar9) goto LAB_00003d5c;
        goto LAB_00003d66;
      }
LAB_00003cb0:
      uVar9 = uVar6 - *(uint *)(DAT_00003da0 + 0xd8);
      uVar7 = (uVar3 - *(int *)(DAT_00003da0 + 0xdc)) -
              (uint)(uVar6 < *(uint *)(DAT_00003da0 + 0xd8));
      if (uVar7 != 0 || uVar7 < (0x18ff < uVar9)) {
        uVar8 = 0x3200;
        goto LAB_00003d04;
      }
LAB_00003ccc:
      uVar8 = uVar6 - *(uint *)(DAT_00003da0 + 0xd0);
      uVar7 = uVar3 - *(int *)(DAT_00003da0 + 0xd4);
      uVar9 = (uint)(uVar6 < *(uint *)(DAT_00003da0 + 0xd0));
      if (uVar7 == uVar9 && (uint)(7 < uVar8) <= uVar7 - uVar9) {
        *(uint *)(iVar2 + 4) = *(uint *)(iVar2 + 4) | 2;
        uVar4 = 1;
LAB_00003cfe:
        *DAT_00003dbc = uVar4;
        return;
      }
      if (uVar7 == uVar9 && (uint)(0x1d < uVar8) <= uVar7 - uVar9) {
        *(uint *)(iVar2 + 4) = *(uint *)(iVar2 + 4) & 0xfffffffd;
        uVar4 = 0;
        goto LAB_00003cfe;
      }
      goto LAB_00003d0c;
    }
    *(uint *)(iVar2 + 4) = *(uint *)(iVar2 + 4) & 0xfffffffd;
    uVar4 = 0;
  }
  *DAT_00003dbc = uVar4;
  iVar5 = DAT_00003da0;
  *(uint *)(DAT_00003da0 + 0xd0) = uVar6;
  *(uint *)(iVar5 + 0xd4) = uVar3;
LAB_00003c62:
  *(uint *)(iVar5 + 0xd8) = uVar6;
  *(uint *)(iVar5 + 0xdc) = uVar3;
  return;
}

/* 0x3DC0 FUN_00003dc0 */
void FUN_00003dc0(void)

{
  int iVar1;
  uint *puVar2;
  uint *puVar3;
  uint *local_78;
  undefined4 local_74;
  undefined1 local_70;
  int local_6c;
  undefined1 local_68;
  undefined4 local_64;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  
  local_3c = 2;
  local_38 = 0x60000;
  FUN_00008780(0x48000000,0x100,&local_3c);
  FUN_00008780(0x48000000,0x200,&local_3c);
  FUN_00008780(0x48000000,0x400,&local_3c);
  iVar1 = DAT_00003f1c;
  FUN_00008780(DAT_00003f1c,0x2000,&local_3c);
  FUN_00008780(iVar1,0x4000,&local_3c);
  FUN_00008780(iVar1,iVar1 << 5,&local_3c);
  FUN_00008780(iVar1,0x1000,&local_3c);
  FUN_0000021a(&local_78,0x3c);
  puVar2 = DAT_00003f20;
  local_74 = 0;
  local_78 = DAT_00003f20;
  local_70 = 3;
  local_6c = DAT_00003f24;
  local_68 = 0;
  local_64 = 0;
  FUN_00009280();
  FUN_000091c8(&local_78);
  local_34 = 6;
  local_30 = DAT_00003f28;
  local_2c = 0x100;
  local_28 = 1;
  FUN_000097c0(&local_78,&local_34,0);
  FUN_000097c0(&local_78,&local_34,1);
  FUN_000097c0(&local_78,&local_34,2);
  FUN_000097c0(&local_78,&local_34,4);
  puVar2[0xc] = puVar2[0xc] | 1;
  puVar2[0xc] = puVar2[0xc] | 0x10;
  puVar2[0xc] = puVar2[0xc] | 0x100;
  puVar2[0xc] = puVar2[0xc] | 0x1000;
  puVar2[0xc] = puVar2[0xc] | 4;
  puVar2[0xc] = puVar2[0xc] | 0x40;
  puVar2[0xc] = puVar2[0xc] | 0x400;
  local_24 = 0x10101;
  local_20 = 0x24;
  local_1c = 1;
  FUN_000093f0(&local_78,&local_24);
  puVar2[3] = puVar2[3] | 0x80;
  FUN_00009cc4(0xd,0,1);
  puVar3 = DAT_00003f20;
  DAT_00003f20[0x11] = 0;
  puVar3[0x12] = 0;
  puVar3[0x13] = 0;
  puVar3[0x14] = DAT_00003f24 - 1;
  *puVar2 = *puVar2 | 1;
  return;
}

/* 0x3F2C FUN_00003f2c */
undefined8 FUN_00003f2c(undefined4 param_1,undefined4 param_2)

{
  short *psVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 local_20;
  short sStack_1c;
  short sStack_1a;
  
  uVar2 = FUN_00004b90(param_2);
  psVar1 = DAT_00003f94;
  local_20._0_2_ = (short)uVar2;
  *DAT_00003f94 = (short)local_20;
  local_20._2_2_ = (short)((uint)uVar2 >> 0x10);
  psVar1[1] = local_20._2_2_;
  sStack_1c = (short)param_1;
  iVar3 = (int)psVar1[1] * (int)sStack_1c;
  sStack_1a = (short)((uint)param_1 >> 0x10);
  iVar5 = (int)*psVar1 * (int)sStack_1a;
  iVar4 = (int)*psVar1 * (int)sStack_1c;
  iVar6 = (int)psVar1[1] * (int)sStack_1a;
  local_20 = CONCAT22((short)((int)(((uint)(iVar4 >> 0x1f) >> 0x11) + iVar4) >> 0xf) +
                      (short)((int)(((uint)(iVar6 >> 0x1f) >> 0x11) + iVar6) >> 0xf),
                      (short)((int)(((uint)(iVar5 >> 0x1f) >> 0x11) + iVar5) >> 0xf) -
                      (short)((int)(((uint)(iVar3 >> 0x1f) >> 0x11) + iVar3) >> 0xf));
  return CONCAT44(local_20,local_20);
}

/* 0x3F98 FUN_00003f98 */
undefined4 FUN_00003f98(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 local_1c;
  short sStack_18;
  short sStack_16;
  
  sStack_18 = (short)param_1;
  iVar1 = (int)DAT_00003ff0[1] * (int)sStack_18;
  sStack_16 = (short)((uint)param_1 >> 0x10);
  iVar3 = (int)*DAT_00003ff0 * (int)sStack_16;
  iVar2 = (int)*DAT_00003ff0 * (int)sStack_18;
  iVar4 = (int)DAT_00003ff0[1] * (int)sStack_16;
  local_1c = CONCAT22((short)((int)(((uint)(iVar2 >> 0x1f) >> 0x11) + iVar2) >> 0xf) +
                      (short)((int)(((uint)(iVar4 >> 0x1f) >> 0x11) + iVar4) >> 0xf),
                      (short)((int)(((uint)(iVar3 >> 0x1f) >> 0x11) + iVar3) >> 0xf) -
                      (short)((int)(((uint)(iVar1 >> 0x1f) >> 0x11) + iVar1) >> 0xf));
  return local_1c;
}

/* 0x3FF4 FUN_00003ff4 */
int FUN_00003ff4(undefined4 param_1,int param_2)

{
  int iVar1;
  short sVar2;
  
  iVar1 = DAT_00004010;
  if (param_2 == 0) {
    sVar2 = 0;
  }
  else {
    sVar2 = FUN_00000114(DAT_00004014,param_1);
  }
  *(short *)(iVar1 + 2) = sVar2;
  return (int)sVar2;
}
