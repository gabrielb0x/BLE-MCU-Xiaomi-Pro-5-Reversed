/* DEPRD5C, extrait classé par adresse Thumb.
 * Adresses de 0x08010000 à 0x08011FFF.
 * Les déclarations, types et avertissements du décompilateur restent visibles.
 * Voir README.md pour la cartographie et les liens vers le pseudo-C annoté.
 */

/* 0x0801006C | fichier +0x0E06C | 62 octets | FUN_0801006c */

bool FUN_0801006c(uint param_1,uint param_2)

{
  int *piVar1;
  undefined1 local_f;
  
  piVar1 = DAT_080100ac;
  local_f = (char)(param_1 >> 8);
  if (local_f == '\x05') {
    *DAT_080100ac =
         (param_2 >> 0x10 & 0xff) +
         (param_1 & 0xff000000) + (param_2 & 0xff) * 0x10000 + (param_2 >> 8 & 0xff) * 0x100;
    *(int *)(DAT_080100b0 + 6) = *piVar1;
  }
  return local_f == '\x05';
}


/* 0x080100B4 | fichier +0x0E0B4 | 164 octets | FUN_080100b4 */

undefined4 FUN_080100b4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  char local_f;
  byte local_d;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uStack_4 = param_4;
  uStack_8 = param_3;
  uStack_c = param_2;
  uVar2 = 0;
  local_f = (char)((uint)param_1 >> 8);
  if (local_f == '\a') {
    for (uVar3 = 0; iVar1 = DAT_0801015c, uVar3 < 7; uVar3 = uVar3 + 1 & 0xff) {
      *(uint *)(DAT_08010158 + uVar3 * 2) =
           (uint)(&local_d)[uVar3 * 4] * 0x1000000 + (uint)*(byte *)(&uStack_c + uVar3) * 0x10000 +
           (uint)*(byte *)((int)&uStack_c + uVar3 * 4 + 1) * 0x100 +
           (uint)*(byte *)((int)&uStack_c + uVar3 * 4 + 2);
    }
    *(ushort *)(DAT_0801015c + 0xb) = (ushort)(((uint)*DAT_08010158 << 0x14) >> 0x14);
    *(ushort *)(iVar1 + 0xd) = (ushort)(((uint)DAT_08010158[3] << 0x14) >> 0x16);
    *(byte *)(iVar1 + 0xf) = (byte)(((uint)*(ushort *)((int)DAT_08010158 + 5) << 0x16) >> 0x1a);
    *(ushort *)(iVar1 + 0x10) = (ushort)(((uint)DAT_08010158[2] << 0x14) >> 0x14);
    *(ushort *)(iVar1 + 0x12) = DAT_08010158[5] >> 4;
    *(ushort *)(iVar1 + 0x14) = (ushort)(((uint)*(ushort *)((int)DAT_08010158 + 9) << 0x14) >> 0x16)
    ;
    *(ushort *)(iVar1 + 0x16) = (ushort)(((uint)DAT_08010158[4] << 0x16) >> 0x16);
    uVar2 = 1;
  }
  return uVar2;
}


/* 0x08010160 | fichier +0x0E160 | 24 octets | FUN_08010160 */

void FUN_08010160(undefined4 param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08018880(param_1,DAT_08010178 + 0x140,DAT_08010178,6);
  *param_2 = uVar1;
  return;
}


/* 0x0801017C | fichier +0x0E17C | 128 octets | FUN_0801017c */

void FUN_0801017c(int param_1,undefined4 param_2,undefined2 *param_3,int param_4)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  int local_20;
  
  local_20 = param_4;
  FUN_08010160(param_2,&local_20);
  iVar2 = FUN_08018222(0,10000);
  iVar2 = local_20 - iVar2;
  iVar3 = FUN_08018222((10000 - param_1) * 0x98b,10000);
  local_20 = FUN_080182ce((local_20 - iVar3) * 10000,iVar2);
  if (local_20 < 0x2711) {
    if (local_20 < DAT_080101fc) {
      local_20 = DAT_080101fc;
    }
  }
  else {
    local_20 = 10000;
  }
  uVar1 = FUN_08018222(local_20 * 10000,10000);
  *param_3 = uVar1;
  return;
}


/* 0x08010200 | fichier +0x0E200 | 198 octets | FUN_08010200 */

void FUN_08010200(uint param_1,uint param_2,uint param_3,uint param_4,uint *param_5,
                 undefined1 *param_6)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  
  if ((param_3 < param_1) || (param_4 <= param_2)) {
    *param_5 = 0xffffffea;
    if (*param_5 == 0xffffffff) {
      *param_5 = 0;
    }
    *param_6 = 0;
  }
  else {
    param_2 = param_4 - param_2;
    if (param_4 < param_2) {
      param_2 = 0;
    }
    param_1 = param_3 - param_1;
    if (param_3 < param_1) {
      param_1 = 0;
    }
    if ((param_1 < param_2) && (iVar1 = FUN_0800af58(), 0x1e < iVar1)) {
      param_1 = param_2 - param_1;
      if (param_2 < param_1) {
        param_1 = 0;
      }
      uVar2 = FUN_0800af58();
      uVar2 = FUN_08018938(uVar2,DAT_080102c8 + 0x70,DAT_080102c8,6,uVar2,param_3,param_4);
      uVar2 = FUN_08019150(uVar2,4);
      uVar3 = FUN_0801838a(param_1 * 0x262c,uVar2);
      *param_5 = 0x4c58;
      if (uVar3 <= *param_5) {
        uVar4 = FUN_08018266(0x262c,5);
        if (uVar3 < uVar4) {
          *param_5 = uVar4;
        }
        else {
          *param_5 = uVar3;
        }
      }
      *param_6 = 1;
    }
    else {
      *param_5 = 0xfffffff4;
      if (*param_5 == 0xffffffff) {
        *param_5 = 0;
      }
      *param_6 = 0;
    }
  }
  return;
}


/* 0x080102CC | fichier +0x0E2CC | 44 octets | FUN_080102cc */

void FUN_080102cc(int param_1,int param_2,undefined4 param_3,undefined1 *param_4)

{
  undefined1 uVar1;
  
  uVar1 = FUN_08018d8e(param_1 - param_2,param_3,DAT_080102f8 + -0x60,DAT_080102f8 + -0x30,
                       DAT_080102f8 + 0x59f,DAT_080102f8,0xc);
  *param_4 = uVar1;
  return;
}


/* 0x080102FC | fichier +0x0E2FC | 104 octets | FUN_080102fc */

void FUN_080102fc(undefined4 param_1,int param_2,undefined4 param_3,undefined2 *param_4)

{
  undefined2 uVar1;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  
  local_28 = FUN_08019306(param_1,DAT_08010364,0x1a,&local_1c);
  local_34 = local_1c;
  if (param_2 < 0) {
    param_2 = -param_2;
  }
  local_24 = FUN_0801936a(param_2,DAT_08010368,3,&local_1c);
  local_30 = local_1c;
  local_20 = FUN_08019306(param_3,DAT_08010364 + 0x36,4,&local_1c);
  local_2c = local_1c;
  uVar1 = FUN_08018588(&local_28,&local_34,DAT_08010368 + 0x1ae);
  *param_4 = uVar1;
  return;
}


/* 0x0801036C | fichier +0x0E36C | 114 octets | FUN_0801036c */

void FUN_0801036c(int param_1,int param_2,undefined2 *param_3)

{
  int iVar1;
  
  iVar1 = param_2;
  if (param_2 <= param_1) {
    iVar1 = param_1;
    param_1 = param_2;
  }
  if (iVar1 - param_1 < 10000) {
    if (iVar1 < 0x2711) {
      if (param_1 < 0) {
        *param_3 = (short)param_1;
      }
      else {
        iVar1 = FUN_08018328(param_1 * 10000,(10000 - iVar1) + param_1);
        if (iVar1 < 0x8000) {
          if (iVar1 < -0x8000) {
            iVar1 = DAT_080103e0;
          }
        }
        else {
          iVar1 = 0x7fff;
        }
        *param_3 = (short)iVar1;
      }
    }
    else {
      *param_3 = (short)iVar1;
    }
  }
  else {
    *param_3 = 0;
  }
  return;
}


/* 0x080103E4 | fichier +0x0E3E4 | 6 octets | FUN_080103e4 */

void FUN_080103e4(undefined2 *param_1)

{
  *param_1 = 0;
  return;
}


/* 0x080103EC | fichier +0x0E3EC | 24 octets | FUN_080103ec */

void FUN_080103ec(undefined4 param_1,undefined2 *param_2)

{
  undefined2 uVar1;
  
  uVar1 = FUN_08018aa2(param_1,DAT_08010404 + 0x8a,DAT_08010404,0x15);
  *param_2 = uVar1;
  return;
}


/* 0x08010408 | fichier +0x0E408 | 566 octets | FUN_08010408 */

void FUN_08010408(int param_1,int param_2,int param_3,int param_4,uint param_5,ushort *param_6,
                 byte *param_7)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  byte bVar4;
  int iVar5;
  ushort uVar6;
  int iVar7;
  int local_28;
  
  uVar6 = (ushort)param_1;
  uVar2 = (ushort)param_2;
  if ((param_4 < 1) || (param_2 <= param_1)) {
    sVar3 = (short)param_3;
    if ((param_4 < 0) && (param_2 < param_1)) {
      sVar1 = uVar6 - uVar2;
      if (sVar1 < 0) {
        iVar7 = -(int)sVar1;
        if (0x7fff < iVar7) {
          iVar7 = 0x7fff;
        }
        sVar1 = (short)iVar7;
      }
      local_28 = (int)sVar1;
      if (param_4 < -0x13) {
        if (sVar1 < 9) {
          FUN_08010650(&local_28);
        }
        else if (sVar1 < 200) {
          FUN_0801064a(&local_28);
        }
        else if (sVar1 < 400) {
          local_28 = 3;
        }
        else {
          local_28 = 7;
        }
      }
      else {
        FUN_08010644(&local_28);
      }
      sVar1 = (short)(param_5 / 10);
      if ((short)(ushort)local_28 < sVar1) {
        local_28._0_2_ = sVar1;
      }
      uVar6 = sVar3 * (ushort)local_28 + uVar6;
      if ((short)uVar6 <= param_2) {
        uVar6 = uVar2;
      }
      if ((99 < param_1) && (uVar6 < 100)) {
        local_28._0_2_ = 100;
        uVar6 = (ushort)local_28;
      }
    }
    else {
      iVar7 = (int)(short)uVar6;
      local_28._0_2_ = sVar3;
      if (param_3 < 0) {
        local_28._0_2_ = -sVar3;
      }
      bVar4 = *param_7 + (0 < (short)(ushort)local_28);
      iVar5 = (uint)((uint)bVar4 % 3 == 0) * param_3 + iVar7;
      if (iVar5 < 0x8000) {
        if (iVar5 < -0x8000) {
          iVar5 = DAT_08010640;
        }
      }
      else {
        iVar5 = 0x7fff;
      }
      uVar2 = (ushort)iVar5;
      if ((iVar7 < 100) || (99 < (short)uVar2)) {
        if ((iVar7 < 0x26d5) && (0x26d4 < (short)uVar2)) {
          local_28._0_2_ = 0x26d4;
        }
        else {
          local_28._0_2_ = uVar6;
          if ((iVar7 < 0x26d5) && (local_28._0_2_ = uVar2, (short)uVar2 < 1)) {
            local_28._0_2_ = 0;
          }
        }
      }
      else {
        local_28._0_2_ = 100;
      }
      *param_7 = bVar4;
      uVar6 = (ushort)local_28;
    }
  }
  else {
    iVar7 = (int)(short)uVar6;
    local_28 = param_4;
    if (param_4 < 0x14) {
      FUN_08010650(&local_28);
    }
    else if ((short)(uVar2 - uVar6) < 9) {
      FUN_08010644(&local_28);
    }
    else if ((short)(uVar2 - uVar6) < 0x32) {
      FUN_0801064a(&local_28);
    }
    else {
      local_28 = 5;
    }
    param_3 = param_3 * (short)(ushort)local_28;
    if (param_3 < 0x8000) {
      if (param_3 < -0x8000) {
        param_3 = DAT_08010640;
      }
    }
    else {
      param_3 = 0x7fff;
    }
    param_3 = param_3 + iVar7;
    if (param_3 < 0x8000) {
      if (param_3 < -0x8000) {
        param_3 = DAT_08010640;
      }
    }
    else {
      param_3 = 0x7fff;
    }
    local_28 = (int)(short)param_3;
    if (param_2 <= (short)param_3) {
      local_28 = param_2;
    }
    if ((iVar7 < 0x26d5) && (0x26d4 < (short)(ushort)local_28)) {
      local_28._0_2_ = 0x26d4;
    }
    else if (0x26d4 < iVar7) goto LAB_0801060e;
    uVar6 = (ushort)local_28;
  }
LAB_0801060e:
  local_28._0_2_ = uVar6;
  if ((short)(ushort)local_28 < 0x2711) {
    if ((short)(ushort)local_28 < 0) {
      *param_6 = 0;
    }
    else {
      *param_6 = (ushort)local_28;
    }
  }
  else {
    *param_6 = 10000;
  }
  return;
}


/* 0x08010644 | fichier +0x0E644 | 6 octets | FUN_08010644 */

void FUN_08010644(undefined2 *param_1)

{
  *param_1 = 1;
  return;
}


/* 0x0801064A | fichier +0x0E64A | 6 octets | FUN_0801064a */

void FUN_0801064a(undefined2 *param_1)

{
  *param_1 = 2;
  return;
}


/* 0x08010650 | fichier +0x0E650 | 6 octets | FUN_08010650 */

void FUN_08010650(undefined2 *param_1)

{
  *param_1 = 1;
  return;
}


/* 0x08010658 | fichier +0x0E658 | 126 octets | FUN_08010658 */

void FUN_08010658(void)

{
  byte *pbVar1;
  
  if ((((*DAT_080106e0 == '\0') || (*DAT_080106e0 == '\x01')) || (*DAT_080106e0 == '\x02')) &&
     (*DAT_080106e4 == '\x01')) {
    FUN_08008618();
    switch(*DAT_080106e8) {
    case 0:
      FUN_08008e50();
      break;
    case 1:
      FUN_080083b8();
      break;
    case 2:
      FUN_0800999c();
      break;
    case 3:
      FUN_08009a30();
      break;
    case 4:
      FUN_080089e4();
      break;
    case 5:
      FUN_08008838();
      break;
    case 6:
      break;
    case 7:
      break;
    case 8:
      break;
    case 9:
      break;
    default:
      *DAT_080106e8 = 0;
    }
    pbVar1 = DAT_080106e8;
    *DAT_080106e8 = *DAT_080106e8 + 1;
    if (9 < *pbVar1) {
      *pbVar1 = 0;
    }
  }
  return;
}


/* 0x080106EC | fichier +0x0E6EC | 18 octets | FUN_080106ec */

void FUN_080106ec(void)

{
  if (*(char *)(DAT_08010700 + 0x45) == '\x01') {
    FUN_0801114c();
  }
  return;
}


/* 0x08010704 | fichier +0x0E704 | 54 octets | FUN_08010704 */

void FUN_08010704(void)

{
  int iVar1;
  
  iVar1 = FUN_0801854c();
  if (iVar1 < 0) {
    iVar1 = FUN_0801854c();
    if (iVar1 < -0x7fffffff) {
      iVar1 = 0x7fffffff;
    }
    else {
      iVar1 = FUN_0801854c();
      iVar1 = -iVar1;
    }
  }
  else {
    iVar1 = FUN_0801854c();
  }
  if (200 < iVar1) {
    *(undefined1 *)(DAT_0801073c + 0x56) = 0;
  }
  return;
}


/* 0x08010740 | fichier +0x0E740 | 190 octets | FUN_08010740 */

void FUN_08010740(undefined1 *param_1)

{
  short sVar1;
  undefined2 uVar2;
  int iVar3;
  uint uVar4;
  
  *param_1 = 0;
  iVar3 = FUN_08018504();
  if (iVar3 < (int)(uint)*(ushort *)(DAT_08010800 + 0x50)) {
    iVar3 = FUN_08018504();
    uVar4 = (uint)*(ushort *)(DAT_08010800 + 0x50) - iVar3;
    if ((int)uVar4 < 0) {
      uVar4 = 0;
    }
  }
  else {
    iVar3 = FUN_08018504();
    uVar4 = iVar3 - (uint)*(ushort *)(DAT_08010800 + 0x50);
    if ((int)uVar4 < 0) {
      uVar4 = 0;
    }
  }
  iVar3 = FUN_080184f8();
  if (iVar3 < *(short *)(DAT_08010800 + 0x48)) {
    iVar3 = FUN_080184f8();
    iVar3 = *(short *)(DAT_08010800 + 0x48) - iVar3;
    if (iVar3 < 0x8000) {
      if (iVar3 < -0x8000) {
        iVar3 = DAT_08010804;
      }
    }
    else {
      iVar3 = 0x7fff;
    }
    sVar1 = (short)iVar3;
  }
  else {
    iVar3 = FUN_080184f8();
    iVar3 = iVar3 - *(short *)(DAT_08010800 + 0x48);
    if (iVar3 < 0x8000) {
      if (iVar3 < -0x8000) {
        iVar3 = DAT_08010804;
      }
    }
    else {
      iVar3 = 0x7fff;
    }
    sVar1 = (short)iVar3;
  }
  if ((499 < (uVar4 & 0xffff)) || (500 < sVar1)) {
    *param_1 = 1;
    uVar2 = FUN_08018504();
    *(undefined2 *)(DAT_08010800 + 0x50) = uVar2;
    uVar2 = FUN_080184f8();
    *(undefined2 *)(DAT_08010800 + 0x48) = uVar2;
  }
  return;
}


/* 0x08010808 | fichier +0x0E808 | 592 octets | FUN_08010808 */

void FUN_08010808(char *param_1,ushort *param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  
  iVar4 = DAT_08010a58;
  if (*(int *)(DAT_08010a58 + 0x40) == 500) {
    *(undefined4 *)(DAT_08010a58 + 0x40) = 0;
    uVar5 = (uint)*(ushort *)(iVar4 + 0x4c);
    *(ushort *)(iVar4 + 0x4c) = *param_2;
    if (((uVar5 < *(ushort *)(iVar4 + 0x4c)) || (1 < (int)(uVar5 - *(ushort *)(iVar4 + 0x4c)))) &&
       ((*(ushort *)(DAT_08010a58 + 0x4c) <= uVar5 ||
        (1 < (int)(*(ushort *)(DAT_08010a58 + 0x4c) - uVar5))))) {
      if (*(char *)(DAT_08010a58 + 0x67) != '\0') {
        iVar4 = *(byte *)(DAT_08010a58 + 0x67) - 1;
        if (iVar4 < 0) {
          iVar4 = 0;
        }
        *(char *)(DAT_08010a58 + 0x67) = (char)iVar4;
      }
    }
    else {
      if (*(byte *)(DAT_08010a58 + 0x67) < 0xc) {
        uVar5 = *(byte *)(DAT_08010a58 + 0x67) + 2;
        if (0xff < uVar5) {
          uVar5 = 0xff;
        }
        *(char *)(DAT_08010a58 + 0x67) = (char)uVar5;
      }
      if ((0xb < *(byte *)(DAT_08010a58 + 0x67)) &&
         (iVar2 = FUN_0801854c(), iVar4 = DAT_08010a58, iVar2 < 0xc9)) {
        *(undefined1 *)(DAT_08010a58 + 0x67) = 0;
        *(uint *)(iVar4 + 0x2c) = *(ushort *)(iVar4 + 0x4c) - 0xe;
      }
    }
  }
  else {
    uVar5 = *(int *)(DAT_08010a58 + 0x40) + 1;
    if (uVar5 < *(uint *)(DAT_08010a58 + 0x40)) {
      uVar5 = 0xffffffff;
    }
    *(uint *)(DAT_08010a58 + 0x40) = uVar5;
  }
  if (*(ushort *)(DAT_08010a58 + 0x4e) < 0xbb9) {
    uVar5 = *(ushort *)(DAT_08010a58 + 0x4e) + 1;
    if (0xffff < uVar5) {
      uVar5 = 0xffff;
    }
    *(short *)(DAT_08010a58 + 0x4e) = (short)uVar5;
  }
  uVar3 = FUN_0801854c();
  iVar4 = FUN_08019094(uVar3,0x32);
  iVar4 = (uint)*param_2 - iVar4 / 1000;
  if (*(int *)(DAT_08010a58 + 0x2c) < iVar4) {
    *(int *)(DAT_08010a58 + 0x2c) = iVar4;
  }
  if (0xf3c < iVar4) {
    if (*(int *)(DAT_08010a58 + 0x2c) < (int)DAT_08010a5c) {
      iVar2 = DAT_08010a5c << 0x1d;
    }
    else {
      iVar2 = *(int *)(DAT_08010a58 + 0x2c) + -0xf3c;
    }
    uVar3 = FUN_08019094(iVar4 + -0xf3c,0x123);
    iVar4 = FUN_08018328(uVar3,iVar2);
    if ((int)~DAT_08010a5c < iVar4) {
      iVar4 = 0x7fffffff;
    }
    else {
      iVar4 = iVar4 + 0xf3c;
    }
  }
  iVar2 = FUN_08018570();
  if ((iVar2 < 0x267a) &&
     (((0x1059 < iVar4 && (iVar2 = FUN_0801854c(), iVar2 < 0x65)) ||
      ((0x104a < iVar4 && (iVar2 = FUN_0801854c(), iVar2 < 0x3d)))))) {
    *param_1 = 'd';
  }
  else if (iVar4 < 0xf93) {
    *param_1 = '\n';
  }
  else {
    iVar4 = FUN_080189f0(iVar4,DAT_08010a60 + -0x5d6,DAT_08010a60,10,uVar3);
    if (0x7fff < iVar4) {
      iVar4 = 0x7fff;
    }
    iVar2 = FUN_08018570();
    iVar4 = iVar4 - iVar2;
    if (0x7fff < iVar4) {
      iVar4 = 0x7fff;
    }
    iVar4 = FUN_080187b6((int)(short)iVar4,DAT_08010a60 + -0x474,DAT_08010a60 + 0x52,2);
    if (iVar4 < 0xb) {
      *param_1 = (char)iVar4;
    }
    else {
      if (*(ushort *)(DAT_08010a58 + 0x4e) < 3000) {
        uVar5 = 5;
      }
      else {
        iVar2 = FUN_0801854c();
        if (iVar2 < 0xbb9) {
          iVar2 = FUN_0801854c();
          if (iVar2 < 500) {
            iVar2 = 500;
          }
          else {
            iVar2 = FUN_0801854c();
          }
        }
        else {
          iVar2 = 3000;
        }
        iVar2 = FUN_080181c6(iVar2 + -500,0x271);
        uVar5 = iVar2 + 1U & 0xff;
      }
      if (uVar5 == 0) {
        cVar1 = -1;
      }
      else {
        cVar1 = (char)((iVar4 - 10U) / uVar5);
      }
      *param_1 = cVar1 + '\n';
    }
  }
  return;
}


/* 0x08010A64 | fichier +0x0EA64 | 504 octets | FUN_08010a64 */

void FUN_08010a64(int *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar1 = FUN_0800ad90();
  if (iVar1 < 0) {
    iVar1 = FUN_0800ad90();
    if (-0x80000000 - iVar1 <= *param_1) goto LAB_08010a86;
    iVar1 = -0x80000000;
  }
  else {
LAB_08010a86:
    iVar1 = FUN_0800ad90();
    if (0 < iVar1) {
      iVar1 = FUN_0800ad90();
      if (0x7fffffff - iVar1 < *param_1) {
        iVar1 = 0x7fffffff;
        goto LAB_08010aac;
      }
    }
    iVar1 = FUN_0800ad90();
    iVar1 = iVar1 + *param_1;
  }
LAB_08010aac:
  iVar2 = FUN_0800ad90();
  if ((iVar2 <= DAT_08010c5c) && (DAT_08010c5c < iVar1)) {
    FUN_08012e5c();
    uVar3 = FUN_0800ad90();
    *(undefined4 *)(DAT_08010c60 + 0x18) = uVar3;
    goto LAB_08010bce;
  }
  iVar1 = FUN_0800ad90();
  if (iVar1 < 0) {
    iVar1 = FUN_0800ad90();
    if (-0x80000000 - iVar1 <= *param_1) goto LAB_08010ae6;
    iVar1 = -0x80000000;
  }
  else {
LAB_08010ae6:
    iVar1 = FUN_0800ad90();
    if (0 < iVar1) {
      iVar1 = FUN_0800ad90();
      if (0x7fffffff - iVar1 < *param_1) {
        iVar1 = 0x7fffffff;
        goto LAB_08010b0c;
      }
    }
    iVar1 = FUN_0800ad90();
    iVar1 = iVar1 + *param_1;
  }
LAB_08010b0c:
  if (iVar1 < DAT_08010c64) {
    FUN_08012e5c();
    uVar3 = FUN_0800ad90();
    *(undefined4 *)(DAT_08010c60 + 0x18) = uVar3;
    goto LAB_08010bce;
  }
  iVar1 = FUN_0800ad90();
  if (iVar1 < 0) {
    iVar1 = FUN_0800ad90();
    if (-0x80000000 - iVar1 <= *param_1) goto LAB_08010b3c;
    iVar1 = -0x80000000;
  }
  else {
LAB_08010b3c:
    iVar1 = FUN_0800ad90();
    if (0 < iVar1) {
      iVar1 = FUN_0800ad90();
      if (0x7fffffff - iVar1 < *param_1) {
        iVar1 = 0x7fffffff;
        goto LAB_08010b62;
      }
    }
    iVar1 = FUN_0800ad90();
    iVar1 = iVar1 + *param_1;
  }
LAB_08010b62:
  if (DAT_08010c68 <= iVar1) {
    FUN_08012e5c();
    uVar3 = FUN_0800ad90();
    *(undefined4 *)(DAT_08010c60 + 0x18) = uVar3;
    goto LAB_08010bce;
  }
  iVar1 = FUN_0800ad90();
  if (iVar1 < 0) {
    iVar1 = FUN_0800ad90();
    if (-0x80000000 - iVar1 <= *param_1) goto LAB_08010b96;
    FUN_08012e5c(0x80000000);
  }
  else {
LAB_08010b96:
    iVar1 = FUN_0800ad90();
    if (0 < iVar1) {
      iVar1 = FUN_0800ad90();
      if (0x7fffffff - iVar1 < *param_1) {
        FUN_08012e5c(0x7fffffff);
        goto LAB_08010bc6;
      }
    }
    iVar1 = FUN_0800ad90();
    FUN_08012e5c(iVar1 + *param_1);
  }
LAB_08010bc6:
  uVar3 = FUN_0800ad90();
  *(undefined4 *)(DAT_08010c60 + 0x18) = uVar3;
LAB_08010bce:
  iVar1 = FUN_0801854c();
  if (iVar1 < 0) {
    iVar1 = FUN_0801854c();
    if (iVar1 < -0x7fffffff) {
      iVar1 = 0x7fffffff;
    }
    else {
      iVar1 = FUN_0801854c();
      iVar1 = -iVar1;
    }
  }
  else {
    iVar1 = FUN_0801854c();
  }
  if (iVar1 < 100) {
    uVar4 = *(int *)(DAT_08010c6c + 0x44) + 1;
    if (uVar4 < *(uint *)(DAT_08010c6c + 0x44)) {
      uVar4 = 0xffffffff;
    }
    *(uint *)(DAT_08010c6c + 0x44) = uVar4;
  }
  else {
    iVar1 = FUN_0801854c();
    if (iVar1 < 0) {
      iVar1 = FUN_0801854c();
      if (iVar1 < -0x7fffffff) {
        iVar1 = 0x7fffffff;
      }
      else {
        iVar1 = FUN_0801854c();
        iVar1 = -iVar1;
      }
    }
    else {
      iVar1 = FUN_0801854c();
    }
    if (iVar1 < 200) {
      uVar4 = *(int *)(DAT_08010c6c + 0x44) - 100;
      if (*(uint *)(DAT_08010c6c + 0x44) < uVar4) {
        uVar4 = 0;
      }
      *(uint *)(DAT_08010c6c + 0x44) = uVar4;
    }
    else {
      *(undefined4 *)(DAT_08010c6c + 0x44) = 0;
    }
  }
  return;
}


/* 0x08010C70 | fichier +0x0EC70 | 352 octets | FUN_08010c70 */

void FUN_08010c70(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 in_r3;
  undefined4 uStack_8;
  
  *(undefined4 *)*DAT_08010dd0 = 0;
  uStack_8 = in_r3;
  FUN_080031d6(DAT_08010dd4,0x2f);
  FUN_080031d6(DAT_08010dd8,0x8a);
  FUN_08012ff8(0);
  FUN_080103e4(&uStack_8);
  puVar1 = DAT_08010dd4;
  DAT_08010dd4[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  *(undefined2 *)((int)puVar1 + 0x22) = 0;
  puVar1[4] = 0;
  *(undefined1 *)((int)puVar1 + 0x2b) = 0;
  *(undefined2 *)(puVar1 + 8) = 0;
  FUN_08012fb0();
  FUN_08012fec(0);
  iVar2 = DAT_08010dd8;
  *(undefined1 *)(DAT_08010dd8 + 0x60) = 0;
  *(undefined1 *)(iVar2 + 0x61) = 0;
  *(undefined1 *)(iVar2 + 0x5e) = 0;
  *(undefined1 *)(iVar2 + 0x5f) = 0;
  FUN_08012fa4();
  iVar2 = DAT_08010dd8;
  *(undefined1 *)(DAT_08010dd8 + 0x6d) = 1;
  *(undefined1 *)(iVar2 + 0x70) = 0;
  *(undefined1 *)(iVar2 + 0x6e) = 0;
  *(undefined1 *)(iVar2 + 0x6f) = 0;
  *(undefined4 *)(iVar2 + 0x44) = 0;
  puVar1 = DAT_08010dd4;
  DAT_08010dd4[6] = 0;
  *(undefined1 *)((int)puVar1 + 0x2e) = 0;
  *(undefined2 *)(puVar1 + 10) = 0;
  FUN_080103e4(&uStack_8);
  FUN_08013010(0);
  FUN_0801301c(0);
  iVar2 = DAT_08010dd8;
  *(undefined1 *)(DAT_08010dd8 + 0x53) = 1;
  *(undefined1 *)(iVar2 + 0x54) = 0;
  *(undefined1 *)(iVar2 + 0x55) = 0;
  *(undefined1 *)(iVar2 + 0x56) = 0;
  *(undefined2 *)(DAT_08010dd4 + 7) = 0;
  FUN_08012fd4();
  iVar2 = DAT_08010dd8;
  *(undefined1 *)(DAT_08010dd8 + 0x65) = 0;
  *(undefined1 *)(iVar2 + 0x66) = 0;
  *(undefined4 *)(iVar2 + 0x40) = 0;
  *(undefined2 *)(iVar2 + 0x4c) = 0;
  *(undefined1 *)(iVar2 + 0x67) = 0;
  *(undefined4 *)(iVar2 + 0x2c) = 0;
  *(undefined2 *)(iVar2 + 0x4e) = 0;
  *(undefined2 *)(DAT_08010dd4 + 9) = 0;
  FUN_08012fbc();
  iVar2 = DAT_08010dd8;
  *(undefined1 *)(DAT_08010dd8 + 0x6a) = 1;
  *(undefined1 *)(iVar2 + 0x6b) = 0;
  *(undefined1 *)(iVar2 + 0x6c) = 0;
  *(undefined2 *)((int)DAT_08010dd4 + 0x26) = 0;
  FUN_08012fe0();
  iVar2 = DAT_08010dd8;
  *(undefined1 *)(DAT_08010dd8 + 100) = 0;
  *(undefined1 *)(iVar2 + 0x62) = 0;
  *(undefined1 *)(iVar2 + 99) = 0;
  *(undefined4 *)(iVar2 + 0x34) = 0;
  *(undefined4 *)(iVar2 + 0x38) = 0;
  *(undefined4 *)(iVar2 + 0x3c) = 0;
  puVar1 = DAT_08010dd4;
  *(undefined1 *)(DAT_08010dd4 + 0xb) = 0;
  puVar1[5] = 0;
  FUN_08013004();
  iVar2 = DAT_08010dd8;
  *(undefined1 *)(DAT_08010dd8 + 0x59) = 0;
  *(undefined1 *)(iVar2 + 0x57) = 0;
  *(undefined1 *)(iVar2 + 0x58) = 0;
  *(undefined4 *)(iVar2 + 0x30) = 0;
  *(undefined2 *)((int)DAT_08010dd4 + 0x1e) = 0;
  iVar2 = DAT_08010dd8;
  *(undefined1 *)(DAT_08010dd8 + 0x5c) = 0;
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  *DAT_08010dd4 = 0;
  iVar2 = DAT_08010dd8;
  *(undefined1 *)(DAT_08010dd8 + 0x5a) = 0;
  *(undefined1 *)(iVar2 + 0x5b) = 0;
  *(undefined2 *)(iVar2 + 0x4a) = 0;
  *(undefined1 *)((int)DAT_08010dd4 + 0x2a) = 0;
  FUN_08012fc8();
  iVar2 = DAT_08010dd8;
  *(undefined1 *)(DAT_08010dd8 + 0x68) = 0;
  *(undefined1 *)(iVar2 + 0x69) = 0;
  *(undefined2 *)(iVar2 + 0x50) = 0;
  *(undefined2 *)(iVar2 + 0x48) = 0;
  return;
}


/* 0x08010DDC | fichier +0x0EDDC | 98 octets | FUN_08010ddc */

void FUN_08010ddc(void)

{
  uint *puVar1;
  int iVar2;
  bool bVar3;
  int local_8;
  
  iVar2 = FUN_0800efb8();
  if (iVar2 == 0) {
    local_8 = 1000;
    do {
      bVar3 = local_8 != 0;
      local_8 = local_8 + -1;
    } while (bVar3);
    FUN_0800efb8();
  }
  puVar1 = DAT_08010e40;
  if ((((500 < *DAT_08010e40) || (DAT_08010e40[1] < 0x21000)) || (DAT_08010e44 < DAT_08010e40[1]))
     || ((DAT_08010e40[2] < 0x21000 || (DAT_08010e44 < DAT_08010e40[2])))) {
    *DAT_08010e40 = 0;
    puVar1[1] = 0x21000;
    puVar1[2] = 0x21000;
    FUN_0801770c();
  }
  return;
}


/* 0x08010E48 | fichier +0x0EE48 | 298 octets | FUN_08010e48 */

void FUN_08010e48(ushort *param_1,ushort *param_2,int *param_3)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  iVar2 = *param_1 - 0xf;
  if ((uint)*param_1 < *param_1 - 0xf) {
    iVar2 = 0;
  }
  if ((int)(uint)*param_2 < iVar2) {
    cVar1 = (char)DAT_08010f74[5] + '\x01';
    if (0x7f < (char)DAT_08010f74[5] + 1) {
      cVar1 = '\x7f';
    }
    *(char *)(DAT_08010f74 + 5) = cVar1;
  }
  else {
    *(undefined1 *)(DAT_08010f74 + 5) = 0;
  }
  uVar3 = *param_1 + 1;
  if (0xffff < *param_1 + 1) {
    uVar3 = 0xffff;
  }
  if (*param_2 < uVar3) {
    iVar2 = 0;
  }
  else {
    if ((int)*DAT_08010f74 < 0) {
      if (*DAT_08010f74 == 0x80000000) {
        uVar3 = 0x80000000;
      }
      else {
        uVar3 = -*DAT_08010f74;
      }
    }
    else {
      uVar3 = *DAT_08010f74;
    }
    uVar4 = uVar3 / 1000;
    if (499 < uVar3 % 1000) {
      uVar4 = uVar4 + 1;
    }
    if ((int)*DAT_08010f74 < 0) {
      uVar4 = -uVar4;
    }
    uVar3 = (uint)*param_2 - (uint)*param_1;
    if (*param_2 < uVar3) {
      uVar3 = 0;
    }
    if ((int)uVar4 < 8) {
      uVar4 = 8;
    }
    iVar2 = FUN_080190e0(uVar4,uVar3);
  }
  if (iVar2 < (int)*DAT_08010f74) {
    if (((int)*DAT_08010f74 < 0) || ((int)(*DAT_08010f74 + 0x80000001) <= iVar2)) {
      if (((int)*DAT_08010f74 < 0) && ((int)(*DAT_08010f74 + 0x80000000) < iVar2)) {
        *param_3 = -0x80000000;
      }
      else {
        *param_3 = *DAT_08010f74 - iVar2;
      }
    }
    else {
      *param_3 = 0x7fffffff;
    }
  }
  else {
    *param_3 = 0;
  }
  return;
}


/* 0x08010F78 | fichier +0x0EF78 | 140 octets | FUN_08010f78 */

void FUN_08010f78(void)

{
  int iVar1;
  int iVar2;
  
  *(undefined4 *)*DAT_08011004 = 0;
  FUN_080031d6(DAT_08011008,0xe);
  FUN_080031d6(DAT_0801100c,0x15);
  iVar1 = DAT_0801100c;
  *(byte *)(DAT_0801100c + 4) = (*(byte *)(DAT_0801100c + 4) & 0xf7) + 8;
  *(byte *)(iVar1 + 4) = (*(byte *)(iVar1 + 4) & 0xef) + 0x10;
  *(byte *)(iVar1 + 4) = (*(byte *)(iVar1 + 4) & 0xdf) + 0x20;
  *(byte *)(iVar1 + 4) = (*(byte *)(iVar1 + 4) & 0xbf) + 0x40;
  *(byte *)(iVar1 + 4) = (*(byte *)(iVar1 + 4) & 0x7f) + 0x80;
  *(byte *)(iVar1 + 5) = (*(byte *)(iVar1 + 5) & 0xfe) + 1;
  *(byte *)(iVar1 + 5) = (*(byte *)(iVar1 + 5) & 0xfd) + 2;
  iVar2 = DAT_0801100c;
  *(byte *)(DAT_0801100c + 5) = *(byte *)(iVar1 + 5) & 0xfb;
  iVar1 = DAT_0801100c;
  *(byte *)(DAT_0801100c + 4) = *(byte *)(iVar2 + 4) & 0xf8;
  *(undefined1 *)(iVar1 + 0x14) = 0;
  return;
}


/* 0x08011010 | fichier +0x0F010 | 20 octets | FUN_08011010 */

void FUN_08011010(int param_1,int param_2,undefined2 *param_3)

{
  if ((param_1 < param_2) && (param_2 < param_1 + 8)) {
    *param_3 = (short)param_2;
  }
  else {
    *param_3 = (short)param_1;
  }
  return;
}


/* 0x08011024 | fichier +0x0F024 | 20 octets | FUN_08011024 */

void FUN_08011024(int param_1,int param_2,undefined2 *param_3)

{
  if ((param_2 < param_1) && (param_1 < param_2 + 8)) {
    *param_3 = (short)param_2;
  }
  else {
    *param_3 = (short)param_1;
  }
  return;
}


/* 0x08011038 | fichier +0x0F038 | 262 octets | FUN_08011038 */

undefined4 FUN_08011038(void)

{
  byte bVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 local_3c;
  undefined4 local_38;
  uint local_34;
  undefined4 local_30;
  undefined2 local_2c;
  ushort local_2a;
  undefined1 local_28;
  ushort local_26;
  
  FUN_080031d6(&local_3c,0x30);
  iVar4 = 0;
  for (bVar1 = 0; bVar1 < 3; bVar1 = bVar1 + 1) {
    iVar4 = FUN_0800cb0c(&local_3c);
    if (iVar4 == 1) break;
  }
  if ((iVar4 == 1) &&
     (uVar2 = FUN_0800aa50(&local_3c,0x16), iVar4 = DAT_08011140, uVar2 == local_26)) {
    *(undefined4 *)(DAT_08011140 + 8) = local_3c;
    *(undefined4 *)(iVar4 + 0xc) = local_38;
    *(undefined1 *)(iVar4 + 7) = 0;
    if (local_34 < 60000) {
      *(uint *)(DAT_08011140 + 0x11) = local_34;
      *(uint *)(DAT_08011140 + 0x11) = local_34;
    }
    else {
      *(undefined4 *)(DAT_08011140 + 0x11) = 0;
      *(undefined4 *)(DAT_08011140 + 0x11) = 0;
    }
    iVar4 = DAT_08011140;
    *(undefined4 *)(DAT_08011140 + 0x27) = local_30;
    *(undefined2 *)(iVar4 + 0x15) = local_2c;
    *(undefined1 *)(iVar4 + 0x10) = 0;
    iVar4 = DAT_08011140;
    if ((local_2a < 0x3e9) && (299 < local_2a)) {
      *(ushort *)(DAT_08011140 + 0x18) = local_2a;
      *(undefined1 *)(iVar4 + 0x17) = 0;
    }
    else {
      *(undefined2 *)(DAT_08011140 + 0x18) = 1000;
      *(undefined1 *)(iVar4 + 0x17) = 1;
    }
    *(undefined1 *)(DAT_08011140 + 0x1a) = local_28;
    uVar3 = 1;
    *DAT_08011144 = 1;
    *DAT_08011148 = 1;
  }
  else {
    iVar4 = DAT_08011140;
    *(undefined4 *)(DAT_08011140 + 8) = 0;
    *(undefined4 *)(iVar4 + 0xc) = 0;
    *(undefined1 *)(iVar4 + 7) = 1;
    *(undefined4 *)(iVar4 + 0x11) = 0;
    *(undefined2 *)(iVar4 + 0x15) = 0;
    *(undefined1 *)(iVar4 + 0x10) = 1;
    *(undefined2 *)(iVar4 + 0x18) = 0;
    *(undefined1 *)(iVar4 + 0x1a) = 0;
    *(undefined1 *)(iVar4 + 0x17) = 1;
    uVar3 = 0;
  }
  return uVar3;
}


/* 0x0801114C | fichier +0x0F14C | 156 octets | FUN_0801114c */

undefined4 FUN_0801114c(void)

{
  byte bVar1;
  int iVar2;
  undefined1 auStack_58 [32];
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined2 local_28;
  undefined2 local_26;
  ushort local_24;
  undefined2 local_22;
  
  bVar1 = 0;
  FUN_080031d6(&local_38,0x30);
  while ((bVar1 < 3 && (iVar2 = FUN_0800cb0c(&local_38), iVar2 != 1))) {
    bVar1 = bVar1 + 1;
  }
  local_30 = *(undefined4 *)(DAT_080111e8 + 0x2f);
  local_38 = *(undefined4 *)(DAT_080111e8 + 0x17);
  local_34 = *(undefined4 *)(DAT_080111e8 + 0x1b);
  local_2c = *(undefined4 *)(DAT_080111e8 + 0x46);
  local_28 = *(undefined2 *)(DAT_080111e8 + 0x2d);
  local_26 = *(undefined2 *)(DAT_080111e8 + 0x41);
  local_24 = (ushort)*(byte *)(DAT_080111e8 + 0x43);
  local_22 = FUN_0800aa50(&local_38,0x16);
  bVar1 = 0;
  while( true ) {
    if (2 < bVar1) {
      return 0;
    }
    FUN_080031a4(auStack_58,&local_28,0x20);
    iVar2 = FUN_0800cccc(local_38,local_34,local_30,local_2c);
    if (iVar2 != 0) break;
    bVar1 = bVar1 + 1;
  }
  return 1;
}


/* 0x080111EC | fichier +0x0F1EC | 142 octets | FUN_080111ec */

void FUN_080111ec(void)

{
  ushort *puVar1;
  ushort *puVar2;
  
  puVar2 = DAT_0801128c;
  puVar1 = DAT_08011288;
  if ((int)((uint)*(byte *)(DAT_0801127c + 2) << 0x1e) < 0) {
    if (*(ushort *)(DAT_08011280 + 6) < *(ushort *)(DAT_08011284 + 0xc)) {
      *DAT_0801128c = 0;
    }
    else {
      *DAT_0801128c = *DAT_0801128c + 1;
      if (*(ushort *)(DAT_08011284 + 0x10) <= *puVar2) {
        *(byte *)(DAT_0801127c + 2) = *(byte *)(DAT_0801127c + 2) & 0xfd;
        *DAT_0801128c = 0;
        FUN_080176ac();
      }
    }
  }
  else if (*(ushort *)(DAT_08011284 + 10) < *(ushort *)(DAT_08011280 + 6)) {
    *DAT_08011288 = 0;
  }
  else {
    *DAT_08011288 = *DAT_08011288 + 1;
    if (*(ushort *)(DAT_08011284 + 0xe) <= *puVar1) {
      *(byte *)(DAT_0801127c + 2) = (*(byte *)(DAT_0801127c + 2) & 0xfd) + 2;
      *DAT_08011288 = 0;
      FUN_080176ac();
    }
  }
  return;
}


/* 0x08011290 | fichier +0x0F290 | 94 octets | FUN_08011290 */

void FUN_08011290(void)

{
  ushort *puVar1;
  
  puVar1 = DAT_08011300;
  if (-1 < (int)((uint)*(byte *)(DAT_080112f0 + 2) << 0x1d)) {
    if (((((int)((uint)*(byte *)(DAT_080112f0 + 1) << 0x1e) < 0) || (*DAT_080112f4 != '\0')) ||
        (*(uint *)(DAT_080112f8 + 4) < 1000)) || (*DAT_080112fc != '\x01')) {
      *DAT_08011300 = 0;
    }
    else {
      *DAT_08011300 = *DAT_08011300 + 1;
      if (299 < *puVar1) {
        *(byte *)(DAT_080112f0 + 2) = (*(byte *)(DAT_080112f0 + 2) & 0xfb) + 4;
        *DAT_08011300 = 0;
      }
    }
  }
  return;
}


/* 0x08011304 | fichier +0x0F304 | 88 octets | FUN_08011304 */

void FUN_08011304(void)

{
  ushort *puVar1;
  
  puVar1 = DAT_08011368;
  if (-1 < (int)((uint)*(byte *)(DAT_0801135c + 2) << 0x1c)) {
    if ((((*(byte *)(DAT_0801135c + 1) & 1) == 0) && (*DAT_08011360 == '\x01')) &&
       (999 < *(uint *)(DAT_08011364 + 4))) {
      *DAT_08011368 = *DAT_08011368 + 1;
      if (299 < *puVar1) {
        *(byte *)(DAT_0801135c + 2) = (*(byte *)(DAT_0801135c + 2) & 0xf7) + 8;
        *DAT_08011368 = 0;
      }
    }
    else {
      *DAT_08011368 = 0;
    }
  }
  return;
}


/* 0x0801136C | fichier +0x0F36C | 148 octets | FUN_0801136c */

void FUN_0801136c(void)

{
  ushort *puVar1;
  ushort *puVar2;
  
  puVar2 = DAT_08011408;
  puVar1 = DAT_08011404;
  if ((int)((uint)*(byte *)(DAT_08011400 + 9) << 0x1c) < 0) {
    if ((*(char *)(DAT_08011400 + 8) < -0x1e) || ('d' < *(char *)(DAT_08011400 + 8))) {
      *DAT_08011408 = 0;
    }
    else {
      *DAT_08011408 = *DAT_08011408 + 1;
      if (0x31 < *puVar2) {
        *(byte *)(DAT_08011400 + 9) = *(byte *)(DAT_08011400 + 9) & 0xf7;
        *DAT_08011408 = 0;
      }
    }
  }
  else if ((*(char *)(DAT_08011400 + 8) < -0x1e) || ('d' < *(char *)(DAT_08011400 + 8))) {
    *DAT_08011404 = *DAT_08011404 + 1;
    if (0x31 < *puVar1) {
      *(byte *)(DAT_08011400 + 9) = (*(byte *)(DAT_08011400 + 9) & 0xf7) + 8;
      *DAT_08011404 = 0;
    }
  }
  else {
    *DAT_08011404 = 0;
  }
  return;
}


/* 0x0801140C | fichier +0x0F40C | 410 octets | FUN_0801140c */

void FUN_0801140c(void)

{
  ushort *puVar1;
  ushort *puVar2;
  int iVar3;
  
  puVar2 = DAT_080115b8;
  puVar1 = DAT_080115b4;
  if ((int)((uint)*(byte *)(DAT_080115a8 + 2) << 0x1b) < 0) {
    if (*(ushort *)(DAT_080115ac + 6) < *(ushort *)(DAT_080115ac + 8)) {
      iVar3 = (uint)*(ushort *)(DAT_080115ac + 8) - (uint)*(ushort *)(DAT_080115ac + 6);
    }
    else {
      iVar3 = (uint)*(ushort *)(DAT_080115ac + 6) - (uint)*(ushort *)(DAT_080115ac + 8);
    }
    if ((int)(uint)*(ushort *)(DAT_080115b0 + 0x14) < iVar3) {
      *DAT_080115b8 = 0;
    }
    else {
      *DAT_080115b8 = *DAT_080115b8 + 1;
      if (*(ushort *)(DAT_080115b0 + 0x18) <= *puVar2) {
        *(byte *)(DAT_080115a8 + 2) = *(byte *)(DAT_080115a8 + 2) & 0xef;
        *DAT_080115b8 = 0;
      }
    }
  }
  else {
    if (*(ushort *)(DAT_080115ac + 6) < *(ushort *)(DAT_080115ac + 8)) {
      iVar3 = (uint)*(ushort *)(DAT_080115ac + 8) - (uint)*(ushort *)(DAT_080115ac + 6);
    }
    else {
      iVar3 = (uint)*(ushort *)(DAT_080115ac + 6) - (uint)*(ushort *)(DAT_080115ac + 8);
    }
    if ((iVar3 < (int)(uint)*(ushort *)(DAT_080115b0 + 0x12)) ||
       (*(ushort *)(DAT_080115ac + 6) < 0xc1d)) {
      *DAT_080115b4 = 0;
    }
    else {
      *DAT_080115b4 = *DAT_080115b4 + 1;
      if (*(ushort *)(DAT_080115b0 + 0x16) <= *puVar1) {
        *(byte *)(DAT_080115a8 + 2) = (*(byte *)(DAT_080115a8 + 2) & 0xef) + 0x10;
        *DAT_080115b4 = 0;
      }
    }
  }
  puVar2 = DAT_080115c0;
  puVar1 = DAT_080115bc;
  if ((*(byte *)(DAT_080115a8 + 2) & 1) == 0) {
    if (*(ushort *)(DAT_080115ac + 6) < *(ushort *)(DAT_080115ac + 8)) {
      iVar3 = (uint)*(ushort *)(DAT_080115ac + 8) - (uint)*(ushort *)(DAT_080115ac + 6);
    }
    else {
      iVar3 = (uint)*(ushort *)(DAT_080115ac + 6) - (uint)*(ushort *)(DAT_080115ac + 8);
    }
    if ((iVar3 < (int)(uint)*(ushort *)(DAT_080115b0 + 2)) ||
       (*(ushort *)(DAT_080115ac + 6) < 0xc1d)) {
      *DAT_080115bc = 0;
    }
    else {
      *DAT_080115bc = *DAT_080115bc + 1;
      if (*(ushort *)(DAT_080115b0 + 6) <= *puVar1) {
        *(byte *)(DAT_080115a8 + 2) = (*(byte *)(DAT_080115a8 + 2) & 0xfe) + 1;
        *DAT_080115bc = 0;
      }
    }
  }
  else {
    if (*(ushort *)(DAT_080115ac + 6) < *(ushort *)(DAT_080115ac + 8)) {
      iVar3 = (uint)*(ushort *)(DAT_080115ac + 8) - (uint)*(ushort *)(DAT_080115ac + 6);
    }
    else {
      iVar3 = (uint)*(ushort *)(DAT_080115ac + 6) - (uint)*(ushort *)(DAT_080115ac + 8);
    }
    if ((int)(uint)*(ushort *)(DAT_080115b0 + 4) < iVar3) {
      *DAT_080115c0 = 0;
    }
    else {
      *DAT_080115c0 = *DAT_080115c0 + 1;
      if (*(ushort *)(DAT_080115b0 + 8) <= *puVar2) {
        *(byte *)(DAT_080115a8 + 2) = *(byte *)(DAT_080115a8 + 2) & 0xfe;
        *DAT_080115c0 = 0;
      }
    }
  }
  return;
}


/* 0x080115C4 | fichier +0x0F5C4 | 192 octets | FUN_080115c4 */

void FUN_080115c4(void)

{
  ushort *puVar1;
  ushort *puVar2;
  
  puVar2 = DAT_08011690;
  puVar1 = DAT_0801168c;
  if ((int)((uint)*(byte *)(DAT_08011684 + 6) << 0x19) < 0) {
    if ((((*DAT_08011688 < -0x1e) || ('d' < *DAT_08011688)) || (DAT_08011688[1] < -0x1e)) ||
       ('d' < DAT_08011688[1])) {
      *DAT_08011690 = 0;
    }
    else {
      *DAT_08011690 = *DAT_08011690 + 1;
      if (0x31 < *puVar2) {
        *(byte *)(DAT_08011684 + 6) = *(byte *)(DAT_08011684 + 6) & 0xbf;
        *DAT_08011690 = 0;
      }
    }
  }
  else if (((*DAT_08011688 < -0x1e) || ('d' < *DAT_08011688)) ||
          ((DAT_08011688[1] < -0x1e || ('d' < DAT_08011688[1])))) {
    *DAT_0801168c = *DAT_0801168c + 1;
    if (0x31 < *puVar1) {
      *(byte *)(DAT_08011684 + 6) = (*(byte *)(DAT_08011684 + 6) & 0xbf) + 0x40;
      *DAT_0801168c = 0;
    }
  }
  else {
    *DAT_0801168c = 0;
  }
  return;
}


/* 0x08011694 | fichier +0x0F694 | 746 octets | FUN_08011694 */

void FUN_08011694(void)

{
  int iVar1;
  uint uVar2;
  
  for (uVar2 = 0; uVar2 < 0xc; uVar2 = uVar2 + 1 & 0xff) {
    if (((uVar2 < 0xb) &&
        ((int)(uint)DAT_08011980[uVar2] < (int)(*(ushort *)(DAT_08011984 + 4) - 800))) &&
       (*(ushort *)(DAT_08011984 + 4) + 700 < (uint)DAT_08011980[uVar2 + 2])) {
      DAT_08011988[uVar2] = DAT_08011988[uVar2] + 1;
      DAT_0801198c[uVar2] = 0;
      iVar1 = DAT_08011984;
      if (99 < DAT_08011988[uVar2]) {
        *(uint *)(DAT_08011984 + 0x11) = *(uint *)(DAT_08011984 + 0x11) | 1 << uVar2;
        *(uint *)(DAT_08011984 + 0x11) = *(uint *)(iVar1 + 0x11) | 1 << (uVar2 + 1 & 0xff);
        DAT_08011988[uVar2] = 0;
      }
    }
    else if (((int)(uint)DAT_08011980[uVar2] < (int)(*(ushort *)(DAT_08011984 + 4) - 800)) &&
            (*(ushort *)(DAT_08011984 + 4) + 700 < (uint)DAT_08011980[uVar2 + 1])) {
      DAT_08011988[uVar2] = DAT_08011988[uVar2] + 1;
      DAT_0801198c[uVar2] = 0;
      if (99 < DAT_08011988[uVar2]) {
        *(uint *)(DAT_08011984 + 0x11) = *(uint *)(DAT_08011984 + 0x11) | 1 << uVar2;
        DAT_08011988[uVar2] = 0;
      }
    }
    else if (((int)(uint)DAT_08011980[uVar2] < (int)(*(ushort *)(DAT_08011984 + 4) - 800)) &&
            ((int)(uint)DAT_08011980[uVar2 + 1] < (int)(*(ushort *)(DAT_08011984 + 4) - 800))) {
      DAT_08011988[uVar2] = DAT_08011988[uVar2] + 1;
      DAT_0801198c[uVar2] = 0;
      if (99 < DAT_08011988[uVar2]) {
        *(uint *)(DAT_08011984 + 0x11) = *(uint *)(DAT_08011984 + 0x11) | 1 << uVar2;
        DAT_08011988[uVar2] = 0;
      }
    }
    else if (((((int)(*(ushort *)(DAT_08011984 + 4) - 300) < (int)(uint)DAT_08011980[uVar2]) &&
              ((uint)DAT_08011980[uVar2] < *(ushort *)(DAT_08011984 + 4) + 300)) &&
             ((int)(*(ushort *)(DAT_08011984 + 4) - 300) < (int)(uint)DAT_08011980[uVar2 + 1])) &&
            ((uint)DAT_08011980[uVar2 + 1] < *(ushort *)(DAT_08011984 + 4) + 300)) {
      DAT_0801198c[uVar2] = DAT_0801198c[uVar2] + 1;
      DAT_08011988[uVar2] = 0;
      if (0x31 < DAT_0801198c[uVar2]) {
        *(uint *)(DAT_08011984 + 0x11) = *(uint *)(DAT_08011984 + 0x11) & ~(1 << uVar2);
        DAT_0801198c[uVar2] = 0;
      }
    }
    else {
      DAT_0801198c[uVar2] = 0;
    }
    if (uVar2 == 0) {
      if (*DAT_08011980 < 1000) {
        *DAT_08011988 = *DAT_08011988 + 1;
        *DAT_0801198c = 0;
        if (99 < *DAT_08011988) {
          *(uint *)(DAT_08011984 + 0x11) = *(uint *)(DAT_08011984 + 0x11) | 1;
          *DAT_08011988 = 0;
        }
      }
      else {
        *DAT_0801198c = *DAT_0801198c + 1;
        *DAT_08011988 = 0;
        if (0x31 < *DAT_0801198c) {
          *(uint *)(DAT_08011984 + 0x11) = *(uint *)(DAT_08011984 + 0x11) & 0xfffffffe;
          *DAT_0801198c = 0;
        }
      }
    }
    iVar1 = DAT_08011990;
    if (DAT_08011988[uVar2] == 0) {
      *(undefined1 *)(DAT_08011990 + uVar2) = 0;
    }
    else {
      *(char *)(DAT_08011990 + uVar2) = *(char *)(DAT_08011990 + uVar2) + '\x01';
      if (0x1d < *(byte *)(iVar1 + uVar2)) {
        *(undefined1 *)(iVar1 + uVar2) = 0;
        DAT_08011988[uVar2] = DAT_08011988[uVar2] - 1;
      }
    }
  }
  if (uVar2 == 0xc) {
    if (DAT_08011980[0xc] < 1000) {
      DAT_08011988[0xc] = DAT_08011988[0xc] + 1;
      DAT_0801198c[0xc] = 0;
      if (99 < DAT_08011988[0xc]) {
        *(uint *)(DAT_08011984 + 0x11) = *(uint *)(DAT_08011984 + 0x11) | 0x1000;
        DAT_08011988[0xc] = 0;
      }
    }
    else {
      DAT_0801198c[0xc] = DAT_0801198c[0xc] + 1;
      DAT_08011988[0xc] = 0;
      if (0x31 < DAT_0801198c[0xc]) {
        *(uint *)(DAT_08011984 + 0x11) = *(uint *)(DAT_08011984 + 0x11) & 0xffffefff;
        DAT_0801198c[0xc] = 0;
      }
    }
  }
  if (*(int *)(DAT_08011984 + 0x11) == 0) {
    *(byte *)(DAT_08011984 + 0xc) = *(byte *)(DAT_08011984 + 0xc) & 0x7f;
  }
  else {
    *(byte *)(DAT_08011984 + 0xc) = (*(byte *)(DAT_08011984 + 0xc) & 0x7f) + 0x80;
  }
  return;
}


/* 0x08011994 | fichier +0x0F994 | 564 octets | FUN_08011994 */

void FUN_08011994(void)

{
  int iVar1;
  ushort *puVar2;
  ushort *puVar3;
  
  puVar2 = DAT_08011bd4;
  if (*DAT_08011bc8 == '\0') {
    if ((*(byte *)(DAT_08011bcc + 8) & 1) == 0) {
      if (*(uint *)(DAT_08011bcc + 4) < *DAT_08011bd0) {
        *DAT_08011bd4 = 0;
      }
      else {
        *DAT_08011bd4 = *DAT_08011bd4 + 1;
        if ((ushort)DAT_08011bd0[1] <= *puVar2) {
          *(byte *)(DAT_08011bcc + 8) = (*(byte *)(DAT_08011bcc + 8) & 0xfe) + 1;
          *DAT_08011bd4 = 0;
        }
      }
    }
    puVar2 = DAT_08011bd8;
    if (-1 < (int)((uint)*(byte *)(DAT_08011bcc + 8) << 0x1e)) {
      if (*(uint *)(DAT_08011bcc + 4) < DAT_08011bd0[0xc]) {
        *DAT_08011bd8 = 0;
      }
      else {
        *DAT_08011bd8 = *DAT_08011bd8 + 1;
        if ((ushort)DAT_08011bd0[0xd] <= *puVar2) {
          *(byte *)(DAT_08011bcc + 8) = (*(byte *)(DAT_08011bcc + 8) & 0xfd) + 2;
          *DAT_08011bd8 = 0;
        }
      }
    }
  }
  else {
    *DAT_08011bd4 = 0;
    *DAT_08011bd8 = 0;
  }
  puVar3 = DAT_08011bf4;
  puVar2 = DAT_08011bdc;
  if (((*(byte *)(DAT_08011bcc + 8) & 1) == 0) &&
     (-1 < (int)((uint)*(byte *)(DAT_08011bcc + 8) << 0x1e))) {
    *DAT_08011bf4 = *DAT_08011bf4 + 1;
    if (699 < *puVar3) {
      *DAT_08011be0 = 0;
      *DAT_08011bf4 = 0;
    }
  }
  else {
    if ((*(byte *)(DAT_08011bcc + 8) & 1) != 0) {
      *DAT_08011bdc = *DAT_08011bdc + 1;
      if (((*DAT_08011bc8 != '\0') && (*(ushort *)((int)DAT_08011bd0 + 6) <= *puVar2)) &&
         ((*DAT_08011be0 < 3 ||
          ((((int)((uint)*(byte *)(DAT_08011be4 + 0xc) << 0x1c) < 0 ||
            ((int)((uint)*(byte *)(DAT_08011be4 + 0xc) << 0x1b) < 0)) ||
           ((int)((uint)*(byte *)(DAT_08011be4 + 0xc) << 0x19) < 0)))))) {
        *(byte *)(DAT_08011bcc + 8) = *(byte *)(DAT_08011bcc + 8) & 0xfe;
        *DAT_08011be0 = *DAT_08011be0 + 1;
        *DAT_08011bdc = 0;
      }
    }
    puVar2 = DAT_08011be8;
    if ((int)((uint)*(byte *)(DAT_08011bcc + 8) << 0x1e) < 0) {
      *DAT_08011be8 = *DAT_08011be8 + 1;
      if (((*DAT_08011bc8 != '\0') && (*(ushort *)((int)DAT_08011bd0 + 0x36) <= *puVar2)) &&
         (((*DAT_08011be0 < 3 ||
           (((int)((uint)*(byte *)(DAT_08011be4 + 0xc) << 0x1c) < 0 ||
            ((int)((uint)*(byte *)(DAT_08011be4 + 0xc) << 0x1b) < 0)))) ||
          ((int)((uint)*(byte *)(DAT_08011be4 + 0xc) << 0x19) < 0)))) {
        *(byte *)(DAT_08011bcc + 8) = *(byte *)(DAT_08011bcc + 8) & 0xfd;
        *DAT_08011be0 = *DAT_08011be0 + 1;
        *DAT_08011be8 = 0;
      }
    }
    puVar2 = DAT_08011bec;
    if (((*DAT_08011bc8 == '\x01') && (99 < *(uint *)(DAT_08011bcc + 4))) && (2 < *DAT_08011be0)) {
      *DAT_08011bec = *DAT_08011bec + 1;
      iVar1 = DAT_08011bcc;
      if (0x1d < *puVar2) {
        *(byte *)(DAT_08011bcc + 8) = *(byte *)(DAT_08011bcc + 8) & 0xfe;
        *(byte *)(iVar1 + 8) = *(byte *)(iVar1 + 8) & 0xfd;
        *DAT_08011be0 = 0;
        *DAT_08011bec = 0;
      }
    }
    else {
      *DAT_08011bec = 0;
    }
    if ((*DAT_08011bf0 == '\0') && (2 < *DAT_08011be0)) {
      *DAT_08011bdc = 0;
      *DAT_08011be8 = 0;
      iVar1 = DAT_08011bcc;
      *(byte *)(DAT_08011bcc + 8) = *(byte *)(DAT_08011bcc + 8) & 0xfe;
      *(byte *)(iVar1 + 8) = *(byte *)(iVar1 + 8) & 0xfd;
      *DAT_08011be0 = 0;
    }
    *DAT_08011bf4 = 0;
  }
  return;
}


/* 0x08011BF8 | fichier +0x0FBF8 | 190 octets | FUN_08011bf8 */

void FUN_08011bf8(void)

{
  ushort *puVar1;
  
  puVar1 = DAT_08011cc4;
  if (((*DAT_08011cb8 == '\0') || (*DAT_08011cb8 == '\x02')) &&
     ((*(byte *)(DAT_08011cbc + 0xc) & 1) == 0)) {
    if (*(ushort *)(DAT_08011cbc + 8) < *DAT_08011cc0) {
      *DAT_08011cc4 = 0;
    }
    else {
      *DAT_08011cc4 = *DAT_08011cc4 + 1;
      if (DAT_08011cc0[2] <= *puVar1) {
        *(byte *)(DAT_08011cbc + 0xc) = (*(byte *)(DAT_08011cbc + 0xc) & 0xfe) + 1;
        *DAT_08011cc4 = 0;
      }
    }
  }
  puVar1 = DAT_08011ccc;
  if ((*(byte *)(DAT_08011cbc + 0xc) & 1) != 0) {
    if ((*DAT_08011cb8 == '\x01') && (99 < *(uint *)(DAT_08011cc8 + 4))) {
      *(byte *)(DAT_08011cbc + 0xc) = *(byte *)(DAT_08011cbc + 0xc) & 0xfe;
      *DAT_08011ccc = 0;
    }
    else if (DAT_08011cc0[1] < *(ushort *)(DAT_08011cbc + 8)) {
      *DAT_08011ccc = 0;
    }
    else {
      *DAT_08011ccc = *DAT_08011ccc + 1;
      if (DAT_08011cc0[3] <= *puVar1) {
        *(byte *)(DAT_08011cbc + 0xc) = *(byte *)(DAT_08011cbc + 0xc) & 0xfe;
        *DAT_08011ccc = 0;
      }
    }
  }
  return;
}


/* 0x08011CD0 | fichier +0x0FCD0 | 194 octets | FUN_08011cd0 */

void FUN_08011cd0(void)

{
  ushort *puVar1;
  
  puVar1 = DAT_08011da0;
  if (((*DAT_08011d94 == '\x01') || (*DAT_08011d94 == '\x02')) &&
     (-1 < (int)((uint)*(byte *)(DAT_08011d98 + 0xc) << 0x1c))) {
    if (*(ushort *)(DAT_08011d9c + 0xe) < *(ushort *)(DAT_08011d98 + 6)) {
      *DAT_08011da0 = 0;
    }
    else {
      *DAT_08011da0 = *DAT_08011da0 + 1;
      if (*(ushort *)(DAT_08011d9c + 0x12) <= *puVar1) {
        *(byte *)(DAT_08011d98 + 0xc) = (*(byte *)(DAT_08011d98 + 0xc) & 0xf7) + 8;
        *DAT_08011da0 = 0;
        *DAT_08011da4 = 0;
      }
    }
  }
  puVar1 = DAT_08011da4;
  if ((int)((uint)*(byte *)(DAT_08011d98 + 0xc) << 0x1c) < 0) {
    if ((*DAT_08011d94 == '\0') && (99 < *(uint *)(DAT_08011da8 + 4))) {
      *(byte *)(DAT_08011d98 + 0xc) = *(byte *)(DAT_08011d98 + 0xc) & 0xf7;
      *DAT_08011da4 = 0;
    }
    else if (*(ushort *)(DAT_08011d98 + 6) < *(ushort *)(DAT_08011d9c + 0x10)) {
      *DAT_08011da4 = 0;
    }
    else {
      *DAT_08011da4 = *DAT_08011da4 + 1;
      if (*(ushort *)(DAT_08011d9c + 0x14) <= *puVar1) {
        *(byte *)(DAT_08011d98 + 0xc) = *(byte *)(DAT_08011d98 + 0xc) & 0xf7;
        *DAT_08011da4 = 0;
      }
    }
  }
  return;
}


/* 0x08011DAC | fichier +0x0FDAC | 174 octets | FUN_08011dac */

void FUN_08011dac(void)

{
  ushort *puVar1;
  
  puVar1 = DAT_08011e68;
  if ((*DAT_08011e5c == '\0') && ((*(byte *)(DAT_08011e60 + 6) & 1) == 0)) {
    if (*(char *)(DAT_08011e60 + 2) < *DAT_08011e64) {
      *DAT_08011e68 = 0;
    }
    else {
      *DAT_08011e68 = *DAT_08011e68 + 1;
      if (*(ushort *)(DAT_08011e64 + 1) <= *puVar1) {
        *DAT_08011e6c = 0x8000;
        *(byte *)(DAT_08011e60 + 6) = (*(byte *)(DAT_08011e60 + 6) & 0xfe) + 1;
        *DAT_08011e68 = 0;
      }
    }
  }
  puVar1 = DAT_08011e70;
  if ((*(byte *)(DAT_08011e60 + 6) & 1) != 0) {
    if (DAT_08011e64[3] < *(char *)(DAT_08011e60 + 2)) {
      *DAT_08011e70 = 0;
    }
    else {
      *DAT_08011e70 = *DAT_08011e70 + 1;
      if (*(ushort *)(DAT_08011e64 + 4) <= *puVar1) {
        DAT_08011e6c[4] = 0x8000;
        *(byte *)(DAT_08011e60 + 6) = *(byte *)(DAT_08011e60 + 6) & 0xfe;
        *DAT_08011e70 = 0;
      }
    }
  }
  return;
}


/* 0x08011E74 | fichier +0x0FE74 | 174 octets | FUN_08011e74 */

void FUN_08011e74(void)

{
  ushort *puVar1;
  
  puVar1 = DAT_08011f30;
  if ((*DAT_08011f24 == '\0') && (-1 < (int)((uint)*(byte *)(DAT_08011f28 + 6) << 0x1e))) {
    if (*(char *)(DAT_08011f2c + 6) < *(char *)(DAT_08011f28 + 1)) {
      *DAT_08011f30 = 0;
    }
    else {
      *DAT_08011f30 = *DAT_08011f30 + 1;
      if (*(ushort *)(DAT_08011f2c + 7) <= *puVar1) {
        *DAT_08011f34 = 0x8000;
        *(byte *)(DAT_08011f28 + 6) = (*(byte *)(DAT_08011f28 + 6) & 0xfd) + 2;
        *DAT_08011f30 = 0;
      }
    }
  }
  puVar1 = DAT_08011f38;
  if ((int)((uint)*(byte *)(DAT_08011f28 + 6) << 0x1e) < 0) {
    if (*(char *)(DAT_08011f28 + 1) < *(char *)(DAT_08011f2c + 9)) {
      *DAT_08011f38 = 0;
    }
    else {
      *DAT_08011f38 = *DAT_08011f38 + 1;
      if (*(ushort *)(DAT_08011f2c + 10) <= *puVar1) {
        DAT_08011f34[4] = 0x8000;
        *(byte *)(DAT_08011f28 + 6) = *(byte *)(DAT_08011f28 + 6) & 0xfd;
        *DAT_08011f38 = 0;
      }
    }
  }
  return;
}


/* 0x08011F3C | fichier +0x0FF3C | 1072 octets | FUN_08011f3c */

void FUN_08011f3c(void)

{
  int iVar1;
  ushort *puVar2;
  ushort *puVar3;
  
  puVar2 = DAT_08012344;
  if (*DAT_08012338 == '\x01') {
    if (-1 < (int)((uint)*(byte *)(DAT_0801233c + 8) << 0x1c)) {
      if (*(uint *)(DAT_0801233c + 4) < *(uint *)(DAT_08012340 + 8)) {
        *DAT_08012344 = 0;
      }
      else {
        *DAT_08012344 = *DAT_08012344 + 1;
        if (*(ushort *)(DAT_08012340 + 0xc) <= *puVar2) {
          *(byte *)(DAT_0801233c + 8) = (*(byte *)(DAT_0801233c + 8) & 0xf7) + 8;
          *DAT_08012344 = 0;
        }
      }
    }
    puVar2 = DAT_08012348;
    if (-1 < (int)((uint)*(byte *)(DAT_0801233c + 8) << 0x1b)) {
      if (*(uint *)(DAT_0801233c + 4) < *(uint *)(DAT_08012340 + 0x10)) {
        *DAT_08012348 = 0;
      }
      else {
        *DAT_08012348 = *DAT_08012348 + 1;
        if (*(ushort *)(DAT_08012340 + 0x14) <= *puVar2) {
          *(byte *)(DAT_0801233c + 8) = (*(byte *)(DAT_0801233c + 8) & 0xef) + 0x10;
          *DAT_08012348 = 0;
        }
      }
    }
  }
  else {
    *DAT_08012344 = 0;
    *DAT_08012348 = 0;
  }
  puVar3 = DAT_08012374;
  puVar2 = DAT_0801234c;
  if (((((int)((uint)*(byte *)(DAT_0801233c + 8) << 0x1c) < 0) ||
       ((int)((uint)*(byte *)(DAT_0801233c + 8) << 0x1b) < 0)) ||
      ((int)((uint)*(byte *)(DAT_0801233c + 8) << 0x1a) < 0)) ||
     ((int)((uint)*(byte *)(DAT_0801233c + 8) << 0x19) < 0)) {
    if (((((int)((uint)*(byte *)(DAT_0801233c + 8) << 0x1c) < 0) &&
         (*DAT_0801234c = *DAT_0801234c + 1, *DAT_08012338 != '\x01')) &&
        (*(ushort *)(DAT_08012340 + 0xe) <= *puVar2)) &&
       (((*DAT_08012350 < 3 || ((*(byte *)(DAT_08012354 + 0xc) & 1) != 0)) ||
        (((int)((uint)*(byte *)(DAT_08012354 + 0xc) << 0x1e) < 0 ||
         ((*(byte *)(DAT_08012354 + 0x17) & 1) != 0)))))) {
      *(byte *)(DAT_0801233c + 8) = *(byte *)(DAT_0801233c + 8) & 0xf7;
      *DAT_08012350 = *DAT_08012350 + 1;
      *DAT_0801234c = 0;
    }
    puVar2 = DAT_08012358;
    if (((((int)((uint)*(byte *)(DAT_0801233c + 8) << 0x1b) < 0) &&
         (*DAT_08012358 = *DAT_08012358 + 1, *DAT_08012338 != '\x01')) &&
        (*(ushort *)(DAT_08012340 + 0x16) <= *puVar2)) &&
       (((*DAT_08012350 < 3 || ((*(byte *)(DAT_08012354 + 0xc) & 1) != 0)) ||
        (((int)((uint)*(byte *)(DAT_08012354 + 0xc) << 0x1e) < 0 ||
         ((*(byte *)(DAT_08012354 + 0x17) & 1) != 0)))))) {
      *(byte *)(DAT_0801233c + 8) = *(byte *)(DAT_0801233c + 8) & 0xef;
      *DAT_08012350 = *DAT_08012350 + 1;
      *DAT_08012358 = 0;
    }
    puVar2 = DAT_0801235c;
    if (((((int)((uint)*(byte *)(DAT_0801233c + 8) << 0x1a) < 0) &&
         (*DAT_0801235c = *DAT_0801235c + 1, *DAT_08012338 != '\x01')) &&
        (*(ushort *)(DAT_08012340 + 0x1e) <= *puVar2)) &&
       ((((*DAT_08012350 < 3 || ((*(byte *)(DAT_08012354 + 0xc) & 1) != 0)) ||
         ((int)((uint)*(byte *)(DAT_08012354 + 0xc) << 0x1e) < 0)) ||
        ((*(byte *)(DAT_08012354 + 0x17) & 1) != 0)))) {
      *(byte *)(DAT_0801233c + 8) = *(byte *)(DAT_0801233c + 8) & 0xdf;
      *DAT_08012350 = *DAT_08012350 + 1;
      *DAT_0801235c = 0;
    }
    if ((int)((uint)*(byte *)(DAT_0801233c + 8) << 0x19) < 0) {
      *DAT_08012360 = *DAT_08012360 + 1;
      puVar2 = DAT_08012368;
      if ((*DAT_08012364 == '\0') && (*DAT_08012350 < 3)) {
        *DAT_08012368 = *DAT_08012368 + 1;
        if (99 < *puVar2) {
          *puVar2 = 0;
          *DAT_08012350 = *DAT_08012350 + 1;
          *(byte *)(DAT_0801233c + 8) = *(byte *)(DAT_0801233c + 8) & 0xbf;
        }
      }
      else {
        *DAT_08012368 = 0;
      }
      if (((*DAT_08012338 != '\x01') && (*(ushort *)(DAT_08012340 + 0x24) <= *DAT_08012360)) &&
         ((*DAT_08012350 < 3 ||
          ((((*(byte *)(DAT_08012354 + 0xc) & 1) != 0 ||
            ((int)((uint)*(byte *)(DAT_08012354 + 0xc) << 0x1e) < 0)) ||
           ((*(byte *)(DAT_08012354 + 0x17) & 1) != 0)))))) {
        *(byte *)(DAT_0801233c + 8) = *(byte *)(DAT_0801233c + 8) & 0xbf;
        *DAT_08012350 = *DAT_08012350 + 1;
        *DAT_08012360 = 0;
      }
    }
    puVar2 = DAT_0801236c;
    if ((*DAT_08012350 < 3) || (*DAT_08012364 != '\0')) {
      *DAT_0801236c = 0;
    }
    else {
      *DAT_0801236c = *DAT_0801236c + 1;
      iVar1 = DAT_0801233c;
      if (100 < *puVar2) {
        *(byte *)(DAT_0801233c + 8) = *(byte *)(DAT_0801233c + 8) & 0xfb;
        *(byte *)(iVar1 + 8) = *(byte *)(iVar1 + 8) & 0xf7;
        *(byte *)(iVar1 + 8) = *(byte *)(iVar1 + 8) & 0xef;
        *DAT_08012350 = 0;
        *DAT_0801236c = 0;
        if ((int)((uint)*(byte *)(DAT_0801233c + 8) << 0x1a) < 0) {
          *(byte *)(DAT_0801233c + 8) = *(byte *)(DAT_0801233c + 8) & 0xdf;
        }
        if ((int)((uint)*(byte *)(DAT_0801233c + 8) << 0x19) < 0) {
          *(byte *)(DAT_0801233c + 8) = *(byte *)(DAT_0801233c + 8) & 0xbf;
        }
      }
    }
    puVar2 = DAT_08012370;
    if (((*DAT_08012338 == '\0') && (2 < *DAT_08012350)) &&
       (*DAT_08012370 = *DAT_08012370 + 1, iVar1 = DAT_0801233c, 100 < *puVar2)) {
      *(byte *)(DAT_0801233c + 8) = *(byte *)(DAT_0801233c + 8) & 0xfb;
      *(byte *)(iVar1 + 8) = *(byte *)(iVar1 + 8) & 0xf7;
      *(byte *)(iVar1 + 8) = *(byte *)(iVar1 + 8) & 0xef;
      *DAT_08012350 = 0;
      *DAT_0801236c = 0;
      if ((int)((uint)*(byte *)(DAT_0801233c + 8) << 0x1a) < 0) {
        *(byte *)(DAT_0801233c + 8) = *(byte *)(DAT_0801233c + 8) & 0xdf;
      }
      if ((int)((uint)*(byte *)(DAT_0801233c + 8) << 0x19) < 0) {
        *(byte *)(DAT_0801233c + 8) = *(byte *)(DAT_0801233c + 8) & 0xbf;
      }
    }
    *DAT_08012374 = 0;
  }
  else {
    *DAT_08012374 = *DAT_08012374 + 1;
    if (699 < *puVar3) {
      *DAT_08012350 = 0;
      *DAT_08012374 = 0;
    }
    *DAT_0801234c = 0;
    *DAT_08012358 = 0;
    *DAT_0801235c = 0;
    *DAT_08012360 = 0;
  }
  if (*DAT_08012378 == '\x01') {
    *DAT_08012350 = 0;
    iVar1 = DAT_080123b0;
    *(byte *)(DAT_080123b0 + 8) = *(byte *)(DAT_0801233c + 8) & 0xf7;
    *(byte *)(iVar1 + 8) = *(byte *)(iVar1 + 8) & 0xef;
    *(byte *)(iVar1 + 8) = *(byte *)(iVar1 + 8) & 0xdf;
    *(byte *)(iVar1 + 8) = *(byte *)(iVar1 + 8) & 0xbf;
    *(byte *)(iVar1 + 8) = *(byte *)(iVar1 + 8) & 0xfb;
    *DAT_080123b4 = 0;
  }
  return;
}
