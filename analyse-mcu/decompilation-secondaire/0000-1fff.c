/* MCU secondaire SZMC-ES-ZM-0283M, reconstruction Ghidra ARM Thumb.
 * Adresse de code + 0x19880 = offset dans le fichier original.
 * Voir README.md et ../image_secondaire_pseudo.c pour le contexte.
 */

/* 0x00C0 Runtime_Entry_Stub */
void Runtime_Entry_Stub(void)

{
  FUN_000009a8();
  (*DAT_000000cc)();
  return;
}

/* 0x00C8 Runtime_Entry */
void Runtime_Entry(void)

{
  (*DAT_000000cc)();
  return;
}

/* 0x00D4 Reset_Handler */
void Reset_Handler(void)

{
  (*DAT_000000e4)();
  return;
}

/* 0x00DA HardFault_Handler */
void HardFault_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

/* 0x00DE PendSV_Handler */
void PendSV_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

/* 0x00E2 Default_Handler */
void Default_Handler(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

/* 0x00E8 FUN_000000e8 */
int FUN_000000e8(uint param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  iVar1 = 0;
  uVar2 = 0x20;
  while (uVar3 = uVar2 - 1, 0 < (int)uVar2) {
    uVar2 = uVar3;
    if (param_2 <= param_1 >> (uVar3 & 0xff)) {
      param_1 = param_1 - (param_2 << (uVar3 & 0xff));
      iVar1 = iVar1 + (1 << (uVar3 & 0xff));
    }
  }
  return iVar1;
}

/* 0x0114 FUN_00000114 */
int FUN_00000114(int param_1,int param_2)

{
  int iVar1;
  bool bVar2;
  bool bVar3;
  
  bVar2 = param_1 < 0;
  if (bVar2) {
    param_1 = -param_1;
  }
  bVar3 = param_2 < 0;
  if (bVar3) {
    param_2 = -param_2;
  }
  iVar1 = FUN_000000e8(param_1,param_2);
  if (bVar2 != bVar3) {
    iVar1 = -iVar1;
  }
  return iVar1;
}

/* 0x013C FUN_0000013c */
longlong FUN_0000013c(uint param_1,int param_2,uint param_3,uint param_4)

{
  longlong lVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  bool bVar5;
  undefined8 uVar6;
  longlong lVar7;
  int local_2c;
  
  lVar1 = 0;
  iVar3 = 0x40;
  local_2c = param_2;
  while (iVar4 = iVar3 + -1, 0 < iVar3) {
    uVar6 = FUN_00000820(param_1,local_2c,iVar4);
    uVar2 = (uint)((ulonglong)uVar6 >> 0x20);
    iVar3 = iVar4;
    if (param_4 < uVar2 || uVar2 - param_4 < (uint)(param_3 <= (uint)uVar6)) {
      uVar6 = FUN_00000800(param_3,param_4,iVar4);
      bVar5 = param_1 < (uint)uVar6;
      param_1 = param_1 - (uint)uVar6;
      local_2c = (local_2c - (int)((ulonglong)uVar6 >> 0x20)) - (uint)bVar5;
      lVar7 = FUN_00000800(1,0,iVar4);
      lVar1 = lVar7 + lVar1;
    }
  }
  return lVar1;
}

/* 0x019C FUN_0000019c */
undefined8 FUN_0000019c(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  bool bVar2;
  bool bVar3;
  undefined8 uVar4;
  
  bVar2 = param_2 < 0;
  if (bVar2) {
    bVar3 = param_1 != 0;
    param_1 = -param_1;
    param_2 = -(uint)bVar3 - param_2;
  }
  iVar1 = param_4;
  if (param_4 < 0) {
    bVar3 = param_3 != 0;
    param_3 = -param_3;
    iVar1 = -(uint)bVar3 - param_4;
  }
  uVar4 = FUN_0000013c(param_1,param_2,param_3,iVar1,param_4);
  if (bVar2 != param_4 < 0) {
    uVar4 = CONCAT44(-(uint)((int)uVar4 != 0) - (int)((ulonglong)uVar4 >> 0x20),-(int)uVar4);
  }
  return uVar4;
}

/* 0x01E8 FUN_000001e8 */
void FUN_000001e8(undefined4 *param_1,undefined4 *param_2,uint param_3)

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

/* 0x020C FUN_0000020c */
void FUN_0000020c(undefined1 *param_1,int param_2,undefined1 param_3)

{
  bool bVar1;
  
  while (bVar1 = param_2 != 0, param_2 = param_2 + -1, bVar1) {
    *param_1 = param_3;
    param_1 = param_1 + 1;
  }
  return;
}

/* 0x021A FUN_0000021a */
void FUN_0000021a(undefined4 param_1,undefined4 param_2)

{
  FUN_0000020c(param_1,param_2,0);
  return;
}

/* 0x021E FUN_0000021e */
undefined4 FUN_0000021e(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  FUN_0000020c(param_1,param_3,param_2);
  return param_1;
}

/* 0x0230 FUN_00000230 */
void FUN_00000230(uint param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  
  uVar4 = param_1 ^ param_2;
  uVar1 = param_1;
  if ((param_1 & 0x7fffffff) < (param_2 & 0x7fffffff)) {
    uVar1 = param_2;
    param_2 = param_1;
  }
  if ((param_2 & 0x7fffffff) == 0) {
    return;
  }
  uVar7 = uVar1 >> 0x17;
  uVar8 = (uVar7 & 0xff) - ((param_2 & 0x7fffffff) >> 0x17);
  if ((int)uVar8 < 0x20) {
    iVar5 = (param_2 & 0x7fffff) + 0x800000;
    if ((int)uVar4 < 0) {
      iVar5 = -iVar5;
    }
    uVar3 = iVar5 << (0x20 - uVar8 & 0xff);
    uVar2 = (iVar5 >> (uVar8 & 0xff)) + uVar1;
    uVar6 = uVar2 >> 0x17;
    if (uVar6 != uVar7) {
      if ((int)uVar4 < 0) {
        if ((int)uVar8 < 2) {
          FUN_00000878(uVar2 + uVar7 * -0x800000 + 0x800000,uVar3,uVar1 & 0x80000000,uVar7 & 0xff);
          return;
        }
        iVar5 = uVar7 * -0x800000;
        uVar7 = 0x1000000;
        uVar6 = uVar3 >> 0x1f;
        uVar2 = uVar2 * 2 + iVar5 | uVar6;
        uVar3 = uVar3 << 1;
      }
      else {
        uVar3 = uVar3 >> 1 | uVar2 * -0x80000000;
        uVar6 = uVar7 * 0x800000;
        uVar2 = (uVar2 + uVar7 * -0x800000 + 0x800000 >> 1) + uVar6;
      }
    }
  }
  else {
    uVar6 = 1;
    uVar3 = ((int)uVar4 >> 0x1f) * 2 + 1;
    uVar2 = uVar1 + ((int)uVar4 >> 0x1f);
  }
  FUN_00000868(uVar2,uVar3,uVar6,uVar7,param_4);
  return;
}

/* 0x02DA FUN_000002da */
void FUN_000002da(uint param_1)

{
  FUN_00000230(param_1 ^ 0x80000000);
  return;
}

/* 0x02E2 FUN_000002e2 */
uint FUN_000002e2(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  if (((param_1 & 0x7fffffff) != 0) && ((param_2 & 0x7fffffff) != 0)) {
    iVar3 = ((param_1 & 0x7fffffff) >> 0x17) + ((param_2 & 0x7fffffff) >> 0x17);
    uVar1 = param_1 & 0x7fffff;
    uVar5 = param_2 & 0x7fffff;
    uVar2 = uVar5 * uVar1 + (uVar1 + uVar5) * 0x800000 >> 0x10;
    uVar6 = ((~uVar2 + (uVar5 >> 8) * (uVar1 >> 8) + (uVar1 + uVar5) * 0x80 >> 0x10) + 0x4001) *
            0x10000;
    iVar4 = iVar3 + -0x7f;
    if ((uVar5 * uVar1 & 0xffff) != 0) {
      uVar6 = uVar6 + 1;
    }
    uVar2 = uVar2 | uVar6;
    if (-1 < (int)uVar2) {
      uVar2 = uVar2 << 1;
      iVar4 = iVar3 + -0x80;
    }
    uVar1 = iVar4 * 0x1000000 + (uVar2 >> 7) + 1;
    uVar5 = uVar1 >> 1;
    if ((uVar2 & 0xff) == 0x80) {
      uVar5 = (uVar1 >> 2) << 1;
    }
    if (iVar4 < 0) {
      uVar5 = 0;
    }
    return uVar5 | (param_1 ^ param_2) & 0x80000000;
  }
  return 0;
}

/* 0x035C FUN_0000035c */
undefined4 FUN_0000035c(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  
  if (((param_1 & 0x7fffffff) != 0) && ((param_2 & 0x7fffffff) != 0)) {
    uVar1 = 0x800000;
    iVar6 = ((param_1 & 0x7fffffff) >> 0x17) - ((param_2 & 0x7fffffff) >> 0x17);
    uVar2 = (param_1 & 0x7fffff) + 0x800000;
    uVar4 = (param_2 & 0x7fffff) + 0x800000;
    iVar7 = iVar6 + 0x7d;
    if (uVar2 < uVar4) {
      uVar2 = uVar2 * 2;
    }
    else {
      iVar7 = iVar6 + 0x7e;
    }
    if (-1 < iVar7) {
      uVar5 = 0;
      do {
        if (uVar4 <= uVar2) {
          uVar2 = uVar2 - uVar4;
          uVar5 = uVar5 | uVar1;
        }
        uVar1 = uVar1 >> 1;
        uVar2 = uVar2 * 2;
      } while (uVar1 != 0);
      uVar3 = 0;
      if (uVar2 != 0) {
        if (uVar2 - uVar4 == 0) {
          uVar3 = 0x80000000;
        }
        else if (uVar2 < uVar4) {
          uVar3 = 1;
        }
        else {
          uVar3 = 0xfffffffe;
        }
      }
      uVar3 = FUN_00000868(iVar7 * 0x800000 + uVar5 + ((param_1 ^ param_2) & 0x80000000),uVar3);
      return uVar3;
    }
  }
  return 0;
}

/* 0x03D8 FUN_000003d8 */
uint FUN_000003d8(uint param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  bool bVar7;
  ulonglong uVar8;
  longlong lVar9;
  uint local_24;
  uint local_20;
  uint local_1c;
  
  iVar1 = (int)(param_2 ^ param_4) >> 0x1f;
  local_20 = -iVar1;
  uVar5 = param_3;
  uVar3 = param_4;
  if ((param_2 & 0x7fffffff) <= (param_4 & 0x7fffffff) &&
      (uint)(param_3 <= param_1) <= (param_2 & 0x7fffffff) - (param_4 & 0x7fffffff)) {
    uVar5 = param_1;
    uVar3 = param_2;
    param_2 = param_4;
    param_1 = param_3;
  }
  if ((uVar3 & 0x7fffffff) != 0 || uVar5 != 0) {
    local_24 = param_2 >> 0x14;
    local_1c = local_24 & 0x7ff;
    iVar2 = local_1c - ((uVar3 & 0x7fffffff) >> 0x14);
    if (iVar2 < 0x40) {
      uVar3 = uVar3 & 0xfffff | 0x100000;
      if (local_20 != 0) {
        bVar7 = uVar5 != 0;
        uVar5 = -uVar5;
        uVar3 = -(uint)bVar7 - uVar3;
      }
      uVar8 = FUN_00000800(uVar5,uVar3,0x40 - iVar2);
      uVar6 = (uint)(uVar8 >> 0x20);
      uVar4 = (uint)uVar8;
      lVar9 = FUN_00000842(uVar5,uVar3,iVar2,&local_24);
      lVar9 = lVar9 + CONCAT44(param_2,param_1);
      uVar5 = (uint)lVar9;
      uVar3 = (uint)((ulonglong)lVar9 >> 0x20);
      if (uVar3 >> 0x14 != local_24 || (int)local_24 < 0) {
        if (local_20 == 0) {
          uVar8 = CONCAT44((uint)((uVar8 >> 1) >> 0x20) | uVar5 * -0x80000000,(int)(uVar8 >> 1));
          lVar9 = CONCAT44((uVar3 + local_24 * -0x100000 + 0x100000 >> 1) + local_24 * 0x100000,
                           uVar5 >> 1 | uVar3 * -0x80000000);
        }
        else {
          if (iVar2 < 2) {
            uVar5 = FUN_00000904(uVar5,uVar3 + local_24 * -0x100000 + 0x100000,uVar4,uVar6,0,
                                 ((local_24 & 0xfff) >> 0xb) << 0x1f,local_1c);
            return uVar5;
          }
          lVar9 = CONCAT44(local_24 * -0x100000 + DAT_00000538 +
                           uVar3 * 2 + 0x200000 + (uint)CARRY4(uVar5,uVar5),
                           uVar5 * 2 | uVar6 >> 0x1f);
          uVar8 = CONCAT44(uVar6 * 2 + (uint)CARRY4(uVar4,uVar4),uVar4 * 2);
        }
      }
    }
    else {
      uVar8 = CONCAT44(-(uint)(1 < (uint)(iVar1 * -2)),iVar1 * 2 + 1);
      lVar9 = CONCAT44(param_2 - (param_1 < local_20),param_1 + iVar1);
    }
    param_1 = FUN_000008ea((int)lVar9,(int)((ulonglong)lVar9 >> 0x20),(int)uVar8,
                           (int)(uVar8 >> 0x20));
  }
  return param_1;
}

/* 0x053C FUN_0000053c */
void FUN_0000053c(int param_1,uint param_2,int param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  bool bVar8;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  int local_28;
  uint local_24;
  int local_20;
  uint local_1c;
  
  local_20 = param_3;
  local_28 = param_1;
  if ((param_1 != 0 || (param_2 & 0x7fffffff) != 0) && (param_3 != 0 || (param_4 & 0x7fffffff) != 0)
     ) {
    local_24 = param_2 & 0xfffff | 0x100000;
    local_1c = param_4 & 0xfffff | 0x100000;
    uVar3 = 0;
    uVar6 = 0;
    iVar1 = 0;
    iVar4 = iVar1;
    while( true ) {
      iVar5 = iVar4;
      for (iVar2 = iVar1 - iVar4; iVar2 <= iVar4; iVar2 = iVar2 + 1) {
        uVar7 = (uint)*(ushort *)((int)&local_20 + iVar2 * 2) *
                (uint)*(ushort *)((int)&local_28 + iVar5 * 2);
        bVar8 = CARRY4(uVar7,uVar3);
        uVar3 = uVar7 + uVar3;
        uVar6 = uVar6 + bVar8;
        iVar5 = iVar5 + -1;
      }
      *(short *)((int)&local_38 + iVar1 * 2) = (short)uVar3;
      uVar3 = uVar3 >> 0x10 | uVar6 << 0x10;
      uVar6 = uVar6 >> 0x10;
      iVar1 = iVar1 + 1;
      if (7 < iVar1) break;
      iVar4 = iVar1;
      if (2 < iVar1) {
        iVar4 = 3;
      }
    }
    FUN_00000904(local_30,local_2c,local_38,local_34,0,(param_2 ^ param_4) & 0x80000000,
                 ((param_2 & 0x7fffffff) >> 0x14) + ((param_4 & 0x7fffffff) >> 0x14) + DAT_00000608)
    ;
  }
  return;
}

/* 0x060C FUN_0000060c */
void FUN_0000060c(uint param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  bool bVar9;
  
  if ((param_1 != 0 || (param_2 & 0x7fffffff) != 0) && (param_3 != 0 || (param_4 & 0x7fffffff) != 0)
     ) {
    iVar1 = (((param_2 & 0x7fffffff) >> 0x14) - ((param_4 & 0x7fffffff) >> 0x14)) + DAT_000006f8;
    uVar4 = param_2 & 0xfffff | 0x100000;
    uVar6 = param_4 & 0xfffff | 0x100000;
    if (uVar6 < uVar4 || uVar4 - uVar6 < (uint)(param_3 <= param_1)) {
      iVar1 = iVar1 + 1;
    }
    else {
      bVar9 = CARRY4(param_1,param_1);
      param_1 = param_1 * 2;
      uVar4 = uVar4 * 2 + (uint)bVar9;
    }
    if (-1 < iVar1) {
      uVar3 = 0x100000;
      uVar7 = 0;
      uVar8 = 0;
      for (uVar2 = 0; uVar2 != 0 || uVar3 != 0; uVar2 = uVar2 >> 1 | uVar5) {
        if (uVar6 < uVar4 || uVar4 - uVar6 < (uint)(param_3 <= param_1)) {
          bVar9 = param_1 < param_3;
          param_1 = param_1 - param_3;
          uVar4 = (uVar4 - uVar6) - (uint)bVar9;
          uVar7 = uVar7 | uVar2;
          uVar8 = uVar8 | uVar3;
        }
        uVar5 = uVar3 << 0x1f;
        uVar3 = uVar3 >> 1;
        bVar9 = CARRY4(param_1,param_1);
        param_1 = param_1 * 2;
        uVar4 = uVar4 * 2 + (uint)bVar9;
      }
      if (param_1 != 0 || uVar4 != 0) {
        if (param_3 == param_1 && uVar4 == uVar6) {
          param_1 = 0;
          uVar4 = 0x80000000;
        }
        else if (uVar6 < uVar4 || uVar4 - uVar6 < (uint)(param_3 <= param_1)) {
          param_1 = 0xfffffffe;
          uVar4 = 0xffffffff;
        }
        else {
          param_1 = 1;
          uVar4 = 0;
        }
      }
      FUN_000008ea(uVar7,iVar1 * 0x100000 + uVar8 + ((param_2 ^ param_4) & 0x80000000),param_1,uVar4
                  );
    }
  }
  return;
}

/* 0x06FC FUN_000006fc */
undefined8 FUN_000006fc(int param_1,uint param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  bool bVar4;
  
  if ((param_2 & 0x7fffffff) != 0 || param_1 != 0) {
    uVar2 = (param_2 & 0x7fffffff) >> 0x14;
    iVar1 = -(uint)(uVar2 != 0);
    iVar3 = (int)param_3 >> 0x1f;
    bVar4 = -uVar2 < param_3;
    if ((int)((iVar1 - iVar3) - (uint)bVar4) < 0 !=
        (SBORROW4(iVar1,iVar3) != SBORROW4(iVar1 - iVar3,(uint)bVar4))) {
      return CONCAT44(param_2 + param_3 * 0x100000,param_1);
    }
    param_1 = 0;
    param_2 = 0;
  }
  return CONCAT44(param_2,param_1);
}

/* 0x0728 FUN_00000728 */
void FUN_00000728(uint param_1)

{
  uint uVar1;
  
  uVar1 = (int)param_1 >> 0x1f;
  FUN_00000878((param_1 ^ uVar1) - uVar1,0,uVar1 * -0x80000000,0x96);
  return;
}

/* 0x073E FUN_0000073e */
void FUN_0000073e(undefined4 param_1)

{
  FUN_00000878(param_1,0,0,0x96);
  return;
}

/* 0x074C FUN_0000074c */
void FUN_0000074c(uint param_1)

{
  uint uVar1;
  
  uVar1 = (int)param_1 >> 0x1f;
  FUN_00000904((param_1 ^ uVar1) - uVar1,0,0,0,0,uVar1 * -0x80000000,DAT_00000770);
  return;
}

/* 0x0774 FUN_00000774 */
void FUN_00000774(undefined4 param_1)

{
  FUN_00000904(param_1,0,0,0,0,0,DAT_0000078c);
  return;
}

/* 0x0790 FUN_00000790 */
uint FUN_00000790(uint param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = (param_1 & 0x7fffffff) >> 0x17;
  uVar1 = (param_1 & 0x7fffff) + 0x800000;
  if (uVar2 < 0x7f) {
    uVar1 = 0;
  }
  else {
    if (uVar2 < 0x97) {
      uVar1 = uVar1 >> (0x96 - uVar2 & 0xff);
    }
    else {
      uVar1 = uVar1 << (uVar2 - 0x96 & 0xff);
    }
    if ((param_1 & 0x80000000) != 0) {
      return -uVar1;
    }
  }
  return uVar1;
}

/* 0x07C4 FUN_000007c4 */
int FUN_000007c4(int param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = (param_2 & 0x7fffffff) >> 0x14;
  if ((int)uVar2 < DAT_000007f8) {
    return 0;
  }
  if ((int)uVar2 <= DAT_000007f8 + 0x34) {
    iVar1 = FUN_00000820(param_1,param_2 & 0xfffff | 0x100000,(DAT_000007f8 + 0x34) - uVar2);
    return iVar1;
  }
  return param_1 << (uVar2 + DAT_000007fc & 0xff);
}

/* 0x0800 FUN_00000800 */
longlong FUN_00000800(uint param_1,int param_2,uint param_3)

{
  if (0x1f < (int)param_3) {
    return (ulonglong)(param_1 << (param_3 - 0x20 & 0xff)) << 0x20;
  }
  return CONCAT44(param_2 << (param_3 & 0xff) | param_1 >> (0x20 - param_3 & 0xff),
                  param_1 << (param_3 & 0xff));
}

/* 0x0820 FUN_00000820 */
ulonglong FUN_00000820(uint param_1,uint param_2,uint param_3)

{
  if (0x1f < (int)param_3) {
    return (ulonglong)(param_2 >> (param_3 - 0x20 & 0xff));
  }
  return CONCAT44(param_2 >> (param_3 & 0xff),
                  param_1 >> (param_3 & 0xff) | param_2 << (0x20 - param_3 & 0xff));
}

/* 0x0842 FUN_00000842 */
undefined8 FUN_00000842(uint param_1,uint param_2,uint param_3)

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

/* 0x0868 FUN_00000868 */
uint FUN_00000868(uint param_1,uint param_2)

{
  if (((int)param_2 < 0) && (param_1 = param_1 + 1, (param_2 & 0x7fffffff) == 0)) {
    param_1 = param_1 & 0xfffffffe;
  }
  return param_1;
}

/* 0x0878 FUN_00000878 */
uint FUN_00000878(uint param_1,uint param_2,int param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0;
  if (param_1 >> 0x10 == 0) {
    iVar2 = 0x10;
    param_1 = param_1 << 0x10;
    if (param_1 == 0) {
      if (param_2 == 0) {
        return 0;
      }
      iVar2 = 0x11;
    }
  }
  if (param_1 >> 0x18 == 0) {
    param_1 = param_1 << 8;
    iVar2 = iVar2 + 8;
  }
  if (param_1 >> 0x1c == 0) {
    param_1 = param_1 << 4;
    iVar2 = iVar2 + 4;
  }
  if (param_1 >> 0x1e == 0) {
    param_1 = param_1 << 2;
    iVar2 = iVar2 + 2;
  }
  if (-1 < (int)param_1) {
    param_1 = param_1 << 1;
    iVar2 = iVar2 + 1;
  }
  if (param_2 != 0) {
    param_1 = param_1 | (uint)(param_2 << iVar2 != 0) | param_2 >> (0x20U - iVar2 & 0xff);
  }
  iVar2 = (param_4 - iVar2) + 7;
  if (iVar2 < 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = iVar2 * 0x800000 + (param_1 >> 8) + param_3;
    if (((int)(param_1 * 0x1000000) < 0) && (uVar1 = uVar1 + 1, (param_1 & 0x7f) == 0)) {
      return uVar1 & 0xfffffffe;
    }
  }
  return uVar1;
}

/* 0x08EA FUN_000008ea */
undefined8 FUN_000008ea(uint param_1,int param_2,uint param_3,int param_4)

{
  bool bVar1;
  
  if (param_4 < 0) {
    bVar1 = 0xfffffffe < param_1;
    param_1 = param_1 + 1;
    param_2 = param_2 + (uint)bVar1;
    if ((param_3 & 0x7fffffff) == 0 && param_4 * 2 + (uint)CARRY4(param_3,param_3) == 0) {
      param_1 = param_1 & 0xfffffffe;
    }
  }
  return CONCAT44(param_2,param_1);
}

/* 0x0904 FUN_00000904 */
uint FUN_00000904(undefined4 param_1,int param_2,int param_3,int param_4,uint param_5,int param_6,
                 int param_7)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  ulonglong uVar4;
  undefined8 uVar5;
  longlong lVar6;
  
  if (param_2 == 0) {
    iVar1 = FUN_000082a4();
    iVar1 = iVar1 + 0x20;
  }
  else {
    iVar1 = FUN_000082a4(param_2);
  }
  uVar4 = FUN_00000800(param_1,param_2,iVar1);
  uVar2 = (uint)(uVar4 >> 0x20);
  uVar3 = (uint)uVar4;
  if ((uVar3 != 0 || param_3 != 0) || (uVar2 != 0 || param_4 != 0)) {
    if (param_3 != 0 || param_4 != 0) {
      uVar5 = FUN_00000820(param_3,param_4,0x40 - iVar1);
      lVar6 = FUN_00000800(param_3,param_4,iVar1);
      uVar4 = CONCAT44(uVar2 | (uint)((ulonglong)uVar5 >> 0x20),
                       uVar3 | (uint)uVar5 | (uint)(lVar6 != 0));
    }
    uVar3 = (uint)(uVar4 >> 0xb);
    iVar1 = (param_7 - iVar1) + 10;
    if (iVar1 < 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = FUN_000008ea(uVar3 + param_5,
                           iVar1 * 0x100000 + (int)((uVar4 >> 0xb) >> 0x20) + param_6 +
                           (uint)CARRY4(uVar3,param_5),0,(int)uVar4 << 0x15);
    }
  }
  return uVar3;
}

/* 0x09A8 FUN_000009a8 */
void FUN_000009a8(void)

{
  byte bVar1;
  undefined4 *puVar2;
  byte *pbVar3;
  byte *pbVar4;
  uint extraout_r2;
  uint uVar5;
  uint uVar6;
  byte *pbVar7;
  undefined4 *puVar8;
  byte *pbVar9;
  uint uVar10;
  longlong lVar11;
  
  puVar2 = puRam000009c8;
  for (puVar8 = puRam000009c4; puVar8 < puVar2; puVar8 = puVar8 + 4) {
    (*(code *)puVar8[3])(*puVar8,puVar8[1],puVar8[2]);
  }
  lVar11 = Runtime_Entry();
  uVar5 = extraout_r2;
  do {
    pbVar9 = (byte *)((int)((ulonglong)lVar11 >> 0x20) + uVar5);
    do {
      pbVar4 = (byte *)((ulonglong)lVar11 >> 0x20);
      pbVar7 = (byte *)lVar11;
      uVar10 = (uint)*pbVar7;
      pbVar3 = pbVar7 + 1;
      uVar6 = uVar10 & 7;
      if ((*pbVar7 & 7) == 0) {
        uVar6 = (uint)*pbVar3;
        pbVar3 = pbVar7 + 2;
      }
      uVar5 = (int)uVar10 >> 4;
      if (uVar5 == 0) {
        uVar5 = (uint)*pbVar3;
        pbVar3 = pbVar3 + 1;
      }
      while (uVar6 = uVar6 - 1, uVar6 != 0) {
        *pbVar4 = *pbVar3;
        pbVar3 = pbVar3 + 1;
        pbVar4 = pbVar4 + 1;
      }
      if ((int)(uVar10 << 0x1c) < 0) {
        bVar1 = *pbVar3;
        pbVar3 = pbVar3 + 1;
        pbVar7 = pbVar4 + -(uint)bVar1;
        uVar5 = uVar5 + 2;
        while (uVar5 = uVar5 - 1, -1 < (int)uVar5) {
          *pbVar4 = *pbVar7;
          pbVar4 = pbVar4 + 1;
          pbVar7 = pbVar7 + 1;
        }
      }
      else {
        while (uVar5 = uVar5 - 1, -1 < (int)uVar5) {
          *pbVar4 = 0;
          pbVar4 = pbVar4 + 1;
        }
      }
      lVar11 = CONCAT44(pbVar4,pbVar3);
    } while (pbVar4 < pbVar9);
    lVar11 = ZEXT48(pbVar4) << 0x20;
  } while( true );
}

/* 0x09CC FUN_000009cc */
void FUN_000009cc(byte *param_1,byte *param_2,int param_3)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  byte *pbVar5;
  byte *pbVar6;
  uint uVar7;
  code *UNRECOVERED_JUMPTABLE;
  
  pbVar6 = param_2 + param_3;
  do {
    uVar7 = (uint)*param_1;
    uVar4 = uVar7 & 7;
    pbVar5 = param_1 + 1;
    if ((*param_1 & 7) == 0) {
      uVar4 = (uint)param_1[1];
      pbVar5 = param_1 + 2;
    }
    param_1 = pbVar5;
    uVar2 = (int)uVar7 >> 4;
    if (uVar2 == 0) {
      uVar2 = (uint)*param_1;
      param_1 = param_1 + 1;
    }
    while (uVar4 = uVar4 - 1, uVar4 != 0) {
      *param_2 = *param_1;
      param_1 = param_1 + 1;
      param_2 = param_2 + 1;
    }
    if ((int)(uVar7 << 0x1c) < 0) {
      bVar1 = *param_1;
      param_1 = param_1 + 1;
      pbVar5 = param_2 + -(uint)bVar1;
      iVar3 = uVar2 + 2;
      while (iVar3 = iVar3 + -1, -1 < iVar3) {
        *param_2 = *pbVar5;
        param_2 = param_2 + 1;
        pbVar5 = pbVar5 + 1;
      }
    }
    else {
      while (uVar2 = uVar2 - 1, -1 < (int)uVar2) {
        *param_2 = 0;
        param_2 = param_2 + 1;
      }
    }
  } while (param_2 < pbVar6);
                    /* WARNING: Could not recover jumptable at 0x00000a20. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(0);
  return;
}

/* 0x0A24 IRQ_13 */
void IRQ_13(void)

{
  ushort uVar1;
  int iVar2;
  ushort *puVar3;
  ushort uVar4;
  
  iVar2 = DAT_00000a80;
  if (*(int *)(DAT_00000a80 + 0x1c) << 0x18 < 0) {
    *(uint *)(DAT_00000a80 + 0x54) = *(uint *)(DAT_00000a80 + 0x54) & 0xffff7fff;
    *DAT_00000a84 = 0;
    *(uint *)(iVar2 + 0x20) = *(uint *)(iVar2 + 0x20) | 0x80;
    *DAT_00000a88 = 1;
    *DAT_00000a8c = 0;
    puVar3 = DAT_00000a98;
    uVar1 = *DAT_00000a98;
    if (*DAT_00000a90 == '\0') {
      *DAT_00000a94 = *DAT_00000a94 | 1;
      uVar4 = 8;
    }
    else {
      if (*DAT_00000a90 != '\x02') {
        return;
      }
      *DAT_00000a94 = *DAT_00000a94 | 2;
      uVar4 = 0x2000;
    }
    *puVar3 = uVar1 | uVar4;
  }
  return;
}

/* 0x0A9C IRQ_12 */
void IRQ_12(void)

{
  char *pcVar1;
  undefined2 *puVar2;
  uint *puVar3;
  int iVar4;
  undefined1 *puVar5;
  short *psVar6;
  int *piVar7;
  char cVar8;
  undefined1 uVar9;
  short sVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint *puVar15;
  
  *(undefined4 *)(DAT_00000ca8 + 0x14) = *(undefined4 *)(DAT_00000ca8 + 0xc);
  if (*DAT_00000cac == '\x01') {
    FUN_00001014();
  }
  else {
    if (*DAT_00000cb0 == '\x01') {
      *DAT_00000cb0 = '\0';
      FUN_00004a18();
    }
    iVar4 = DAT_00000cc0;
    puVar3 = DAT_00000cbc;
    puVar2 = DAT_00000cb8;
    pcVar1 = DAT_00000cb4;
    iVar11 = DAT_00000ca8;
    cVar8 = *DAT_00000cb4;
    if (cVar8 == '\0') {
      *DAT_00000cc4 = DAT_00000cb8[1];
      *(undefined2 *)(iVar4 + 6) = 0;
      *puVar3 = 0;
    }
    else {
      if (cVar8 == '\x01') {
        uVar12 = *(int *)(DAT_00000ca8 + 0x74) + *DAT_00000cbc;
        *DAT_00000cbc = uVar12;
        *DAT_00000cc4 = puVar2[1];
        sVar10 = *(short *)(iVar4 + 6) + 1;
        *(short *)(iVar4 + 6) = sVar10;
        iVar11 = DAT_00000cc8;
        if (sVar10 != 0x400) goto LAB_00000c22;
        *(undefined2 *)(iVar4 + 6) = 0;
        *(short *)(iVar11 + 0x3c) = (short)((uVar12 & 0x3ffffff) >> 10);
        cVar8 = '\x02';
      }
      else {
        if (cVar8 != '\x03') {
          if (cVar8 == '\x05') {
            uVar9 = FUN_000026a4();
            psVar6 = DAT_00000ce0;
            puVar5 = DAT_00000cdc;
            *DAT_00000cdc = uVar9;
            if (DAT_00000ce4 < *psVar6) {
              FUN_00000e08();
            }
            uVar9 = *puVar5;
            if (*DAT_00000ce8 != '\0') {
              uVar9 = FUN_00009af4();
            }
            *DAT_00000cec = uVar9;
            FUN_0000229c(DAT_00000cf0);
            sVar10 = (short)*(undefined4 *)(iVar11 + 0x74) - *(short *)(DAT_00000cc8 + 0x3c);
            *DAT_00000cf4 = sVar10;
            psVar6 = DAT_00000cf8;
            iVar11 = (*(int *)(iVar4 + 0xc) + (int)sVar10) - (int)*DAT_00000cf8;
            *(int *)(iVar4 + 0xc) = iVar11;
            *psVar6 = (short)(iVar11 >> 3);
            sVar10 = puVar2[2];
            *DAT_00000cfc = sVar10;
            psVar6 = DAT_00000d04;
            iVar11 = (*DAT_00000d00 + (int)sVar10) - (int)*DAT_00000d04;
            *DAT_00000d00 = iVar11;
            piVar7 = DAT_00000d08;
            sVar10 = (short)((uint)iVar11 >> 8);
            *psVar6 = sVar10;
            piVar7[4] = piVar7[4] | 1;
            *piVar7 = sVar10 * 0x19a;
            piVar7[1] = (uint)*DAT_00000d0c;
            *(short *)(DAT_00000d10 + 0xc) = (short)piVar7[2];
            *DAT_00000cc4 = puVar2[1];
            *DAT_00000d14 = puVar2[3];
            FUN_000027c0(*DAT_00000ce0);
            *DAT_00000d18 = puVar2[4];
            *DAT_00000d1c = *puVar2;
            FUN_000010b8();
          }
          goto LAB_00000c22;
        }
        uVar13 = *(int *)(DAT_00000ca8 + 0x68) + *DAT_00000ccc;
        *DAT_00000ccc = uVar13;
        uVar12 = *(int *)(iVar11 + 0x6c) + *DAT_00000cd0;
        *DAT_00000cd0 = uVar12;
        uVar14 = *(int *)(iVar11 + 0x70) + *DAT_00000cd4;
        *DAT_00000cd4 = uVar14;
        sVar10 = *(short *)(iVar4 + 6) + 1;
        *(short *)(iVar4 + 6) = sVar10;
        iVar11 = DAT_00000cd8;
        if (sVar10 != 0x400) goto LAB_00000c22;
        *(undefined2 *)(iVar4 + 6) = 0;
        *(uint *)(iVar11 + 0x14) = *(uint *)(iVar11 + 0x14) & 0xffff7fff;
        iVar11 = DAT_00000cc8;
        *(short *)(DAT_00000cc8 + 0x18) = (short)((uVar13 & 0x3ffffff) >> 10);
        *(short *)(iVar11 + 0x1a) = (short)((uVar12 & 0x3ffffff) >> 10);
        *(short *)(iVar11 + 0x1c) = (short)((uVar14 & 0x3ffffff) >> 10);
        cVar8 = '\x04';
      }
      *pcVar1 = cVar8;
    }
  }
LAB_00000c22:
  puVar3 = DAT_00000d24;
  *DAT_00000d20 = *DAT_00000d20 + 1;
  uVar12 = *puVar3;
  *puVar3 = uVar12 + 1;
  puVar3[1] = puVar3[1] + (uint)(0xfffffffe < uVar12);
  puVar3 = DAT_00000d28;
  uVar12 = *DAT_00000d28;
  puVar15 = DAT_00000d28 + 1;
  *DAT_00000d28 = uVar12 + 1;
  puVar3[1] = *puVar15 + (uint)(0xfffffffe < uVar12);
  puVar3 = DAT_00000d2c;
  uVar12 = *DAT_00000d2c;
  puVar15 = DAT_00000d2c + 1;
  *DAT_00000d2c = uVar12 + 1;
  puVar3[1] = *puVar15 + (uint)(0xfffffffe < uVar12);
  if (*DAT_00000d30 < 16000) {
    *DAT_00000d30 = *DAT_00000d30 + 1;
  }
  if (*DAT_00000d34 < 16000) {
    *DAT_00000d34 = *DAT_00000d34 + 1;
  }
  if (*DAT_00000d38 < 64000) {
    *DAT_00000d38 = *DAT_00000d38 + 1;
  }
  if (*DAT_00000d3c < 64000) {
    *DAT_00000d3c = *DAT_00000d3c + 1;
  }
  if (*DAT_00000d40 < 16000) {
    *DAT_00000d40 = *DAT_00000d40 + 1;
  }
  FUN_00003b50();
  FUN_00005d80();
  FUN_00007e64();
  FUN_00000d44();
  return;
}

/* 0x0D44 FUN_00000d44 */
void FUN_00000d44(void)

{
  *(uint *)(DAT_00000d50 + 0x18) = *(uint *)(DAT_00000d50 + 0x18) | 8;
  return;
}

/* 0x0D54 FUN_00000d54 */
void FUN_00000d54(void)

{
  *(uint *)(DAT_00000d60 + 0x18) = *(uint *)(DAT_00000d60 + 0x18) | 0x20;
  return;
}

/* 0x0D64 FUN_00000d64 */
void FUN_00000d64(undefined4 param_1,undefined4 param_2)

{
  FUN_00000f2c(param_2,param_1);
  return;
}

/* 0x0D72 FUN_00000d72 */
void FUN_00000d72(void)

{
  FUN_00002720();
  return;
}

/* 0x0D7A FUN_00000d7a */
void FUN_00000d7a(int param_1,int param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = 0;
  do {
    uVar1 = 0;
    iVar3 = uVar2 * 4 + param_2;
    do {
      *(byte *)(iVar3 + uVar1) =
           *(byte *)(iVar3 + uVar1) ^ *(byte *)(param_3 + (param_1 * 4 + uVar2) * 4 + uVar1);
      uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < 4);
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 4);
  return;
}

/* 0x0DA8 FUN_00000da8 */
void FUN_00000da8(undefined4 param_1)

{
  FUN_00000d72(DAT_00000db4,param_1);
  return;
}

/* 0x0DB8 FUN_00000db8 */
uint FUN_00000db8(uint param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if (*(uint *)(uVar1 * 4 + DAT_00000dfc + 4) < param_1) {
      uVar1 = FUN_000045de((int)*(short *)(DAT_00000dfc + -0x6c + uVar1 * 2),
                           *(undefined4 *)(DAT_00000dfc + uVar1 * 4),
                           (int)*(short *)(uVar1 * 2 + DAT_00000dfc + -0x6c + 2),
                           *(undefined4 *)(uVar1 * 4 + DAT_00000dfc + 4),param_1);
      if (DAT_00000e00 < uVar1) {
        uVar1 = DAT_00000e00;
      }
      return uVar1;
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x35);
  return DAT_00000e04;
}

/* 0x0E08 FUN_00000e08 */
void FUN_00000e08(uint param_1)

{
  char cVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  char *pcVar7;
  int iVar8;
  undefined1 *puVar9;
  uint uVar10;
  uint uVar11;
  
  pcVar7 = DAT_00000f14;
  if (DAT_00000f18 < *(uint *)(DAT_00000f14 + 0x40)) {
    *(uint *)(DAT_00000f14 + 0x40) = DAT_00000f18;
  }
  else {
    *(uint *)(DAT_00000f14 + 0x40) = *(uint *)(DAT_00000f14 + 0x40) + 1;
  }
  uVar10 = (uint)*(ushort *)(pcVar7 + 0xe);
  if (uVar10 == param_1) {
    return;
  }
  uVar11 = *(uint *)(pcVar7 + 0x40);
  if (((uVar11 <= *(uint *)(pcVar7 + 0x3c) << 1) && (*(uint *)(pcVar7 + 0x3c) >> 1 <= uVar11)) ||
     (*(short *)(DAT_00000f1c + 8) < 0x1e)) {
    *(uint *)(pcVar7 + 0x3c) = uVar11;
    pcVar7[0x40] = '\0';
    pcVar7[0x41] = '\0';
    pcVar7[0x42] = '\0';
    pcVar7[0x43] = '\0';
    uVar10 = param_1;
  }
  iVar8 = DAT_00000f20;
  uVar3 = *(ushort *)(pcVar7 + 6);
  uVar6 = (ushort)uVar10;
  *(ushort *)(pcVar7 + 6) = uVar3 & uVar6;
  uVar4 = *(ushort *)(pcVar7 + 0x10);
  *(ushort *)(pcVar7 + 0x10) = uVar4 | uVar6;
  *(ushort *)(pcVar7 + 0xe) = uVar6;
  puVar9 = DAT_00000f24;
  cVar1 = pcVar7[1];
  pcVar7[1] = cVar1 + '\x01';
  cVar2 = DAT_00000f14[3];
  if (uVar10 == 7) {
    pcVar7[0x16] = '\0';
    pcVar7[0x17] = '\0';
    pcVar7[0x14] = '\0';
    pcVar7[0x15] = '\0';
    if (cVar2 == '\0') {
      *(uint *)(iVar8 + 0x14) = *(uint *)(iVar8 + 0x14) & 0xffff7fff;
      *DAT_00000f28 = 0;
      *puVar9 = 1;
      pcVar7[3] = '\x01';
    }
    uVar5 = *(ushort *)(pcVar7 + 0x12);
    if (uVar5 != 0) {
      *pcVar7 = '\x01';
      pcVar7[0xc] = '\0';
      pcVar7[0xd] = '\0';
      if (9 < uVar5) goto LAB_00000eec;
    }
    *(ushort *)(pcVar7 + 0x12) = uVar5 + 1;
  }
  else if (uVar10 == 0) {
    pcVar7[0x16] = '\0';
    pcVar7[0x17] = '\0';
    pcVar7[0x12] = '\0';
    pcVar7[0x13] = '\0';
    if (cVar2 == '\0') {
      *(uint *)(iVar8 + 0x14) = *(uint *)(iVar8 + 0x14) & 0xffff7fff;
      *DAT_00000f28 = 0;
      *puVar9 = 1;
      pcVar7[3] = '\x01';
    }
    uVar5 = *(ushort *)(pcVar7 + 0x14);
    if (uVar5 != 0) {
      *pcVar7 = '\x01';
      pcVar7[0xc] = '\x01';
      pcVar7[0xd] = '\0';
      if (9 < uVar5) goto LAB_00000eec;
    }
    *(ushort *)(pcVar7 + 0x14) = uVar5 + 1;
  }
  else if (*(ushort *)(pcVar7 + 0x16) < 6) {
    *(ushort *)(pcVar7 + 0x16) = *(ushort *)(pcVar7 + 0x16) + 1;
  }
  else {
    pcVar7[0x12] = '\0';
    pcVar7[0x13] = '\0';
    pcVar7[0x14] = '\0';
    pcVar7[0x15] = '\0';
    pcVar7[0x18] = '\0';
    pcVar7[0x19] = '\0';
    pcVar7[2] = '\0';
    *pcVar7 = '\0';
    pcVar7[0xc] = '\0';
    pcVar7[0xd] = '\0';
    *puVar9 = 0;
    pcVar7[8] = '\0';
    pcVar7[9] = '\0';
    pcVar7[3] = '\0';
  }
LAB_00000eec:
  if ((char)(cVar1 + '\x01') == '\x04') {
    *(ushort *)(pcVar7 + 8) = uVar3 & uVar6;
    *(ushort *)(pcVar7 + 10) = uVar4 | uVar6;
    pcVar7[0x10] = '\0';
    pcVar7[0x11] = '\0';
    pcVar7[6] = -1;
    pcVar7[7] = '\0';
    pcVar7[1] = '\0';
  }
  if ((*pcVar7 != '\0') && ((byte)pcVar7[2] < 100)) {
    pcVar7[2] = pcVar7[2] + 1;
  }
  return;
}

/* 0x0F2C FUN_00000f2c */
void FUN_00000f2c(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  undefined1 uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  char cVar7;
  
  FUN_00000d7a(0,param_1,param_2,param_4,param_4);
  iVar3 = DAT_00000fb4;
  cVar7 = '\x01';
  while( true ) {
    uVar6 = 0;
    do {
      uVar4 = 0;
      do {
        iVar5 = uVar4 * 4 + param_1;
        uVar2 = *(undefined1 *)(iVar3 + (uint)*(byte *)(iVar5 + uVar6));
        uVar4 = uVar4 + 1 & 0xff;
        *(undefined1 *)(iVar5 + uVar6) = uVar2;
      } while (uVar4 < 4);
      uVar6 = uVar6 + 1 & 0xff;
    } while (uVar6 < 4);
    uVar1 = *(undefined1 *)(param_1 + 1);
    *(undefined1 *)(param_1 + 1) = *(undefined1 *)(param_1 + 5);
    *(undefined1 *)(param_1 + 5) = *(undefined1 *)(param_1 + 9);
    *(undefined1 *)(param_1 + 9) = *(undefined1 *)(param_1 + 0xd);
    *(undefined1 *)(param_1 + 0xd) = uVar1;
    uVar1 = *(undefined1 *)(param_1 + 2);
    *(undefined1 *)(param_1 + 2) = *(undefined1 *)(param_1 + 10);
    *(undefined1 *)(param_1 + 10) = uVar1;
    uVar1 = *(undefined1 *)(param_1 + 6);
    *(undefined1 *)(param_1 + 6) = *(undefined1 *)(param_1 + 0xe);
    *(undefined1 *)(param_1 + 0xe) = uVar1;
    uVar1 = *(undefined1 *)(param_1 + 3);
    *(undefined1 *)(param_1 + 3) = *(undefined1 *)(param_1 + 0xf);
    *(undefined1 *)(param_1 + 0xf) = *(undefined1 *)(param_1 + 0xb);
    *(undefined1 *)(param_1 + 0xb) = *(undefined1 *)(param_1 + 7);
    *(undefined1 *)(param_1 + 7) = uVar1;
    if (cVar7 == '\n') break;
    FUN_0000450c(param_1);
    FUN_00000d7a(cVar7,param_1,param_2);
    cVar7 = cVar7 + '\x01';
  }
  FUN_00000d7a(10,param_1,param_2,uVar2,param_4);
  return;
}

/* 0x0FB8 FUN_00000fb8 */
void FUN_00000fb8(uint param_1,int param_2)

{
  byte bVar1;
  
  bVar1 = 0;
  param_1 = param_2 << 0x18 ^ param_1;
  do {
    if ((int)param_1 < 0) {
      param_1 = param_1 << 1 ^ DAT_00000fd8;
    }
    else {
      param_1 = param_1 << 1;
    }
    bVar1 = bVar1 + 1;
  } while (bVar1 < 8);
  return;
}

/* 0x0FDC IRQ_9 */
void IRQ_9(void)

{
  ushort uVar1;
  int iVar2;
  
  iVar2 = DAT_00001004;
  uVar1 = *(ushort *)(DAT_00001004 + 2);
  *(ushort *)(DAT_00001004 + 2) = uVar1 + 1;
  if (DAT_00001008 < uVar1) {
    *(undefined2 *)(iVar2 + 2) = 0;
    *(short *)(iVar2 + 4) = *(short *)(iVar2 + 4) + 1;
  }
  *DAT_0000100c = 1;
  *(undefined4 *)(DAT_00001010 + 0x24) = *(undefined4 *)(DAT_00001010 + 0x1c);
  return;
}

/* 0x1014 FUN_00001014 */
void FUN_00001014(void)

{
  short sVar1;
  undefined2 uVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined4 uVar6;
  
  FUN_00004b64();
  iVar3 = DAT_000010a0;
  *(undefined4 *)(DAT_000010a0 + 4) = 0;
  *(undefined4 *)(iVar3 + 8) = 0;
  *(undefined4 *)(iVar3 + 0xc) = 0;
  puVar4 = DAT_000010a4;
  *DAT_000010a4 = 0;
  puVar4[1] = 1;
  *(uint *)(iVar3 + 0x14) = *(uint *)(iVar3 + 0x14) | 0x8000;
  puVar5 = DAT_000010a8;
  *DAT_000010a8 = 1;
  do {
    sVar1 = *(short *)(puVar4 + 4);
    *(short *)(puVar4 + 4) = sVar1 + -1;
  } while (sVar1 != 0);
  *(undefined2 *)(puVar4 + 4) = 500;
  *(uint *)(iVar3 + 0x14) = *(uint *)(iVar3 + 0x14) & 0xffff7fff;
  *puVar5 = 0;
  do {
    sVar1 = *(short *)(puVar4 + 4);
    *(short *)(puVar4 + 4) = sVar1 + -1;
  } while (sVar1 != 0);
  uVar2 = (undefined2)DAT_000010ac;
  *(undefined2 *)(puVar4 + 4) = uVar2;
  uVar6 = DAT_000010b0;
  *(undefined4 *)(iVar3 + 4) = DAT_000010b0;
  *(undefined4 *)(iVar3 + 8) = uVar6;
  *(undefined4 *)(iVar3 + 0xc) = uVar6;
  *puVar4 = 2;
  puVar4[1] = 3;
  *(uint *)(iVar3 + 0x14) = *(uint *)(iVar3 + 0x14) | 0x8000;
  *puVar5 = 1;
  do {
    sVar1 = *(short *)(puVar4 + 4);
    *(short *)(puVar4 + 4) = sVar1 + -1;
  } while (sVar1 != 0);
  *(undefined2 *)(puVar4 + 4) = 500;
  *(uint *)(iVar3 + 0x14) = *(uint *)(iVar3 + 0x14) & 0xffff7fff;
  *puVar5 = 0;
  do {
    sVar1 = *(short *)(puVar4 + 4);
    *(short *)(puVar4 + 4) = sVar1 + -1;
  } while (sVar1 != 0);
  *(undefined2 *)(puVar4 + 4) = uVar2;
  *puVar4 = 4;
  puVar4[1] = 4;
  *DAT_000010b4 = 0;
  return;
}

/* 0x10B8 FUN_000010b8 */
void FUN_000010b8(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  char *pcVar4;
  char *pcVar5;
  char *pcVar6;
  undefined2 *puVar7;
  short *psVar8;
  int *piVar9;
  int *piVar10;
  int *piVar11;
  ushort *puVar12;
  undefined2 uVar13;
  undefined4 uVar14;
  int *piVar15;
  int *piVar16;
  uint uVar17;
  undefined4 extraout_r1;
  int iVar18;
  short *psVar19;
  int iVar20;
  int iVar21;
  int iVar22;
  int iVar23;
  short sVar24;
  short sVar25;
  undefined2 local_30;
  undefined2 uStack_2e;
  
  pcVar4 = DAT_000014b4;
  *(undefined2 *)(DAT_000014b4 + 2) = *DAT_000014b0;
  FUN_0000259c(DAT_000014b8,pcVar4 + 0x5c);
  puVar7 = DAT_000014bc;
  *(undefined2 *)(pcVar4 + 0x60) = *DAT_000014bc;
  *(short *)(pcVar4 + 0x62) =
       (short)((uint)(DAT_000014c0 * (*(int *)(puVar7 + 2) - *(int *)(puVar7 + 4))) >> 0x10);
  iVar20 = DAT_000014c4;
  uVar17 = (uint)*(short *)(pcVar4 + 2);
  if (uVar17 < 0x4000) {
    iVar18 = (int)uVar17 >> 4;
    *(short *)(pcVar4 + 4) = (short)iVar18;
    psVar19 = DAT_000014c8;
    *DAT_000014c8 = *(short *)(iVar20 + iVar18 * 2);
    sVar24 = *(short *)(iVar20 + (0x400 - iVar18) * 2);
LAB_00001150:
    psVar19[1] = sVar24;
  }
  else if (DAT_000014cc < uVar17 - 0x4000) {
    if (uVar17 + 0x8000 < DAT_000014cc + 2) {
      iVar18 = (int)(uVar17 + 0x8000) >> 4;
      *(short *)(pcVar4 + 4) = (short)iVar18;
      psVar19 = DAT_000014c8;
      *DAT_000014c8 = -*(short *)(iVar20 + iVar18 * 2);
      sVar24 = -*(short *)(iVar20 + (0x400 - iVar18) * 2);
      goto LAB_00001150;
    }
    if (uVar17 + DAT_000014cc < DAT_000014cc) {
      iVar18 = (int)-uVar17 >> 4;
      *(short *)(pcVar4 + 4) = (short)iVar18;
      psVar19 = DAT_000014c8;
      *DAT_000014c8 = -*(short *)(iVar20 + iVar18 * 2);
      sVar24 = *(short *)(iVar20 + (0x400 - iVar18) * 2);
      goto LAB_00001170;
    }
  }
  else {
    iVar18 = (int)(DAT_000014d0 - uVar17) >> 4;
    *(short *)(pcVar4 + 4) = (short)iVar18;
    psVar19 = DAT_000014c8;
    *DAT_000014c8 = *(short *)(iVar20 + iVar18 * 2);
    sVar24 = -*(short *)(iVar20 + (0x400 - iVar18) * 2);
LAB_00001170:
    psVar19[1] = sVar24;
  }
  pcVar5 = DAT_000014b4;
  uVar14 = FUN_00003f2c(*(undefined4 *)(DAT_000014b4 + 0x60));
  local_30 = (undefined2)uVar14;
  *(undefined2 *)(pcVar5 + 100) = local_30;
  uStack_2e = (undefined2)((uint)uVar14 >> 0x10);
  *(undefined2 *)(pcVar5 + 0x66) = uStack_2e;
  psVar19 = DAT_000014d4;
  pcVar6 = DAT_000014b4;
  sVar24 = *DAT_000014d4;
  *DAT_000014d8 = sVar24;
  psVar8 = DAT_000014dc;
  sVar25 = -*(short *)(pcVar6 + 0x66);
  *psVar19 = sVar25;
  iVar20 = (int)*psVar8;
  if ((iVar20 < sVar25) || (iVar20 = -iVar20, sVar25 < iVar20)) {
    *psVar19 = (short)iVar20;
  }
  piVar9 = DAT_000014e8;
  piVar16 = DAT_000014e4;
  sVar25 = *psVar19;
  iVar18 = ((int)sVar25 + (int)sVar24) * (*DAT_000014e0 >> 1) + *DAT_000014e4;
  *DAT_000014e4 = iVar18;
  iVar20 = *piVar9 * 0x8000;
  if ((iVar20 < iVar18) || (iVar20 = *piVar9 * -0x8000, iVar20 - iVar18 != 0 && iVar18 <= iVar20)) {
    *piVar16 = iVar20;
  }
  piVar15 = DAT_000014f4;
  piVar9 = DAT_000014f0;
  iVar18 = *piVar16 >> (*DAT_000014ec + 0xf & 0xff);
  *DAT_000014f0 = iVar18;
  piVar11 = DAT_00001500;
  piVar10 = DAT_000014fc;
  iVar18 = ((int)sVar25 * *piVar15 >> (*DAT_000014f8 + 0xf & 0xff)) + iVar18;
  *DAT_000014fc = iVar18;
  iVar20 = *piVar11;
  if ((iVar20 < iVar18) || (iVar20 = -iVar20, iVar18 < iVar20)) {
    *piVar10 = iVar20;
  }
  iVar20 = (int)*(short *)(DAT_00001504 + 8);
  uVar14 = 0;
  if (iVar20 < 0x3e) {
    *piVar16 = 0;
    *piVar10 = 0;
  }
  *(short *)(DAT_000014b4 + 0x5a) = (short)*DAT_000014fc;
  iVar18 = ((int)*(short *)(pcVar6 + 100) + *(int *)(pcVar4 + 0x54)) - (int)*(short *)(pcVar4 + 6);
  *(int *)(pcVar4 + 0x54) = iVar18;
  psVar19 = DAT_00001508;
  sVar24 = (short)(iVar18 >> 5);
  iVar21 = (int)sVar24;
  *(short *)(pcVar4 + 6) = sVar24;
  *psVar19 = sVar24;
  piVar15 = DAT_00001514;
  iVar18 = DAT_000014d0;
  if (*DAT_0000150c == '\x01') {
    if (*DAT_00001518 == '\x01') {
      if (*DAT_00001528 != '\x01') {
        if (*DAT_0000152c != '\x01') {
          if ((*DAT_00001530 < -5) || ((int)(uint)*DAT_00001538 < (int)*DAT_00001534))
          goto LAB_00001404;
          goto LAB_000013fa;
        }
        if (iVar20 < 0x54) goto LAB_000012f8;
        piVar16 = DAT_00001514;
        if ((iVar21 <= *DAT_0000153c) && ((int)*DAT_00001530 <= -(int)*DAT_00001540)) {
          iVar18 = *DAT_00001514 + 5;
          goto LAB_00001ac8;
        }
        iVar18 = *DAT_00001514;
        if (iVar18 < 0) goto code_r0x000012e8;
LAB_000012ec:
        iVar18 = iVar18 + -2;
        goto LAB_00001ac8;
      }
      iVar20 = *DAT_00001514;
      if (iVar20 < *(int *)(DAT_00001544 + 8)) {
        iVar20 = iVar20 + 1;
LAB_00001326:
        *DAT_00001514 = iVar20;
      }
      else if (*(int *)(DAT_00001544 + 8) < iVar20) {
        iVar20 = iVar20 + -1;
        goto LAB_00001326;
      }
      iVar18 = DAT_000014d0 + -7;
      if ((iVar18 < iVar20) || (iVar18 = -iVar18, iVar20 < iVar18)) goto LAB_000018d0;
    }
    else {
      if (*DAT_0000151c < 0x5b) {
        bVar1 = *DAT_00001520;
        if (*DAT_00001524 == '\x01') {
          if (bVar1 < 0x1f) goto LAB_0000133e;
          if (bVar1 < 0x3d) goto LAB_0000135e;
          uVar13 = 0x142;
        }
        else {
          if (bVar1 < 0x1f) goto LAB_00001292;
          if (bVar1 < 0x3d) goto LAB_00001350;
          uVar13 = 0x14a;
        }
LAB_0000136c:
        *(undefined2 *)(pcVar4 + 0x12) = uVar13;
      }
      else if (*DAT_00001524 == '\x01') {
        if (*DAT_00001520 < 0x1f) {
LAB_0000133e:
          uVar13 = 0xd2;
          goto LAB_0000136c;
        }
LAB_0000135e:
        pcVar4[0x12] = '\x18';
        pcVar4[0x13] = '\x01';
      }
      else {
        if (*DAT_00001520 < 0x1f) {
LAB_00001292:
          uVar13 = 0x73;
          goto LAB_0000136c;
        }
LAB_00001350:
        pcVar4[0x12] = -0x1a;
        pcVar4[0x13] = '\0';
      }
      piVar9 = DAT_00001dac;
      piVar16 = DAT_00001558;
      pcVar6 = DAT_00001554;
      if (*DAT_00001528 == '\x01') {
        if (*DAT_00001530 < -5) {
LAB_00001404:
          iVar18 = *DAT_00001514;
          if (iVar18 < *(int *)(DAT_00001544 + 8)) goto LAB_00001304;
LAB_0000130c:
          iVar18 = iVar18 + -4;
          piVar15 = DAT_00001514;
        }
        else {
LAB_000013fa:
          iVar18 = *DAT_00001514;
          if (-5 < iVar18) {
            if (4 < iVar18) goto LAB_0000130c;
code_r0x000012e8:
            *DAT_00001514 = 0;
            goto LAB_00001b72;
          }
LAB_00001304:
          iVar18 = iVar18 + 4;
          piVar15 = DAT_00001514;
        }
      }
      else {
        cVar2 = *DAT_00001548;
        if (cVar2 == '\0' && *DAT_0000154c == '\0') {
          if (DAT_00001db0 < iVar21) {
            iVar18 = *DAT_00001dac + -0x11;
            piVar16 = DAT_00001dac;
            goto LAB_00001ac8;
          }
          sVar24 = *DAT_00001da0;
          if ((int)*DAT_00001db4 < (int)sVar24) {
            iVar20 = *DAT_00001dac;
            if (iVar20 < 0) {
              *DAT_00001dac = iVar20 + 10;
            }
            else {
              *DAT_00001dac = iVar20 - ((int)*DAT_00001db8 - (int)*DAT_00001db4 >> 3);
            }
          }
          else {
            iVar21 = *(int *)(DAT_00001dbc + 8);
            iVar18 = *DAT_00001dac;
            if ((iVar21 < iVar18) || (iVar21 == 0)) {
              *DAT_00001dc0 = 1;
              if ((sVar24 < -4) || ((int)(uint)*DAT_00001da8 < (int)*DAT_00001da4)) {
                iVar18 = iVar18 + 4;
              }
              else {
                iVar18 = iVar18 + -2;
              }
            }
            else {
              *DAT_00001dc0 = 0;
              if (iVar20 < 0x7d) {
                *pcVar4 = '\0';
              }
              else {
                *pcVar4 = '\x01';
              }
              if (iVar18 < 0) {
                iVar18 = iVar18 + 10;
              }
              else {
                if (iVar21 - iVar18 < 4) {
                  *piVar9 = iVar21;
                  goto LAB_000012f8;
                }
                iVar18 = iVar18 + 3;
              }
            }
            *piVar9 = iVar18;
          }
        }
        else {
          if ((*DAT_00001550 == '\x01') || (*DAT_0000155c == '\x01')) {
            iVar22 = *DAT_00001514;
            if ((iVar22 <= *(int *)(DAT_00001544 + 8)) && (*(int *)(DAT_00001544 + 8) != 0)) {
              *DAT_0000154c = '\0';
            }
            if (*pcVar6 == '\x01') {
              *DAT_00001560 = 5;
              pcVar4[0xe] = '\0';
              pcVar4[0xf] = '\0';
LAB_00001728:
              pcVar4[0xc] = '\0';
              pcVar4[0xd] = '\0';
            }
            else {
              if (cVar2 == '\0') {
                if (*pcVar4 == '\0') {
                  *DAT_00001974 = 1;
LAB_0000162a:
                  pcVar4[0x10] = '\0';
                  pcVar4[0x11] = '\0';
                }
                else {
                  uVar3 = *(ushort *)(pcVar4 + 0x12);
                  *DAT_00001974 = uVar3;
                  if (uVar3 < 5) goto LAB_0000162a;
                  piVar16[4] = piVar16[4] | 1;
                  *piVar16 = DAT_00001978 * (uVar3 - 5);
                  piVar16[1] = 0x163;
                  *(short *)(pcVar4 + 0x10) = (short)piVar16[2];
                }
                if (iVar20 < 0x178) {
                  if (0x7c < iVar20) {
                    piVar16[4] = piVar16[4] | 1;
                    *piVar16 = (int)*(short *)(pcVar4 + 0x10) * (iVar20 + -0x7d);
                    piVar16[1] = 0xfb;
                    uVar13 = (undefined2)piVar16[2];
                    goto LAB_00001654;
                  }
                  pcVar4[0xe] = '\0';
                  pcVar4[0xf] = '\0';
                }
                else {
                  uVar13 = *(undefined2 *)(pcVar4 + 0x10);
LAB_00001654:
                  *(undefined2 *)(pcVar4 + 0xe) = uVar13;
                }
                if (0 < *(short *)(pcVar4 + 0xe)) {
                  pcVar4[0xe] = '\0';
                  pcVar4[0xf] = '\0';
                }
                if (iVar20 < 0x1a2) {
                  if (0x139 < iVar20) {
                    piVar16[4] = piVar16[4] | 1;
                    sVar24 = *DAT_00001970;
                    *piVar16 = sVar24 * 0x32;
                    piVar16[1] = 0x68;
                    piVar16[4] = piVar16[4] | 1;
                    *piVar16 = (int)(short)piVar16[2] * (iVar20 + -0x139);
                    piVar16[1] = 10;
                    sVar24 = sVar24 * 7 + (short)piVar16[2];
LAB_000016fa:
                    sVar24 = -sVar24;
                    goto LAB_000016fc;
                  }
                  if (0xd0 < iVar20) {
                    sVar25 = *DAT_00001970;
                    sVar24 = -7;
                    goto LAB_000016c2;
                  }
                  if (0x7d < iVar20) {
                    piVar16[4] = piVar16[4] | 1;
                    *piVar16 = *DAT_00001970 * 0x46;
                    piVar16[1] = 0x53;
                    piVar16[4] = piVar16[4] | 1;
                    *piVar16 = (int)(short)piVar16[2] * (iVar20 + -0x7d);
                    piVar16[1] = 10;
                    sVar24 = (short)piVar16[2];
                    goto LAB_000016fa;
                  }
                  pcVar4[10] = '\0';
                  pcVar4[0xb] = '\0';
                  *pcVar4 = '\0';
                }
                else {
                  sVar25 = *DAT_00001970;
                  sVar24 = -0xc;
LAB_000016c2:
                  sVar24 = sVar24 * sVar25;
LAB_000016fc:
                  *(short *)(pcVar4 + 10) = sVar24;
                }
                uVar3 = *DAT_00001974;
                if (uVar3 < 5) goto LAB_00001728;
                piVar16[4] = piVar16[4] | 1;
                *piVar16 = (int)*(short *)(pcVar4 + 10) * (uVar3 - 1);
              }
              else {
                uVar17 = (uint)*DAT_00001560;
                if (uVar17 < 0xfa) {
                  if (0x95 < uVar17) {
                    piVar16[4] = piVar16[4] | 1;
                    *piVar16 = DAT_00001574 * (uVar17 - 0x96);
                    piVar16[1] = 100;
                    sVar24 = (short)piVar16[2];
                    sVar25 = (short)DAT_00001578;
                    goto LAB_0000147e;
                  }
                  if (0x31 < uVar17) {
                    piVar16[4] = piVar16[4] | 1;
                    *piVar16 = DAT_00001564 * (uVar17 - 0x32);
                    piVar16[1] = 100;
                    sVar24 = (short)piVar16[2] + -8000;
                    goto LAB_00001594;
                  }
                  if (4 < uVar17) {
                    piVar16[4] = piVar16[4] | 1;
                    *piVar16 = DAT_0000196c * (uVar17 - 5);
                    piVar16[1] = 0x2d;
                    sVar24 = (short)piVar16[2];
                    goto LAB_00001594;
                  }
                  pcVar4[0x10] = '\0';
                  pcVar4[0x11] = '\0';
                }
                else {
                  piVar16[4] = piVar16[4] | 1;
                  *piVar16 = DAT_0000156c * (uVar17 - 0xfa);
                  piVar16[1] = 0x6e;
                  sVar24 = (short)piVar16[2];
                  sVar25 = (short)DAT_00001570;
LAB_0000147e:
                  sVar24 = sVar24 + sVar25;
LAB_00001594:
                  *(short *)(pcVar4 + 0x10) = sVar24;
                }
                if (iVar20 < 0x68) {
                  if (0x28 < iVar20) {
                    piVar16[4] = piVar16[4] | 1;
                    *piVar16 = (int)*(short *)(pcVar4 + 0x10) * (iVar20 + -0x29);
                    piVar16[1] = 0x3f;
                    uVar13 = (undefined2)piVar16[2];
                    goto LAB_000015be;
                  }
                  pcVar4[0xe] = '\0';
                  pcVar4[0xf] = '\0';
                }
                else {
                  uVar13 = *(undefined2 *)(pcVar4 + 0x10);
LAB_000015be:
                  *(undefined2 *)(pcVar4 + 0xe) = uVar13;
                }
                if (0 < *(short *)(pcVar4 + 0xe)) {
                  pcVar4[0xe] = '\0';
                  pcVar4[0xf] = '\0';
                }
                if (iVar20 < 0x3e) {
                  pcVar4[10] = '\0';
                  pcVar4[0xb] = '\0';
                  *pcVar4 = '\0';
                }
                else {
                  *(short *)(pcVar4 + 10) = *DAT_00001970 * -0xd;
                }
                if (uVar17 < 5) goto LAB_00001728;
                piVar16[4] = piVar16[4] | 1;
                *piVar16 = (int)*(short *)(pcVar4 + 10) * (uVar17 - 5);
              }
              piVar16[1] = 0x163;
              *(short *)(pcVar4 + 0xc) = (short)piVar16[2];
            }
            if (*(short *)(pcVar4 + 0xc) < *(short *)(pcVar4 + 8)) {
              sVar24 = -1;
            }
            else {
              sVar24 = 1;
            }
            *(short *)(pcVar4 + 8) = *(short *)(pcVar4 + 8) + sVar24;
            iVar23 = DAT_00001980;
            if (((*DAT_0000197c == '\x01') && (cVar2 != '\0')) && (0x29 < iVar20)) {
              *(short *)(pcVar4 + 0x14) = (short)DAT_00001980;
            }
            else {
              pcVar4[0x14] = '\0';
              pcVar4[0x15] = '\0';
            }
            piVar15 = DAT_00001984;
            sVar24 = *(short *)(DAT_00001988 + DAT_0000198c);
            if (iVar22 < 0) {
              if (((*DAT_00001998 < sVar24) || (sVar24 < *(short *)(pcVar4 + 8))) ||
                 (((int)(uint)*DAT_00001994 < (int)*DAT_00001990 ||
                  ((iVar21 < *(short *)(pcVar4 + 0xe) || (iVar22 < *(short *)(pcVar4 + 0x14))))))) {
                iVar22 = iVar22 + 5;
              }
              else {
                iVar22 = iVar22 + -3;
              }
            }
            else if (((sVar24 < *(short *)(pcVar4 + 8)) ||
                     ((int)(uint)*DAT_00001994 < (int)*DAT_00001990)) ||
                    (iVar21 < *(short *)(pcVar4 + 0xe))) {
              if (sVar24 < 2) {
                iVar22 = iVar22 + 8;
              }
              else {
                iVar22 = iVar22 + -6;
              }
            }
            else {
              iVar22 = iVar22 + -8;
            }
            *DAT_00001984 = iVar22;
            iVar18 = DAT_0000199c;
            if (iVar22 <= DAT_0000199c) {
              if (iVar22 < iVar23) {
                *piVar15 = iVar23;
              }
              goto LAB_00001b72;
            }
            goto LAB_000018d0;
          }
          iVar18 = *DAT_00001514;
          if ((iVar18 <= *(int *)(DAT_00001544 + 8)) && (*(int *)(DAT_00001544 + 8) != 0)) {
            *DAT_0000154c = '\0';
          }
          puVar12 = DAT_00001560;
          if (*pcVar6 == '\x01') {
            *DAT_00001974 = 1;
            pcVar4[0xe] = '\0';
            pcVar4[0xf] = '\0';
LAB_00001a82:
            pcVar4[0xc] = '\0';
            pcVar4[0xd] = '\0';
          }
          else {
            if (cVar2 == '\0') {
              if (*pcVar4 == '\0') {
                *DAT_00001974 = 1;
LAB_0000193e:
                pcVar4[0x10] = '\0';
                pcVar4[0x11] = '\0';
              }
              else {
                uVar3 = *(ushort *)(pcVar4 + 0x12);
                *DAT_00001974 = uVar3;
                if (uVar3 < 5) goto LAB_0000193e;
                piVar16[4] = piVar16[4] | 1;
                *piVar16 = DAT_00001978 * (uVar3 - 5);
                piVar16[1] = 0x163;
                *(short *)(pcVar4 + 0x10) = (short)piVar16[2];
              }
              if (iVar20 < 0x178) {
                if (0x7c < iVar20) {
                  piVar16[4] = piVar16[4] | 1;
                  *piVar16 = (int)*(short *)(pcVar4 + 0x10) * (iVar20 + -0x7d);
                  piVar16[1] = 0xfb;
                  uVar13 = (undefined2)piVar16[2];
                  goto LAB_00001968;
                }
                pcVar4[0xe] = '\0';
                pcVar4[0xf] = '\0';
              }
              else {
                uVar13 = *(undefined2 *)(pcVar4 + 0x10);
LAB_00001968:
                *(undefined2 *)(pcVar4 + 0xe) = uVar13;
              }
              if (0 < *(short *)(pcVar4 + 0xe)) {
                pcVar4[0xe] = '\0';
                pcVar4[0xf] = '\0';
              }
              if (iVar20 < 0x1a2) {
                if (0x139 < iVar20) {
                  piVar16[4] = piVar16[4] | 1;
                  sVar24 = *DAT_00001d98;
                  *piVar16 = sVar24 * 0x32;
                  piVar16[1] = 0x68;
                  piVar16[4] = piVar16[4] | 1;
                  *piVar16 = (int)(short)piVar16[2] * (iVar20 + -0x139);
                  piVar16[1] = 10;
                  sVar24 = sVar24 * 7 + (short)piVar16[2];
LAB_00001a52:
                  sVar24 = -sVar24;
                  goto LAB_00001a54;
                }
                if (0xd0 < iVar20) {
                  sVar25 = *DAT_00001d98;
                  sVar24 = -7;
                  goto LAB_00001a1e;
                }
                if (0x7d < iVar20) {
                  piVar16[4] = piVar16[4] | 1;
                  *piVar16 = *DAT_00001d98 * 0x46;
                  piVar16[1] = 0x53;
                  piVar16[4] = piVar16[4] | 1;
                  *piVar16 = (int)(short)piVar16[2] * (iVar20 + -0x7d);
                  piVar16[1] = 10;
                  sVar24 = (short)piVar16[2];
                  goto LAB_00001a52;
                }
                pcVar4[10] = '\0';
                pcVar4[0xb] = '\0';
                *pcVar4 = '\0';
              }
              else {
                sVar25 = *DAT_00001d98;
                sVar24 = -0xc;
LAB_00001a1e:
                sVar24 = sVar24 * sVar25;
LAB_00001a54:
                *(short *)(pcVar4 + 10) = sVar24;
              }
              uVar3 = *DAT_00001d9c;
              if (uVar3 < 5) goto LAB_00001a82;
              piVar16[4] = piVar16[4] | 1;
              *piVar16 = (int)*(short *)(pcVar4 + 10) * (uVar3 - 5);
              iVar20 = 0x163;
            }
            else {
              if ((int)(uint)*DAT_00001560 < (int)(short)*(ushort *)(pcVar4 + 0x12)) {
                *DAT_00001560 = *(ushort *)(pcVar4 + 0x12);
              }
              uVar17 = (uint)*puVar12;
              if (uVar17 < 0xfa) {
                if (0x95 < uVar17) {
                  piVar16[4] = piVar16[4] | 1;
                  *piVar16 = DAT_000019a0 * (uVar17 - 0x96);
                  piVar16[1] = 100;
                  sVar24 = (short)piVar16[2];
                  sVar25 = (short)DAT_000019a4;
                  goto LAB_0000180c;
                }
                if (0x31 < uVar17) {
                  piVar16[4] = piVar16[4] | 1;
                  *piVar16 = DAT_000019a8 * (uVar17 - 0x32);
                  piVar16[1] = 100;
                  sVar24 = (short)piVar16[2];
                  sVar25 = (short)DAT_000019ac;
                  goto LAB_0000180c;
                }
                if (4 < uVar17) {
                  piVar16[4] = piVar16[4] | 1;
                  *piVar16 = DAT_000019ac * (uVar17 - 5);
                  piVar16[1] = 0x2d;
                  sVar24 = (short)piVar16[2];
                  goto LAB_00001846;
                }
                pcVar4[0x10] = '\0';
                pcVar4[0x11] = '\0';
              }
              else {
                piVar16[4] = piVar16[4] | 1;
                *piVar16 = DAT_00001564 * (uVar17 - 0xfa);
                piVar16[1] = 0x6e;
                sVar24 = (short)piVar16[2];
                sVar25 = (short)DAT_00001568;
LAB_0000180c:
                sVar24 = sVar24 + sVar25;
LAB_00001846:
                *(short *)(pcVar4 + 0x10) = sVar24;
              }
              if (iVar20 < 0x178) {
                if (0x3d < iVar20) {
                  piVar16[4] = piVar16[4] | 1;
                  *piVar16 = (int)*(short *)(pcVar4 + 0x10) * (iVar20 + -0x3e);
                  piVar16[1] = 0x13a;
                  uVar13 = (undefined2)piVar16[2];
                  goto LAB_00001876;
                }
                pcVar4[0xe] = '\0';
                pcVar4[0xf] = '\0';
              }
              else {
                uVar13 = *(undefined2 *)(pcVar4 + 0x10);
LAB_00001876:
                *(undefined2 *)(pcVar4 + 0xe) = uVar13;
              }
              if (0 < *(short *)(pcVar4 + 0xe)) {
                pcVar4[0xe] = '\0';
                pcVar4[0xf] = '\0';
              }
              if (iVar20 < 0x1a2) {
                if (0x139 < iVar20) {
                  piVar16[4] = piVar16[4] | 1;
                  sVar24 = *DAT_00001970;
                  *piVar16 = sVar24 * 0x46;
                  piVar16[1] = 0x68;
                  piVar16[4] = piVar16[4] | 1;
                  *piVar16 = (int)(short)piVar16[2] * (iVar20 + -0x139);
                  piVar16[1] = 10;
                  sVar24 = -(sVar24 * 5 + (short)piVar16[2]);
                  goto LAB_000018ee;
                }
                if (0x3e < iVar20) {
                  sVar25 = *DAT_00001970;
                  sVar24 = -5;
                  goto LAB_000018ec;
                }
                pcVar4[10] = '\0';
                pcVar4[0xb] = '\0';
              }
              else {
                sVar25 = *DAT_00001970;
                sVar24 = -0xc;
LAB_000018ec:
                sVar24 = sVar24 * sVar25;
LAB_000018ee:
                *(short *)(pcVar4 + 10) = sVar24;
              }
              if (uVar17 == 0) goto LAB_00001a82;
              piVar16[4] = piVar16[4] | 1;
              *piVar16 = (int)*(short *)(pcVar4 + 10) * (uVar17 - 1);
              iVar20 = 0x167;
            }
            piVar16[1] = iVar20;
            *(short *)(pcVar4 + 0xc) = (short)piVar16[2];
          }
          if (*(short *)(pcVar4 + 0xc) < *(short *)(pcVar4 + 8)) {
            sVar24 = -1;
          }
          else {
            sVar24 = 1;
          }
          *(short *)(pcVar4 + 8) = *(short *)(pcVar4 + 8) + sVar24;
          piVar16 = DAT_00001dac;
          if ((((*(short *)(pcVar4 + 8) <= *DAT_00001da0) &&
               ((int)*DAT_00001da4 <= (int)(uint)*DAT_00001da8)) &&
              (*(short *)(pcVar4 + 0xe) <= iVar21)) || (1 < *DAT_00001da0)) goto LAB_000012ec;
          iVar18 = iVar18 + 3;
LAB_00001ac8:
          *piVar16 = iVar18;
        }
LAB_000012f8:
        piVar15 = DAT_00001514;
        iVar18 = DAT_000014d0;
        if (*DAT_00001514 <= DAT_000014d0) {
          piVar16 = DAT_00001514;
          if (*DAT_00001514 < 0) goto LAB_00001b6e;
          goto LAB_00001b72;
        }
      }
LAB_000018d0:
      *piVar15 = iVar18;
    }
  }
  else {
    iVar20 = *DAT_00001510;
    *DAT_00001514 = iVar20;
    if (iVar18 < iVar20) {
      *piVar15 = iVar18;
    }
    else if (iVar20 < 0) {
      *piVar15 = 0;
    }
    *piVar16 = 0;
    piVar16 = DAT_00001dcc;
    *piVar9 = 0;
LAB_00001b6e:
    FUN_000012e8(piVar16);
    uVar14 = extraout_r1;
  }
LAB_00001b72:
  psVar19 = DAT_00001dc8;
  iVar22 = *DAT_00001dac;
  *(short *)DAT_00001dc4 = (short)iVar22;
  piVar16 = DAT_00001dd4;
  iVar21 = (int)psVar19[1];
  iVar20 = (int)*psVar19;
  iVar18 = (*DAT_00001dcc * iVar21 >> 0xf) - (iVar22 * iVar20 >> 0xf);
  iVar21 = (*DAT_00001dcc * iVar20 >> 0xf) + (iVar22 * iVar21 >> 0xf);
  *DAT_00001dd0 = iVar18;
  *piVar16 = iVar21;
  iVar20 = DAT_00001dd8 * iVar18;
  *(int *)(pcVar4 + 0x1c) = iVar21 * -0x4000 + iVar20 >> 0xf;
  *(int *)(pcVar4 + 0x20) = iVar21 * -0x4000 - iVar20 >> 0xf;
  iVar20 = DAT_00001ddc;
  *(int *)(pcVar4 + 0x18) = iVar21;
  iVar22 = iVar21 * 0x4000 >> 0xf;
  iVar20 = iVar20 * iVar18 + iVar21 * 0x2000 >> 0xf;
  *(int *)(pcVar4 + 0x28) = iVar22;
  *(int *)(pcVar4 + 0x24) = iVar20;
  if ((iVar20 < 0) || (iVar22 < 0)) {
    if (iVar22 < iVar20) {
      *(undefined4 *)(pcVar4 + 0x30) = uVar14;
      *(int *)(pcVar4 + 0x2c) = iVar20 - iVar22;
      *(int *)(pcVar4 + 0x34) = -iVar22;
      goto LAB_00001c0a;
    }
    *(int *)(pcVar4 + 0x30) = iVar22 - iVar20;
    *(undefined4 *)(pcVar4 + 0x2c) = uVar14;
    *(int *)(pcVar4 + 0x34) = -iVar20;
LAB_00001c12:
    if ((DAT_00001de0 < *(int *)(pcVar4 + 0x30)) ||
       (iVar20 = *(int *)(pcVar4 + 0x34), DAT_00001de0 < iVar20)) goto LAB_00001c28;
    *(int *)(pcVar4 + 0x3c) = *(int *)(pcVar4 + 0x30);
    *(undefined4 *)(pcVar4 + 0x38) = *(undefined4 *)(pcVar4 + 0x2c);
LAB_00001cae:
    *(int *)(pcVar4 + 0x40) = iVar20;
  }
  else {
    *(int *)(pcVar4 + 0x30) = iVar22;
    *(undefined4 *)(pcVar4 + 0x34) = uVar14;
    *(int *)(pcVar4 + 0x2c) = iVar20;
LAB_00001c0a:
    if (*(int *)(pcVar4 + 0x2c) <= DAT_00001de0) goto LAB_00001c12;
LAB_00001c28:
    iVar20 = DAT_00001de0;
    iVar21 = *(int *)(pcVar4 + 0x2c);
    iVar18 = *(int *)(pcVar4 + 0x30);
    if ((iVar21 < iVar18) || (iVar18 < *(int *)(pcVar4 + 0x34))) {
      iVar22 = *(int *)(pcVar4 + 0x34);
      if ((iVar21 < iVar22) || (iVar22 < iVar18)) {
        if ((iVar18 < iVar21) || (iVar21 < iVar22)) {
          if ((iVar22 <= iVar18) && (iVar21 <= iVar22)) {
            iVar18 = (iVar22 - (iVar18 >> 1)) + 0x2000;
            *(int *)(pcVar4 + 0x3c) = DAT_00001de0;
            *(undefined4 *)(pcVar4 + 0x38) = uVar14;
            *(int *)(pcVar4 + 0x40) = iVar18;
            if (iVar20 < iVar18) goto LAB_00001cae;
            goto joined_r0x00001cb4;
          }
          if ((iVar22 < iVar21) || (iVar21 < iVar18)) {
            if ((iVar18 <= iVar22) && (iVar21 <= iVar18)) {
              iVar18 = (iVar18 - (iVar22 >> 1)) + 0x2000;
              *(int *)(pcVar4 + 0x3c) = iVar18;
              *(undefined4 *)(pcVar4 + 0x38) = uVar14;
              *(int *)(pcVar4 + 0x40) = iVar20;
              if (iVar18 <= iVar20) goto joined_r0x00001d00;
              *(int *)(pcVar4 + 0x3c) = iVar20;
            }
            goto LAB_00001d04;
          }
          iVar18 = (iVar21 - (iVar22 >> 1)) + 0x2000;
          *(int *)(pcVar4 + 0x38) = iVar18;
          iVar20 = DAT_00001de0;
          *(undefined4 *)(pcVar4 + 0x3c) = uVar14;
          *(int *)(pcVar4 + 0x40) = iVar20;
        }
        else {
          iVar18 = (iVar21 - (iVar18 >> 1)) + 0x2000;
          *(int *)(pcVar4 + 0x38) = iVar18;
          iVar20 = DAT_00001de0;
          *(undefined4 *)(pcVar4 + 0x40) = uVar14;
          *(int *)(pcVar4 + 0x3c) = iVar20;
        }
        if (iVar20 < iVar18) {
          *(int *)(pcVar4 + 0x38) = iVar20;
        }
        else if (iVar18 < 0) {
          *(undefined4 *)(pcVar4 + 0x38) = uVar14;
        }
      }
      else {
        iVar18 = (iVar22 - (iVar21 >> 1)) + 0x2000;
        *(int *)(pcVar4 + 0x40) = iVar18;
        *(undefined4 *)(pcVar4 + 0x3c) = uVar14;
        *(int *)(pcVar4 + 0x38) = iVar20;
        if (iVar20 < iVar18) {
          *(int *)(pcVar4 + 0x40) = iVar20;
        }
        else {
joined_r0x00001cb4:
          if (iVar18 < 0) {
            *(undefined4 *)(pcVar4 + 0x40) = uVar14;
          }
        }
      }
    }
    else {
      iVar18 = (iVar18 - (iVar21 >> 1)) + 0x2000;
      *(int *)(pcVar4 + 0x38) = DAT_00001de0;
      *(undefined4 *)(pcVar4 + 0x40) = uVar14;
      *(int *)(pcVar4 + 0x3c) = iVar18;
      if (iVar20 < iVar18) {
        *(int *)(pcVar4 + 0x3c) = iVar20;
      }
      else {
joined_r0x00001d00:
        if (iVar18 < 0) {
          *(undefined4 *)(pcVar4 + 0x3c) = uVar14;
        }
      }
    }
  }
LAB_00001d04:
  iVar20 = DAT_00001de4;
  iVar21 = DAT_00001de4 * *(int *)(pcVar4 + 0x38) >> 0xf;
  *(int *)(pcVar4 + 0x44) = iVar21;
  iVar18 = DAT_00001de4;
  iVar20 = iVar20 * *(int *)(pcVar4 + 0x3c) >> 0xf;
  *(int *)(pcVar4 + 0x48) = iVar20;
  iVar22 = iVar18 * *(int *)(pcVar4 + 0x40) >> 0xf;
  iVar18 = iVar18 >> 1;
  *(int *)(pcVar4 + 0x4c) = iVar22;
  if ((iVar21 < iVar20) || (iVar21 < iVar22)) {
    if ((iVar20 < iVar21) || (iVar20 < iVar22)) {
      if ((iVar22 < iVar21) || (iVar22 < iVar20)) goto LAB_00001d4a;
      iVar23 = iVar18 - iVar22;
    }
    else {
      iVar23 = iVar18 - iVar20;
    }
  }
  else {
    iVar23 = iVar18 - iVar21;
  }
  *(int *)(pcVar4 + 0x50) = iVar23 >> 1;
LAB_00001d4a:
  sVar25 = (short)*(undefined4 *)(pcVar4 + 0x50);
  sVar24 = (short)iVar18;
  *DAT_00001de8 = sVar24 - ((short)iVar21 + sVar25);
  *DAT_00001dec = sVar24 - ((short)iVar20 + sVar25);
  *DAT_00001df0 = sVar24 - ((short)iVar22 + sVar25);
  uVar14 = FUN_00003f98(*DAT_00001dc4);
  local_30 = (undefined2)uVar14;
  *(undefined2 *)(pcVar5 + 0x68) = local_30;
  uStack_2e = (undefined2)((uint)uVar14 >> 0x10);
  *(undefined2 *)(pcVar5 + 0x6a) = uStack_2e;
  FUN_00002508(DAT_00001df8,DAT_00001dc4 + 4,DAT_00001df4);
  return;
}

/* 0x12E8 FUN_000012e8 */
void FUN_000012e8(undefined4 *param_1,undefined4 param_2)

{
  short sVar1;
  short sVar2;
  short *psVar3;
  int *piVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int unaff_r4;
  int iVar9;
  int iVar10;
  undefined2 uStack00000000;
  undefined2 uStack00000002;
  int in_stack_00000018;
  
  *param_1 = param_2;
  psVar3 = DAT_00001dc8;
  iVar9 = *DAT_00001dac;
  *(short *)DAT_00001dc4 = (short)iVar9;
  piVar4 = DAT_00001dd4;
  iVar8 = (int)psVar3[1];
  iVar7 = (int)*psVar3;
  iVar5 = (*DAT_00001dcc * iVar8 >> 0xf) - (iVar9 * iVar7 >> 0xf);
  iVar8 = (*DAT_00001dcc * iVar7 >> 0xf) + (iVar9 * iVar8 >> 0xf);
  *DAT_00001dd0 = iVar5;
  *piVar4 = iVar8;
  iVar7 = DAT_00001dd8 * iVar5;
  *(int *)(unaff_r4 + 0x1c) = iVar8 * -0x4000 + iVar7 >> 0xf;
  *(int *)(unaff_r4 + 0x20) = iVar8 * -0x4000 - iVar7 >> 0xf;
  iVar7 = DAT_00001ddc;
  *(int *)(unaff_r4 + 0x18) = iVar8;
  iVar9 = iVar8 * 0x4000 >> 0xf;
  iVar7 = iVar7 * iVar5 + iVar8 * 0x2000 >> 0xf;
  *(int *)(unaff_r4 + 0x28) = iVar9;
  *(int *)(unaff_r4 + 0x24) = iVar7;
  if ((iVar7 < 0) || (iVar9 < 0)) {
    if (iVar9 < iVar7) {
      *(undefined4 *)(unaff_r4 + 0x30) = param_2;
      *(int *)(unaff_r4 + 0x2c) = iVar7 - iVar9;
      *(int *)(unaff_r4 + 0x34) = -iVar9;
      goto LAB_00001c0a;
    }
    *(int *)(unaff_r4 + 0x30) = iVar9 - iVar7;
    *(undefined4 *)(unaff_r4 + 0x2c) = param_2;
    *(int *)(unaff_r4 + 0x34) = -iVar7;
LAB_00001c12:
    if ((DAT_00001de0 < *(int *)(unaff_r4 + 0x30)) ||
       (iVar7 = *(int *)(unaff_r4 + 0x34), DAT_00001de0 < iVar7)) goto LAB_00001c28;
    *(int *)(unaff_r4 + 0x3c) = *(int *)(unaff_r4 + 0x30);
    *(undefined4 *)(unaff_r4 + 0x38) = *(undefined4 *)(unaff_r4 + 0x2c);
LAB_00001cae:
    *(int *)(unaff_r4 + 0x40) = iVar7;
  }
  else {
    *(int *)(unaff_r4 + 0x30) = iVar9;
    *(undefined4 *)(unaff_r4 + 0x34) = param_2;
    *(int *)(unaff_r4 + 0x2c) = iVar7;
LAB_00001c0a:
    if (*(int *)(unaff_r4 + 0x2c) <= DAT_00001de0) goto LAB_00001c12;
LAB_00001c28:
    iVar7 = DAT_00001de0;
    iVar8 = *(int *)(unaff_r4 + 0x2c);
    iVar5 = *(int *)(unaff_r4 + 0x30);
    if ((iVar8 < iVar5) || (iVar5 < *(int *)(unaff_r4 + 0x34))) {
      iVar9 = *(int *)(unaff_r4 + 0x34);
      if ((iVar8 < iVar9) || (iVar9 < iVar5)) {
        if ((iVar5 < iVar8) || (iVar8 < iVar9)) {
          if ((iVar9 <= iVar5) && (iVar8 <= iVar9)) {
            iVar5 = (iVar9 - (iVar5 >> 1)) + 0x2000;
            *(int *)(unaff_r4 + 0x3c) = DAT_00001de0;
            *(undefined4 *)(unaff_r4 + 0x38) = param_2;
            *(int *)(unaff_r4 + 0x40) = iVar5;
            if (iVar7 < iVar5) goto LAB_00001cae;
            goto joined_r0x00001cb4;
          }
          if ((iVar9 < iVar8) || (iVar8 < iVar5)) {
            if ((iVar5 <= iVar9) && (iVar8 <= iVar5)) {
              iVar5 = (iVar5 - (iVar9 >> 1)) + 0x2000;
              *(int *)(unaff_r4 + 0x3c) = iVar5;
              *(undefined4 *)(unaff_r4 + 0x38) = param_2;
              *(int *)(unaff_r4 + 0x40) = iVar7;
              if (iVar5 <= iVar7) goto joined_r0x00001d00;
              *(int *)(unaff_r4 + 0x3c) = iVar7;
            }
            goto LAB_00001d04;
          }
          iVar5 = (iVar8 - (iVar9 >> 1)) + 0x2000;
          *(int *)(unaff_r4 + 0x38) = iVar5;
          iVar7 = DAT_00001de0;
          *(undefined4 *)(unaff_r4 + 0x3c) = param_2;
          *(int *)(unaff_r4 + 0x40) = iVar7;
        }
        else {
          iVar5 = (iVar8 - (iVar5 >> 1)) + 0x2000;
          *(int *)(unaff_r4 + 0x38) = iVar5;
          iVar7 = DAT_00001de0;
          *(undefined4 *)(unaff_r4 + 0x40) = param_2;
          *(int *)(unaff_r4 + 0x3c) = iVar7;
        }
        if (iVar7 < iVar5) {
          *(int *)(unaff_r4 + 0x38) = iVar7;
        }
        else if (iVar5 < 0) {
          *(undefined4 *)(unaff_r4 + 0x38) = param_2;
        }
      }
      else {
        iVar5 = (iVar9 - (iVar8 >> 1)) + 0x2000;
        *(int *)(unaff_r4 + 0x40) = iVar5;
        *(undefined4 *)(unaff_r4 + 0x3c) = param_2;
        *(int *)(unaff_r4 + 0x38) = iVar7;
        if (iVar7 < iVar5) {
          *(int *)(unaff_r4 + 0x40) = iVar7;
        }
        else {
joined_r0x00001cb4:
          if (iVar5 < 0) {
            *(undefined4 *)(unaff_r4 + 0x40) = param_2;
          }
        }
      }
    }
    else {
      iVar5 = (iVar5 - (iVar8 >> 1)) + 0x2000;
      *(int *)(unaff_r4 + 0x38) = DAT_00001de0;
      *(undefined4 *)(unaff_r4 + 0x40) = param_2;
      *(int *)(unaff_r4 + 0x3c) = iVar5;
      if (iVar7 < iVar5) {
        *(int *)(unaff_r4 + 0x3c) = iVar7;
      }
      else {
joined_r0x00001d00:
        if (iVar5 < 0) {
          *(undefined4 *)(unaff_r4 + 0x3c) = param_2;
        }
      }
    }
  }
LAB_00001d04:
  iVar7 = DAT_00001de4;
  iVar8 = DAT_00001de4 * *(int *)(unaff_r4 + 0x38) >> 0xf;
  *(int *)(unaff_r4 + 0x44) = iVar8;
  iVar5 = DAT_00001de4;
  iVar7 = iVar7 * *(int *)(unaff_r4 + 0x3c) >> 0xf;
  *(int *)(unaff_r4 + 0x48) = iVar7;
  iVar9 = iVar5 * *(int *)(unaff_r4 + 0x40) >> 0xf;
  iVar5 = iVar5 >> 1;
  *(int *)(unaff_r4 + 0x4c) = iVar9;
  if ((iVar8 < iVar7) || (iVar8 < iVar9)) {
    if ((iVar7 < iVar8) || (iVar7 < iVar9)) {
      if ((iVar9 < iVar8) || (iVar9 < iVar7)) goto LAB_00001d4a;
      iVar10 = iVar5 - iVar9;
    }
    else {
      iVar10 = iVar5 - iVar7;
    }
  }
  else {
    iVar10 = iVar5 - iVar8;
  }
  *(int *)(unaff_r4 + 0x50) = iVar10 >> 1;
LAB_00001d4a:
  sVar2 = (short)*(undefined4 *)(unaff_r4 + 0x50);
  sVar1 = (short)iVar5;
  *DAT_00001de8 = sVar1 - ((short)iVar8 + sVar2);
  *DAT_00001dec = sVar1 - ((short)iVar7 + sVar2);
  *DAT_00001df0 = sVar1 - ((short)iVar9 + sVar2);
  _uStack00000000 = *DAT_00001dc4;
  uVar6 = FUN_00003f98(_uStack00000000);
  uStack00000000 = (undefined2)uVar6;
  *(undefined2 *)(in_stack_00000018 + 8) = uStack00000000;
  uStack00000002 = (undefined2)((uint)uVar6 >> 0x10);
  *(undefined2 *)(in_stack_00000018 + 10) = uStack00000002;
  _uStack00000000 = uVar6;
  FUN_00002508(DAT_00001df8,DAT_00001dc4 + 4,DAT_00001df4);
  return;
}

/* 0x1DFC FUN_00001dfc */
byte * FUN_00001dfc(void)

{
  short sVar1;
  short *psVar2;
  int iVar3;
  undefined4 uVar4;
  char *pcVar5;
  undefined1 *puVar6;
  uint *puVar7;
  byte *pbVar8;
  byte *pbVar9;
  int iVar10;
  int iVar11;
  short sVar12;
  uint uVar13;
  uint uVar14;
  bool bVar15;
  uint local_18;
  
  psVar2 = DAT_000021e4;
  iVar11 = DAT_000021dc;
  iVar10 = (*(int *)(DAT_000021dc + 0x68) + (int)*DAT_000021e0) - (int)*DAT_000021e4;
  *(int *)(DAT_000021dc + 0x68) = iVar10;
  *psVar2 = (short)(iVar10 >> 5);
  (**(code **)(DAT_000021e8 + (uint)*(byte *)(iVar11 + 0x10) * 4))();
  if ((byte *)(uint)*DAT_000021ec != (byte *)((int)&Reset + 2U)) {
    return (byte *)(uint)*DAT_000021ec;
  }
  if ((*DAT_000021f0 < 0x2e) && (*(short *)(DAT_000021f4 + 0xc) < 0x21d)) {
    *DAT_000021f8 = '\0';
  }
  else {
    *DAT_000021f8 = '\x01';
  }
  FUN_00004920();
  FUN_00004018();
  uVar4 = DAT_000021fc;
  *DAT_00002200 = DAT_000021fc;
  *DAT_00002204 = uVar4;
  pcVar5 = DAT_00002210;
  if (*DAT_0000220c < *DAT_00002208) {
    if (*(byte *)(iVar11 + 0xc) < 10) {
      *(byte *)(iVar11 + 0xc) = *(byte *)(iVar11 + 0xc) + 1;
    }
    else {
      *(undefined1 *)(iVar11 + 0xb) = 1;
      *(uint *)(DAT_00002214 + 0x14) = *(uint *)(DAT_00002214 + 0x14) & 0xffff7fff;
    }
LAB_00001e98:
    *(undefined2 *)(iVar11 + 0x32) = 0;
    if ((*(char *)(iVar11 + 0xb) == '\x01') && (*pcVar5 == '\0')) {
      if (*(ushort *)(iVar11 + 0x30) < 0x96) {
        pbVar9 = (byte *)(*(ushort *)(iVar11 + 0x30) + 1);
        *(short *)(iVar11 + 0x30) = (short)pbVar9;
        return pbVar9;
      }
      *DAT_00002228 = *DAT_00002224;
      pbVar9 = DAT_00002214;
      pbVar8 = (byte *)(uint)*DAT_00002220;
      if ((byte *)(uint)*DAT_00002220 == (byte *)((int)&MasterStackPointer + 1U)) {
        *(uint *)(DAT_00002214 + 0x14) = *(uint *)(DAT_00002214 + 0x14) | 0x8000;
        pbVar8 = pbVar9;
      }
      *(undefined1 *)(iVar11 + 0xb) = 0;
      *(undefined2 *)(iVar11 + 0x30) = 0;
      *(undefined1 *)(iVar11 + 0xc) = 0;
      return pbVar8;
    }
  }
  else {
    if (*(char *)(iVar11 + 0xb) != '\0') goto LAB_00001e98;
    if (*(ushort *)(iVar11 + 0x32) < 1000) {
      *(ushort *)(iVar11 + 0x32) = *(ushort *)(iVar11 + 0x32) + 1;
    }
    else {
      *(undefined1 *)(iVar11 + 0xc) = 0;
    }
  }
  puVar7 = DAT_00002238;
  puVar6 = DAT_00002218;
  iVar3 = DAT_000021f4;
  iVar10 = DAT_000021dc;
  if (*pcVar5 == '\x01') {
    *(undefined1 *)(iVar11 + 0xb) = 0;
    *(undefined2 *)(iVar11 + 0x30) = 0;
    *(undefined1 *)(iVar11 + 0xc) = 0;
LAB_00001ed0:
    *(uint *)(DAT_00002214 + 0x14) = *(uint *)(DAT_00002214 + 0x14) & 0xffff7fff;
    pbVar9 = DAT_00002220;
    *DAT_00002220 = 0;
    *puVar6 = 0;
    *(undefined4 *)(iVar3 + -0x30) = 0;
    return pbVar9;
  }
  if (((*DAT_0000221c != 0) || (*DAT_0000222c != 0)) || (*DAT_00002230 != '\0')) goto LAB_00001ed0;
  pbVar9 = (byte *)(DAT_000021dc + 0x80);
  if (*DAT_00002234 != '\x01') {
    if ((*DAT_0000223c == '\x01') && (*DAT_0000225c == '\x01')) {
      iVar11 = *(int *)(DAT_000021f4 + -0x34);
    }
    else {
      iVar11 = *(int *)(DAT_000021f4 + -0x14);
    }
    *(int *)(DAT_000021f4 + -0x30) = iVar11;
    if (*(short *)(DAT_000021f4 + 10) < iVar11) {
      *(int *)(iVar3 + -0x30) = (int)*(short *)(DAT_000021f4 + 10);
    }
    pbVar8 = DAT_00002244;
    if ((*DAT_00002260 == '\x01') || (*DAT_00002240 == '\x01')) {
      sVar1 = *(short *)(DAT_00002244 + 8);
      if (sVar1 < 0x65) {
        if (-0x65 < sVar1) {
          pbVar8[8] = 0;
          pbVar8[9] = 0;
          goto LAB_00002090;
        }
        sVar12 = 100;
      }
      else {
        sVar12 = -100;
      }
      *(short *)(DAT_00002244 + 8) = sVar1 + sVar12;
LAB_00002090:
      if ((*DAT_00002254 < *DAT_00002258) && (*(short *)(pbVar8 + 8) == 0)) {
        iVar11 = (puVar7[1] - *(int *)(iVar10 + 0xc4)) - (uint)(*puVar7 < *(uint *)(iVar10 + 0xc0));
        bVar15 = *puVar7 - *(uint *)(iVar10 + 0xc0) < 0x1f41;
        pbVar9 = (byte *)(-(uint)!bVar15 - iVar11);
        if ((uint)bVar15 <= (uint)-iVar11) {
          *DAT_00002260 = '\0';
          *DAT_00002240 = '\0';
          *DAT_0000224c = 0;
          *DAT_00002220 = 0;
          pbVar9 = DAT_00002214;
          *(uint *)(DAT_00002214 + 0x14) = *(uint *)(DAT_00002214 + 0x14) & 0xffff7fff;
        }
      }
      else {
        uVar13 = *puVar7;
        *(uint *)(iVar10 + 0xc4) = puVar7[1];
        *(uint *)(iVar10 + 0xc0) = uVar13;
      }
      pbVar8[8] = 0;
      pbVar8[9] = 0;
      pbVar8[6] = 0;
      pbVar8[7] = 0;
      pbVar8[4] = 0;
      pbVar8[5] = 0;
      return pbVar9;
    }
    if (*DAT_00002264 != '\0') {
      *(undefined4 *)(iVar3 + -0x30) = 0;
      pbVar8 = DAT_00002214;
      if (*(int *)(DAT_00002214 + 0x14) << 0x10 < 0) {
        if ((*(short *)(DAT_00002268 + DAT_0000226c) < 0x15) && (*DAT_00002254 <= *DAT_00002258)) {
          uVar13 = *puVar7;
          uVar14 = puVar7[1];
          if ((uint)(uVar13 - *(uint *)(iVar10 + 0xc0) < 0x641) <=
              -((uVar14 - *(int *)(iVar10 + 0xc4)) - (uint)(uVar13 < *(uint *)(iVar10 + 0xc0)))) {
            *DAT_00002220 = 0;
            *(uint *)(pbVar8 + 0x14) = *(uint *)(pbVar8 + 0x14) & 0xffff7fff;
            *DAT_00002240 = '\0';
            *(uint *)(iVar10 + 0xc4) = uVar14;
            *(uint *)(iVar10 + 0xc0) = uVar13;
          }
          goto LAB_000020fc;
        }
      }
      else {
        if ((*(short *)(DAT_00002268 + DAT_0000226c) < 0x3f) || (*DAT_00002270 != '\x01'))
        goto LAB_000020fc;
        *DAT_00002220 = 1;
        *(uint *)(pbVar8 + 0x14) = *(uint *)(pbVar8 + 0x14) | 0x8000;
      }
      uVar13 = *puVar7;
      *(uint *)(iVar10 + 0xc4) = puVar7[1];
      *(uint *)(iVar10 + 0xc0) = uVar13;
LAB_000020fc:
      uVar13 = *puVar7;
      *(uint *)(iVar10 + 0xcc) = puVar7[1];
      *(uint *)(iVar10 + 200) = uVar13;
      return pbVar9;
    }
    if (*(int *)(DAT_00002214 + 0x14) << 0x10 < 0) {
      if ((*DAT_000021f8 == '\0') && (*DAT_00002274 == '\0')) {
        if (0 < *(int *)(iVar3 + -0x30)) goto LAB_00001fc4;
        if (((0x3e < *(short *)(DAT_00002268 + 8)) || (*DAT_00002228 < -0x31)) ||
           (*DAT_00002258 < *DAT_00002254)) goto LAB_000021ce;
        uVar13 = *puVar7;
        local_18 = puVar7[1];
        if (-((local_18 - *(int *)(iVar10 + 0xcc)) - (uint)(uVar13 < *(uint *)(iVar10 + 200))) <
            (uint)(uVar13 - *(uint *)(iVar10 + 200) < 0x641)) goto LAB_00001fc4;
        *DAT_00002220 = 0;
        *(uint *)(DAT_00002214 + 0x14) = *(uint *)(DAT_00002214 + 0x14) & 0xffff7fff;
        *DAT_00002240 = '\0';
      }
      else {
        if ((0 < *(int *)(iVar3 + -0x30)) || (*DAT_00002278 < *DAT_00002254)) goto LAB_000021ce;
        uVar13 = *puVar7;
        local_18 = puVar7[1];
        if (-((local_18 - *(int *)(iVar10 + 0xcc)) - (uint)(uVar13 < *(uint *)(iVar10 + 200))) <
            (uint)(uVar13 - *(uint *)(iVar10 + 200) < 0x641)) goto LAB_00001fc4;
        *DAT_00002220 = 0;
        *(uint *)(DAT_00002214 + 0x14) = *(uint *)(DAT_00002214 + 0x14) & 0xffff7fff;
      }
      *(uint *)(iVar10 + 0xcc) = local_18;
      *(uint *)(iVar10 + 200) = uVar13;
    }
    else {
      if (0 < *(int *)(iVar3 + -0x30)) {
        *DAT_00002294 = 1;
        *(uint *)(DAT_00002298 + 0x14) = *(uint *)(DAT_00002298 + 0x14) | 0x8000;
      }
LAB_000021ce:
      uVar13 = *puVar7;
      *(uint *)(iVar10 + 0xcc) = puVar7[1];
      *(uint *)(iVar10 + 200) = uVar13;
    }
    goto LAB_00001fc4;
  }
  *DAT_00002218 = 0;
  iVar11 = DAT_000021f4;
  if (*DAT_00002240 != '\x01') {
    FUN_000035b8();
    pbVar9 = DAT_00002244;
    *(int *)(iVar3 + -0x30) = (int)*(short *)(DAT_00002244 + 8);
    return pbVar9;
  }
  *(undefined4 *)(iVar3 + -0x30) = 0;
  sVar1 = *(short *)(iVar11 + -0x24);
  if (sVar1 < 0xa8) {
    if (*DAT_0000224c < DAT_00002250) {
      sVar12 = *DAT_0000224c + 100;
      goto LAB_00001f7e;
    }
    *DAT_0000224c = (short)DAT_00002250;
  }
  else {
    sVar12 = (short)DAT_00002248;
LAB_00001f7e:
    *DAT_0000224c = sVar12;
  }
  pbVar8 = DAT_00002214;
  if (*(int *)(DAT_00002214 + 0x14) << 0x10 < 0) {
    if ((sVar1 < 0x54) && (*DAT_00002254 <= *DAT_00002258)) {
      uVar14 = *puVar7;
      uVar13 = puVar7[1];
      if (-((uVar13 - *(int *)(iVar10 + 0xc4)) - (uint)(uVar14 < *(uint *)(iVar10 + 0xc0))) <
          (uint)(uVar14 - *(uint *)(iVar10 + 0xc0) < 0x641)) {
        return pbVar9;
      }
      *DAT_00002240 = '\0';
      *DAT_0000224c = 0;
      *(uint *)(iVar10 + 0xc0) = uVar14;
      *(uint *)(iVar10 + 0xc4) = uVar13;
      return pbVar9;
    }
  }
  else {
    if (sVar1 < 0x54) {
      return pbVar9;
    }
    *DAT_00002220 = 1;
    *(uint *)(pbVar8 + 0x14) = *(uint *)(pbVar8 + 0x14) | 0x8000;
  }
LAB_00001fc4:
  uVar13 = *puVar7;
  *(uint *)(iVar10 + 0xc4) = puVar7[1];
  *(uint *)(iVar10 + 0xc0) = uVar13;
  return pbVar9;
}
