/* DEPRD5C, extrait classé par adresse Thumb.
 * Adresses de 0x0800E000 à 0x0800FFFF.
 * Les déclarations, types et avertissements du décompilateur restent visibles.
 * Voir README.md pour la cartographie et les liens vers le pseudo-C annoté.
 */

/* 0x0800E02C | fichier +0x0C02C | 92 octets | FUN_0800e02c */

void FUN_0800e02c(void)

{
  ushort *puVar1;
  
  puVar1 = DAT_0800e094;
  if (((*(byte *)(DAT_0800e088 + 1) & 1) == *DAT_0800e08c) &&
     ((*(byte *)(DAT_0800e088 + 1) & 3) >> 1 == (uint)*DAT_0800e090)) {
    *DAT_0800e094 = 0;
    *(byte *)(DAT_0800e088 + 3) = *(byte *)(DAT_0800e088 + 3) & 0xf7;
  }
  else {
    *DAT_0800e094 = *DAT_0800e094 + 1;
    if (0x31 < *puVar1) {
      *(byte *)(DAT_0800e088 + 3) = (*(byte *)(DAT_0800e088 + 3) & 0xf7) + 8;
      *DAT_0800e094 = 0x32;
    }
  }
  return;
}


/* 0x0800E098 | fichier +0x0C098 | 24 octets | FUN_0800e098 */

void FUN_0800e098(void)

{
  FUN_08006630();
  FUN_0800f33c();
  FUN_08007274();
  FUN_080068f8();
  FUN_0800e02c();
  return;
}


/* 0x0800E0B0 | fichier +0x0C0B0 | 2 octets | NMI_Handler */

void NMI_Handler(void)

{
  return;
}


/* 0x0800E0B4 | fichier +0x0C0B4 | 100 octets | FUN_0800e0b4 */

void FUN_0800e0b4(byte *param_1)

{
  uint uVar1;
  
  if (param_1[3] == 0) {
    *(int *)(DAT_0800e120 + ((int)(uint)*param_1 >> 5) * 4) = 1 << (*param_1 & 0x1f);
  }
  else {
    uVar1 = 0x700 - (*DAT_0800e118 & 0x700) >> 8;
    *(char *)(DAT_0800e11c + (uint)*param_1) =
         (char)(((uint)param_1[1] << (4 - uVar1 & 0xff) | (uint)param_1[2] & 0xfU >> (uVar1 & 0xff))
               << 4);
    *(int *)(((int)(uint)*param_1 >> 5) * 4 + -0x1fff1f00) = 1 << (*param_1 & 0x1f);
  }
  return;
}


/* 0x0800E124 | fichier +0x0C124 | 10 octets | FUN_0800e124 */

void FUN_0800e124(uint param_1)

{
  *DAT_0800e134 = DAT_0800e130 | param_1;
  return;
}


/* 0x0800E138 | fichier +0x0C138 | 26 octets | FUN_0800e138 */

bool FUN_0800e138(void)

{
  FUN_08003d78();
  return *DAT_0800e154 == -0x14fc;
}


/* 0x0800E158 | fichier +0x0C158 | 164 octets | FUN_0800e158 */

undefined4 FUN_0800e158(void)

{
  int iVar1;
  uint uVar2;
  bool bVar3;
  undefined1 auStack_2c [32];
  
  FUN_080031d6(auStack_2c,0x20);
  for (uVar2 = 0; uVar2 < 9; uVar2 = uVar2 + 1 & 0xff) {
    FUN_080031a4(auStack_2c,*(undefined4 *)(DAT_0800e1fc + uVar2 * 8 + 4),0x20);
    FUN_08003bdc(0x90);
    iVar1 = 1000;
    do {
      bVar3 = iVar1 != 0;
      iVar1 = iVar1 + -1;
    } while (bVar3);
    iVar1 = FUN_0800480c(0,8,*(undefined2 *)(DAT_0800e1fc + uVar2 * 8),auStack_2c,0x1e);
    if (iVar1 != 1) {
      iVar1 = 1000;
      do {
        bVar3 = iVar1 != 0;
        iVar1 = iVar1 + -1;
      } while (bVar3);
      FUN_0800480c(0,8,*(undefined2 *)(DAT_0800e1fc + uVar2 * 8),auStack_2c,0x1e);
    }
    FUN_08003bdc(0x92);
    iVar1 = 1000;
    do {
      bVar3 = iVar1 != 0;
      iVar1 = iVar1 + -1;
    } while (bVar3);
  }
  return 1;
}


/* 0x0800E200 | fichier +0x0C200 | 12 octets | FUN_0800e200 */

undefined4 FUN_0800e200(void)

{
  undefined4 extraout_r3;
  
  FUN_0800bf64();
  return extraout_r3;
}


/* 0x0800E20C | fichier +0x0C20C | 128 octets | FUN_0800e20c */

void FUN_0800e20c(undefined4 param_1)

{
  bool bVar1;
  int local_10;
  
  switch(param_1) {
  case 0:
  case 2:
    break;
  case 1:
    FUN_0800cf94(DAT_0800e294);
    FUN_08003bdc(0x9a);
    FUN_080036d4();
    local_10 = DAT_0800e298;
    do {
      bVar1 = local_10 != 0;
      local_10 = local_10 + -1;
    } while (bVar1);
    FUN_0800375c();
    FUN_0800378c();
    FUN_08012780();
    FUN_0800a468();
    break;
  case 3:
  case 4:
    FUN_0800cf94(DAT_0800e294);
    FUN_08003bdc(0x9a);
    FUN_080036d4();
    local_10 = DAT_0800e298;
    do {
      bVar1 = local_10 != 0;
      local_10 = local_10 + -1;
    } while (bVar1);
    FUN_0800375c();
    FUN_0800378c();
    FUN_08012780();
    FUN_08004a94();
    FUN_0800a468();
  }
  return;
}


/* 0x0800E29C | fichier +0x0C29C | 6 octets | FUN_0800e29c */

void FUN_0800e29c(undefined4 param_1)

{
  *(undefined4 *)(DAT_0800e2a4 + 0x20) = param_1;
  return;
}


/* 0x0800E2A8 | fichier +0x0C2A8 | 84 octets | FUN_0800e2a8 */

void FUN_0800e2a8(int param_1,uint param_2)

{
  uint *puVar1;
  
  puVar1 = DAT_0800e2fc;
  do {
  } while ((DAT_0800e2fc[4] & 2) != 2);
  DAT_0800e2fc[2] = DAT_0800e2fc[2] & 0xffffcfff | param_2;
  *puVar1 = *puVar1 & 0xfffffff8 | 2;
  *DAT_0800e300 = *DAT_0800e300 | 4;
  if (param_1 == 1) {
    WaitForInterrupt();
  }
  else {
    WaitForEvent();
    WaitForEvent();
  }
  *DAT_0800e300 = *DAT_0800e300 & 0xfffffffb;
  return;
}


/* 0x0800E304 | fichier +0x0C304 | 96 octets | FUN_0800e304 */

void FUN_0800e304(void)

{
  byte bVar1;
  int iVar2;
  undefined4 local_10;
  
  local_10 = 0;
  bVar1 = 0;
  do {
    if (2 < bVar1) {
      return;
    }
    iVar2 = FUN_0800eee0(8,0x91a0,&local_10,2);
    if (iVar2 != 0) {
      *(ushort *)(DAT_0800e364 + 0x18) = (ushort)local_10;
      if ((31999 < (ushort)local_10) && ((ushort)local_10 < 0x8ca1)) {
        return;
      }
      local_10 = 34000;
      iVar2 = FUN_080175ac(8,0x91a0,34000,2);
      if (iVar2 != 0) {
        return;
      }
    }
    bVar1 = bVar1 + 1;
  } while( true );
}


/* 0x0800E368 | fichier +0x0C368 | 172 octets | FUN_0800e368 */

/* Appelle plusieurs aides de gestion des données internes lors d'une
 * sauvegarde.
 */


/* 0x0800E420 | fichier +0x0C420 | 60 octets | FUN_0800e420 */

void FUN_0800e420(void)

{
  int iVar1;
  bool bVar2;
  int local_10;
  
  iVar1 = FUN_0800f240();
  if (iVar1 == 0) {
    local_10 = 1000;
    do {
      bVar2 = local_10 != 0;
      local_10 = local_10 + -1;
    } while (bVar2);
    FUN_0800f240();
  }
  iVar1 = FUN_0800aa50(DAT_0800e45c,4);
  if (*(int *)(DAT_0800e45c + 4) == iVar1) {
    *DAT_0800e460 = *DAT_0800e45c;
  }
  return;
}


/* 0x0800E464 | fichier +0x0C464 | 20 octets | FUN_0800e464 */

undefined4
FUN_0800e464(undefined4 *param_1,undefined4 param_2,undefined1 param_3,undefined1 param_4)

{
  *(undefined1 *)(param_1 + 1) = 0;
  *(undefined1 *)((int)param_1 + 5) = 0;
  *(undefined1 *)((int)param_1 + 6) = param_3;
  *(undefined1 *)((int)param_1 + 7) = param_4;
  *param_1 = param_2;
  return 1;
}


/* 0x0800E478 | fichier +0x0C478 | 18 octets | FUN_0800e478 */

void FUN_0800e478(uint param_1)

{
  *(uint *)(DAT_0800e48c + 0x2c) = *(uint *)(DAT_0800e48c + 0x2c) & 0xfffffff0 | param_1;
  return;
}


/* 0x0800E490 | fichier +0x0C490 | 30 octets | FUN_0800e490 */

void FUN_0800e490(uint param_1,int param_2)

{
  if (param_2 == 0) {
    param_1 = param_1 & 0xfffffeff;
  }
  *(uint *)(DAT_0800e4b0 + 0x2c) = *(uint *)(DAT_0800e4b0 + 0x2c) & 0xfffffe0f | param_1;
  return;
}


/* 0x0800E4B4 | fichier +0x0C4B4 | 18 octets | FUN_0800e4b4 */

void FUN_0800e4b4(uint param_1)

{
  *(uint *)(DAT_0800e4c8 + 4) = *(uint *)(DAT_0800e4c8 + 4) & 0xffffff0f | param_1;
  return;
}


/* 0x0800E4CC | fichier +0x0C4CC | 70 octets | FUN_0800e4cc */

void FUN_0800e4cc(int param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_0800e514;
  *DAT_0800e514 = *DAT_0800e514 & 0xfffeffff;
  *puVar1 = *puVar1 & 0xfffbffff;
  if (param_1 == 0x10000) {
    *DAT_0800e514 = *DAT_0800e514 | 0x10000;
  }
  else if (param_1 == 0x40000) {
    *DAT_0800e514 = *DAT_0800e514 | 0x50000;
  }
  return;
}


/* 0x0800E518 | fichier +0x0C518 | 34 octets | FUN_0800e518 */

void FUN_0800e518(int param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_0800e53c;
  *DAT_0800e53c = *DAT_0800e53c & 0xfffffffe;
  if (param_1 == 1) {
    *puVar1 = *puVar1 | 1;
  }
  return;
}


/* 0x0800E540 | fichier +0x0C540 | 58 octets | FUN_0800e540 */

void FUN_0800e540(int param_1,uint param_2)

{
  int iVar1;
  
  iVar1 = DAT_0800e57c;
  *(uint *)(DAT_0800e57c + 0x24) = *(uint *)(DAT_0800e57c + 0x24) & 0xffffff8f;
  *(uint *)(iVar1 + 0x24) = *(uint *)(iVar1 + 0x24) | param_2;
  if (param_1 == 0) {
    *(uint *)(DAT_0800e57c + 0x24) = *(uint *)(DAT_0800e57c + 0x24) & 0xfffffffb;
  }
  else if (param_1 == 4) {
    *(uint *)(iVar1 + 0x24) = *(uint *)(iVar1 + 0x24) | 4;
  }
  return;
}


/* 0x0800E580 | fichier +0x0C580 | 18 octets | FUN_0800e580 */

void FUN_0800e580(uint param_1)

{
  *(uint *)(DAT_0800e594 + 4) = *(uint *)(DAT_0800e594 + 4) & 0xfffff8ff | param_1;
  return;
}


/* 0x0800E598 | fichier +0x0C598 | 20 octets | FUN_0800e598 */

void FUN_0800e598(int param_1)

{
  *(uint *)(DAT_0800e5ac + 4) = *(uint *)(DAT_0800e5ac + 4) & 0xffffc7ff | param_1 << 3;
  return;
}


/* 0x0800E5B0 | fichier +0x0C5B0 | 56 octets | FUN_0800e5b0 */

void FUN_0800e5b0(uint param_1,uint param_2,uint param_3)

{
  uint *puVar1;
  int iVar2;
  
  iVar2 = DAT_0800e5e8;
  puVar1 = (uint *)(DAT_0800e5e8 + 0x40);
  if ((param_1 == 0) || (param_1 == 1)) {
    param_3 = param_1 | param_3;
  }
  else {
    param_2 = param_1 | param_2;
  }
  *(uint *)(DAT_0800e5e8 + 4) = *(uint *)(DAT_0800e5e8 + 4) & DAT_0800e5ec | param_2;
  *(uint *)(iVar2 + 0x40) = *puVar1 & 0xfffffffc | param_3;
  return;
}


/* 0x0800E5F0 | fichier +0x0C5F0 | 22 octets | FUN_0800e5f0 */

void FUN_0800e5f0(uint param_1)

{
  int iVar1;
  
  iVar1 = DAT_0800e608;
  *(uint *)(DAT_0800e608 + 0x20) = *(uint *)(DAT_0800e608 + 0x20) & 0xfffffcff;
  *(uint *)(iVar1 + 0x20) = *(uint *)(iVar1 + 0x20) | param_1;
  return;
}


/* 0x0800E60C | fichier +0x0C60C | 18 octets | FUN_0800e60c */

void FUN_0800e60c(uint param_1)

{
  *(uint *)(DAT_0800e620 + 4) = *(uint *)(DAT_0800e620 + 4) & 0xfffffffc | param_1;
  return;
}


/* 0x0800E624 | fichier +0x0C624 | 26 octets | FUN_0800e624 */

void FUN_0800e624(uint param_1,int param_2)

{
  if (param_2 == 0) {
    *(uint *)(DAT_0800e640 + 0x14) = *(uint *)(DAT_0800e640 + 0x14) & ~param_1;
  }
  else {
    *(uint *)(DAT_0800e640 + 0x14) = *(uint *)(DAT_0800e640 + 0x14) | param_1;
  }
  return;
}


/* 0x0800E644 | fichier +0x0C644 | 26 octets | FUN_0800e644 */

void FUN_0800e644(uint param_1,int param_2)

{
  if (param_2 == 0) {
    *(uint *)(DAT_0800e660 + 0x28) = *(uint *)(DAT_0800e660 + 0x28) & ~param_1;
  }
  else {
    *(uint *)(DAT_0800e660 + 0x28) = *(uint *)(DAT_0800e660 + 0x28) | param_1;
  }
  return;
}


/* 0x0800E664 | fichier +0x0C664 | 26 octets | FUN_0800e664 */

void FUN_0800e664(uint param_1,int param_2)

{
  if (param_2 == 0) {
    *(uint *)(DAT_0800e680 + 0x1c) = *(uint *)(DAT_0800e680 + 0x1c) & ~param_1;
  }
  else {
    *(uint *)(DAT_0800e680 + 0x1c) = *(uint *)(DAT_0800e680 + 0x1c) | param_1;
  }
  return;
}


/* 0x0800E684 | fichier +0x0C684 | 26 octets | FUN_0800e684 */

void FUN_0800e684(uint param_1,int param_2)

{
  if (param_2 == 0) {
    *(uint *)(DAT_0800e6a0 + 0x10) = *(uint *)(DAT_0800e6a0 + 0x10) & ~param_1;
  }
  else {
    *(uint *)(DAT_0800e6a0 + 0x10) = *(uint *)(DAT_0800e6a0 + 0x10) | param_1;
  }
  return;
}


/* 0x0800E6A4 | fichier +0x0C6A4 | 26 octets | FUN_0800e6a4 */

void FUN_0800e6a4(uint param_1,int param_2)

{
  if (param_2 == 0) {
    *(uint *)(DAT_0800e6c0 + 0x18) = *(uint *)(DAT_0800e6c0 + 0x18) & ~param_1;
  }
  else {
    *(uint *)(DAT_0800e6c0 + 0x18) = *(uint *)(DAT_0800e6c0 + 0x18) | param_1;
  }
  return;
}


/* 0x0800E6C4 | fichier +0x0C6C4 | 26 octets | FUN_0800e6c4 */

void FUN_0800e6c4(uint param_1,int param_2)

{
  if (param_2 == 0) {
    *(uint *)(DAT_0800e6e0 + 0xc) = *(uint *)(DAT_0800e6e0 + 0xc) & ~param_1;
  }
  else {
    *(uint *)(DAT_0800e6e0 + 0xc) = *(uint *)(DAT_0800e6e0 + 0xc) | param_1;
  }
  return;
}


/* 0x0800E6E4 | fichier +0x0C6E4 | 6 octets | FUN_0800e6e4 */

void FUN_0800e6e4(undefined4 param_1)

{
  *DAT_0800e6ec = param_1;
  return;
}


/* 0x0800E6F0 | fichier +0x0C6F0 | 6 octets | FUN_0800e6f0 */

void FUN_0800e6f0(undefined4 param_1)

{
  *(undefined4 *)(DAT_0800e6f8 + 0x60) = param_1;
  return;
}


/* 0x0800E6FC | fichier +0x0C6FC | 6 octets | FUN_0800e6fc */

void FUN_0800e6fc(undefined4 param_1)

{
  *DAT_0800e704 = param_1;
  return;
}


/* 0x0800E708 | fichier +0x0C708 | 302 octets | FUN_0800e708 */

void FUN_0800e708(uint *param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  uVar2 = *(uint *)(DAT_0800e838 + 4) & DAT_0800e83c;
  uVar4 = (*(uint *)(DAT_0800e838 + 0x24) & 0x7f) >> 4;
  if ((uVar2 & 0x8000000) == 0) {
    iVar3 = (uVar2 >> 0x12) + 2;
  }
  else {
    iVar3 = (uVar2 >> 0x12) - 0x1ef;
  }
  if ((*(uint *)(DAT_0800e838 + 4) & 0x10000) == 0) {
    if ((*(uint *)(DAT_0800e838 + 0x40) & 1) == 0) {
      uVar2 = iVar3 * DAT_0800e844;
    }
    else {
      uVar2 = iVar3 * DAT_0800e840;
    }
  }
  else if ((*(uint *)(DAT_0800e838 + 4) & 0x20000) == 0) {
    uVar2 = iVar3 * DAT_0800e844;
  }
  else {
    uVar2 = iVar3 * DAT_0800e840;
  }
  if ((*(uint *)(DAT_0800e838 + 0x40) & 2) != 0) {
    uVar2 = uVar2 >> 1;
  }
  uVar1 = *(uint *)(DAT_0800e838 + 4) & 0xc;
  if (uVar1 == 0) {
    *param_1 = *(uint *)(DAT_0800e848 + uVar4 * 4);
  }
  else if (uVar1 == 4) {
    *param_1 = DAT_0800e844;
  }
  else if (uVar1 == 8) {
    *param_1 = DAT_0800e844;
  }
  else if (uVar1 == 0xc) {
    *param_1 = uVar2;
  }
  else {
    *param_1 = *(uint *)(DAT_0800e848 + uVar4 * 4);
  }
  param_1[1] = *param_1 >> *(sbyte *)(DAT_0800e84c + ((*(uint *)(DAT_0800e838 + 4) & 0xf0) >> 4));
  param_1[2] = param_1[1] >> *(sbyte *)(DAT_0800e84c + ((*(uint *)(DAT_0800e838 + 4) & 0x700) >> 8))
  ;
  param_1[3] = param_1[1] >>
               *(sbyte *)(DAT_0800e84c + ((*(uint *)(DAT_0800e838 + 4) & 0x3800) >> 0xb));
  param_1[5] = param_1[1] / (uint)*(byte *)(DAT_0800e850 + (*(uint *)(DAT_0800e838 + 0x2c) & 0xf));
  param_1[4] = uVar2 / *(ushort *)
                        (DAT_0800e854 + ((*(uint *)(DAT_0800e838 + 0x2c) & 0x1f0) >> 4 & 0xf) * 2);
  return;
}


/* 0x0800E858 | fichier +0x0C858 | 56 octets | FUN_0800e858 */

bool FUN_0800e858(uint param_1)

{
  uint uVar1;
  
  if ((int)param_1 >> 5 == 1) {
    uVar1 = *DAT_0800e890;
  }
  else if ((int)param_1 >> 5 == 2) {
    uVar1 = DAT_0800e890[8];
  }
  else {
    uVar1 = DAT_0800e890[9];
  }
  return (1 << (param_1 & 0x1f) & uVar1) != 0;
}


/* 0x0800E894 | fichier +0x0C894 | 10 octets | FUN_0800e894 */

uint FUN_0800e894(void)

{
  return *(uint *)(DAT_0800e8a0 + 4) & 0xc;
}


/* 0x0800E8A4 | fichier +0x0C8A4 | 56 octets | FUN_0800e8a4 */

bool FUN_0800e8a4(void)

{
  int iVar1;
  int local_10;
  
  local_10 = 0;
  do {
    iVar1 = FUN_0800e858(0x31);
    local_10 = local_10 + 1;
    if (local_10 == 0x2000) break;
  } while (iVar1 == 0);
  iVar1 = FUN_0800e858(0x31);
  return iVar1 != 0;
}


/* 0x0800E8DC | fichier +0x0C8DC | 56 octets | FUN_0800e8dc */

bool FUN_0800e8dc(void)

{
  int iVar1;
  int local_10;
  
  local_10 = 0;
  do {
    iVar1 = FUN_0800e858(0x21);
    local_10 = local_10 + 1;
    if (local_10 == 0x500) break;
  } while (iVar1 == 0);
  iVar1 = FUN_0800e858(0x21);
  return iVar1 != 0;
}


/* 0x0800E914 | fichier +0x0C914 | 56 octets | FUN_0800e914 */

bool FUN_0800e914(void)

{
  int iVar1;
  int local_10;
  
  local_10 = 0;
  do {
    iVar1 = FUN_0800e858(99);
    local_10 = local_10 + 1;
    if (local_10 == 0x500) break;
  } while (iVar1 == 0);
  iVar1 = FUN_0800e858(99);
  return iVar1 != 0;
}


/* 0x0800E94C | fichier +0x0C94C | 54 octets | FUN_0800e94c */

void FUN_0800e94c(undefined4 param_1)

{
  FUN_08016958(5);
  FUN_0800ee4c(param_1);
  FUN_080078b0(1);
  FUN_08007970(0x100000);
  FUN_0800e9fc(0x4000);
  FUN_0800e9dc(0x4000);
  FUN_0800eb40(1);
  return;
}


/* 0x0800E984 | fichier +0x0C984 | 30 octets | FUN_0800e984 */

void FUN_0800e984(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = param_3;
  local_c = param_4;
  FUN_0800aa90(&local_10);
  puVar1 = DAT_0800e9a4;
  *DAT_0800e9a4 = local_10;
  *(undefined2 *)(puVar1 + 1) = (undefined2)local_c;
  *(undefined1 *)((int)puVar1 + 6) = local_c._2_1_;
  return;
}


/* 0x0800E9A8 | fichier +0x0C9A8 | 22 octets | FUN_0800e9a8 */

uint FUN_0800e9a8(uint param_1)

{
  return (param_1 & 0xf) + (param_1 >> 4) * 10 & 0xff;
}


/* 0x0800E9BE | fichier +0x0C9BE | 28 octets | FUN_0800e9be */

uint FUN_0800e9be(uint param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  for (; 9 < (int)param_1; param_1 = param_1 - 10 & 0xff) {
    uVar1 = uVar1 + 1 & 0xff;
  }
  return param_1 | (uVar1 & 0xf) << 4;
}


/* 0x0800E9DC | fichier +0x0C9DC | 28 octets | FUN_0800e9dc */

void FUN_0800e9dc(uint param_1)

{
  *DAT_0800e9f8 = *DAT_0800e9f8 & 0x80 | ~(param_1 >> 4 & 0xffff | 0x80);
  return;
}


/* 0x0800E9FC | fichier +0x0C9FC | 58 octets | FUN_0800e9fc */

void FUN_0800e9fc(uint param_1,int param_2)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0800ea38;
  *DAT_0800ea38 = 0xca;
  *puVar1 = 0x53;
  if (param_2 == 0) {
    DAT_0800ea38[-7] = DAT_0800ea38[-7] & ~(param_1 & 0xfffffffb);
  }
  else {
    DAT_0800ea38[-7] = DAT_0800ea38[-7] | param_1 & 0xfffffffb;
  }
  *DAT_0800ea38 = 0xff;
  return;
}


/* 0x0800EA3C | fichier +0x0CA3C | 204 octets | FUN_0800ea3c */

undefined4 FUN_0800ea3c(int param_1,byte *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint *puVar4;
  uint uVar5;
  
  if (param_1 == 0) {
    if ((*DAT_0800eb08 & 0x40) == 0) {
      param_2[3] = 0;
    }
  }
  else if ((*DAT_0800eb08 & 0x40) == 0) {
    param_2[3] = 0;
  }
  else {
    FUN_0800e9a8(*param_2);
  }
  if (param_1 == 0) {
    iVar2 = FUN_0800e9be(*param_2);
    iVar1 = FUN_0800e9be(param_2[1]);
    uVar5 = FUN_0800e9be(param_2[2]);
    uVar5 = iVar2 << 0x10 | iVar1 << 8 | uVar5 | (uint)param_2[3] << 0x10;
  }
  else {
    uVar5 = (uint)*param_2 << 0x10 | (uint)param_2[1] << 8 | (uint)param_2[2] |
            (uint)param_2[3] << 0x10;
  }
  puVar4 = DAT_0800eb08 + 7;
  *puVar4 = 0xca;
  *puVar4 = 0x53;
  iVar2 = FUN_0800ebb8();
  if (iVar2 != 0) {
    DAT_0800eb08[-2] = DAT_0800eb0c & uVar5;
    FUN_0800ec08();
    if ((*DAT_0800eb08 & 0x20) == 0) {
      FUN_0800ee70();
    }
  }
  DAT_0800eb08[7] = 0xff;
  uVar3 = FUN_0800ee70();
  return uVar3;
}


/* 0x0800EB10 | fichier +0x0CB10 | 42 octets | FUN_0800eb10 */

void FUN_0800eb10(uint param_1)

{
  undefined4 *puVar1;
  uint *puVar2;
  
  puVar1 = DAT_0800eb3c;
  *DAT_0800eb3c = 0xca;
  *puVar1 = 0x53;
  puVar2 = DAT_0800eb3c + -7;
  *puVar2 = DAT_0800eb3c[-7] & 0xfffffff8;
  *puVar2 = *puVar2 | param_1;
  *DAT_0800eb3c = 0xff;
  return;
}


/* 0x0800EB40 | fichier +0x0CB40 | 116 octets | FUN_0800eb40 */

undefined4 FUN_0800eb40(int param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int local_c;
  
  puVar1 = DAT_0800ebb4;
  local_c = 0;
  *DAT_0800ebb4 = 0xca;
  *puVar1 = 0x53;
  if (param_1 == 0) {
    DAT_0800ebb4[-7] = DAT_0800ebb4[-7] & 0xfffffbff;
    do {
      local_c = local_c + 1;
      if (local_c == 0x2000) break;
    } while ((DAT_0800ebb4[-6] & 4) == 0);
    if ((DAT_0800ebb4[-6] & 4) == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = 1;
    }
  }
  else {
    DAT_0800ebb4[-7] = DAT_0800ebb4[-7] | 0x400;
    uVar2 = 1;
  }
  *DAT_0800ebb4 = 0xff;
  return uVar2;
}


/* 0x0800EBB8 | fichier +0x0CBB8 | 76 octets | FUN_0800ebb8 */

undefined8 FUN_0800ebb8(void)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 local_8;
  
  local_8 = 0;
  uVar2 = 0;
  if ((*DAT_0800ec04 & 0x40) == 0) {
    *DAT_0800ec04 = 0x80;
    do {
      uVar2 = *DAT_0800ec04 & 0x40;
      local_8 = local_8 + 1;
      if (local_8 == 0x2000) break;
    } while (uVar2 == 0);
    if ((*DAT_0800ec04 & 0x40) == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 1;
    }
  }
  else {
    uVar1 = 1;
  }
  return CONCAT44(uVar2,uVar1);
}


/* 0x0800EC08 | fichier +0x0CC08 | 14 octets | FUN_0800ec08 */

void FUN_0800ec08(void)

{
  *DAT_0800ec18 = *DAT_0800ec18 & 0xffffff7f;
  return;
}


/* 0x0800EC1C | fichier +0x0CC1C | 68 octets | FUN_0800ec1c */

void FUN_0800ec1c(int param_1,byte *param_2)

{
  byte bVar1;
  uint uVar2;
  
  uVar2 = *DAT_0800ec60 & DAT_0800ec64;
  param_2[3] = (byte)(uVar2 >> 0x10);
  param_2[1] = (byte)((uVar2 << 0x13) >> 0x1b);
  param_2[2] = (byte)uVar2 & 0x3f;
  *param_2 = (byte)(uVar2 >> 8) >> 5;
  if (param_1 == 0) {
    bVar1 = FUN_0800e9a8(param_2[3]);
    param_2[3] = bVar1;
    bVar1 = FUN_0800e9a8(param_2[1]);
    param_2[1] = bVar1;
    bVar1 = FUN_0800e9a8(param_2[2]);
    param_2[2] = bVar1;
  }
  return;
}


/* 0x0800EC68 | fichier +0x0CC68 | 80 octets | FUN_0800ec68 */

undefined4 FUN_0800ec68(uint param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (((param_1 == 0x20000) || (param_1 == 0x40000)) || (param_1 == 0x80000)) {
    if ((*DAT_0800ecb8 & 0xffffff) >> 0x10 != 0) {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = DAT_0800ecb8[-0xe] & param_1;
  }
  if ((uVar2 == 0) || ((DAT_0800ecb8[-0xd] & param_1 >> 4 & 0xffff) == 0)) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}


/* 0x0800ECBC | fichier +0x0CCBC | 72 octets | FUN_0800ecbc */

void FUN_0800ecbc(int param_1,byte *param_2)

{
  byte bVar1;
  uint uVar2;
  
  uVar2 = *DAT_0800ed04 & DAT_0800ed08;
  *param_2 = (byte)((uVar2 << 10) >> 0x1a);
  param_2[1] = (byte)((uVar2 << 0x11) >> 0x19);
  param_2[2] = (byte)uVar2 & 0x7f;
  param_2[3] = (byte)(uVar2 >> 0x10) & 0x40;
  if (param_1 == 0) {
    bVar1 = FUN_0800e9a8(*param_2);
    *param_2 = bVar1;
    bVar1 = FUN_0800e9a8(param_2[1]);
    param_2[1] = bVar1;
    bVar1 = FUN_0800e9a8(param_2[2]);
    param_2[2] = bVar1;
  }
  return;
}


/* 0x0800ED0C | fichier +0x0CD0C | 110 octets | FUN_0800ed0c */

bool FUN_0800ed0c(uint *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  uint *puVar3;
  uint uVar4;
  
  puVar1 = DAT_0800ed7c;
  *DAT_0800ed7c = 0xca;
  *puVar1 = 0x53;
  iVar2 = FUN_0800ebb8();
  if (iVar2 != 0) {
    puVar3 = DAT_0800ed7c + -7;
    *puVar3 = DAT_0800ed7c[-7] & 0xffffffbf;
    DAT_0800ed7c[-7] = *puVar3 | *param_1;
    puVar3 = DAT_0800ed7c + -5;
    *puVar3 = param_1[2];
    DAT_0800ed7c[-5] = *puVar3 | (uint)(ushort)param_1[1] << 0x10;
    FUN_0800ec08();
  }
  *DAT_0800ed7c = 0xff;
  for (uVar4 = 0; uVar4 < 0x2ff; uVar4 = uVar4 + 1) {
  }
  return iVar2 != 0;
}


/* 0x0800ED80 | fichier +0x0CD80 | 196 octets | FUN_0800ed80 */

undefined4 FUN_0800ed80(int param_1,byte *param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  
  if ((param_1 == 0) && ((param_2[1] & 0x10) == 0x10)) {
    param_2[1] = (param_2[1] & 0xef) + 10;
  }
  if (param_1 == 0) {
    iVar3 = FUN_0800e9be(param_2[3]);
    iVar2 = FUN_0800e9be(param_2[1]);
    uVar5 = FUN_0800e9be(param_2[2]);
    uVar5 = iVar3 << 0x10 | iVar2 << 8 | uVar5 | (uint)*param_2 << 0xd;
  }
  else {
    FUN_0800e9a8(param_2[1]);
    FUN_0800e9a8(param_2[2]);
    uVar5 = (uint)param_2[3] << 0x10 | (uint)param_2[1] << 8 | (uint)param_2[2] |
            (uint)*param_2 << 0xd;
  }
  puVar1 = DAT_0800ee44;
  *DAT_0800ee44 = 0xca;
  *puVar1 = 0x53;
  iVar3 = FUN_0800ebb8();
  if (iVar3 != 0) {
    DAT_0800ee44[-8] = DAT_0800ee48 & uVar5;
    FUN_0800ec08();
    if ((DAT_0800ee44[-7] & 0x20) == 0) {
      FUN_0800ee70();
    }
  }
  *DAT_0800ee44 = 0xff;
  uVar4 = FUN_0800ee70();
  return uVar4;
}


/* 0x0800EE4C | fichier +0x0CE4C | 22 octets | FUN_0800ee4c */

void FUN_0800ee4c(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0800ee64;
  *DAT_0800ee64 = 0xca;
  *puVar1 = 0x53;
  DAT_0800ee64[-4] = param_1;
  *puVar1 = 0xff;
  return;
}


/* 0x0800EE68 | fichier +0x0CE68 | 8 octets | IRQ_3 */

void IRQ_3(void)

{
  FUN_08005168();
  return;
}


/* 0x0800EE70 | fichier +0x0CE70 | 92 octets | FUN_0800ee70 */

bool FUN_0800ee70(void)

{
  undefined4 *puVar1;
  uint *puVar2;
  int local_8;
  
  puVar1 = DAT_0800eecc;
  local_8 = 0;
  *DAT_0800eecc = 0xca;
  *puVar1 = 0x53;
  DAT_0800eecc[-6] = DAT_0800eecc[-6] & 0xffffffdf;
  do {
    local_8 = local_8 + 1;
    if (local_8 == 0x8000) break;
  } while ((DAT_0800eecc[-6] & 0x20) == 0);
  puVar2 = DAT_0800eecc + -6;
  *DAT_0800eecc = 0xff;
  return (*puVar2 & 0x20) != 0;
}


/* 0x0800EED0 | fichier +0x0CED0 | 16 octets | FUN_0800eed0 */

void FUN_0800eed0(void)

{
  FUN_0800510c();
  FUN_08005150();
  FUN_080051dc();
  return;
}


/* 0x0800EEE0 | fichier +0x0CEE0 | 128 octets | FUN_0800eee0 */

undefined4
FUN_0800eee0(undefined4 param_1,undefined2 param_2,undefined2 *param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  bool bVar3;
  undefined4 local_1c;
  
  local_1c = CONCAT13((char)((ushort)*param_3 >> 8),CONCAT12((char)*param_3,param_2));
  iVar1 = FUN_08003e72(param_1,0x3e,1,&local_1c,2);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    iVar1 = 4000;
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


/* 0x0800EF60 | fichier +0x0CF60 | 84 octets | FUN_0800ef60 */

bool FUN_0800ef60(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  bool bVar3;
  
  iVar1 = FUN_0800a380(DAT_0800efb4,param_1,0x28,param_4,param_4);
  if (iVar1 == 0) {
    iVar1 = 100;
    do {
      bVar3 = iVar1 != 0;
      iVar1 = iVar1 + -1;
    } while (bVar3);
    FUN_0800a380(DAT_0800efb4,param_1,0x28);
  }
  uVar2 = FUN_0800aa50(DAT_0800efb4,0x26);
  bVar3 = uVar2 != *(ushort *)(DAT_0800efb4 + 0x26);
  if (bVar3) {
    *(undefined2 *)(DAT_0800efb4 + 0x24) = 0;
  }
  else {
    *(undefined2 *)(DAT_0800efb4 + 0x24) = 1;
  }
  return bVar3;
}


/* 0x0800EFB8 | fichier +0x0CFB8 | 78 octets | FUN_0800efb8 */

int FUN_0800efb8(void)

{
  int iVar1;
  int iVar2;
  undefined4 in_r3;
  bool bVar3;
  
  iVar1 = FUN_0800a380(DAT_0800f008,0x20000,0x10,in_r3,in_r3);
  if (iVar1 == 0) {
    iVar1 = 100;
    do {
      bVar3 = iVar1 != 0;
      iVar1 = iVar1 + -1;
    } while (bVar3);
    iVar1 = FUN_0800a380(DAT_0800f008,0x20000);
  }
  if ((iVar1 == 1) &&
     (iVar2 = FUN_0800aa50(DAT_0800f008,0xc), *(int *)(DAT_0800f008 + 0xc) != iVar2)) {
    iVar1 = 0;
  }
  return iVar1;
}


/* 0x0800F00C | fichier +0x0D00C | 534 octets | FUN_0800f00c */

void FUN_0800f00c(void)

{
  bool bVar1;
  undefined4 *puVar2;
  int iVar3;
  byte bVar4;
  undefined2 uVar5;
  uint uVar6;
  int unaff_r4;
  undefined4 local_80;
  undefined4 uStack_7c;
  undefined4 local_64;
  undefined2 local_60;
  undefined1 local_5e;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined1 auStack_34 [8];
  undefined4 local_2c;
  undefined1 local_28;
  undefined1 uStack_27;
  undefined2 uStack_26;
  undefined2 local_24;
  ushort uStack_22;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined1 local_1a;
  ushort local_19;
  byte local_17;
  ushort local_16;
  
  bVar4 = 0;
  while ((bVar4 < 3 && (unaff_r4 = FUN_0800cb0c(&local_44), unaff_r4 != 1))) {
    bVar4 = bVar4 + 1;
  }
  *DAT_0800f224 = 0;
  uVar6 = FUN_0800aa50(&local_2c,10);
  puVar2 = DAT_0800f228;
  if ((uStack_22 == uVar6) && (unaff_r4 == 1)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (bVar1) {
    *DAT_0800f228 = local_2c;
    puVar2[1] = CONCAT22(uStack_26,CONCAT11(uStack_27,local_28));
    puVar2[2] = CONCAT22(uStack_22,local_24);
  }
  else {
    FUN_0800aa90(&local_64);
    puVar2 = DAT_0800f22c;
    *DAT_0800f22c = local_64;
    *(undefined2 *)(puVar2 + 1) = local_60;
    *(undefined1 *)((int)puVar2 + 6) = local_5e;
    local_2c = CONCAT13(*(undefined1 *)((int)DAT_0800f22c + 3),
                        CONCAT12(*(undefined1 *)(DAT_0800f22c + 1),*(byte *)((int)puVar2 + 5) + 2000
                                ));
    local_28 = *(undefined1 *)((int)DAT_0800f22c + 2);
    uStack_26 = 0;
    local_24 = 0;
    uStack_22 = FUN_0800aa50(&local_2c,10);
    FUN_080031a4(&local_80,auStack_34,0x20);
    FUN_0800cccc(local_44,uStack_40,uStack_3c,uStack_38);
    puVar2 = DAT_0800f228;
    *DAT_0800f228 = local_2c;
    puVar2[1] = CONCAT22(uStack_26,CONCAT11(uStack_27,local_28));
    puVar2[2] = CONCAT22(uStack_22,local_24);
  }
  uVar6 = FUN_0800aa50(&local_20,7);
  if ((local_19 == uVar6) && (unaff_r4 == 1)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (bVar1) {
    *(undefined2 *)(DAT_0800f230 + 7) = local_20;
    *(undefined2 *)(DAT_0800f234 + 0x15) = local_1e;
    *(undefined2 *)(DAT_0800f238 + 9) = local_1c;
    *(undefined1 *)(DAT_0800f23c + 5) = local_1a;
  }
  else {
    local_20 = 0;
    local_1c = 0;
    local_1e = 0;
    local_1a = 0x19;
    local_19 = FUN_0800aa50(&local_20,7);
    FUN_080031a4(&local_80,auStack_34,0x20);
    FUN_0800cccc(local_44,uStack_40,uStack_3c,uStack_38);
  }
  uVar6 = FUN_0800aa50(&local_17,1);
  if ((local_16 == uVar6) && (unaff_r4 == 1)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (bVar1) {
    *(byte *)(DAT_0800f230 + 2) = *(byte *)(DAT_0800f230 + 2) & 0xfd | (local_17 & 1) << 1;
  }
  bVar4 = 0;
  while ((bVar4 < 3 && (unaff_r4 = FUN_0800cbf0(&local_5c), unaff_r4 != 1))) {
    bVar4 = bVar4 + 1;
  }
  uVar6 = FUN_0800aa50(&local_5c,0x16);
  iVar3 = DAT_0800f230;
  if ((local_48._2_2_ == uVar6) && (unaff_r4 == 1)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (bVar1) {
    *(undefined4 *)(DAT_0800f230 + 9) = local_5c;
    *(undefined4 *)(iVar3 + 0xd) = local_58;
    *(undefined4 *)(iVar3 + 0x11) = local_54;
    *(undefined4 *)(iVar3 + 0x15) = local_50;
    *(undefined4 *)(iVar3 + 0x1f) = local_4c;
    *(undefined2 *)(iVar3 + 0x23) = (undefined2)local_48;
  }
  else {
    local_5c = 0;
    local_58 = 0;
    local_54 = 0x78;
    local_50 = 0;
    local_4c = 0;
    local_48 = (uint)local_48._2_2_ << 0x10;
    uVar5 = FUN_0800aa50(&local_44,0x2e);
    local_48 = CONCAT22(uVar5,(undefined2)local_48);
    local_80 = local_4c;
    uStack_7c = local_48;
    FUN_0800cd9c(local_5c,local_58,local_54,local_50);
  }
  return;
}


/* 0x0800F240 | fichier +0x0D240 | 82 octets | FUN_0800f240 */

int FUN_0800f240(void)

{
  int iVar1;
  int iVar2;
  undefined4 in_r3;
  bool bVar3;
  
  iVar1 = FUN_0800a380(DAT_0800f294,0x30000,8,in_r3,in_r3);
  if (iVar1 == 0) {
    iVar1 = 100;
    do {
      bVar3 = iVar1 != 0;
      iVar1 = iVar1 + -1;
    } while (bVar3);
    iVar1 = FUN_0800a380(DAT_0800f294,0x30000,8);
  }
  if ((iVar1 == 1) && (iVar2 = FUN_0800aa50(DAT_0800f294,4), *(int *)(DAT_0800f294 + 4) != iVar2)) {
    iVar1 = 0;
  }
  return iVar1;
}


/* 0x0800F33C | fichier +0x0D33C | 84 octets | FUN_0800f33c */

void FUN_0800f33c(void)

{
  byte *pbVar1;
  int iVar2;
  
  pbVar1 = DAT_0800f390;
  *DAT_0800f390 = *DAT_0800f390 + 1;
  if (5 < *pbVar1) {
    iVar2 = FUN_08003c60(8,0x7f,DAT_0800f394,1);
    if (iVar2 != 0) {
      *(byte *)(DAT_0800f398 + 1) = *(byte *)(DAT_0800f398 + 1) & 0xfd | (*DAT_0800f394 & 1) << 1;
      *(byte *)(DAT_0800f398 + 1) = *(byte *)(DAT_0800f398 + 1) & 0xfe | *DAT_0800f394 >> 2 & 1;
    }
    *DAT_0800f390 = 0;
  }
  return;
}


/* 0x0800F39C | fichier +0x0D39C | 202 octets | FUN_0800f39c */

undefined4 FUN_0800f39c(int param_1)

{
  byte bVar1;
  undefined2 uVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  
  iVar5 = 0;
  bVar1 = 0;
  while ((bVar1 < 3 && (iVar5 = FUN_0800cbf0(&local_2c), iVar5 != 1))) {
    bVar1 = bVar1 + 1;
  }
  if (iVar5 == 1) {
    uVar3 = FUN_0800aa50(&local_2c,0x16);
    if (local_18._2_2_ != uVar3) {
      local_2c = 0;
      local_28 = 0;
      local_24 = 0x78;
      local_20 = 0;
      local_1c = 0;
      local_18 = (uint)local_18._2_2_ << 0x10;
    }
    if (param_1 == 0xd) {
      local_2c = *(undefined4 *)(DAT_0800f468 + 9);
    }
    else if (param_1 == 0xe) {
      local_28 = *(undefined4 *)(DAT_0800f468 + 0xd);
    }
    else if (param_1 == 0xf) {
      local_24 = *(undefined4 *)(DAT_0800f468 + 0x11);
    }
    else if (param_1 == 0x10) {
      local_20 = *(undefined4 *)(DAT_0800f468 + 0x15);
    }
    else if (param_1 == 0x11) {
      local_1c = *(undefined4 *)(DAT_0800f468 + 0x1f);
    }
    else if (param_1 == 0x12) {
      local_18 = CONCAT22(local_18._2_2_,*(undefined2 *)(DAT_0800f468 + 0x23));
    }
  }
  uVar2 = FUN_0800aa50(&local_2c,0x16);
  local_18 = CONCAT22(uVar2,(undefined2)local_18);
  uVar4 = FUN_0800cd9c(local_2c,local_28,local_24,local_20,local_1c,local_18);
  return uVar4;
}


/* 0x0800F46C | fichier +0x0D46C | 182 octets | FUN_0800f46c */

undefined4 FUN_0800f46c(int param_1)

{
  byte bVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined1 auStack_68 [36];
  undefined4 local_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined1 auStack_34 [20];
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined1 local_1a;
  ushort local_19;
  
  iVar4 = 0;
  bVar1 = 0;
  while ((bVar1 < 3 && (iVar4 = FUN_0800cb0c(&local_44), iVar4 != 1))) {
    bVar1 = bVar1 + 1;
  }
  if (iVar4 == 1) {
    uVar2 = FUN_0800aa50(&local_20,7);
    if (local_19 != uVar2) {
      local_20 = 0;
      local_1c = 0;
      local_1e = 0;
      local_1a = 0x19;
    }
    if (param_1 == 9) {
      local_20 = *(undefined2 *)(DAT_0800f524 + 7);
    }
    else if (param_1 == 10) {
      local_1e = *(undefined2 *)(DAT_0800f528 + 0x15);
    }
    else if (param_1 == 0xb) {
      local_1c = *(undefined2 *)(DAT_0800f52c + 9);
    }
    else if (param_1 == 0xc) {
      local_1a = *(undefined1 *)(DAT_0800f530 + 5);
    }
  }
  local_19 = FUN_0800aa50(&local_20,7);
  FUN_080031a4(auStack_68,auStack_34,0x20);
  uVar3 = FUN_0800cccc(local_44,uStack_40,uStack_3c,uStack_38);
  return uVar3;
}


/* 0x0800F534 | fichier +0x0D534 | 152 octets | FUN_0800f534 */

void FUN_0800f534(void)

{
  undefined4 *puVar1;
  byte bVar2;
  int iVar3;
  undefined1 auStack_58 [24];
  undefined4 local_40;
  undefined2 local_3c;
  undefined1 local_3a;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined1 auStack_28 [8];
  undefined4 local_20;
  undefined1 local_1c;
  undefined1 uStack_1b;
  undefined2 uStack_1a;
  undefined2 uStack_18;
  undefined2 uStack_16;
  
  FUN_080031d6(&local_38,0x30);
  bVar2 = 0;
  while ((bVar2 < 3 && (iVar3 = FUN_0800cb0c(&local_38), iVar3 != 1))) {
    bVar2 = bVar2 + 1;
  }
  FUN_0800aa90(&local_40);
  puVar1 = DAT_0800f5cc;
  *DAT_0800f5cc = local_40;
  *(undefined2 *)(puVar1 + 1) = local_3c;
  *(undefined1 *)((int)puVar1 + 6) = local_3a;
  local_20 = CONCAT13(*(undefined1 *)((int)DAT_0800f5cc + 3),
                      CONCAT12(*(undefined1 *)(DAT_0800f5cc + 1),*(byte *)((int)puVar1 + 5) + 2000))
  ;
  local_1c = *(undefined1 *)((int)DAT_0800f5cc + 2);
  uStack_1a = 0;
  uStack_18 = 0;
  uStack_16 = FUN_0800aa50(&local_20,10);
  FUN_080031a4(auStack_58,auStack_28,0x20);
  FUN_0800cccc(local_38,uStack_34,uStack_30,uStack_2c);
  puVar1 = DAT_0800f5d0;
  *DAT_0800f5d0 = local_20;
  puVar1[1] = CONCAT22(uStack_1a,CONCAT11(uStack_1b,local_1c));
  puVar1[2] = CONCAT22(uStack_16,uStack_18);
  return;
}


/* 0x0800F5D4 | fichier +0x0D5D4 | 146 octets | FUN_0800f5d4 */

void FUN_0800f5d4(void)

{
  undefined4 *puVar1;
  byte bVar2;
  undefined2 uVar3;
  int iVar4;
  undefined1 auStack_58 [24];
  undefined4 local_40;
  undefined2 local_3c;
  undefined1 local_3a;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined1 auStack_28 [8];
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  
  FUN_080031d6(&local_38,0x30);
  for (bVar2 = 0; bVar2 < 3; bVar2 = bVar2 + 1) {
    iVar4 = FUN_0800cb0c(&local_38);
    if (iVar4 == 1) break;
  }
  FUN_0800aa90(&local_40);
  puVar1 = DAT_0800f668;
  *DAT_0800f668 = local_40;
  *(undefined2 *)(puVar1 + 1) = local_3c;
  *(undefined1 *)((int)puVar1 + 6) = local_3a;
  local_20 = CONCAT13(*(undefined1 *)((int)DAT_0800f668 + 3),
                      CONCAT12(*(undefined1 *)(DAT_0800f668 + 1),*(byte *)((int)puVar1 + 5) + 2000))
  ;
  local_1c = CONCAT31(local_1c._1_3_,*(undefined1 *)((int)DAT_0800f668 + 2));
  uVar3 = FUN_0800aa50(&local_20,10);
  local_18 = CONCAT22(uVar3,(undefined2)local_18);
  FUN_080031a4(auStack_58,auStack_28,0x20);
  FUN_0800cccc(local_38,uStack_34,uStack_30,uStack_2c);
  puVar1 = DAT_0800f66c;
  *DAT_0800f66c = local_20;
  puVar1[1] = local_1c;
  puVar1[2] = local_18;
  return;
}


/* 0x0800F670 | fichier +0x0D670 | 110 octets | FUN_0800f670 */

void FUN_0800f670(void)

{
  undefined4 *puVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  undefined1 auStack_60 [36];
  undefined4 local_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined1 auStack_2c [8];
  undefined4 local_24;
  undefined2 uStack_20;
  undefined2 local_1e;
  undefined2 uStack_1c;
  undefined2 local_1a;
  
  FUN_080031d6(&local_3c,0x30);
  bVar2 = 0;
  uVar3 = FUN_0800a938();
  if (*(uint *)((int)DAT_0800f6e0 + 6) < uVar3) {
    while ((bVar2 < 3 && (iVar4 = FUN_0800cb0c(&local_3c), iVar4 != 1))) {
      bVar2 = bVar2 + 1;
    }
    local_1e = (undefined2)uVar3;
    uStack_1c = (undefined2)(uVar3 >> 0x10);
    local_1a = FUN_0800aa50(&local_24,10);
    FUN_080031a4(auStack_60,auStack_2c,0x20);
    FUN_0800cccc(local_3c,uStack_38,uStack_34,uStack_30);
    puVar1 = DAT_0800f6e0;
    *DAT_0800f6e0 = local_24;
    puVar1[1] = CONCAT22(local_1e,uStack_20);
    puVar1[2] = CONCAT22(local_1a,uStack_1c);
  }
  return;
}


/* 0x0800F6E4 | fichier +0x0D6E4 | 36 octets | FUN_0800f6e4 */

void FUN_0800f6e4(void)

{
  int iVar1;
  
  if (((int)((uint)(ushort)*DAT_0800f708 << 0x11) < 0) && (iVar1 = FUN_0800f39c(0xe), iVar1 == 1)) {
    *DAT_0800f708 = *DAT_0800f708 & 0xffffbfff;
  }
  return;
}


/* 0x0800F70C | fichier +0x0D70C | 36 octets | FUN_0800f70c */

void FUN_0800f70c(void)

{
  int iVar1;
  
  if (((int)((uint)(ushort)*DAT_0800f730 << 0x16) < 0) && (iVar1 = FUN_0800f46c(9), iVar1 == 1)) {
    *DAT_0800f730 = *DAT_0800f730 & 0xfffffdff;
  }
  return;
}


/* 0x0800F734 | fichier +0x0D734 | 36 octets | FUN_0800f734 */

void FUN_0800f734(void)

{
  int iVar1;
  
  if (((int)((uint)(ushort)*DAT_0800f758 << 0x12) < 0) && (iVar1 = FUN_0800f39c(0xd), iVar1 == 1)) {
    *DAT_0800f758 = *DAT_0800f758 & 0xffffdfff;
  }
  return;
}


/* 0x0800F75C | fichier +0x0D75C | 36 octets | FUN_0800f75c */

void FUN_0800f75c(void)

{
  int iVar1;
  
  if (((int)(*DAT_0800f780 << 0xf) < 0) && (iVar1 = FUN_0800f39c(0x10), iVar1 == 1)) {
    *DAT_0800f780 = *DAT_0800f780 & 0xfffeffff;
  }
  return;
}


/* 0x0800F784 | fichier +0x0D784 | 36 octets | FUN_0800f784 */

void FUN_0800f784(void)

{
  int iVar1;
  
  if (((int)(*DAT_0800f7a8 << 0xe) < 0) && (iVar1 = FUN_0800f39c(0x11), iVar1 == 1)) {
    *DAT_0800f7a8 = *DAT_0800f7a8 & 0xfffdffff;
  }
  return;
}


/* 0x0800F7AC | fichier +0x0D7AC | 36 octets | FUN_0800f7ac */

void FUN_0800f7ac(void)

{
  int iVar1;
  
  if (((int)((uint)(ushort)*DAT_0800f7d0 << 0x14) < 0) && (iVar1 = FUN_0800f46c(0xb), iVar1 == 1)) {
    *DAT_0800f7d0 = *DAT_0800f7d0 & 0xfffff7ff;
  }
  return;
}


/* 0x0800F7D4 | fichier +0x0D7D4 | 36 octets | FUN_0800f7d4 */

void FUN_0800f7d4(void)

{
  int iVar1;
  
  if (((int)((uint)(ushort)*DAT_0800f7f8 << 0x10) < 0) && (iVar1 = FUN_0800f39c(0xf), iVar1 == 1)) {
    *DAT_0800f7f8 = *DAT_0800f7f8 & 0xffff7fff;
  }
  return;
}


/* 0x0800F7FC | fichier +0x0D7FC | 36 octets | FUN_0800f7fc */

void FUN_0800f7fc(void)

{
  int iVar1;
  
  if (((int)((uint)(ushort)*DAT_0800f820 << 0x13) < 0) && (iVar1 = FUN_0800f46c(0xc), iVar1 == 1)) {
    *DAT_0800f820 = *DAT_0800f820 & 0xffffefff;
  }
  return;
}


/* 0x0800F824 | fichier +0x0D824 | 36 octets | FUN_0800f824 */

void FUN_0800f824(void)

{
  int iVar1;
  
  if (((int)((uint)(ushort)*DAT_0800f848 << 0x15) < 0) && (iVar1 = FUN_0800f46c(10), iVar1 == 1)) {
    *DAT_0800f848 = *DAT_0800f848 & 0xfffffbff;
  }
  return;
}


/* 0x0800F84C | fichier +0x0D84C | 2 octets | FUN_0800f84c */

void FUN_0800f84c(void)

{
  return;
}


/* 0x0800F850 | fichier +0x0D850 | 36 octets | FUN_0800f850 */

void FUN_0800f850(void)

{
  int iVar1;
  
  if (((int)(*DAT_0800f874 << 0xd) < 0) && (iVar1 = FUN_0800f39c(0x12), iVar1 == 1)) {
    *DAT_0800f874 = *DAT_0800f874 & 0xfffbffff;
  }
  return;
}


/* 0x0800F878 | fichier +0x0D878 | 190 octets | FUN_0800f878 */

/* Sauvegarde l'horloge RTC en deux copies vérifiables après effacement des
 * deux emplacements.
 */


/* 0x0800F938 | fichier +0x0D938 | 970 octets | FUN_0800f938 */

/* Prépare des données de fonctionnement et leur intégrité avant stockage.
 */


/* 0x0800FD2C | fichier +0x0DD2C | 84 octets | FUN_0800fd2c */

uint FUN_0800fd2c(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = param_2 * param_3 + param_1;
  uVar1 = param_1;
  if ((param_1 <= param_4) && (uVar1 = uVar2, param_4 <= uVar2)) {
    if (param_2 < ((param_4 - param_1) - param_2 * ((param_4 - param_1) / param_2)) * 2) {
      uVar1 = (param_4 - param_1) / param_2 + 1;
    }
    else {
      uVar1 = (param_4 - param_1) / param_2;
    }
    if (param_3 < uVar1) {
      uVar1 = param_3;
    }
    uVar1 = param_2 * uVar1 + param_1;
  }
  return uVar1;
}


/* 0x0800FD80 | fichier +0x0DD80 | 60 octets | FUN_0800fd80 */

/* Demande une réinitialisation système avec synchronisation des accès.
 */


/* 0x0800FDC4 | fichier +0x0DDC4 | 58 octets | FUN_0800fdc4 */

/* Intervient sur des données persistantes avant une réinitialisation.
 */


/* 0x0800FE08 | fichier +0x0DE08 | 144 octets | FUN_0800fe08 */

undefined4 FUN_0800fe08(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  uint uVar2;
  undefined4 uVar3;
  char local_30 [16];
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uVar3 = 0;
  local_30[0] = '\0';
  local_30[1] = '\0';
  local_30[2] = '\0';
  local_30[3] = '\0';
  local_30[4] = '\0';
  local_30[5] = '\0';
  local_30[6] = '\0';
  local_30[7] = '\0';
  local_30[8] = '\0';
  local_30[9] = '\0';
  local_30[10] = '\0';
  local_30[0xb] = '\0';
  local_30[0xc] = '\0';
  local_30[0xd] = '\0';
  local_30[0xe] = '\0';
  local_30[0xf] = '\0';
  uStack_10._1_1_ = (char)((uint)param_1 >> 8);
  cVar1 = uStack_10._1_1_;
  uStack_10 = param_1;
  uStack_c = param_2;
  uStack_8 = param_3;
  uStack_4 = param_4;
  FUN_080031a4(local_30,DAT_0800fe98,0x10);
  local_30[0xd] = (char)((uint)*DAT_0800fe9c >> 0x10);
  local_30[0xc] = (char)((uint)*DAT_0800fe9c >> 0x18);
  local_30[0xe] = (char)((ushort)*(undefined2 *)DAT_0800fe9c >> 8);
  local_30[0xf] = *(undefined1 *)DAT_0800fe9c;
  FUN_08003ac8(local_30,0x10);
  *(undefined1 *)(DAT_0800fea0 + 10) = 0;
  if (cVar1 == '\x1d') {
    for (uVar2 = 0; uVar2 < 0x10; uVar2 = uVar2 + 1 & 0xff) {
      if (local_30[uVar2] != *(char *)((int)&uStack_10 + uVar2 + 3)) {
        *(undefined1 *)(DAT_0800fea0 + 10) = 2;
        return 0;
      }
      uVar3 = 1;
      *(undefined1 *)(DAT_0800fea0 + 10) = 1;
    }
  }
  return uVar3;
}


/* 0x0800FEA4 | fichier +0x0DEA4 | 42 octets | FUN_0800fea4 */

undefined4 FUN_0800fea4(undefined4 param_1)

{
  undefined4 uVar1;
  undefined1 local_f;
  
  uVar1 = 0;
  local_f = (char)((uint)param_1 >> 8);
  if ((local_f == '\t') || (local_f == '\v')) {
    uVar1 = 1;
    *DAT_0800fed0 = 3;
  }
  if (local_f == '\n') {
    uVar1 = 1;
    *DAT_0800fed0 = 3;
  }
  return uVar1;
}


/* 0x0800FED4 | fichier +0x0DED4 | 54 octets | FUN_0800fed4 */

bool FUN_0800fed4(uint param_1,uint param_2)

{
  undefined1 local_f;
  
  local_f = (char)(param_1 >> 8);
  if (local_f == '\x03') {
    *(uint *)(DAT_0800ff0c + 2) =
         (param_2 >> 0x10 & 0xff) +
         (param_1 & 0xff000000) + (param_2 & 0xff) * 0x10000 + (param_2 >> 8 & 0xff) * 0x100;
  }
  return local_f == '\x03';
}


/* 0x0800FF10 | fichier +0x0DF10 | 332 octets | FUN_0800ff10 */

/* Interprète des messages d'état de l'autre liaison série après contrôle de
 * la trame.
 */
