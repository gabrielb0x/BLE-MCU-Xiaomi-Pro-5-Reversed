/* DEPRD5C, extrait classé par adresse Thumb.
 * Adresses de 0x08004000 à 0x08005FFF.
 * Les déclarations, types et avertissements du décompilateur restent visibles.
 * Voir README.md pour la cartographie et les liens vers le pseudo-C annoté.
 */

/* 0x080040D8 | fichier +0x020D8 | 84 octets | FUN_080040d8 */

void FUN_080040d8(void)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  bool bVar4;
  undefined4 local_8;
  
  pbVar2 = DAT_08004130;
  if ((int)((uint)*DAT_0800412c << 0x1c) < 0) {
    bVar1 = *DAT_08004130;
    *DAT_08004130 = bVar1 + 1;
    if (4 < (byte)(bVar1 + 1)) {
      *pbVar2 = 0;
      FUN_0800cf94(DAT_08004134);
      local_8 = 500;
      do {
        bVar4 = local_8 != 0;
        local_8 = local_8 + -1;
      } while (bVar4);
      iVar3 = FUN_08004a5c();
      if (iVar3 != 0) {
        *DAT_0800412c = *DAT_0800412c & 0xf7;
      }
    }
  }
  else {
    *DAT_08004130 = 0;
  }
  return;
}


/* 0x0800414C | fichier +0x0214C | 60 octets | FUN_0800414c */

undefined4
FUN_0800414c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_0800af7c(DAT_08004188,param_2,param_3,param_4,param_5);
  if (iVar1 == 0) {
    iVar1 = FUN_0800af7c(DAT_08004188,param_2,param_3,param_4,param_5);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}


/* 0x0800418C | fichier +0x0218C | 76 octets | FUN_0800418c */

undefined2 FUN_0800418c(void)

{
  uint uVar1;
  undefined4 in_r3;
  undefined4 local_10;
  
  local_10 = in_r3;
  uVar1 = FUN_08003c7a(8,0x83,&local_10,2);
  if ((uVar1 & 1) == 0) {
    local_10._0_2_ = 0;
  }
  else if (((char)local_10 == -1) || (local_10._1_1_ == -1)) {
    local_10._0_2_ = *DAT_080041d8;
  }
  else {
    *DAT_080041d8 = (undefined2)local_10;
  }
  return (undefined2)local_10;
}


/* 0x080041DC | fichier +0x021DC | 16 octets | FUN_080041dc */

void FUN_080041dc(void)

{
  FUN_08003c60(8,0x12,DAT_080041ec,2);
  return;
}


/* 0x080042F4 | fichier +0x022F4 | 16 octets | FUN_080042f4 */

void FUN_080042f4(void)

{
  FUN_08003c60(8,0x3a,DAT_08004304,2);
  return;
}


/* 0x0800436C | fichier +0x0236C | 74 octets | FUN_0800436c */

void FUN_0800436c(void)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  
  iVar3 = FUN_080041dc();
  if (iVar3 == 0) {
    *DAT_080043bc = 0;
    pbVar2 = DAT_080043b8;
    bVar1 = *DAT_080043b8;
    *DAT_080043b8 = bVar1 + 1;
    if (3 < (byte)(bVar1 + 1)) {
      *pbVar2 = 0;
      *DAT_080043c0 = 0;
    }
  }
  else {
    *DAT_080043b8 = 0;
    pbVar2 = DAT_080043bc;
    bVar1 = *DAT_080043bc;
    *DAT_080043bc = bVar1 + 1;
    if (3 < (byte)(bVar1 + 1)) {
      *pbVar2 = 0;
      *DAT_080043c0 = 1;
    }
  }
  return;
}


/* 0x080043C4 | fichier +0x023C4 | 866 octets | FUN_080043c4 */

void FUN_080043c4(void)

{
  uint *puVar1;
  undefined4 local_c;
  uint local_8;
  
  puVar1 = DAT_0800472c;
  local_8 = 0;
  local_c = (uint)(*(char *)(DAT_08004728 + 3) < '\0');
  if ((int)((uint)*(byte *)(DAT_08004728 + 3) << 0x1a) < 0) {
    local_c = local_c | 2;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 3) << 0x19) < 0) {
    local_c = local_c | 4;
  }
  if (*(char *)(DAT_08004728 + 7) < '\0') {
    local_c._0_2_ = CONCAT11(0x20,(undefined1)local_c);
    local_c = (uint)(ushort)local_c;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 3) << 0x1b) < 0) {
    local_c = local_c | 8;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 3) << 0x1c) < 0) {
    local_c = local_c | 0x10;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 3) << 0x1d) < 0) {
    local_c = local_c | 0x20;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 5) << 0x1a) < 0) {
    local_c = local_c | 0x100;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 5) << 0x1e) < 0) {
    local_c = local_c | 0x800;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 5) << 0x1b) < 0) {
    local_c = local_c | 0x200;
  }
  if ((*(byte *)(DAT_08004728 + 5) & 1) != 0) {
    local_c = local_c | 0x1000;
  }
  if (*(char *)(DAT_08004728 + 5) < '\0') {
    local_c = local_c | 0x40;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 5) << 0x19) < 0) {
    local_c = local_c | 0x80;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 5) << 0x1d) < 0) {
    local_c = local_c | 0x400;
  }
  if (*(char *)(DAT_08004728 + 0x11) < '\0') {
    local_8 = 0x200;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 0x11) << 0x1c) < 0) {
    local_8 = local_8 | 0x800;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 0x11) << 0x1d) < 0) {
    local_8 = local_8 | 0x1000;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 0x11) << 0x1b) < 0) {
    local_8 = local_8 | 0x400;
  }
  if (*(char *)(DAT_08004728 + 9) < '\0') {
    local_c._0_3_ = CONCAT12(8,(ushort)local_c);
    local_c = (uint)(uint3)local_c;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 9) << 0x19) < 0) {
    local_c = local_c | 0x100000;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 9) << 0x1b) < 0) {
    local_c = local_c | 0x200000;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 9) << 0x1c) < 0) {
    local_c = local_c | 0x400000;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 9) << 0x1d) < 0) {
    local_c = local_c | 0x800000;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 9) << 0x1e) < 0) {
    local_c = CONCAT13(1,(uint3)local_c);
  }
  if ((*(byte *)(DAT_08004728 + 9) & 1) != 0) {
    local_c = local_c | 0x2000000;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 0xb) << 0x1c) < 0) {
    local_c = local_c | 0x8000000;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 0xb) << 0x1b) < 0) {
    local_c = local_c | 0x10000000;
  }
  if ((*(byte *)(DAT_08004728 + 0xb) & 1) != 0) {
    local_c = local_c | 0x80000000;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 0xb) << 0x1e) < 0) {
    local_c = local_c | 0x40000000;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 0xb) << 0x1d) < 0) {
    local_c = local_c | 0x20000000;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 0xd) << 0x1a) < 0) {
    local_8 = CONCAT31(local_8._1_3_,4);
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 0xd) << 0x1c) < 0) {
    local_8 = local_8 | 0x10;
  }
  if ((int)((uint)*(byte *)(DAT_08004728 + 0xd) << 0x19) < 0) {
    local_8 = local_8 | 2;
  }
  *DAT_0800472c = local_c;
  puVar1[1] = local_8;
  return;
}


/* 0x08004730 | fichier +0x02730 | 60 octets | FUN_08004730 */

undefined4
FUN_08004730(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_0800b048(DAT_0800476c,param_2,param_3,param_4,param_5);
  if (iVar1 == 0) {
    iVar1 = FUN_0800b048(DAT_0800476c,param_2,param_3,param_4,param_5);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}


/* 0x08004770 | fichier +0x02770 | 152 octets | FUN_08004770 */

undefined8
FUN_08004770(undefined4 param_1,undefined4 param_2,undefined2 param_3,undefined4 param_4,
            char param_5)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  bool bVar4;
  int local_28;
  undefined4 local_24;
  undefined4 local_20;
  
  local_24 = 0;
  local_20 = CONCAT13((char)((uint)param_4 >> 8),CONCAT12((char)param_4,param_3));
  local_28 = 4;
  iVar2 = FUN_0800b0a0(DAT_08004808,param_2,0x3e,&local_20);
  if (iVar2 == 0) {
    uVar3 = 0;
  }
  else {
    local_28 = 1000;
    do {
      bVar4 = local_28 != 0;
      local_28 = local_28 + -1;
    } while (bVar4);
    uVar1 = FUN_080068d8(&local_20,param_5 + '\x02');
    local_24._0_2_ = CONCAT11(param_5 + '\x04',uVar1);
    local_28 = 2;
    iVar2 = FUN_0800b0a0(DAT_08004808,param_2,0x60,&local_24);
    if (iVar2 == 0) {
      uVar3 = 0;
    }
    else {
      local_28 = 1000;
      do {
        bVar4 = local_28 != 0;
        local_28 = local_28 + -1;
      } while (bVar4);
      uVar3 = 1;
      local_28 = 0xffffffff;
    }
  }
  return CONCAT44(local_28,uVar3);
}


/* 0x0800480C | fichier +0x0280C | 452 octets | FUN_0800480c */

undefined4 FUN_0800480c(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  char cVar1;
  undefined1 uVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  bool bVar6;
  undefined4 local_34;
  char local_30;
  undefined1 local_2f;
  undefined1 auStack_2e [18];
  
  FUN_080031d6(&local_30,0x14);
  local_34 = 0;
  cVar1 = (char)param_3;
  local_2f = (undefined1)((uint)param_3 >> 8);
  for (uVar5 = 0; uVar5 < 0xf; uVar5 = uVar5 + 1 & 0xff) {
    auStack_2e[uVar5] = *(undefined1 *)(param_4 + uVar5);
  }
  local_30 = cVar1;
  iVar3 = FUN_0800b048(DAT_080049d0,param_2,0x3e,&local_30,0x11);
  if (iVar3 == 0) {
    uVar4 = 0;
  }
  else {
    iVar3 = 30000;
    do {
      bVar6 = iVar3 != 0;
      iVar3 = iVar3 + -1;
    } while (bVar6);
    uVar2 = FUN_080068d8(&local_30,0x11);
    local_34._0_2_ = CONCAT11(0x13,uVar2);
    iVar3 = FUN_0800b048(DAT_080049d0,param_2,0x60,&local_34,2);
    if (iVar3 == 0) {
      uVar4 = 0;
    }
    else {
      iVar3 = 10000;
      do {
        bVar6 = iVar3 != 0;
        iVar3 = iVar3 + -1;
      } while (bVar6);
      local_30 = cVar1 + '\x0f';
      local_2f = (undefined1)((uint)(param_3 + 0xf) >> 8);
      for (uVar5 = 0; uVar5 < 0xf; uVar5 = uVar5 + 1 & 0xff) {
        auStack_2e[uVar5] = *(undefined1 *)(param_4 + uVar5 + 0xf);
      }
      iVar3 = FUN_0800b048(DAT_080049d0,param_2,0x3e,&local_30,0x11);
      if (iVar3 == 0) {
        uVar4 = 0;
      }
      else {
        iVar3 = 30000;
        do {
          bVar6 = iVar3 != 0;
          iVar3 = iVar3 + -1;
        } while (bVar6);
        uVar2 = FUN_080068d8(&local_30,0x11);
        local_34._0_2_ = CONCAT11(0x13,uVar2);
        iVar3 = FUN_0800b048(DAT_080049d0,param_2,0x60,&local_34,2);
        if (iVar3 == 0) {
          uVar4 = 0;
        }
        else {
          iVar3 = 10000;
          do {
            bVar6 = iVar3 != 0;
            iVar3 = iVar3 + -1;
          } while (bVar6);
          local_30 = cVar1 + '\x1e';
          local_2f = (undefined1)((uint)(param_3 + 0x1e) >> 8);
          for (uVar5 = 0; uVar5 < 2; uVar5 = uVar5 + 1 & 0xff) {
            auStack_2e[uVar5] = *(undefined1 *)(param_4 + uVar5 + 0x1e);
          }
          iVar3 = FUN_0800b048(DAT_080049d0,param_2,0x3e,&local_30,4);
          if (iVar3 == 0) {
            uVar4 = 0;
          }
          else {
            iVar3 = 10000;
            do {
              bVar6 = iVar3 != 0;
              iVar3 = iVar3 + -1;
            } while (bVar6);
            uVar2 = FUN_080068d8(&local_30,4);
            local_34._0_2_ = CONCAT11(6,uVar2);
            iVar3 = FUN_0800b048(DAT_080049d0,param_2,0x60,&local_34,2);
            if (iVar3 == 0) {
              uVar4 = 0;
            }
            else {
              iVar3 = 10000;
              do {
                bVar6 = iVar3 != 0;
                iVar3 = iVar3 + -1;
              } while (bVar6);
              uVar4 = 1;
            }
          }
        }
      }
    }
  }
  return uVar4;
}


/* 0x080049D4 | fichier +0x029D4 | 14 octets | FUN_080049d4 */

bool FUN_080049d4(void)

{
  return *DAT_080049e4 != 0;
}


/* 0x080049E8 | fichier +0x029E8 | 104 octets | FUN_080049e8 */

void FUN_080049e8(void)

{
  int iVar1;
  
  if (*(int *)(DAT_08004a50 + *DAT_08004a54 * 4) == 0) {
    *DAT_08004a54 = 0;
    FUN_080043c4();
    FUN_08003e94();
  }
  if (*(int *)(DAT_08004a50 + *DAT_08004a54 * 4) != 0) {
    iVar1 = (**(code **)(DAT_08004a50 + *DAT_08004a54 * 4))();
    if (iVar1 == 0) {
      *DAT_08004a58 = 1 << (sbyte)*DAT_08004a54 | *DAT_08004a58;
    }
    else {
      *DAT_08004a58 = *DAT_08004a58 & ~(1 << (sbyte)*DAT_08004a54);
    }
  }
  *DAT_08004a54 = *DAT_08004a54 + 1;
  return;
}


/* 0x08004A5C | fichier +0x02A5C | 16 octets | FUN_08004a5c */

uint FUN_08004a5c(void)

{
  uint uVar1;
  
  uVar1 = FUN_08003bdc(0x9a);
  return uVar1 & 1;
}


/* 0x08004A6C | fichier +0x02A6C | 28 octets | FUN_08004a6c */

void FUN_08004a6c(void)

{
  FUN_0801502c(*(undefined4 *)(DAT_08004a88 + 8));
  FUN_08006e50(*(undefined4 *)(DAT_08004a8c + 0x10));
  FUN_08006e50(*(undefined4 *)(DAT_08004a90 + 0x10));
  return;
}


/* 0x08004A94 | fichier +0x02A94 | 132 octets | FUN_08004a94 */

void FUN_08004a94(void)

{
  FUN_0800e624(1);
  FUN_0800a588(1,7);
  FUN_0800532c(DAT_08004b18,2);
  FUN_0800507c();
  FUN_08005278(*DAT_08004b20,DAT_08004b20[1],DAT_08004b20[2],DAT_08004b20[3],DAT_08004b20[4],
               DAT_08004b20[5],DAT_08004b20[6]);
  FUN_08005220(*DAT_08004b28,DAT_08004b28[1],DAT_08004b28[2],DAT_08004b28[3],DAT_08004b28[4],
               DAT_08004b28[5],DAT_08004b28[6],DAT_08004b24,0x96);
  FUN_080150e0(DAT_08004b20[2],0xc0,1);
  FUN_08014fe0(DAT_08004b20[2],0x424,1);
  FUN_08006f38(DAT_08004b28[4],1);
  FUN_080150c8(DAT_08004b20[2],1);
  return;
}


/* 0x08004B2C | fichier +0x02B2C | 124 octets | FUN_08004b2c */

void FUN_08004b2c(void)

{
  FUN_0800e624(1);
  FUN_0800532c(DAT_08004ba8,2);
  FUN_0800507c();
  FUN_08005278(*DAT_08004bb0,DAT_08004bb0[1],DAT_08004bb0[2],DAT_08004bb0[3],DAT_08004bb0[4],
               DAT_08004bb0[5],DAT_08004bb0[6]);
  FUN_08005220(*DAT_08004bb8,DAT_08004bb8[1],DAT_08004bb8[2],DAT_08004bb8[3],DAT_08004bb8[4],
               DAT_08004bb8[5],DAT_08004bb8[6],DAT_08004bb4,0x96);
  FUN_080150e0(DAT_08004bb0[2],0xc0,1);
  FUN_08014fe0(DAT_08004bb0[2],0x424,1);
  FUN_08006f38(DAT_08004bb8[4],1);
  FUN_080150c8(DAT_08004bb0[2],1);
  return;
}


/* 0x08004BBC | fichier +0x02BBC | 328 octets | FUN_08004bbc */

void FUN_08004bbc(int param_1,int param_2,undefined4 *param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  if (param_1 == DAT_08004d04) {
    uVar2 = 0;
  }
  else if (param_1 == DAT_08004d08) {
    uVar2 = 1;
  }
  else if (param_1 == DAT_08004d0c) {
    uVar2 = 2;
  }
  else {
    if (param_1 != DAT_08004d10) {
      return;
    }
    uVar2 = 3;
  }
  if (param_2 == 0x100) {
    uVar1 = 8;
    *param_3 = 0x100;
    goto code_r0x08004cf8;
  }
  if (param_2 < 0x101) {
    if (param_2 == 0x10) {
      uVar1 = 4;
      *param_3 = 0x10;
      goto code_r0x08004cf8;
    }
    if (param_2 < 0x11) {
      if (param_2 == 1) {
        uVar1 = 0;
        *param_3 = 1;
        goto code_r0x08004cf8;
      }
      if (param_2 == 2) {
        uVar1 = 1;
        *param_3 = 2;
        goto code_r0x08004cf8;
      }
      if (param_2 == 4) {
        uVar1 = 2;
        *param_3 = 4;
        goto code_r0x08004cf8;
      }
      if (param_2 == 8) {
        uVar1 = 3;
        *param_3 = 8;
        goto code_r0x08004cf8;
      }
    }
    else {
      if (param_2 == 0x20) {
        uVar1 = 5;
        *param_3 = 0x20;
        goto code_r0x08004cf8;
      }
      if (param_2 == 0x40) {
        uVar1 = 6;
        *param_3 = 0x40;
        goto code_r0x08004cf8;
      }
      if (param_2 == 0x80) {
        uVar1 = 7;
        *param_3 = 0x80;
        goto code_r0x08004cf8;
      }
    }
  }
  else {
    if (param_2 == 0x1000) {
      uVar1 = 0xc;
      *param_3 = 0x1000;
      goto code_r0x08004cf8;
    }
    if (param_2 < 0x1001) {
      if (param_2 == 0x200) {
        uVar1 = 9;
        *param_3 = 0x200;
        goto code_r0x08004cf8;
      }
      if (param_2 == 0x400) {
        uVar1 = 10;
        *param_3 = 0x400;
        goto code_r0x08004cf8;
      }
      if (param_2 == 0x800) {
        uVar1 = 0xb;
        *param_3 = 0x800;
        goto code_r0x08004cf8;
      }
    }
    else {
      if (param_2 == 0x2000) {
        uVar1 = 0xd;
        *param_3 = 0x2000;
        goto code_r0x08004cf8;
      }
      if (param_2 == 0x4000) {
        uVar1 = 0xe;
        *param_3 = 0x4000;
        goto code_r0x08004cf8;
      }
      if (param_2 == 0x8000) {
        uVar1 = 0xf;
        *param_3 = 0x8000;
        goto code_r0x08004cf8;
      }
    }
  }
  uVar1 = 0;
  *param_3 = 1;
code_r0x08004cf8:
  FUN_0800a588(uVar2,uVar1);
  return;
}


/* 0x08004D14 | fichier +0x02D14 | 8 octets | FUN_08004d14 */

void FUN_08004d14(void)

{
  FUN_0800b678();
  return;
}


/* 0x08004D1C | fichier +0x02D1C | 20 octets | FUN_08004d1c */

void FUN_08004d1c(void)

{
  if (*DAT_08004d30 == 0) {
    disableIRQinterrupts();
  }
  *DAT_08004d30 = *DAT_08004d30 + 1;
  return;
}


/* 0x08004D34 | fichier +0x02D34 | 36 octets | FUN_08004d34 */

void FUN_08004d34(void)

{
  if ((*DAT_08004d58 == 1) || (*DAT_08004d58 == 0)) {
    enableIRQinterrupts();
    *DAT_08004d58 = 0;
  }
  else {
    *DAT_08004d58 = *DAT_08004d58 + -1;
  }
  return;
}


/* 0x08004D5C | fichier +0x02D5C | 16 octets | FUN_08004d5c */

void FUN_08004d5c(void)

{
  FUN_08005588();
  FUN_0800532c(DAT_08004d6c,0x1a);
  return;
}


/* 0x08004D70 | fichier +0x02D70 | 130 octets | FUN_08004d70 */

void FUN_08004d70(void)

{
  int iVar1;
  bool bVar2;
  int local_18;
  undefined4 local_14;
  undefined2 local_10;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  undefined2 local_8;
  
  local_10 = 0;
  local_e = 0xbfff;
  local_c = 0x30;
  local_a = 0x400;
  local_8 = 0x4000;
  local_14 = DAT_08004df4;
  FUN_0800b7f4(DAT_08004df8);
  FUN_0800532c(DAT_08004dfc,1);
  FUN_0800532c(DAT_08004e00,1);
  local_18 = 1000;
  do {
    bVar2 = local_18 != 0;
    local_18 = local_18 + -1;
  } while (bVar2);
  FUN_08004e0c(DAT_08004df8,&local_14);
  *DAT_08004e04 = (*DAT_08004e04 & 0xf) + 0x10;
  iVar1 = FUN_0800b874(DAT_08004df8,0x20000);
  if (iVar1 != 0) {
    *DAT_08004e08 = *DAT_08004e08 + '\x01';
  }
  return;
}


/* 0x08004E0C | fichier +0x02E0C | 112 octets | FUN_08004e0c */

undefined4 FUN_08004e0c(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int local_20;
  int *local_1c;
  int local_18;
  undefined4 local_14;
  
  if ((param_1 == 0) || (param_2 == (int *)0x0)) {
    uVar1 = 1;
  }
  else {
    local_20 = param_1;
    local_1c = param_2;
    local_18 = param_3;
    local_14 = param_4;
    if (param_1 == DAT_08004e7c) {
      FUN_0800e664(0x200000);
    }
    else {
      if (param_1 != DAT_08004e80) {
        return 1;
      }
      FUN_0800e664(0x400000);
    }
    FUN_0800b7f4(param_1);
    local_1c = (int *)param_2[1];
    local_18 = param_2[2];
    local_14 = CONCAT22(local_14._2_2_,(short)param_2[3]);
    local_20 = *param_2;
    FUN_0800b8c8(param_1,&local_20);
    FUN_0800b82c(param_1,1);
    uVar1 = 0;
  }
  return uVar1;
}


/* 0x08004E84 | fichier +0x02E84 | 414 octets | FUN_08004e84 */

undefined4
FUN_08004e84(int param_1,undefined4 param_2,undefined4 param_3,undefined1 *param_4,uint param_5)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  iVar2 = FUN_0800b874(param_1,0x20000,param_3,param_4,param_4);
  if (iVar2 != 0) {
    *DAT_08005024 = *DAT_08005024 + '\x01';
  }
  iVar2 = 0x1000;
  if (param_1 == 0) {
    return 1;
  }
  FUN_0800b7ca(param_1,1);
  while (iVar3 = FUN_0800b874(param_1,0x20000), iVar3 != 0) {
    bVar1 = iVar2 == 0;
    iVar2 = iVar2 + -1;
    if (bVar1) {
      return 2;
    }
  }
  FUN_0800b844(param_1,1);
  iVar2 = 0x1000;
  while (iVar3 = FUN_0800b794(param_1,DAT_08005028), iVar3 == 0) {
    bVar1 = iVar2 == 0;
    iVar2 = iVar2 + -1;
    if (bVar1) {
      FUN_0800b85c(param_1,1);
      return 3;
    }
  }
  FUN_0800b9bc(param_1,param_2,0);
  iVar2 = 0x1000;
  do {
    iVar3 = FUN_0800b794(param_1,DAT_08005030);
    if (iVar3 != 0) {
      FUN_0800b9ce(param_1,param_3);
      iVar2 = 0x1000;
      do {
        iVar3 = FUN_0800b794(param_1,DAT_08005030 + -2);
        if (iVar3 != 0) {
          do {
            uVar4 = param_5 - 1;
            if ((int)param_5 < 1) {
              FUN_0800b85c(param_1,1);
              return 0;
            }
            FUN_0800b9ce(param_1,*param_4);
            param_4 = param_4 + 1;
            iVar2 = 0x1000;
            while (iVar3 = FUN_0800b794(param_1,DAT_08005030 + 2), param_5 = uVar4 & 0xff,
                  iVar3 == 0) {
              iVar3 = FUN_0800b874(param_1,DAT_0800502c);
              if (iVar3 == 1) {
                FUN_0800b85c(param_1,1);
                FUN_0800b7be(param_1,DAT_0800502c);
                return 1;
              }
              bVar1 = iVar2 == 0;
              iVar2 = iVar2 + -1;
              if (bVar1) {
                FUN_0800b85c(param_1,1);
                return 3;
              }
            }
          } while( true );
        }
        iVar3 = FUN_0800b874(param_1,DAT_0800502c);
        if (iVar3 == 1) {
          FUN_0800b85c(param_1,1);
          FUN_0800b7be(param_1,DAT_0800502c);
          return 1;
        }
        bVar1 = iVar2 != 0;
        iVar2 = iVar2 + -1;
      } while (bVar1);
      FUN_0800b85c(param_1,1);
      return 3;
    }
    iVar3 = FUN_0800b874(param_1,DAT_0800502c);
    if (iVar3 == 1) {
      FUN_0800b85c(param_1,1);
      FUN_0800b7be(param_1,DAT_0800502c);
      return 1;
    }
    bVar1 = iVar2 != 0;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  FUN_0800b85c(param_1,1);
  return 3;
}


/* 0x08005034 | fichier +0x03034 | 62 octets | FUN_08005034 */

void FUN_08005034(void)

{
  FUN_080050e0();
  FUN_08005600();
  FUN_0800eed0();
  FUN_08004d5c();
  FUN_0800cf94(DAT_08005074);
  FUN_08004a94();
  FUN_0800375c();
  FUN_0800378c();
  FUN_08009ed4();
  FUN_08012780();
  FUN_0800ba20(0xfff);
  *DAT_08005078 = 0xaaaa;
  return;
}


/* 0x0800507C | fichier +0x0307C | 42 octets | FUN_0800507c */

void FUN_0800507c(undefined4 param_1)

{
  undefined1 local_c;
  undefined1 local_b;
  undefined1 local_a;
  undefined1 local_9;
  undefined4 local_8;
  
  local_8._0_1_ = (undefined1)param_1;
  local_c = (undefined1)local_8;
  local_8._1_1_ = (undefined1)((uint)param_1 >> 8);
  local_b = local_8._1_1_;
  local_8._2_1_ = (undefined1)((uint)param_1 >> 0x10);
  local_a = local_8._2_1_;
  local_9 = 1;
  local_8 = param_1;
  FUN_0800e0b4(&local_c);
  return;
}


/* 0x080050A6 | fichier +0x030A6 | 58 octets | FUN_080050a6 */

void FUN_080050a6(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = param_3;
  local_c = param_4;
  FUN_0800e624(1);
  FUN_0800a588(1,0xb);
  FUN_08007970(0x800);
  local_10 = 0x800;
  local_c = CONCAT13((char)((uint)local_c >> 0x18),0x800);
  FUN_080079a4(&local_10);
  return;
}


/* 0x080050E0 | fichier +0x030E0 | 44 octets | FUN_080050e0 */

/* WARNING: Removing unreachable block (ram,0x080050e6) */
/* WARNING: Removing unreachable block (ram,0x080050ea) */

void FUN_080050e0(void)

{
  FUN_08012cdc();
  FUN_0800e664(0x10000000);
  FUN_0800e124(0x400);
  return;
}


/* 0x0800510C | fichier +0x0310C | 68 octets | FUN_0800510c */

void FUN_0800510c(void)

{
  int iVar1;
  
  FUN_0800e664(0x10000000);
  FUN_0800e6a4(1);
  FUN_0800e29c(1);
  FUN_0800e6fc(0);
  FUN_0800e6e4(1);
  do {
    iVar1 = FUN_0800e858(0x61);
  } while (iVar1 == 0);
  FUN_0800e5f0(0x200);
  FUN_0800e6fc(1);
  FUN_0800ee70();
  return;
}


/* 0x08005150 | fichier +0x03150 | 24 octets | FUN_08005150 */

void FUN_08005150(void)

{
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_c = 0x7f;
  local_8 = 0x136;
  local_10 = 0;
  FUN_0800ed0c(&local_10);
  return;
}


/* 0x08005168 | fichier +0x03168 | 96 octets | FUN_08005168 */

void FUN_08005168(void)

{
  ushort *puVar1;
  int iVar2;
  
  iVar2 = FUN_0800ec68(0x4000);
  if (iVar2 != 0) {
    FUN_0800e9dc(0x4000);
    FUN_08007970(0x100000);
    puVar1 = DAT_080051d0;
    if ((*DAT_080051c8 == '\x01') && (*DAT_080051cc == '\x01')) {
      *DAT_080051d0 = *DAT_080051d0 + (ushort)*DAT_080051d4;
      if (*puVar1 < 0x259) {
        *DAT_080051d8 = 1;
      }
      else {
        *DAT_080051d0 = 0;
        *DAT_080051d8 = 2;
      }
    }
    FUN_0800eb40(0);
  }
  return;
}


/* 0x080051DC | fichier +0x031DC | 66 octets | FUN_080051dc */

void FUN_080051dc(undefined4 param_1,undefined4 param_2,undefined *param_3)

{
  undefined *local_10;
  undefined4 local_c;
  
  local_c = 0x18140802;
  local_10 = param_3;
  FUN_0800ed80(0,&local_c);
  local_10 = &UNK_4001010d;
  FUN_0800ea3c(0,&local_10);
  return;
}


/* 0x08005220 | fichier +0x03220 | 84 octets | FUN_08005220 */

undefined4
FUN_08005220(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8,
            undefined4 param_9)

{
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  
  FUN_08006e50(param_5);
  local_44 = param_8;
  local_3c = param_9;
  local_38 = 0;
  local_34 = 0x80;
  local_30 = 0;
  local_2c = 0;
  local_20 = 0;
  local_48 = param_1;
  local_40 = param_2;
  local_28 = param_3;
  local_24 = param_4;
  FUN_08006f70(param_5,&local_48);
  FUN_08006fac(param_6,DAT_08005274,param_5,1);
  return 0;
}


/* 0x08005278 | fichier +0x03278 | 38 octets | FUN_08005278 */

undefined4
FUN_08005278(undefined4 param_1,code *param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  undefined4 local_28;
  code *pcStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  local_28 = param_1;
  pcStack_24 = param_2;
  uStack_20 = param_3;
  uStack_1c = param_4;
  (*param_2)(param_1,1);
  pcStack_24 = (code *)param_5;
  uStack_20 = param_6;
  uStack_1c = param_7;
  local_28 = param_4;
  FUN_08015148(param_3,&local_28);
  return 0;
}


/* 0x0800529E | fichier +0x0329E | 86 octets | FUN_0800529e */

void FUN_0800529e(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8,
                 undefined4 param_9)

{
  undefined1 uVar1;
  
  FUN_08005220(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8,param_9);
  uVar1 = (undefined1)((uint)param_9 >> 0x18);
  if ((char)param_7 == '\x01') {
    FUN_08006e3c(param_5,2,1);
    FUN_0800507c(CONCAT13(uVar1,(int3)((uint)param_7 >> 8)));
  }
  FUN_08006f38(param_5,1);
  return;
}


/* 0x080052F4 | fichier +0x032F4 | 54 octets | FUN_080052f4 */

void FUN_080052f4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = param_3;
  local_c = param_4;
  FUN_0800e624(1);
  FUN_0800a588(1,7);
  FUN_08007970(0x80);
  local_10 = 0x80;
  local_c = CONCAT13((char)((uint)local_c >> 0x18),0xc00);
  FUN_080079a4(&local_10);
  return;
}


/* 0x0800532C | fichier +0x0332C | 574 octets | FUN_0800532c */

void FUN_0800532c(int param_1,int param_2)

{
  uint uVar1;
  undefined4 local_30;
  undefined1 local_2c;
  undefined1 local_2b;
  undefined1 local_2a;
  undefined1 local_29;
  undefined4 local_28;
  undefined1 local_24;
  undefined1 local_23;
  undefined1 local_22;
  undefined2 local_20;
  undefined1 local_1d;
  undefined1 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  local_30 = 1;
  for (uVar1 = 0; (int)uVar1 < param_2; uVar1 = uVar1 + 1 & 0xff) {
    FUN_080183b4(*(undefined4 *)(param_1 + uVar1 * 0x14));
    FUN_0800a7b0(&local_20);
    local_20 = *(undefined2 *)(param_1 + uVar1 * 0x14 + 4);
    if (((((*(int *)(param_1 + uVar1 * 0x14 + 7) == DAT_0800556c) ||
          (*(int *)(param_1 + uVar1 * 0x14 + 7) == DAT_08005570)) ||
         (*(int *)(param_1 + uVar1 * 0x14 + 7) == DAT_08005574)) ||
        ((*(int *)(param_1 + uVar1 * 0x14 + 7) == DAT_08005578 ||
         (*(int *)(param_1 + uVar1 * 0x14 + 7) == DAT_0800557c)))) ||
       (*(int *)(param_1 + uVar1 * 0x14 + 7) == DAT_08005580)) {
      if ((*(int *)(param_1 + uVar1 * 0x14) == DAT_08005584) &&
         (*(short *)(param_1 + uVar1 * 0x14 + 4) == 0x800)) {
        local_1c = *(undefined1 *)(param_1 + uVar1 * 0x14 + 6);
      }
      else {
        local_1c = 0;
      }
      local_18 = 0;
      FUN_0800a5c8(*(undefined4 *)(param_1 + uVar1 * 0x14),&local_20);
      FUN_08004bbc(*(undefined4 *)(param_1 + uVar1 * 0x14),local_20,&local_30);
      if ((*(int *)(param_1 + uVar1 * 0x14 + 7) == DAT_0800556c) ||
         (*(int *)(param_1 + uVar1 * 0x14 + 7) == DAT_08005578)) {
        local_23 = 8;
      }
      else if ((*(int *)(param_1 + uVar1 * 0x14 + 7) == DAT_08005570) ||
              (*(int *)(param_1 + uVar1 * 0x14 + 7) == DAT_0800557c)) {
        local_23 = 0xc;
      }
      else {
        local_23 = 0x10;
      }
      local_28 = local_30;
      local_24 = 0;
      local_22 = 1;
      FUN_080079a4(&local_28);
      local_29 = 1;
      local_2c = *(undefined1 *)(param_1 + uVar1 * 0x14 + 0x11);
      local_2b = *(undefined1 *)(param_1 + uVar1 * 0x14 + 0x12);
      local_2a = *(undefined1 *)(param_1 + uVar1 * 0x14 + 0x13);
      FUN_0800e0b4(&local_2c);
    }
    else {
      local_1d = *(undefined1 *)(param_1 + uVar1 * 0x14 + 0x10);
      local_1c = *(undefined1 *)(param_1 + uVar1 * 0x14 + 6);
      local_18 = *(undefined4 *)(param_1 + uVar1 * 0x14 + 7);
      local_14 = *(undefined4 *)(param_1 + uVar1 * 0x14 + 0xc);
      FUN_0800a5c8(*(undefined4 *)(param_1 + uVar1 * 0x14),&local_20);
    }
    if ((*(int *)(param_1 + uVar1 * 0x14 + 7) == 1) ||
       (*(int *)(param_1 + uVar1 * 0x14 + 7) == 0x11)) {
      FUN_0800a7e2(*(undefined4 *)(param_1 + uVar1 * 0x14),local_20,
                   *(undefined1 *)(param_1 + uVar1 * 0x14 + 0xb));
    }
  }
  return;
}


/* 0x08005588 | fichier +0x03588 | 84 octets | FUN_08005588 */

undefined8 FUN_08005588(undefined4 param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 local_18;
  undefined1 local_16;
  undefined1 local_15;
  uint local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  local_18 = (undefined2)param_1;
  local_16 = (undefined1)((uint)param_1 >> 0x10);
  local_15 = (undefined1)((uint)param_1 >> 0x18);
  local_14 = param_2;
  local_10 = param_3;
  local_c = param_4;
  FUN_0800a7b0(&local_18);
  local_18 = 0xffff;
  local_14 = local_14 & 0xffffff00;
  local_10 = 3;
  local_15 = 1;
  local_c = 0xf;
  local_16 = 0;
  FUN_0800a5c8(DAT_080055dc,&local_18);
  FUN_0800a5c8(DAT_080055e0,&local_18);
  FUN_0800a5c8(DAT_080055e4,&local_18);
  local_18 = 0x9fff;
  FUN_0800a5c8(DAT_080055e8,&local_18);
  return CONCAT44(local_14,CONCAT13(local_15,CONCAT12(local_16,local_18)));
}


/* 0x080055EC | fichier +0x035EC | 18 octets | FUN_080055ec */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080055ec(void)

{
  _DAT_e000e010 = _DAT_e000e010 & 0xfffffffd;
  return;
}


/* 0x08005600 | fichier +0x03600 | 96 octets | FUN_08005600 */

/* WARNING: Removing unreachable block (ram,0x08005634) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08005600(void)

{
  undefined1 auStack_24 [4];
  uint local_20;
  
  FUN_08013c84(4);
  FUN_0800e708(auStack_24);
  if (local_20 / 1000 - 1 < 0x1000000) {
    _DAT_e000e014 = local_20 / 1000 - 1;
    *(undefined1 *)(DAT_08005664 + 0xb) = 0xf0;
    _DAT_e000e018 = 0;
    _DAT_e000e010 = 7;
  }
  return;
}


/* 0x08005668 | fichier +0x03668 | 122 octets | FUN_08005668 */

void FUN_08005668(void)

{
  uint uVar1;
  
  FUN_0800aafc();
  if ((((*(char *)(DAT_080056e4 + 0xc) < '\0') || ((*(byte *)(DAT_080056e8 + 2) & 1) != 0)) ||
      ((int)((uint)*(byte *)(DAT_080056e8 + 2) << 0x1e) < 0)) ||
     (((int)((uint)*(byte *)(DAT_080056ec + 6) << 0x19) < 0 ||
      ((int)((uint)*(byte *)(DAT_080056ec + 9) << 0x1c) < 0)))) {
    if (*(int *)(DAT_080056e4 + 0xd) != 0) {
      FUN_080175ac(8,0x9335,0,1);
      *DAT_080056f0 = '\x01';
    }
  }
  else if ((*DAT_080056f0 == '\x01') && (uVar1 = FUN_080175ac(8,0x9335,3,1), (uVar1 & 1) != 0)) {
    *DAT_080056f0 = '\0';
  }
  return;
}


/* 0x080056F4 | fichier +0x036F4 | 12 octets | FUN_080056f4 */

void FUN_080056f4(void)

{
  FUN_08012900();
  FUN_08005b00();
  return;
}


/* 0x08005700 | fichier +0x03700 | 54 octets | FUN_08005700 */

/* Appelle le traitement d'un message issu d'une famille de protocole.
 */


/* 0x080058EC | fichier +0x038EC | 84 octets | FUN_080058ec */

/* Construit une réponse et ajoute son contrôle d'intégrité.
 */


/* 0x08005940 | fichier +0x03940 | 22 octets | FUN_08005940 */

void FUN_08005940(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08005c04(0x8000000,0x3000,0);
  *(undefined4 *)PTR_DAT_08005958 = uVar1;
  return;
}


/* 0x08005994 | fichier +0x03994 | 52 octets | FUN_08005994 */

/* Recherche les paramètres de traitement dans une table de messages.
 */


/* 0x08005B00 | fichier +0x03B00 | 26 octets | FUN_08005b00 */

void FUN_08005b00(void)

{
  int iVar1;
  
  iVar1 = DAT_08005b1c;
  *(undefined2 *)(DAT_08005b1c + 2) = 0xfe;
  *(undefined2 *)(iVar1 + 4) = 0xfe;
  *(undefined2 *)(iVar1 + 0xe) = 2;
  *(undefined2 *)(iVar1 + 0xc) = 10;
  *(undefined2 *)(iVar1 + 8) = 0x102;
  *(undefined2 *)(iVar1 + 10) = 0x102;
  return;
}


/* 0x08005B20 | fichier +0x03B20 | 10 octets | FUN_08005b20 */

void FUN_08005b20(void)

{
  FUN_08003bdc(0x9a);
  return;
}


/* 0x08005B2A | fichier +0x03B2A | 20 octets | FUN_08005b2a */

void FUN_08005b2a(void)

{
  FUN_0800e304();
  FUN_08014aec();
  FUN_0800c788();
  FUN_08016924();
  return;
}


/* 0x08005B3E | fichier +0x03B3E | 2 octets | thunk_FUN_08005b40 */

void thunk_FUN_08005b40(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* 0x08005B40 | fichier +0x03B40 | 2 octets | FUN_08005b40 */

void FUN_08005b40(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* 0x08005B42 | fichier +0x03B42 | 64 octets | FUN_08005b42 */

uint FUN_08005b42(byte *param_1,uint param_2)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  byte *pbVar4;
  bool bVar5;
  
  uVar3 = 0xffff;
  while (bVar5 = param_2 != 0, param_2 = param_2 - 1 & 0xffff, bVar5) {
    pbVar4 = param_1 + 1;
    uVar3 = uVar3 ^ *param_1;
    for (bVar1 = 0; param_1 = pbVar4, bVar1 < 8; bVar1 = bVar1 + 1) {
      uVar2 = uVar3 & 1;
      uVar3 = (int)uVar3 >> 1;
      if (uVar2 != 0) {
        uVar3 = uVar3 ^ 0xa001;
      }
    }
  }
  return ~uVar3 & 0xffff;
}


/* 0x08005B82 | fichier +0x03B82 | 66 octets | FUN_08005b82 */

void FUN_08005b82(byte *param_1,int param_2)

{
  uint uVar1;
  byte *pbVar2;
  int iVar3;
  bool bVar4;
  
  uVar1 = 0;
  while (bVar4 = param_2 != 0, param_2 = param_2 + -1, bVar4) {
    pbVar2 = param_1 + 1;
    uVar1 = uVar1 ^ (uint)*param_1 << 8;
    for (iVar3 = 0; param_1 = pbVar2, iVar3 < 8; iVar3 = iVar3 + 1) {
      if ((uVar1 & 0x8000) == 0) {
        uVar1 = uVar1 << 1;
      }
      else {
        uVar1 = uVar1 << 1 ^ 0x1021;
      }
      uVar1 = uVar1 & 0xffff;
    }
  }
  return;
}


/* 0x08005BC4 | fichier +0x03BC4 | 62 octets | FUN_08005bc4 */

void FUN_08005bc4(uint param_1,byte *param_2,int param_3)

{
  byte *pbVar1;
  int iVar2;
  bool bVar3;
  
  while (bVar3 = param_3 != 0, param_3 = param_3 + -1, bVar3) {
    pbVar1 = param_2 + 1;
    param_1 = param_1 ^ (uint)*param_2 << 8;
    for (iVar2 = 0; param_2 = pbVar1, iVar2 < 8; iVar2 = iVar2 + 1) {
      if ((param_1 & 0x8000) == 0) {
        param_1 = param_1 << 1;
      }
      else {
        param_1 = param_1 << 1 ^ 0x1021;
      }
      param_1 = param_1 & 0xffff;
    }
  }
  return;
}


/* 0x08005C04 | fichier +0x03C04 | 68 octets | FUN_08005c04 */

uint FUN_08005c04(int param_1,uint param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  if (param_3 == 0) {
    param_3 = 0xffffffff;
  }
  else {
    param_3 = ~param_3;
  }
  for (uVar1 = 0; uVar1 < param_2; uVar1 = uVar1 + 1) {
    param_3 = param_3 ^ *(byte *)(param_1 + uVar1);
    for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
      if ((param_3 & 1) == 0) {
        uVar3 = 0;
      }
      else {
        uVar3 = 0xffffffff;
      }
      param_3 = uVar3 & DAT_08005c48 ^ param_3 >> 1;
    }
  }
  return ~param_3;
}


/* 0x08005C4C | fichier +0x03C4C | 42 octets | FUN_08005c4c */

void FUN_08005c4c(undefined4 param_1,int param_2)

{
  uint uVar1;
  
  for (uVar1 = 0; (int)uVar1 < param_2; uVar1 = uVar1 + 1 & 0xff) {
  }
  return;
}


/* 0x08005C7C | fichier +0x03C7C | 46 octets | FUN_08005c7c */

void FUN_08005c7c(uint param_1,uint param_2)

{
  byte bVar1;
  
  param_2 = param_2 ^ param_1;
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_2 & 0x80) == 0) {
      param_2 = (param_2 & 0x7f) << 1;
    }
    else {
      param_2 = (param_2 & 0x7f) << 1 ^ 7;
    }
  }
  return;
}


/* 0x08005CAC | fichier +0x03CAC | 232 octets | FUN_08005cac */

void FUN_08005cac(void)

{
  if ((*DAT_08005d94 & 1) != 0) {
    *DAT_08005d94 = *DAT_08005d94 & 0xfffe;
    FUN_08013668(*DAT_08005d98);
  }
  if ((int)((uint)(byte)*DAT_08005d94 << 0x1e) < 0) {
    *DAT_08005d94 = *DAT_08005d94 & 0xfffd;
    FUN_08013674(DAT_08005d98[1]);
  }
  if ((int)((uint)(byte)*DAT_08005d94 << 0x1d) < 0) {
    *DAT_08005d94 = *DAT_08005d94 & 0xfffb;
    FUN_08013724(DAT_08005d98[2],*(undefined4 *)(DAT_08005d9c + 0xc));
  }
  if ((int)((uint)(byte)*DAT_08005d94 << 0x1c) < 0) {
    *DAT_08005d94 = *DAT_08005d94 & 0xfff7;
    FUN_08013724(*(undefined4 *)(DAT_08005d9c + 8),DAT_08005d98[3]);
  }
  if ((int)((uint)(byte)*DAT_08005d94 << 0x1b) < 0) {
    *DAT_08005d94 = *DAT_08005d94 & 0xffef;
    FUN_080137d4(*(undefined2 *)(DAT_08005d98 + 4),*(undefined1 *)(DAT_08005d9c + 0x12));
  }
  if ((int)((uint)(byte)*DAT_08005d94 << 0x1a) < 0) {
    *DAT_08005d94 = *DAT_08005d94 & 0xffdf;
    FUN_080137d4(*(undefined2 *)(DAT_08005d9c + 0x10),*(undefined1 *)((int)DAT_08005d98 + 0x12));
  }
  if ((int)((uint)(byte)*DAT_08005d94 << 0x19) < 0) {
    *DAT_08005d94 = *DAT_08005d94 & 0xffbf;
    FUN_08013888(*(undefined2 *)((int)DAT_08005d98 + 0x13));
  }
  return;
}


/* 0x08005DE4 | fichier +0x03DE4 | 252 octets | FUN_08005de4 */

void FUN_08005de4(void)

{
  char cVar1;
  undefined1 *puVar2;
  
  if (*DAT_08005ee0 == '\0') {
    FUN_080031d6(DAT_08005ee4,0x1d);
    *DAT_08005ee8 = '\0';
    *DAT_08005eec = 0;
  }
  puVar2 = DAT_08005ee4;
  DAT_08005ee4[1] = *DAT_08005ef0;
  *puVar2 = *DAT_08005ef4;
  cVar1 = *DAT_08005ef0;
  if (cVar1 == '\0') {
    if (*DAT_08005ee0 == '\x01') {
      *DAT_08005ef0 = '\x01';
      *DAT_08005ee8 = '\0';
    }
  }
  else if (cVar1 == '\x01') {
    if (*DAT_08005ee0 == '\0') {
      *DAT_08005ef0 = '\0';
      *DAT_08005ee8 = '\0';
    }
    else {
      FUN_08005f00();
      if (*DAT_08005ee8 == '\x03') {
        *DAT_08005ef0 = '\x03';
      }
      else if (*DAT_08005ee8 == '\x01') {
        *DAT_08005ef0 = '\x02';
      }
      else if (*DAT_08005ee8 == '\x02') {
        FUN_0800532c(DAT_08005ef8,1);
        FUN_0800532c(DAT_08005efc,1);
        *DAT_08005ef0 = '\x01';
      }
    }
  }
  else if (cVar1 == '\x02') {
    if (*DAT_08005ee0 == '\0') {
      *DAT_08005ef0 = '\x01';
      *DAT_08005ee8 = '\0';
    }
  }
  else if (cVar1 == '\x03') {
    if ((*DAT_08005ee0 == '\0') || (*DAT_08005ee8 == '\x02')) {
      FUN_0800532c(DAT_08005ef8,1);
      FUN_0800532c(DAT_08005efc,1);
      *DAT_08005ef0 = '\x01';
      *DAT_08005ee8 = '\0';
    }
    else {
      FUN_08005f00();
    }
  }
  else {
    *DAT_08005ef0 = '\x01';
    *DAT_08005ee8 = '\0';
  }
  return;
}


/* 0x08005F00 | fichier +0x03F00 | 906 octets | FUN_08005f00 */

void FUN_08005f00(void)

{
  bool bVar1;
  int iVar2;
  byte *pbVar3;
  byte bVar4;
  undefined1 uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  undefined4 local_70;
  undefined1 local_6c;
  undefined2 local_6b;
  undefined1 local_69 [28];
  undefined2 local_4d;
  undefined1 local_48;
  byte local_47;
  undefined1 local_46;
  undefined1 auStack_45 [37];
  
  FUN_080031d6(&local_48,0x28);
  iVar7 = 0;
  bVar1 = false;
  uVar8 = 0;
  FUN_080031d6(&local_6c,0x24);
  *DAT_08006290 = *DAT_08006290 + 1;
  switch(*DAT_08006294) {
  case 0:
    *DAT_08006290 = 0;
    *DAT_08006298 = 0;
    if (*DAT_0800629c == '\x01') {
      FUN_080050a6();
      FUN_08004b2c();
      *DAT_08006294 = 1;
      *DAT_080062a0 = 0;
    }
    else {
      *DAT_080062a0 = 1;
    }
    break;
  case 1:
    if (*DAT_08006298 < 0xb) {
      if (0x14 < *DAT_08006290) {
        local_6b = 2;
        bVar1 = true;
        *DAT_08006290 = 0;
        *DAT_080062a0 = 0;
      }
    }
    else {
      *DAT_08006294 = 0;
      *DAT_080062a0 = 1;
      *DAT_08006298 = 0;
    }
    iVar7 = 0;
    break;
  case 2:
    if (*DAT_08006298 < 4) {
      if (0x14 < *DAT_08006290) {
        local_6b = 4;
        bVar1 = true;
        *DAT_08006290 = 0;
        *DAT_080062a0 = 0;
      }
    }
    else {
      *DAT_08006294 = 0;
      *DAT_080062a0 = 2;
      *DAT_08006298 = 0;
    }
    iVar7 = 0;
    break;
  case 3:
    if (*DAT_08006298 < 4) {
      if (0x14 < *DAT_08006290) {
        bVar4 = (local_6b._1_1_ & 0xf) + 0x40;
        local_6b = CONCAT11(bVar4,0x1c);
        iVar7 = (uint)(bVar4 >> 4) << 2;
        FUN_080031d6(DAT_080062a4,0x10);
        for (uVar8 = 0; uVar8 < 0x10; uVar8 = uVar8 + 1 & 0xff) {
          uVar5 = FUN_08003180();
          iVar2 = DAT_080062a4;
          *(undefined1 *)(DAT_080062a4 + uVar8) = uVar5;
          local_69[uVar8] = *(undefined1 *)(iVar2 + uVar8);
        }
        bVar1 = true;
        *DAT_08006290 = 0;
        *DAT_080062a0 = 0;
      }
    }
    else {
      *DAT_08006294 = 0;
      *DAT_080062a0 = 2;
      *DAT_08006298 = 0;
    }
    break;
  case 4:
    if (*DAT_08006298 < 4) {
      if (0x14 < *DAT_08006290) {
        local_6b = 6;
        bVar1 = true;
        *DAT_08006290 = 0;
        *DAT_080062a0 = 0;
      }
    }
    else {
      *DAT_08006294 = 0;
      *DAT_080062a0 = 2;
      *DAT_08006298 = 0;
    }
    iVar7 = 0;
    break;
  case 5:
    if (*DAT_08006298 < 4) {
      if (0x1e < *DAT_08006290) {
        bVar4 = (local_6b._1_1_ & 0xf) + 0x10;
        local_6b = CONCAT11(bVar4,8);
        iVar7 = (uint)(bVar4 >> 4) << 2;
        if (0x13f < (uint)*DAT_080062a8 * 100) {
          uVar8 = FUN_0800fd2c(((*(ushort *)(DAT_080062ac + 6) & 0xfff) >> 2) * 10,
                               ((*(ushort *)(DAT_080062ac + 5) & 0x3ff) >> 4) * 10,
                               *(ushort *)(DAT_080062ac + 4) & 0xfff,(uint)*DAT_080062a8 * 100);
        }
        uVar6 = FUN_0800fd2c((*(ushort *)(DAT_080062ac + 10) >> 4) * 10,
                             ((*(ushort *)(DAT_080062ac + 9) & 0xfff) >> 2) * 5,
                             *(ushort *)(DAT_080062ac + 8) & 0x3ff,0xd548);
        iVar2 = DAT_080062b0;
        local_70 = CONCAT22((short)(uVar8 / 10),(short)(uVar6 / 5)) & 0xfffffff;
        *(undefined2 *)(DAT_080062b0 + 0x18) = (undefined2)local_70;
        *(ushort *)(iVar2 + 0x1a) = (ushort)(((local_70 >> 0x10) << 0x14) >> 0x14);
        local_69[1] = (undefined1)(local_70 >> 0x10);
        local_69[2] = (undefined1)(local_70 >> 8);
        local_69[3] = (undefined1)local_70;
        bVar1 = true;
        *DAT_08006290 = 0;
        *DAT_080062a0 = 0;
        local_69[0] = local_70._3_1_;
      }
    }
    else {
      *DAT_08006294 = 0;
      *DAT_080062a0 = 2;
      *DAT_08006298 = 0;
    }
  }
  pbVar3 = DAT_080062b4;
  if (bVar1) {
    local_6c = 0xaa;
    local_47 = local_6b._1_1_ & 0xf0 | *DAT_080062b4 & 0xf;
    local_6b = CONCAT11(local_47,(undefined1)local_6b);
    *DAT_080062b4 = *DAT_080062b4 + 1;
    if (7 < *pbVar3) {
      *pbVar3 = 0;
    }
    local_48 = 0xaa;
    local_46 = (undefined1)local_6b;
    if (iVar7 != 0) {
      FUN_080031a4(auStack_45,local_69,iVar7);
    }
    local_4d = FUN_08005b42(&local_47,iVar7 + 2);
    auStack_45[iVar7] = (char)((ushort)local_4d >> 8);
    auStack_45[iVar7 + 1] = (undefined1)local_4d;
    FUN_08015284(2,&local_48,iVar7 + 5);
    *DAT_08006290 = 0;
    *DAT_08006298 = *DAT_08006298 + 1;
  }
  return;
}
