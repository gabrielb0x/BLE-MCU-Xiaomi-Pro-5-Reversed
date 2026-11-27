/* DEPRD5C, extrait classé par adresse Thumb.
 * Adresses de 0x08018000 à 0x08019FFF.
 * Les déclarations, types et avertissements du décompilateur restent visibles.
 * Voir README.md pour la cartographie et les liens vers le pseudo-C annoté.
 */

/* 0x08018040 | fichier +0x16040 | 252 octets | FUN_08018040 */

uint FUN_08018040(void)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar4;
  char cVar5;
  undefined4 uVar6;
  longlong in_d0;
  undefined4 uVar7;
  undefined8 uVar8;
  uint local_20;
  uint uStack_1c;
  undefined4 uVar3;
  
  local_20 = (uint)in_d0;
  uStack_1c = (uint)((ulonglong)in_d0 >> 0x20);
  uVar1 = (uStack_1c & 0x7fffffff) >> 0x14;
  uVar4 = uVar1 - 0x3ff;
  uVar6 = (undefined4)DAT_08018140;
  uVar2 = (undefined4)((ulonglong)DAT_08018140 >> 0x20);
  uVar7 = (undefined4)DAT_08018148;
  uVar3 = (undefined4)((ulonglong)DAT_08018148 >> 0x20);
  if (0x13 < (int)uVar4) {
    cVar5 = 0x32 < uVar4;
    if (0x33 < (int)uVar4) {
      return local_20;
    }
    uVar1 = 0xffffffff >> (uVar1 - 0x413 & 0xff);
    if ((local_20 & uVar1) == 0) {
      return local_20;
    }
    uVar8 = FUN_0800348e(local_20,uStack_1c,uVar6,uVar2);
    FUN_08003494((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),uVar7,uVar3);
    if (cVar5 != '\0') {
      return local_20;
    }
    if ((0 < (int)uStack_1c) && (uVar4 != 0x14)) {
      local_20 = (1 << (0x34 - uVar4 & 0xff)) + local_20;
    }
    return local_20 & ~uVar1;
  }
  cVar5 = '\x01';
  if ((int)uVar4 < 0) {
    uVar8 = FUN_08003346(local_20,uStack_1c,uVar6,uVar2);
    FUN_08003494((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),uVar7,uVar3);
    if (cVar5 != '\0') {
      return local_20;
    }
    if (in_d0 < 0) {
      return 0;
    }
    if (uStack_1c == 0 && local_20 == 0) {
      return local_20;
    }
  }
  else {
    if ((uStack_1c & DAT_08018154 >> (uVar4 & 0xff)) == 0 && local_20 == 0) {
      return local_20;
    }
    uVar8 = FUN_08003346(local_20,uStack_1c,uVar6,uVar2);
    FUN_08003494((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),uVar7,uVar3);
    if (cVar5 != '\0') {
      return local_20;
    }
  }
  return 0;
}


/* 0x08018168 | fichier +0x16168 | 14 octets | zero_ram_words_08018168 */

/* Transcription des instructions Thumb avec la précondition observée d'une
 * taille multiple de quatre. Le pointeur source n'est pas utilisé.
 */
void zero_ram_words_08018168(uint32_t unused_source,
                             uint32_t *destination,
                             uint32_t byte_count)
{
    (void)unused_source;
    for (; byte_count != 0; byte_count -= sizeof(*destination))
        *destination++ = 0;
}


/* 0x08018176 | fichier +0x16176 | 40 octets | FUN_08018176 */

void FUN_08018176(int param_1,int param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = 0;
  while (1 < param_4 - uVar2) {
    uVar1 = param_3;
    if (param_1 < *(short *)(param_2 + param_3 * 2)) {
      uVar1 = uVar2;
      param_4 = param_3;
    }
    param_3 = param_4 + uVar1 >> 1;
    uVar2 = uVar1;
  }
  return;
}


/* 0x0801819E | fichier +0x1619E | 40 octets | FUN_0801819e */

void FUN_0801819e(int param_1,int param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = 0;
  while (1 < param_4 - uVar2) {
    uVar1 = param_3;
    if (param_1 < *(int *)(param_2 + param_3 * 4)) {
      uVar1 = uVar2;
      param_4 = param_3;
    }
    param_3 = param_4 + uVar1 >> 1;
    uVar2 = uVar1;
  }
  return;
}


/* 0x080181C6 | fichier +0x161C6 | 36 octets | FUN_080181c6 */

int FUN_080181c6(int param_1,int param_2)

{
  int iVar1;
  
  if ((-(param_1 >> 0x1f) == -(param_2 >> 0x1f)) || (param_1 == param_2 * (param_1 / param_2))) {
    iVar1 = 0;
  }
  else {
    iVar1 = -1;
  }
  return iVar1 + param_1 / param_2;
}


/* 0x080181EA | fichier +0x161EA | 56 octets | FUN_080181ea */

uint FUN_080181ea(uint param_1,uint param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  bool bVar3;
  
  uVar1 = param_1 / param_2;
  param_1 = param_1 - param_2 * (param_1 / param_2);
  for (uVar2 = 0; uVar2 < param_3; uVar2 = uVar2 + 1) {
    bVar3 = 0x7fffffff < param_1;
    param_1 = param_1 * 2;
    uVar1 = uVar1 * 2;
    if ((bVar3) || (param_2 <= param_1)) {
      uVar1 = uVar1 + 1;
      param_1 = param_1 - param_2;
    }
  }
  return uVar1;
}


/* 0x08018222 | fichier +0x16222 | 68 octets | FUN_08018222 */

uint FUN_08018222(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = param_1;
  if ((int)param_1 < 0) {
    uVar1 = ~param_1 + 1;
  }
  uVar2 = param_2;
  if ((int)param_2 < 0) {
    uVar2 = ~param_2 + 1;
  }
  uVar3 = uVar1 / uVar2;
  if (uVar2 <= (uVar1 - uVar2 * (uVar1 / uVar2)) * 2) {
    uVar3 = uVar3 + 1;
  }
  if (-((int)param_1 >> 0x1f) != -((int)param_2 >> 0x1f)) {
    uVar3 = -uVar3;
  }
  return uVar3;
}


/* 0x08018266 | fichier +0x16266 | 34 octets | FUN_08018266 */

uint FUN_08018266(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = param_1 / param_2;
  param_1 = param_1 - param_2 * (param_1 / param_2);
  if (param_1 < 0x80000000) {
    if (param_2 <= param_1 * 2) {
      uVar1 = uVar1 + 1;
    }
  }
  else {
    uVar1 = uVar1 + 1;
  }
  return uVar1;
}


/* 0x08018288 | fichier +0x16288 | 70 octets | FUN_08018288 */

uint FUN_08018288(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  
  if (param_2 == 0) {
    if ((int)param_1 < 0) {
      uVar1 = 0x80000000;
    }
    else {
      uVar1 = 0x7fffffff;
    }
  }
  else {
    uVar1 = param_1;
    if ((int)param_1 < 0) {
      uVar1 = ~param_1 + 1;
    }
    uVar2 = param_2;
    if ((int)param_2 < 0) {
      uVar2 = ~param_2 + 1;
    }
    uVar1 = uVar1 / uVar2;
    if (-((int)param_1 >> 0x1f) != -((int)param_2 >> 0x1f)) {
      uVar1 = -uVar1;
    }
  }
  return uVar1;
}


/* 0x080182CE | fichier +0x162CE | 90 octets | FUN_080182ce */

uint FUN_080182ce(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  if (param_2 == 0) {
    if ((int)param_1 < 0) {
      uVar1 = 0x80000000;
    }
    else {
      uVar1 = 0x7fffffff;
    }
  }
  else {
    uVar2 = param_1;
    if ((int)param_1 < 0) {
      uVar2 = ~param_1 + 1;
    }
    uVar3 = param_2;
    if ((int)param_2 < 0) {
      uVar3 = ~param_2 + 1;
    }
    uVar1 = uVar2 / uVar3;
    if (uVar3 <= (uVar2 - uVar3 * (uVar2 / uVar3)) * 2) {
      uVar1 = uVar1 + 1;
    }
    if (-((int)param_1 >> 0x1f) != -((int)param_2 >> 0x1f)) {
      uVar1 = -uVar1;
    }
  }
  return uVar1;
}


/* 0x08018328 | fichier +0x16328 | 98 octets | FUN_08018328 */

uint FUN_08018328(uint param_1,uint param_2)

{
  uint uVar1;
  
  if (param_2 == 0) {
    if ((int)param_1 < 0) {
      param_1 = 0x80000000;
    }
    else {
      param_1 = 0x7fffffff;
    }
  }
  else {
    uVar1 = param_1 ^ param_2;
    if ((int)param_1 < 0) {
      param_1 = ~param_1 + 1;
    }
    if ((int)param_2 < 0) {
      param_2 = ~param_2 + 1;
    }
    param_1 = param_1 / param_2;
    if (((int)uVar1 < 0) || (param_1 < 0x7fffffff)) {
      if (((int)uVar1 < 0) && (0x7fffffff < param_1)) {
        param_1 = 0x80000000;
      }
      else if ((int)uVar1 < 0) {
        param_1 = -param_1;
      }
    }
    else {
      param_1 = 0x7fffffff;
    }
  }
  return param_1;
}


/* 0x0801838A | fichier +0x1638A | 42 octets | FUN_0801838a */

uint FUN_0801838a(uint param_1,uint param_2)

{
  uint uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = param_1 / param_2;
    param_1 = param_1 - param_2 * (param_1 / param_2);
    if (param_1 < 0x80000000) {
      if (param_2 <= param_1 * 2) {
        uVar1 = uVar1 + 1;
      }
    }
    else {
      uVar1 = uVar1 + 1;
    }
  }
  return uVar1;
}


/* 0x080183B4 | fichier +0x163B4 | 76 octets | FUN_080183b4 */

void FUN_080183b4(int param_1)

{
  if (param_1 == DAT_08018400) {
    FUN_0800e6a4(4,1);
  }
  else if (param_1 == DAT_08018404) {
    FUN_0800e6a4(8,1);
  }
  else if (param_1 == DAT_08018408) {
    FUN_0800e6a4(0x10,1);
  }
  else if (param_1 == DAT_0801840c) {
    FUN_0800e6a4(0x20,1);
  }
  FUN_0800e6a4(1);
  return;
}


/* 0x08018410 | fichier +0x16410 | 94 octets | FUN_08018410 */

undefined8 FUN_08018410(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 local_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  
  local_20 = DAT_08018470;
  uStack_1c = DAT_08018474;
  uStack_18 = DAT_08018478;
  iVar1 = 0;
  for (uVar2 = 0; (int)uVar2 < param_2 + -1; uVar2 = uVar2 + 1 & 0xff) {
    iVar1 = iVar1 + (uint)*(byte *)((int)&local_20 + uVar2);
  }
  iVar1 = iVar1 + param_3;
  if (2 < param_2) {
    if ((param_1 == ((int)(param_1 + ((uint)(param_1 >> 0x1f) >> 0x1e)) >> 2) * 4) &&
       ((param_1 != (param_1 / 100) * 100 || (param_1 == (param_1 / 400) * 400)))) {
      iVar3 = 1;
    }
    else {
      iVar3 = 0;
    }
    iVar1 = iVar1 + iVar3;
  }
  return CONCAT44(DAT_08018470,iVar1);
}


/* 0x0801847C | fichier +0x1647C | 86 octets | FUN_0801847c */

int FUN_0801847c(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  
  if ((((param_1 < 2000) && (2999 < param_1)) || (param_2 < 1)) ||
     (((0xc < param_2 || (param_3 < 1)) || ((0x1f < param_3 || (0x17 < param_4)))))) {
    param_4 = 0;
  }
  else {
    iVar1 = FUN_08018410(param_1,param_2,param_3);
    param_4 = param_4 + (iVar1 + -1) * 0x18;
  }
  return param_4;
}


/* 0x080184D4 | fichier +0x164D4 | 8 octets | FUN_080184d4 */

undefined4 FUN_080184d4(void)

{
  return *(undefined4 *)(DAT_080184dc + 0x17);
}


/* 0x080184E0 | fichier +0x164E0 | 8 octets | FUN_080184e0 */

undefined4 FUN_080184e0(void)

{
  return *(undefined4 *)(DAT_080184e8 + 0x1b);
}


/* 0x080184EC | fichier +0x164EC | 8 octets | FUN_080184ec */

undefined4 FUN_080184ec(void)

{
  return *(undefined4 *)(DAT_080184f4 + 0x2f);
}


/* 0x080184F8 | fichier +0x164F8 | 8 octets | FUN_080184f8 */

int FUN_080184f8(void)

{
  return (int)*(short *)(DAT_08018500 + 0x20);
}


/* 0x08018504 | fichier +0x16504 | 8 octets | FUN_08018504 */

undefined2 FUN_08018504(void)

{
  return *(undefined2 *)(DAT_0801850c + 0x27);
}


/* 0x08018510 | fichier +0x16510 | 8 octets | FUN_08018510 */

undefined1 FUN_08018510(void)

{
  return *(undefined1 *)(DAT_08018518 + 0x22);
}


/* 0x0801851C | fichier +0x1651C | 6 octets | FUN_0801851c */

undefined4 FUN_0801851c(void)

{
  return *(undefined4 *)(DAT_08018524 + 0x34);
}


/* 0x08018528 | fichier +0x16528 | 8 octets | FUN_08018528 */

undefined4 FUN_08018528(void)

{
  return *(undefined4 *)(DAT_08018530 + 0x12);
}


/* 0x08018534 | fichier +0x16534 | 8 octets | FUN_08018534 */

undefined4 FUN_08018534(void)

{
  return *(undefined4 *)(DAT_0801853c + 10);
}


/* 0x08018540 | fichier +0x16540 | 8 octets | FUN_08018540 */

undefined4 FUN_08018540(void)

{
  return *(undefined4 *)(DAT_08018548 + 0xe);
}


/* 0x0801854C | fichier +0x1654C | 8 octets | FUN_0801854c */

undefined4 FUN_0801854c(void)

{
  return *(undefined4 *)(DAT_08018554 + 6);
}


/* 0x08018558 | fichier +0x16558 | 8 octets | FUN_08018558 */

int FUN_08018558(void)

{
  return (int)*(short *)(DAT_08018560 + 1);
}


/* 0x08018564 | fichier +0x16564 | 8 octets | FUN_08018564 */

undefined2 FUN_08018564(void)

{
  return *(undefined2 *)(DAT_0801856c + 0x3d);
}


/* 0x08018570 | fichier +0x16570 | 8 octets | FUN_08018570 */

int FUN_08018570(void)

{
  return (int)*(short *)(DAT_08018578 + 0x24);
}


/* 0x0801857C | fichier +0x1657C | 8 octets | FUN_0801857c */

undefined2 FUN_0801857c(void)

{
  return *(undefined2 *)(DAT_08018584 + 3);
}


/* 0x08018588 | fichier +0x16588 | 558 octets | FUN_08018588 */

uint FUN_08018588(int *param_1,int *param_2,int param_3,int param_4)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  iVar2 = param_1[1] * *(int *)(param_4 + 4) + param_1[2] * *(int *)(param_4 + 8) + *param_1;
  uVar1 = *(ushort *)(param_3 + (iVar2 + 1) * 2);
  if (uVar1 < *(ushort *)(param_3 + iVar2 * 2)) {
    uVar4 = (uint)*(ushort *)(param_3 + iVar2 * 2) -
            ((uint)(ushort)(*(short *)(param_3 + iVar2 * 2) - uVar1) * *param_2 >> 0x10);
  }
  else {
    uVar4 = (uint)*(ushort *)(param_3 + iVar2 * 2) +
            ((uint)(ushort)(uVar1 - *(short *)(param_3 + iVar2 * 2)) * *param_2 >> 0x10);
  }
  uVar4 = uVar4 & 0xffff;
  iVar3 = *(int *)(param_4 + 4) + iVar2;
  uVar1 = *(ushort *)(param_3 + (iVar3 + 1) * 2);
  if (uVar1 < *(ushort *)(param_3 + iVar3 * 2)) {
    uVar5 = (uint)*(ushort *)(param_3 + iVar3 * 2) -
            ((uint)(ushort)(*(short *)(param_3 + iVar3 * 2) - uVar1) * *param_2 >> 0x10);
  }
  else {
    uVar5 = (uint)*(ushort *)(param_3 + iVar3 * 2) +
            ((uint)(ushort)(uVar1 - *(short *)(param_3 + iVar3 * 2)) * *param_2 >> 0x10);
  }
  uVar5 = uVar5 & 0xffff;
  if (uVar5 < uVar4) {
    uVar5 = -((uVar4 - uVar5 & 0xffff) * param_2[1] >> 0x10);
  }
  else {
    uVar5 = (uVar5 - uVar4 & 0xffff) * param_2[1] >> 0x10;
  }
  uVar4 = uVar4 + uVar5 & 0xffff;
  iVar2 = iVar2 + *(int *)(param_4 + 8);
  uVar1 = *(ushort *)(param_3 + (iVar2 + 1) * 2);
  if (uVar1 < *(ushort *)(param_3 + iVar2 * 2)) {
    uVar5 = (uint)*(ushort *)(param_3 + iVar2 * 2) -
            ((uint)(ushort)(*(short *)(param_3 + iVar2 * 2) - uVar1) * *param_2 >> 0x10);
  }
  else {
    uVar5 = (uint)*(ushort *)(param_3 + iVar2 * 2) +
            ((uint)(ushort)(uVar1 - *(short *)(param_3 + iVar2 * 2)) * *param_2 >> 0x10);
  }
  uVar5 = uVar5 & 0xffff;
  iVar2 = *(int *)(param_4 + 4) + iVar2;
  uVar1 = *(ushort *)(param_3 + (iVar2 + 1) * 2);
  if (uVar1 < *(ushort *)(param_3 + iVar2 * 2)) {
    uVar6 = (uint)*(ushort *)(param_3 + iVar2 * 2) -
            ((uint)(ushort)(*(short *)(param_3 + iVar2 * 2) - uVar1) * *param_2 >> 0x10);
  }
  else {
    uVar6 = (uint)*(ushort *)(param_3 + iVar2 * 2) +
            ((uint)(ushort)(uVar1 - *(short *)(param_3 + iVar2 * 2)) * *param_2 >> 0x10);
  }
  uVar6 = uVar6 & 0xffff;
  if (uVar6 < uVar5) {
    uVar6 = -((uVar5 - uVar6 & 0xffff) * param_2[1] >> 0x10);
  }
  else {
    uVar6 = (uVar6 - uVar5 & 0xffff) * param_2[1] >> 0x10;
  }
  uVar5 = uVar5 + uVar6 & 0xffff;
  if (uVar5 < uVar4) {
    uVar5 = -((uVar4 - uVar5 & 0xffff) * param_2[2] >> 0x10);
  }
  else {
    uVar5 = (uVar5 - uVar4 & 0xffff) * param_2[2] >> 0x10;
  }
  return uVar4 + uVar5 & 0xffff;
}


/* 0x080187B6 | fichier +0x167B6 | 202 octets | FUN_080187b6 */

uint FUN_080187b6(int param_1,short *param_2,int param_3,uint param_4)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  if (*param_2 < param_1) {
    if (param_1 < param_2[param_4]) {
      uVar2 = 0;
      uVar4 = param_4;
      while (uVar4 = uVar4 >> 1, 1 < param_4 - uVar2) {
        uVar3 = uVar4;
        if (param_1 < param_2[uVar4]) {
          uVar3 = uVar2;
          param_4 = uVar4;
        }
        uVar4 = param_4 + uVar3;
        uVar2 = uVar3;
      }
      uVar4 = ((param_1 - (uint)(ushort)param_2[uVar2] & 0xffff) << 8) /
              ((uint)(ushort)param_2[uVar2 + 1] - (uint)(ushort)param_2[uVar2] & 0xffff) & 0xffff;
    }
    else {
      uVar2 = param_4 - 1;
      uVar4 = 0x100;
    }
  }
  else {
    uVar2 = 0;
    uVar4 = 0;
  }
  bVar1 = *(byte *)(param_3 + uVar2 + 1);
  if (bVar1 < *(byte *)(param_3 + uVar2)) {
    uVar2 = (uint)*(byte *)(param_3 + uVar2) -
            ((byte)(*(char *)(param_3 + uVar2) - bVar1) * uVar4 >> 8);
  }
  else {
    uVar2 = (uint)*(byte *)(param_3 + uVar2) +
            ((byte)(bVar1 - *(char *)(param_3 + uVar2)) * uVar4 >> 8);
  }
  return uVar2 & 0xff;
}


/* 0x08018880 | fichier +0x16880 | 184 octets | FUN_08018880 */

int FUN_08018880(int param_1,short *param_2,int param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  
  if (*param_2 < param_1) {
    if (param_1 < param_2[param_4]) {
      uVar1 = 0;
      uVar6 = param_4;
      uVar4 = param_4;
      while (uVar4 = uVar4 >> 1, 1 < uVar6 - uVar1) {
        uVar2 = uVar4;
        if (param_1 < param_2[uVar4]) {
          uVar2 = uVar1;
          uVar6 = uVar4;
        }
        uVar4 = uVar6 + uVar2;
        uVar1 = uVar2;
      }
      uVar3 = FUN_080181ea((param_1 - (uint)(ushort)param_2[uVar1]) * 0x10000,
                           param_2[uVar1 + 1] - param_2[uVar1],0xf,param_2[uVar1],param_4);
    }
    else {
      uVar1 = param_4 - 1;
      uVar3 = 0x80000000;
    }
  }
  else {
    uVar1 = 0;
    uVar3 = 0;
  }
  iVar5 = *(int *)(param_3 + (uVar1 + 1) * 4);
  if (iVar5 < *(int *)(param_3 + uVar1 * 4)) {
    iVar5 = FUN_0801912c(uVar3,*(int *)(param_3 + uVar1 * 4) - iVar5,0x1f);
    iVar5 = *(int *)(param_3 + uVar1 * 4) - iVar5;
  }
  else {
    iVar5 = FUN_0801912c(uVar3,iVar5 - *(int *)(param_3 + uVar1 * 4),0x1f);
    iVar5 = iVar5 + *(int *)(param_3 + uVar1 * 4);
  }
  return iVar5;
}


/* 0x08018938 | fichier +0x16938 | 184 octets | FUN_08018938 */

int FUN_08018938(int param_1,short *param_2,int param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  
  if (*param_2 < param_1) {
    if (param_1 < param_2[param_4]) {
      uVar2 = 0;
      uVar5 = param_4;
      while (uVar5 = uVar5 >> 1, 1 < param_4 - uVar2) {
        uVar3 = uVar5;
        if (param_1 < param_2[uVar5]) {
          uVar3 = uVar2;
          param_4 = uVar5;
        }
        uVar5 = param_4 + uVar3;
        uVar2 = uVar3;
      }
      uVar4 = FUN_080181ea((param_1 - (uint)(ushort)param_2[uVar2]) * 0x10000,
                           param_2[uVar2 + 1] - param_2[uVar2],0xf);
    }
    else {
      uVar2 = param_4 - 1;
      uVar4 = 0x80000000;
    }
  }
  else {
    uVar2 = 0;
    uVar4 = 0;
  }
  uVar5 = *(uint *)(param_3 + (uVar2 + 1) * 4);
  if (uVar5 < *(uint *)(param_3 + uVar2 * 4)) {
    iVar1 = FUN_0801912c(uVar4,*(int *)(param_3 + uVar2 * 4) - uVar5,0x1f);
    iVar1 = *(int *)(param_3 + uVar2 * 4) - iVar1;
  }
  else {
    iVar1 = FUN_0801912c(uVar4,uVar5 - *(int *)(param_3 + uVar2 * 4),0x1f);
    iVar1 = iVar1 + *(int *)(param_3 + uVar2 * 4);
  }
  return iVar1;
}


/* 0x080189F0 | fichier +0x169F0 | 178 octets | FUN_080189f0 */

uint FUN_080189f0(int param_1,int *param_2,int param_3,uint param_4)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  if (*param_2 < param_1) {
    if (param_1 < param_2[param_4]) {
      uVar2 = 0;
      uVar6 = param_4;
      uVar5 = param_4;
      while (uVar5 = uVar5 >> 1, 1 < uVar6 - uVar2) {
        uVar3 = uVar5;
        if (param_1 < param_2[uVar5]) {
          uVar3 = uVar2;
          uVar6 = uVar5;
        }
        uVar5 = uVar6 + uVar3;
        uVar2 = uVar3;
      }
      iVar4 = FUN_080181ea(param_1 - param_2[uVar2],param_2[uVar2 + 1] - param_2[uVar2],0x10,
                           param_2[uVar2],param_4);
    }
    else {
      uVar2 = param_4 - 1;
      iVar4 = 0x10000;
    }
  }
  else {
    uVar2 = 0;
    iVar4 = 0;
  }
  uVar1 = *(ushort *)(param_3 + (uVar2 + 1) * 2);
  if (uVar1 < *(ushort *)(param_3 + uVar2 * 2)) {
    uVar2 = (uint)*(ushort *)(param_3 + uVar2 * 2) -
            (iVar4 * (uint)(ushort)(*(short *)(param_3 + uVar2 * 2) - uVar1) >> 0x10);
  }
  else {
    uVar2 = (uint)*(ushort *)(param_3 + uVar2 * 2) +
            (iVar4 * (uint)(ushort)(uVar1 - *(short *)(param_3 + uVar2 * 2)) >> 0x10);
  }
  return uVar2 & 0xffff;
}


/* 0x08018AA2 | fichier +0x16AA2 | 128 octets | FUN_08018aa2 */

int FUN_08018aa2(int param_1,ushort *param_2,int param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  if ((int)(uint)*param_2 < param_1) {
    if (param_1 < (int)(uint)param_2[param_4]) {
      uVar1 = 0;
      uVar3 = param_4;
      while (uVar3 = uVar3 >> 1, 1 < param_4 - uVar1) {
        uVar2 = uVar3;
        if (param_1 < (int)(uint)param_2[uVar3]) {
          uVar2 = uVar1;
          param_4 = uVar3;
        }
        uVar3 = param_4 + uVar2;
        uVar1 = uVar2;
      }
      uVar3 = ((param_1 - (uint)param_2[uVar1]) * 0x10000) /
              ((uint)param_2[uVar1 + 1] - (uint)param_2[uVar1] & 0xffff);
    }
    else {
      uVar1 = param_4 - 1;
      uVar3 = 0x10000;
    }
  }
  else {
    uVar1 = 0;
    uVar3 = 0;
  }
  return (int)(short)(*(short *)(param_3 + uVar1 * 2) +
                     (short)(uVar3 * ((int)*(short *)(param_3 + (uVar1 + 1) * 2) -
                                     (int)*(short *)(param_3 + uVar1 * 2)) >> 0x10));
}


/* 0x08018B22 | fichier +0x16B22 | 178 octets | FUN_08018b22 */

uint FUN_08018b22(uint param_1,uint *param_2,int param_3,uint param_4)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  if (*param_2 < param_1) {
    if (param_1 < param_2[param_4]) {
      uVar2 = 0;
      uVar6 = param_4;
      uVar5 = param_4;
      while (uVar5 = uVar5 >> 1, 1 < uVar6 - uVar2) {
        uVar3 = uVar5;
        if (param_1 < param_2[uVar5]) {
          uVar3 = uVar2;
          uVar6 = uVar5;
        }
        uVar5 = uVar6 + uVar3;
        uVar2 = uVar3;
      }
      iVar4 = FUN_080181ea(param_1 - param_2[uVar2],param_2[uVar2 + 1] - param_2[uVar2],0x10,
                           param_2[uVar2],param_4);
    }
    else {
      uVar2 = param_4 - 1;
      iVar4 = 0x10000;
    }
  }
  else {
    uVar2 = 0;
    iVar4 = 0;
  }
  uVar1 = *(ushort *)(param_3 + (uVar2 + 1) * 2);
  if (uVar1 < *(ushort *)(param_3 + uVar2 * 2)) {
    uVar2 = (uint)*(ushort *)(param_3 + uVar2 * 2) -
            (iVar4 * (uint)(ushort)(*(short *)(param_3 + uVar2 * 2) - uVar1) >> 0x10);
  }
  else {
    uVar2 = (uint)*(ushort *)(param_3 + uVar2 * 2) +
            (iVar4 * (uint)(ushort)(uVar1 - *(short *)(param_3 + uVar2 * 2)) >> 0x10);
  }
  return uVar2 & 0xffff;
}


/* 0x08018BD4 | fichier +0x16BD4 | 442 octets | FUN_08018bd4 */

uint FUN_08018bd4(int param_1,int param_2,short *param_3,int *param_4,int param_5,uint *param_6,
                 int param_7)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint local_4c;
  uint local_38;
  
  if (*param_3 < param_1) {
    if (param_1 < param_3[*param_6]) {
      uVar5 = *param_6;
      uVar7 = *param_6;
      uVar4 = 0;
      while (uVar5 = uVar5 >> 1, 1 < uVar7 - uVar4) {
        uVar9 = uVar5;
        if (param_1 < param_3[uVar5]) {
          uVar9 = uVar4;
          uVar7 = uVar5;
        }
        uVar5 = uVar7 + uVar9;
        uVar4 = uVar9;
      }
      uVar7 = ((param_1 - (uint)(ushort)param_3[uVar4]) * 0x10000) /
              ((uint)(ushort)param_3[uVar4 + 1] - (uint)(ushort)param_3[uVar4] & 0xffff);
    }
    else {
      uVar4 = *param_6 - 1;
      uVar7 = 0x10000;
    }
  }
  else {
    uVar4 = 0;
    uVar7 = 0;
  }
  if (*param_4 < param_2) {
    if (param_2 < param_4[param_6[1]]) {
      uVar2 = param_6[1];
      uVar9 = param_6[1];
      uVar5 = 0;
      while (uVar2 = uVar2 >> 1, 1 < uVar9 - uVar5) {
        uVar6 = uVar2;
        if (param_2 < param_4[uVar2]) {
          uVar6 = uVar5;
          uVar9 = uVar2;
        }
        uVar2 = uVar9 + uVar6;
        uVar5 = uVar6;
      }
      iVar8 = FUN_080181ea(param_2 - param_4[uVar5],param_4[uVar5 + 1] - param_4[uVar5],0x10);
    }
    else {
      uVar5 = param_6[1] - 1;
      iVar8 = 0x10000;
    }
  }
  else {
    uVar5 = 0;
    iVar8 = 0;
  }
  iVar3 = uVar5 * param_7 + uVar4;
  uVar1 = *(ushort *)(param_5 + (iVar3 + 1) * 2);
  if (uVar1 < *(ushort *)(param_5 + iVar3 * 2)) {
    local_4c = (uint)*(ushort *)(param_5 + iVar3 * 2) -
               (uVar7 * (ushort)(*(short *)(param_5 + iVar3 * 2) - uVar1) >> 0x10);
  }
  else {
    local_4c = (uint)*(ushort *)(param_5 + iVar3 * 2) +
               (uVar7 * (ushort)(uVar1 - *(short *)(param_5 + iVar3 * 2)) >> 0x10);
  }
  local_4c = local_4c & 0xffff;
  iVar3 = iVar3 + param_7;
  uVar1 = *(ushort *)(param_5 + (iVar3 + 1) * 2);
  if (uVar1 < *(ushort *)(param_5 + iVar3 * 2)) {
    uVar4 = (uint)*(ushort *)(param_5 + iVar3 * 2) -
            (uVar7 * (ushort)(*(short *)(param_5 + iVar3 * 2) - uVar1) >> 0x10);
  }
  else {
    uVar4 = (uint)*(ushort *)(param_5 + iVar3 * 2) +
            (uVar7 * (ushort)(uVar1 - *(short *)(param_5 + iVar3 * 2)) >> 0x10);
  }
  uVar4 = uVar4 & 0xffff;
  if (uVar4 < local_4c) {
    uVar4 = -(iVar8 * (local_4c - uVar4 & 0xffff) >> 0x10);
  }
  else {
    uVar4 = iVar8 * (uVar4 - local_4c & 0xffff) >> 0x10;
  }
  local_38 = local_4c + uVar4 & 0xffff;
  return local_38;
}


/* 0x08018D8E | fichier +0x16D8E | 436 octets | FUN_08018d8e */

uint FUN_08018d8e(int param_1,int param_2,int *param_3,int *param_4,int param_5,uint *param_6,
                 int param_7)

{
  byte bVar1;
  ushort uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint local_4c;
  uint local_3c;
  uint local_38;
  
  if (*param_3 < param_1) {
    if (param_1 < param_3[*param_6]) {
      uVar4 = *param_6;
      local_4c = *param_6;
      uVar6 = 0;
      while (uVar4 = uVar4 >> 1, 1 < local_4c - uVar6) {
        uVar7 = uVar4;
        if (param_1 < param_3[uVar4]) {
          uVar7 = uVar6;
          local_4c = uVar4;
        }
        uVar4 = local_4c + uVar7;
        uVar6 = uVar7;
      }
      uVar2 = FUN_080181ea(param_1 - param_3[uVar6],param_3[uVar6 + 1] - param_3[uVar6],8);
      local_3c = (uint)uVar2;
    }
    else {
      uVar6 = *param_6 - 1;
      local_3c = 0x100;
    }
  }
  else {
    uVar6 = 0;
    local_3c = 0;
  }
  uVar4 = local_3c;
  if (*param_4 < param_2) {
    if (param_2 < param_4[param_6[1]]) {
      uVar3 = param_6[1];
      local_4c = param_6[1];
      uVar7 = 0;
      while (uVar3 = uVar3 >> 1, 1 < local_4c - uVar7) {
        uVar8 = uVar3;
        if (param_2 < param_4[uVar3]) {
          uVar8 = uVar7;
          local_4c = uVar3;
        }
        uVar3 = local_4c + uVar8;
        uVar7 = uVar8;
      }
      uVar2 = FUN_080181ea(param_2 - param_4[uVar7],param_4[uVar7 + 1] - param_4[uVar7],8);
      local_3c = (uint)uVar2;
    }
    else {
      uVar7 = param_6[1] - 1;
      local_3c = 0x100;
    }
  }
  else {
    uVar7 = 0;
    local_3c = 0;
  }
  iVar5 = uVar7 * param_7 + uVar6;
  bVar1 = *(byte *)(param_5 + iVar5 + 1);
  if (bVar1 < *(byte *)(param_5 + iVar5)) {
    uVar6 = (uint)*(byte *)(param_5 + iVar5) -
            (uVar4 * (byte)(*(char *)(param_5 + iVar5) - bVar1) >> 8);
  }
  else {
    uVar6 = (uint)*(byte *)(param_5 + iVar5) +
            (uVar4 * (byte)(bVar1 - *(char *)(param_5 + iVar5)) >> 8);
  }
  uVar6 = uVar6 & 0xff;
  iVar5 = iVar5 + param_7;
  bVar1 = *(byte *)(param_5 + iVar5 + 1);
  if (bVar1 < *(byte *)(param_5 + iVar5)) {
    uVar4 = (uint)*(byte *)(param_5 + iVar5) -
            (uVar4 * (byte)(*(char *)(param_5 + iVar5) - bVar1) >> 8);
  }
  else {
    uVar4 = (uint)*(byte *)(param_5 + iVar5) +
            (uVar4 * (byte)(bVar1 - *(char *)(param_5 + iVar5)) >> 8);
  }
  uVar4 = uVar4 & 0xff;
  if (uVar4 < uVar6) {
    uVar4 = -(local_3c * (uVar6 - uVar4 & 0xff) >> 8);
  }
  else {
    uVar4 = local_3c * (uVar4 - uVar6 & 0xff) >> 8;
  }
  local_38 = uVar6 + uVar4 & 0xff;
  return local_38;
}


/* 0x08018F42 | fichier +0x16F42 | 156 octets | FUN_08018f42 */

undefined1
FUN_08018f42(int param_1,int param_2,int *param_3,short *param_4,int param_5,uint *param_6,
            int param_7)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  if (*param_3 < param_1) {
    if (param_1 < param_3[*param_6]) {
      uVar5 = *param_6;
      uVar3 = *param_6;
      uVar2 = 0;
      while (uVar5 = uVar5 >> 1, 1 < uVar3 - uVar2) {
        uVar1 = uVar5;
        if (param_1 < param_3[uVar5]) {
          uVar1 = uVar2;
          uVar3 = uVar5;
        }
        uVar5 = uVar3 + uVar1;
        uVar2 = uVar1;
      }
    }
    else {
      uVar2 = *param_6;
    }
  }
  else {
    uVar2 = 0;
  }
  if (*param_4 < param_2) {
    if (param_2 < param_4[param_6[1]]) {
      uVar1 = param_6[1];
      uVar5 = param_6[1];
      uVar3 = 0;
      while (uVar1 = uVar1 >> 1, 1 < uVar5 - uVar3) {
        uVar4 = uVar1;
        if (param_2 < param_4[uVar1]) {
          uVar4 = uVar3;
          uVar5 = uVar1;
        }
        uVar1 = uVar5 + uVar4;
        uVar3 = uVar4;
      }
    }
    else {
      uVar3 = param_6[1];
    }
  }
  else {
    uVar3 = 0;
  }
  return *(undefined1 *)(param_5 + uVar3 * param_7 + uVar2);
}


/* 0x08018FDE | fichier +0x16FDE | 156 octets | FUN_08018fde */

int FUN_08018fde(int param_1,int param_2,ushort *param_3,short *param_4,int param_5,uint *param_6,
                int param_7)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  if ((int)(uint)*param_3 < param_1) {
    if (param_1 < (int)(uint)param_3[*param_6]) {
      uVar5 = *param_6;
      uVar3 = *param_6;
      uVar2 = 0;
      while (uVar5 = uVar5 >> 1, 1 < uVar3 - uVar2) {
        uVar1 = uVar5;
        if (param_1 < (int)(uint)param_3[uVar5]) {
          uVar1 = uVar2;
          uVar3 = uVar5;
        }
        uVar5 = uVar3 + uVar1;
        uVar2 = uVar1;
      }
    }
    else {
      uVar2 = *param_6;
    }
  }
  else {
    uVar2 = 0;
  }
  if (*param_4 < param_2) {
    if (param_2 < param_4[param_6[1]]) {
      uVar1 = param_6[1];
      uVar5 = param_6[1];
      uVar3 = 0;
      while (uVar1 = uVar1 >> 1, 1 < uVar5 - uVar3) {
        uVar4 = uVar1;
        if (param_2 < param_4[uVar1]) {
          uVar4 = uVar3;
          uVar5 = uVar1;
        }
        uVar1 = uVar5 + uVar4;
        uVar3 = uVar4;
      }
    }
    else {
      uVar3 = param_6[1];
    }
  }
  else {
    uVar3 = 0;
  }
  return (int)*(short *)(param_5 + (uVar3 * param_7 + uVar2) * 2);
}


/* 0x0801907A | fichier +0x1707A | 26 octets | Runtime_Entry */

void Runtime_Entry(void)

{
  FUN_0800ba44();
  FUN_080056f4();
  FUN_08005034();
  FUN_08003df4();
  do {
    FUN_08006cbc(0);
  } while( true );
}


/* 0x08019094 | fichier +0x17094 | 76 octets | FUN_08019094 */

uint FUN_08019094(undefined4 param_1,undefined4 param_2,uint param_3,int param_4)

{
  uint local_18;
  int local_14;
  
  local_18 = param_3;
  local_14 = param_4;
  FUN_08019170(param_1,param_2,&local_14,&local_18);
  if ((local_14 < 1) && ((local_14 != 0 || (local_18 < 0x80000000)))) {
    if ((local_14 < -1) || ((local_14 == -1 && (local_18 < 0x80000000)))) {
      local_18 = 0x80000000;
    }
  }
  else {
    local_18 = 0x7fffffff;
  }
  return local_18;
}


/* 0x080190E0 | fichier +0x170E0 | 76 octets | FUN_080190e0 */

uint FUN_080190e0(undefined4 param_1,undefined4 param_2,uint param_3,int param_4)

{
  uint local_18;
  int local_14;
  
  local_18 = param_3;
  local_14 = param_4;
  FUN_08019214(param_1,param_2,&local_14,&local_18);
  if ((local_14 < 1) && ((local_14 != 0 || (local_18 < 0x80000000)))) {
    if ((local_14 < -1) || ((local_14 == -1 && (local_18 < 0x80000000)))) {
      local_18 = 0x80000000;
    }
  }
  else {
    local_18 = 0x7fffffff;
  }
  return local_18;
}


/* 0x0801912C | fichier +0x1712C | 36 octets | FUN_0801912c */

uint FUN_0801912c(undefined4 param_1,undefined4 param_2,uint param_3,uint param_4)

{
  uint local_18;
  uint local_14;
  
  local_18 = param_3;
  local_14 = param_4;
  FUN_080192b8(param_1,param_2,&local_18,&local_14);
  return local_18 << (0x20 - param_3 & 0xff) | local_14 >> (param_3 & 0xff);
}


/* 0x08019150 | fichier +0x17150 | 32 octets | FUN_08019150 */

undefined4 FUN_08019150(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  int local_18;
  undefined4 local_14;
  
  local_18 = param_3;
  local_14 = param_4;
  FUN_080192b8(param_1,param_2,&local_18,&local_14);
  if (local_18 != 0) {
    local_14 = 0xffffffff;
  }
  return local_14;
}


/* 0x08019170 | fichier +0x17170 | 164 octets | FUN_08019170 */

void FUN_08019170(uint param_1,uint param_2,uint *param_3,uint *param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  uVar5 = param_1;
  if ((int)param_1 < 0) {
    uVar5 = ~param_1 + 1;
  }
  uVar6 = param_2;
  if ((int)param_2 < 0) {
    uVar6 = ~param_2 + 1;
  }
  uVar4 = (uVar5 >> 0x10) * (uVar6 & 0xffff);
  uVar7 = (uVar5 & 0xffff) * (uVar6 >> 0x10);
  uVar1 = (uVar5 & 0xffff) * (uVar6 & 0xffff);
  uVar2 = uVar1 + uVar7 * 0x10000;
  uVar1 = (uint)(uVar2 < uVar1);
  uVar3 = uVar2 + uVar4 * 0x10000;
  if (uVar3 < uVar2) {
    uVar1 = uVar1 + 1;
  }
  uVar1 = (uVar5 >> 0x10) * (uVar6 >> 0x10) + (uVar7 >> 0x10) + (uVar4 >> 0x10) + uVar1;
  if (((param_1 != 0) && (param_2 != 0)) && (0 < (int)param_1 != 0 < (int)param_2)) {
    uVar1 = ~uVar1;
    uVar3 = ~uVar3 + 1;
    if (uVar3 == 0) {
      uVar1 = uVar1 + 1;
    }
  }
  *param_3 = uVar1;
  *param_4 = uVar3;
  return;
}


/* 0x08019214 | fichier +0x17214 | 164 octets | FUN_08019214 */

void FUN_08019214(uint param_1,uint param_2,uint *param_3,uint *param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  uVar5 = param_1;
  if ((int)param_1 < 0) {
    uVar5 = ~param_1 + 1;
  }
  uVar6 = param_2;
  if ((int)param_2 < 0) {
    uVar6 = ~param_2 + 1;
  }
  uVar4 = (uVar5 >> 0x10) * (uVar6 & 0xffff);
  uVar7 = (uVar5 & 0xffff) * (uVar6 >> 0x10);
  uVar1 = (uVar5 & 0xffff) * (uVar6 & 0xffff);
  uVar2 = uVar1 + uVar7 * 0x10000;
  uVar1 = (uint)(uVar2 < uVar1);
  uVar3 = uVar2 + uVar4 * 0x10000;
  if (uVar3 < uVar2) {
    uVar1 = uVar1 + 1;
  }
  uVar1 = (uVar5 >> 0x10) * (uVar6 >> 0x10) + (uVar7 >> 0x10) + (uVar4 >> 0x10) + uVar1;
  if (((param_1 != 0) && (param_2 != 0)) && (0 < (int)param_1 != 0 < (int)param_2)) {
    uVar1 = ~uVar1;
    uVar3 = ~uVar3 + 1;
    if (uVar3 == 0) {
      uVar1 = uVar1 + 1;
    }
  }
  *param_3 = uVar1;
  *param_4 = uVar3;
  return;
}


/* 0x080192B8 | fichier +0x172B8 | 78 octets | FUN_080192b8 */

void FUN_080192b8(uint param_1,uint param_2,int *param_3,uint *param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  uVar5 = (param_1 >> 0x10) * (param_2 & 0xffff);
  uVar4 = (param_1 & 0xffff) * (param_2 >> 0x10);
  uVar1 = (param_2 & 0xffff) * (param_1 & 0xffff);
  uVar2 = uVar1 + uVar4 * 0x10000;
  uVar3 = (uint)(uVar2 < uVar1);
  uVar1 = uVar2 + uVar5 * 0x10000;
  if (uVar1 < uVar2) {
    uVar3 = uVar3 + 1;
  }
  *param_3 = (param_1 >> 0x10) * (param_2 >> 0x10) + (uVar4 >> 0x10) + (uVar5 >> 0x10) + uVar3;
  *param_4 = uVar1;
  return;
}


/* 0x08019306 | fichier +0x17306 | 100 octets | FUN_08019306 */

int FUN_08019306(int param_1,short *param_2,uint param_3,uint *param_4)

{
  int iVar1;
  
  if (*param_2 < param_1) {
    if (param_1 < param_2[param_3]) {
      iVar1 = FUN_08018176(param_1,param_2,param_3 >> 1,param_3);
      *param_4 = ((param_1 - (uint)(ushort)param_2[iVar1]) * 0x10000) /
                 ((uint)(ushort)param_2[iVar1 + 1] - (uint)(ushort)param_2[iVar1] & 0xffff);
    }
    else {
      iVar1 = param_3 - 1;
      *param_4 = 0x10000;
    }
  }
  else {
    iVar1 = 0;
    *param_4 = 0;
  }
  return iVar1;
}


/* 0x0801936A | fichier +0x1736A | 96 octets | FUN_0801936a */

int FUN_0801936a(int param_1,int *param_2,uint param_3,undefined4 *param_4)

{
  undefined4 uVar1;
  int iVar2;
  
  if (*param_2 < param_1) {
    if (param_1 < param_2[param_3]) {
      iVar2 = FUN_0801819e(param_1,param_2,param_3 >> 1,param_3);
      uVar1 = FUN_080181ea(param_1 - param_2[iVar2],param_2[iVar2 + 1] - param_2[iVar2],0x10);
      *param_4 = uVar1;
    }
    else {
      iVar2 = param_3 - 1;
      *param_4 = 0x10000;
    }
  }
  else {
    iVar2 = 0;
    *param_4 = 0;
  }
  return iVar2;
}


/* 0x080193CC | fichier +0x173CC | 294 octets | FUN_080193cc */

undefined8 FUN_080193cc(void)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  ushort local_20;
  undefined1 uStack_1e;
  undefined1 uStack_1d;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  uStack_1e = 0;
  local_14 = 0;
  bVar1 = 0;
  uStack_1d = 1;
  local_18 = 0;
  local_1c = 0;
  local_20 = *(ushort *)(DAT_080194f4 + 1) | *(ushort *)(DAT_080194f8 + 1);
  FUN_0800a5c8(*DAT_080194f4,&local_20);
  local_18 = 0x11;
  local_20 = *(ushort *)(DAT_080194f8 + 1);
  FUN_0800a5c8(*DAT_080194f8,&local_20);
  FUN_0800a7e2(*DAT_080194f8,*(undefined2 *)(DAT_080194f8 + 1),0);
  iVar3 = FUN_0800a7c8(*DAT_080194f4,*(undefined2 *)(DAT_080194f4 + 1));
  if (iVar3 == 0) {
    for (; bVar1 < 9; bVar1 = bVar1 + 1) {
      FUN_0800a7e2(*DAT_080194f8,*(undefined2 *)(DAT_080194f8 + 1),0);
      for (uVar2 = 0; uVar2 < 400; uVar2 = uVar2 + 1) {
      }
      iVar3 = FUN_0800a7c8(*DAT_080194f4,*(undefined2 *)(DAT_080194f4 + 1));
      if (iVar3 != 0) break;
      FUN_0800a7e2(*DAT_080194f8,*(undefined2 *)(DAT_080194f8 + 1),1);
      for (uVar2 = 0; uVar2 < 400; uVar2 = uVar2 + 1) {
      }
    }
  }
  iVar3 = FUN_0800a7c8(*DAT_080194f4,*(undefined2 *)(DAT_080194f4 + 1));
  if (iVar3 == 1) {
    local_20 = *(ushort *)(DAT_080194f4 + 1);
    FUN_0800a5c8(*DAT_080194f4,&local_20);
    FUN_0800a7e2(*DAT_080194f4,*(undefined2 *)(DAT_080194f4 + 1),0);
    for (uVar2 = 0; uVar2 < 200; uVar2 = uVar2 + 1) {
    }
    FUN_0800a7e2(*DAT_080194f8,*(undefined2 *)(DAT_080194f8 + 1),1);
    for (uVar2 = 0; uVar2 < 200; uVar2 = uVar2 + 1) {
    }
    FUN_0800a7e2(*DAT_080194f4,*(undefined2 *)(DAT_080194f4 + 1),1);
    for (uVar2 = 0; uVar2 < 200; uVar2 = uVar2 + 1) {
    }
  }
  FUN_08004d70();
  return CONCAT44(local_1c,CONCAT13(uStack_1d,CONCAT12(uStack_1e,local_20)));
}


/* 0x080194FC | fichier +0x174FC | 22 octets | FUN_080194fc */

void FUN_080194fc(void)

{
  *DAT_08019514 = 0;
  *DAT_0801951c = *DAT_08019518;
  *DAT_08019520 = 0;
  return;
}


/* 0x08019524 | fichier +0x17524 | 40 octets | FUN_08019524 */

undefined4 FUN_08019524(void)

{
  if (*DAT_0801954c < 0x1f) {
    if (0x10df < *DAT_08019550) {
      *DAT_08019550 = 0x10e0;
      return 1;
    }
  }
  else {
    *DAT_08019550 = 0;
  }
  return 0;
}
