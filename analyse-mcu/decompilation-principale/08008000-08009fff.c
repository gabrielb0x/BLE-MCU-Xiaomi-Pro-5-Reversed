/* DEPRD5C, extrait classé par adresse Thumb.
 * Adresses de 0x08008000 à 0x08009FFF.
 * Les déclarations, types et avertissements du décompilateur restent visibles.
 * Voir README.md pour la cartographie et les liens vers le pseudo-C annoté.
 */

/* 0x08008080 | fichier +0x06080 | 312 octets | FUN_08008080 */

undefined8 FUN_08008080(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  ushort *puVar2;
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 local_10;
  undefined4 local_c;
  
  if (((*DAT_080081b8 == '\x01') &&
      ((('@' < *(char *)(DAT_080081bc + 2) && (*(char *)(DAT_080081bc + 2) < 'd')) ||
       ((*(char *)(DAT_080081bc + 1) < -0x13 && (-0x1e < *(char *)(DAT_080081bc + 1))))))) ||
     ((*DAT_080081b8 == '\x02' &&
      (((';' < *(char *)(DAT_080081bc + 2) && (*(char *)(DAT_080081bc + 2) < 'd')) ||
       ((*(char *)(DAT_080081bc + 1) < -0x13 && (-0x1e < *(char *)(DAT_080081bc + 1))))))))) {
    if (*DAT_080081c0 == '\0') {
      *(int *)(DAT_080081c4 + 0x1f) = *(int *)(DAT_080081c4 + 0x1f) + 1;
      puVar2 = DAT_080081c8;
      *DAT_080081c8 = *DAT_080081c8 + 1;
      if (600 < *puVar2) {
        *puVar2 = 0;
        *DAT_080081cc = *DAT_080081cc | 0x20000;
      }
    }
    puVar2 = DAT_080081d0;
    if (*DAT_080081c0 == '\x01') {
      *DAT_080081d0 = *DAT_080081d0 + 1;
      if (5 < *puVar2) {
        *(int *)(DAT_080081c4 + 0x1f) = *(int *)(DAT_080081c4 + 0x1f) + 0x2d0;
        *DAT_080081d0 = 0;
        *DAT_080081cc = *DAT_080081cc | 0x20000;
      }
    }
    else {
      *DAT_080081d0 = 0;
    }
  }
  if (0xffffffe < *(uint *)(DAT_080081c4 + 0x1f)) {
    *(undefined4 *)(DAT_080081c4 + 0x1f) = 0xfffffff;
  }
  local_18 = param_1;
  uStack_14 = param_2;
  local_10 = param_3;
  local_c = param_4;
  FUN_08013bac(&local_18,*(undefined4 *)(DAT_080081c4 + 0x1f));
  iVar1 = DAT_080081c4;
  local_10._0_1_ = (undefined1)local_18;
  *(undefined1 *)(DAT_080081c4 + 0x19) = (undefined1)local_10;
  local_10._1_1_ = (undefined1)((uint)local_18 >> 8);
  *(undefined1 *)(iVar1 + 0x1a) = local_10._1_1_;
  local_10._2_1_ = (undefined1)((uint)local_18 >> 0x10);
  *(undefined1 *)(iVar1 + 0x1b) = local_10._2_1_;
  local_10._3_1_ = (undefined1)((uint)local_18 >> 0x18);
  *(undefined1 *)(iVar1 + 0x1c) = local_10._3_1_;
  local_c._0_1_ = (undefined1)uStack_14;
  *(undefined1 *)(iVar1 + 0x1d) = (undefined1)local_c;
  local_c._1_1_ = (undefined1)((uint)uStack_14 >> 8);
  *(undefined1 *)(iVar1 + 0x1e) = local_c._1_1_;
  return CONCAT44(uStack_14,local_18);
}


/* 0x080081D4 | fichier +0x061D4 | 12 octets | FUN_080081d4 */

/* Met à jour des indicateurs du contrôleur de mémoire interne.
 */


/* 0x080081E4 | fichier +0x061E4 | 72 octets | FUN_080081e4 */

undefined8 FUN_080081e4(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 local_8;
  
  iVar2 = 0;
  local_8 = 0;
  uVar1 = 0;
  if ((*DAT_0800822c & 2) == 0) {
    *DAT_0800822c = *DAT_0800822c | 1;
    do {
      local_8 = local_8 + 1;
      if ((int)(*DAT_0800822c << 0x1e) < 0) break;
    } while (local_8 != 0x500);
    iVar2 = -((int)(*DAT_0800822c << 0x1e) >> 0x1f);
    if (iVar2 == 0) {
      uVar1 = 1;
    }
  }
  return CONCAT44(iVar2,uVar1);
}


/* 0x08008230 | fichier +0x06230 | 78 octets | FUN_08008230 */

/* Commande une opération d'effacement en mémoire interne et attend son
 * résultat.
 */


/* 0x08008284 | fichier +0x06284 | 76 octets | FUN_08008284 */

/* Convertit les indicateurs du contrôleur en statut d'opération.
 */


/* 0x080082D4 | fichier +0x062D4 | 14 octets | FUN_080082d4 */

/* Change l'état de contrôle du pilote de mémoire interne.
 */


/* 0x080082E8 | fichier +0x062E8 | 22 octets | FUN_080082e8 */

void FUN_080082e8(uint param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_08008300;
  *DAT_08008300 = *DAT_08008300 & 0xffffffef;
  *puVar1 = *puVar1 | param_1;
  return;
}


/* 0x08008304 | fichier +0x06304 | 86 octets | FUN_08008304 */

/* Commande la programmation d'un mot aligné et rend le résultat du
 * contrôleur.
 */


/* 0x08008360 | fichier +0x06360 | 18 octets | FUN_08008360 */

void FUN_08008360(uint param_1)

{
  *DAT_08008374 = *DAT_08008374 & 0xf8 | param_1;
  return;
}


/* 0x08008378 | fichier +0x06378 | 12 octets | FUN_08008378 */

/* Prépare le contrôleur pour une opération de mémoire interne.
 */


/* 0x08008390 | fichier +0x06390 | 38 octets | FUN_08008390 */

/* Attend la fin d'une opération du contrôleur avec une limite de passages.
 */


/* 0x080083B8 | fichier +0x063B8 | 590 octets | FUN_080083b8 */

void FUN_080083b8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined4 local_20;
  int local_1c;
  int local_18;
  
  local_20 = param_2;
  local_1c = param_3;
  local_18 = param_4;
  FUN_08012fa4(1);
  if (*(char *)(DAT_08008608 + 0x6d) != '\0') {
    uVar3 = FUN_08018528();
    *(undefined4 *)(DAT_08008608 + 0x18) = uVar3;
  }
  local_18 = FUN_08018528();
  local_18 = local_18 - *(int *)(DAT_08008608 + 0x18);
  iVar4 = local_18;
  if (local_18 < 0) {
    iVar4 = -local_18;
  }
  if (0x31 < iVar4) {
    local_18 = 0;
  }
  local_18 = local_18 * (uint)*(byte *)(DAT_0800860c + 0x2d);
  if (*(byte *)(DAT_08008608 + 0x70) < 0x1f) {
    *(char *)(DAT_08008608 + 0x70) = *(char *)(DAT_08008608 + 0x70) + '\x01';
  }
  iVar4 = DAT_08008608;
  if (*(char *)(DAT_08008608 + 0x6e) == '\0') {
    *(undefined1 *)(DAT_08008608 + 0x6e) = 1;
    *(undefined1 *)(iVar4 + 0x6f) = 2;
    iVar4 = FUN_08018558();
    FUN_08012e5c(iVar4 * 10);
    uVar3 = FUN_0800ad90();
    iVar4 = DAT_0800860c;
    *(undefined4 *)(DAT_0800860c + 0x18) = uVar3;
    *(undefined1 *)(iVar4 + 0x2e) = 0;
    *(undefined2 *)(iVar4 + 0x28) = 0xfffe;
  }
  else {
    cVar1 = *(char *)(DAT_08008608 + 0x6f);
    if (cVar1 == '\x01') {
      iVar5 = FUN_0800ae14();
      iVar4 = DAT_08008608;
      if (iVar5 == 0) {
        *(undefined1 *)(DAT_08008608 + 0x6f) = 3;
        *(undefined4 *)(iVar4 + 0x44) = 0;
        iVar4 = DAT_0800860c;
        *(undefined1 *)(DAT_0800860c + 0x2e) = 0;
        *(undefined2 *)(iVar4 + 0x28) = 0xfffe;
        FUN_08010a64(&local_18);
      }
    }
    else if (cVar1 == '\x02') {
      *(undefined1 *)(DAT_08008608 + 0x6f) = 3;
      *(undefined4 *)(iVar4 + 0x44) = 0;
      iVar4 = DAT_0800860c;
      *(undefined1 *)(DAT_0800860c + 0x2e) = 0;
      *(undefined2 *)(iVar4 + 0x28) = 0xfffe;
      FUN_08010a64(&local_18);
    }
    else if (cVar1 == '\x03') {
      *(undefined1 *)(DAT_0800860c + 0x2e) = 0;
      iVar5 = FUN_0800ae14();
      iVar4 = DAT_08008608;
      if (iVar5 == 1) {
        *(undefined1 *)(DAT_08008608 + 0x6f) = 1;
        *(undefined4 *)(iVar4 + 0x44) = 0;
        FUN_08012e5c(DAT_08008610);
        uVar3 = FUN_0800ad90();
        *(undefined4 *)(DAT_0800860c + 0x18) = uVar3;
      }
      else if ((*(uint *)(DAT_08008608 + 0x44) < 36000) && (uVar6 = FUN_0800aeb4(), uVar6 < 0xe10))
      {
        FUN_08010a64(&local_18);
      }
      else {
        iVar4 = DAT_08008608;
        *(undefined1 *)(DAT_08008608 + 0x6f) = 4;
        *(undefined1 *)(iVar4 + 0x70) = 0;
        *(undefined4 *)(iVar4 + 0x44) = 0;
        uVar3 = FUN_0800aecc();
        FUN_080103ec(uVar3,&local_1c);
        iVar4 = (int)(short)local_1c;
        uVar3 = FUN_0800aee8();
        FUN_080103ec(uVar3,&local_1c);
        FUN_0801036c(iVar4,(int)(short)local_1c,&local_20);
        FUN_08012e5c((short)local_20 * 10);
        uVar3 = FUN_0800ad90();
        iVar4 = DAT_0800860c;
        *(undefined4 *)(DAT_0800860c + 0x18) = uVar3;
        *(undefined1 *)(iVar4 + 0x2e) = 1;
        uVar3 = FUN_0800af58();
        FUN_0801017c((int)(short)local_20,uVar3,&local_1c);
        if ((short)local_1c < 0) {
          local_1c = 0;
        }
        *(short *)(DAT_0800860c + 0x28) = (short)local_1c;
      }
    }
    else {
      *(undefined1 *)(DAT_0800860c + 0x2e) = 1;
      iVar4 = DAT_08008608;
      if (0x13 < *(byte *)(DAT_08008608 + 0x70)) {
        *(undefined1 *)(DAT_08008608 + 0x6f) = 3;
        *(undefined4 *)(iVar4 + 0x44) = 0;
        iVar4 = DAT_0800860c;
        *(undefined1 *)(DAT_0800860c + 0x2e) = 0;
        *(undefined2 *)(iVar4 + 0x28) = 0xfffe;
        FUN_08010a64(&local_18);
      }
    }
  }
  *(undefined1 *)(DAT_08008608 + 0x6d) = 0;
  uVar3 = FUN_08018528();
  *(undefined4 *)(DAT_08008608 + 0x18) = uVar3;
  FUN_08012fa4(0);
  sVar2 = FUN_08018222(*(undefined4 *)(DAT_0800860c + 0x18),10);
  local_1c = (int)sVar2;
  if (sVar2 < 0x2711) {
    if (sVar2 < DAT_08008614) {
      FUN_08012eac(DAT_08008614);
    }
    else {
      FUN_08012eac((int)sVar2);
    }
  }
  else {
    FUN_08012eac(10000);
  }
  FUN_08012f60(*(undefined1 *)(DAT_0800860c + 0x2e));
  return;
}


/* 0x08008618 | fichier +0x06618 | 526 octets | FUN_08008618 */

void FUN_08008618(void)

{
  bool bVar1;
  undefined1 uVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  
  FUN_08012fb0(0);
  iVar3 = FUN_0800af24();
  if (iVar3 < 0) {
    iVar3 = FUN_0800af24();
    iVar3 = -iVar3;
  }
  else {
    iVar3 = FUN_0800af24();
  }
  if (iVar3 < DAT_08008828) {
    iVar3 = FUN_0800af24();
  }
  else {
    iVar3 = 0;
  }
  iVar5 = iVar3 * 10 + *(int *)(DAT_0800882c + 0xc);
  if ((DAT_08008830 < iVar5) && (iVar5 < -DAT_08008830)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (*(char *)(DAT_0800882c + 0x52) == '\0') {
    iVar7 = *(int *)(DAT_0800882c + 8);
  }
  else {
    iVar7 = 0;
  }
  if (bVar1) {
    iVar8 = iVar5 / -DAT_08008830;
  }
  else {
    iVar8 = 0;
  }
  iVar7 = iVar7 + iVar8;
  iVar8 = FUN_08018564();
  if (iVar8 < 0x2711) {
    iVar8 = FUN_08018564();
    if (iVar8 < 3000) {
      iVar8 = 3000;
    }
    else {
      iVar8 = FUN_08018564();
    }
  }
  else {
    iVar8 = 10000;
  }
  uVar4 = FUN_08018222(iVar8 * 0x262c,10000);
  FUN_080182ce(iVar7 * 10000,uVar4);
  FUN_0801305c();
  if (bVar1) {
    iVar8 = FUN_08018288(iVar5,-DAT_08008830);
    *(int *)(DAT_0800882c + 0xc) = iVar5 - -DAT_08008830 * iVar8;
  }
  else {
    *(int *)(DAT_0800882c + 0xc) = iVar5;
  }
  iVar5 = iVar3;
  if (iVar3 < 0) {
    iVar5 = 0;
  }
  iVar6 = iVar5 * 10 + *(int *)(DAT_0800882c + 0x10);
  iVar5 = -DAT_08008830;
  iVar8 = iVar3;
  if (-1 < iVar3) {
    iVar8 = 0;
  }
  iVar10 = iVar8 * -10 + *(int *)(DAT_0800882c + 0x14);
  iVar8 = -DAT_08008830;
  if (iVar6 < iVar5) {
    iVar9 = 0;
  }
  else {
    iVar9 = iVar6 / -DAT_08008830;
  }
  uVar11 = *(int *)(DAT_0800882c + 0x24) + iVar9;
  if (uVar11 < 0xfffffffd) {
    FUN_08013068(uVar11);
  }
  else {
    FUN_08013068(0);
  }
  if (iVar10 < iVar8) {
    iVar9 = 0;
  }
  else {
    iVar9 = iVar10 / -DAT_08008830;
  }
  uVar11 = *(int *)(DAT_0800882c + 0x28) + iVar9;
  if (uVar11 < 0xfffffffd) {
    FUN_08013074(uVar11);
  }
  else {
    FUN_08013074(0);
  }
  if (iVar6 < iVar5) {
    *(int *)(DAT_0800882c + 0x10) = iVar6;
  }
  else {
    iVar5 = FUN_08018288(iVar6,-DAT_08008830);
    *(int *)(DAT_0800882c + 0x10) = iVar6 - -DAT_08008830 * iVar5;
  }
  if (iVar10 < iVar8) {
    *(int *)(DAT_0800882c + 0x14) = iVar10;
  }
  else {
    iVar5 = FUN_08018288(iVar10,-DAT_08008830);
    *(int *)(DAT_0800882c + 0x14) = iVar10 - -DAT_08008830 * iVar5;
  }
  FUN_080182ce(iVar3,4);
  FUN_08013080();
  iVar3 = DAT_0800882c;
  if ((DAT_08008834 < iVar7) || (iVar7 < -DAT_08008834)) {
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  *(undefined1 *)(DAT_0800882c + 0x52) = uVar2;
  *(int *)(iVar3 + 8) = iVar7;
  uVar4 = FUN_08018534();
  *(undefined4 *)(DAT_0800882c + 0x24) = uVar4;
  uVar4 = FUN_08018540();
  *(undefined4 *)(DAT_0800882c + 0x28) = uVar4;
  FUN_08012fb0(1);
  return;
}


/* 0x08008838 | fichier +0x06838 | 310 octets | FUN_08008838 */

void FUN_08008838(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  FUN_08012fbc(1);
  if (*(char *)(DAT_08008970 + 0x6a) != '\0') {
    uVar3 = FUN_0801857c();
    *(undefined4 *)(DAT_08008970 + 4) = uVar3;
  }
  iVar4 = FUN_08018504();
  iVar2 = DAT_08008974;
  iVar1 = DAT_08008970;
  iVar4 = iVar4 - *(int *)(DAT_08008970 + 4);
  if (iVar4 < 0) {
    iVar4 = -iVar4;
  }
  if (499 < iVar4) {
    iVar4 = 0;
  }
  if (*(char *)(DAT_08008970 + 0x6b) == '\0') {
    *(undefined1 *)(DAT_08008970 + 0x6b) = 1;
    *(undefined1 *)(iVar1 + 0x6c) = 2;
    FUN_08012f30(*(undefined4 *)(DAT_08008974 + 0xc));
    FUN_0800adb4();
    FUN_08012e8c();
    *(undefined2 *)(DAT_08008974 + 0x26) = *(undefined2 *)(DAT_08008974 + 0x22);
  }
  else if (*(char *)(DAT_08008970 + 0x6c) == '\x01') {
    iVar4 = iVar4 + (uint)*(ushort *)(DAT_08008974 + 0x26);
    if (iVar4 < 0) {
      iVar4 = 0;
    }
    else if (0xffff < iVar4) {
      iVar4 = 0xffff;
    }
    *(short *)(DAT_08008974 + 0x26) = (short)iVar4;
    if (19999 < *(ushort *)(iVar2 + 0x26)) {
      *(undefined2 *)(DAT_08008974 + 0x26) = 0;
      iVar4 = FUN_0800adb4();
      uVar6 = iVar4 + 1;
      uVar5 = FUN_0800adb4();
      if (uVar6 < uVar5) {
        uVar6 = 0xffffffff;
      }
      FUN_08012f30(uVar6);
    }
    FUN_0800adb4();
    FUN_08012e8c();
  }
  else {
    *(undefined1 *)(DAT_08008970 + 0x6c) = 1;
    iVar1 = DAT_08008974;
    iVar4 = iVar4 + (uint)*(ushort *)(DAT_08008974 + 0x26);
    if (iVar4 < 0) {
      iVar4 = 0;
    }
    else if (0xffff < iVar4) {
      iVar4 = 0xffff;
    }
    *(short *)(DAT_08008974 + 0x26) = (short)iVar4;
    if (19999 < *(ushort *)(iVar1 + 0x26)) {
      *(undefined2 *)(DAT_08008974 + 0x26) = 0;
      iVar4 = FUN_0800adb4();
      uVar6 = iVar4 + 1;
      uVar5 = FUN_0800adb4();
      if (uVar6 < uVar5) {
        uVar6 = 0xffffffff;
      }
      FUN_08012f30(uVar6);
    }
    FUN_0800adb4();
    FUN_08012e8c();
  }
  *(undefined1 *)(DAT_08008970 + 0x6a) = 0;
  uVar3 = FUN_08018504();
  *(undefined4 *)(DAT_08008970 + 4) = uVar3;
  FUN_08012fbc(0);
  FUN_08012ea0(*(undefined2 *)(DAT_08008974 + 0x26));
  return;
}


/* 0x08008978 | fichier +0x06978 | 104 octets | FUN_08008978 */

void FUN_08008978(void)

{
  int iVar1;
  undefined2 uVar2;
  uint in_r3;
  uint local_8;
  
  local_8 = in_r3;
  FUN_08012fc8(1);
  iVar1 = DAT_080089e0;
  if (*(char *)(DAT_080089e0 + 0x68) == '\0') {
    *(undefined1 *)(DAT_080089e0 + 0x68) = 1;
    *(undefined1 *)(iVar1 + 0x69) = 2;
    uVar2 = FUN_08018504();
    *(undefined2 *)(DAT_080089e0 + 0x50) = uVar2;
    uVar2 = FUN_080184f8();
    *(undefined2 *)(DAT_080089e0 + 0x48) = uVar2;
    local_8 = 0;
  }
  else if (*(char *)(DAT_080089e0 + 0x69) == '\x01') {
    FUN_08010740(&local_8);
  }
  else {
    *(undefined1 *)(DAT_080089e0 + 0x69) = 1;
    FUN_08010740(&local_8);
  }
  FUN_08012fc8(0);
  FUN_08012f88(local_8 & 0xff);
  return;
}


/* 0x080089E4 | fichier +0x069E4 | 722 octets | FUN_080089e4 */

void FUN_080089e4(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  uint local_2c;
  uint local_28;
  
  FUN_08012fd4(1);
  iVar1 = FUN_0800aecc();
  iVar2 = FUN_0800aee8();
  if (iVar1 < iVar2) {
    iVar1 = FUN_0800aee8();
    uVar3 = FUN_0800aecc();
  }
  else {
    iVar1 = FUN_0800aecc();
    uVar3 = FUN_0800aee8();
  }
  if ((int)(iVar1 - uVar3) < 1000) {
    if ((int)uVar3 < 0xc80) {
      local_2c = uVar3 & 0xffff;
    }
    else {
      uVar4 = FUN_08019094(1000,uVar3 - 0xc80);
      iVar1 = FUN_08018328(uVar4,(1000 - iVar1) + uVar3);
      if (DAT_08008cb8 < iVar1) {
        local_2c = 0x7fffffff;
      }
      else {
        local_2c = iVar1 + 0xc80;
      }
      if ((int)local_2c < 0) {
        local_2c = 0;
      }
      else if (0xffff < (int)local_2c) {
        local_2c = 0xffff;
      }
      local_2c = local_2c & 0xffff;
    }
  }
  else {
    local_2c = 0xc80;
  }
  iVar1 = FUN_0801854c();
  if (iVar1 < 0) {
    iVar1 = FUN_0801854c();
    iVar1 = -iVar1;
  }
  else {
    iVar1 = FUN_0801854c();
  }
  uVar4 = FUN_0800af58();
  iVar5 = FUN_08018bd4(uVar4,iVar1,DAT_08008cbc + 0xbc,DAT_08008cbc + -0xac,DAT_08008cbc + 0x550,
                       DAT_08008cbc,5);
  iVar2 = DAT_08008cc0;
  if (*(char *)(DAT_08008cc0 + 0x65) == '\0') {
    *(undefined1 *)(DAT_08008cc0 + 0x65) = 1;
    *(undefined1 *)(iVar2 + 0x66) = 3;
    local_28 = 10;
    *(undefined2 *)(DAT_08008cc4 + 0x24) = (undefined2)local_2c;
  }
  else if (*(char *)(DAT_08008cc0 + 0x66) == '\x01') {
    iVar2 = FUN_0801854c();
    if (((iVar2 < 1) && ((int)(local_2c & 0xffff) <= iVar5)) &&
       ((iVar2 = FUN_0800af58(), -6 < iVar2 || (iVar2 = FUN_0801854c(), DAT_08008cc8 <= iVar2)))) {
      uVar4 = FUN_0800af58();
      uVar6 = FUN_0801854c();
      uVar7 = FUN_08018570();
      FUN_080102fc(uVar7,uVar6,uVar4,DAT_08008cc4 + 0x24);
      uVar4 = FUN_0800af58();
      FUN_080102cc(local_2c & 0xffff,*(undefined2 *)(DAT_08008cc4 + 0x24),uVar4,&local_28);
    }
    else {
      *(undefined1 *)(DAT_08008cc0 + 0x66) = 3;
      local_28 = 10;
      *(undefined2 *)(DAT_08008cc4 + 0x24) = (undefined2)local_2c;
    }
  }
  else if (*(char *)(DAT_08008cc0 + 0x66) == '\x02') {
    if (((local_2c & 0xffff) < 0xf6e) || (iVar2 = FUN_0801854c(), iVar2 < 0)) {
      *(undefined1 *)(DAT_08008cc0 + 0x66) = 3;
      local_28 = 10;
      *(undefined2 *)(DAT_08008cc4 + 0x24) = (undefined2)local_2c;
    }
    else {
      FUN_08010808(&local_28,&local_2c);
    }
  }
  else {
    iVar2 = FUN_0801854c();
    if ((iVar2 < 1) && ((int)(local_2c & 0xffff) <= iVar5)) {
      iVar2 = FUN_0800af58();
      if ((iVar2 < -5) && (iVar2 = FUN_0801854c(), iVar2 < DAT_08008cc8 + 0x32)) {
        *(undefined1 *)(DAT_08008cc0 + 0x66) = 3;
        local_28 = 10;
        *(undefined2 *)(DAT_08008cc4 + 0x24) = (undefined2)local_2c;
      }
      else {
        *(undefined1 *)(DAT_08008cc0 + 0x66) = 1;
        uVar4 = FUN_0800af58();
        uVar6 = FUN_0801854c();
        uVar7 = FUN_08018570();
        FUN_080102fc(uVar7,uVar6,uVar4,DAT_08008cc4 + 0x24);
        uVar4 = FUN_0800af58();
        FUN_080102cc(local_2c & 0xffff,*(undefined2 *)(DAT_08008cc4 + 0x24),uVar4,&local_28);
      }
    }
    else if (((local_2c & 0xffff) < 0xfa1) ||
            (iVar5 = FUN_0801854c(), iVar2 = DAT_08008cc0, iVar5 < 1)) {
      local_28 = 10;
      *(undefined2 *)(DAT_08008cc4 + 0x24) = (undefined2)local_2c;
    }
    else {
      *(undefined1 *)(DAT_08008cc0 + 0x66) = 2;
      *(undefined4 *)(iVar2 + 0x40) = 0;
      *(undefined2 *)(iVar2 + 0x4e) = 0;
      *(undefined2 *)(iVar2 + 0x4c) = (undefined2)local_2c;
      *(undefined1 *)(iVar2 + 0x67) = 0;
      *(undefined4 *)(iVar2 + 0x2c) = 0x105f;
      FUN_08010808(&local_28,&local_2c);
    }
  }
  iVar2 = FUN_0801854c();
  if (iVar2 < 1) {
    uVar4 = FUN_0800af58();
    iVar1 = FUN_08018f42(iVar1,uVar4,DAT_08008cbc + -0x30,DAT_08008cbc + 0xcc,DAT_08008cbc + 0x5bf,
                         DAT_08008cbc + -8,5);
  }
  else {
    iVar1 = 100;
  }
  if ((int)(local_28 & 0xff) < iVar1) {
    *(undefined1 *)(DAT_08008cc4 + 0x2d) = (undefined1)local_28;
  }
  else {
    *(char *)(DAT_08008cc4 + 0x2d) = (char)iVar1;
  }
  FUN_08012fd4(0);
  FUN_08013028(*(undefined2 *)(DAT_08008cc4 + 0x24));
  return;
}


/* 0x08008CCC | fichier +0x06CCC | 378 octets | FUN_08008ccc */

/* WARNING: Removing unreachable block (ram,0x08008d6a) */
/* WARNING: Removing unreachable block (ram,0x08008e04) */

void FUN_08008ccc(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  
  FUN_08012fe0(1);
  if (*(byte *)(DAT_08008e48 + 100) < 0x1f) {
    *(char *)(DAT_08008e48 + 100) = *(char *)(DAT_08008e48 + 100) + '\x01';
  }
  iVar1 = DAT_08008e48;
  if (*(char *)(DAT_08008e48 + 0x62) == '\0') {
    *(undefined1 *)(DAT_08008e48 + 0x62) = 1;
    *(undefined1 *)(iVar1 + 99) = 2;
    iVar1 = DAT_08008e4c;
    *(undefined1 *)(DAT_08008e4c + 0x2c) = 0;
    *(undefined4 *)(iVar1 + 0x14) = 0xfffffffe;
    *(undefined4 *)(DAT_08008e48 + 0x3c) = 0;
  }
  else if (*(char *)(DAT_08008e48 + 99) == '\x01') {
    if (0x13 < *(byte *)(DAT_08008e48 + 100)) {
      *(undefined1 *)(DAT_08008e48 + 99) = 2;
      iVar1 = DAT_08008e4c;
      *(undefined1 *)(DAT_08008e4c + 0x2c) = 0;
      *(undefined4 *)(iVar1 + 0x14) = 0xfffffffe;
      *(undefined4 *)(DAT_08008e48 + 0x3c) = 0;
    }
  }
  else if (*(char *)(DAT_08008e48 + 99) == '\x02') {
    iVar2 = FUN_0800ae14();
    iVar1 = DAT_08008e48;
    if (iVar2 == 1) {
      *(undefined1 *)(DAT_08008e48 + 99) = 3;
      *(undefined4 *)(iVar1 + 0x3c) = 0;
      *(undefined4 *)(DAT_08008e4c + 0x14) = 0xffffffe0;
      uVar3 = FUN_080184d4();
      *(undefined4 *)(DAT_08008e48 + 0x34) = uVar3;
      uVar3 = FUN_080184e0();
      *(undefined4 *)(DAT_08008e48 + 0x38) = uVar3;
    }
  }
  else {
    iVar2 = FUN_0800ae20();
    iVar1 = DAT_08008e48;
    if (iVar2 == 1) {
      *(undefined1 *)(DAT_08008e48 + 99) = 1;
      *(undefined1 *)(iVar1 + 100) = 0;
      uVar3 = FUN_080184e0();
      uVar4 = FUN_080184d4();
      FUN_08010200(*(undefined4 *)(DAT_08008e48 + 0x34),*(undefined4 *)(DAT_08008e48 + 0x38),uVar4,
                   uVar3,DAT_08008e4c + 0x14,DAT_08008e4c + 0x2c);
    }
    else if (*(uint *)(DAT_08008e48 + 0x3c) < 0xa8c0) {
      iVar2 = FUN_0800ae14();
      iVar1 = DAT_08008e48;
      if (iVar2 == 1) {
        *(undefined1 *)(DAT_08008e48 + 99) = 3;
        *(undefined4 *)(iVar1 + 0x3c) = 0;
        *(undefined4 *)(DAT_08008e4c + 0x14) = 0xffffffe0;
        uVar3 = FUN_080184d4();
        *(undefined4 *)(DAT_08008e48 + 0x34) = uVar3;
        uVar3 = FUN_080184e0();
        *(undefined4 *)(DAT_08008e48 + 0x38) = uVar3;
      }
      else {
        uVar5 = *(int *)(DAT_08008e48 + 0x3c) + 1;
        if (uVar5 < *(uint *)(DAT_08008e48 + 0x3c)) {
          uVar5 = 0xffffffff;
        }
        *(uint *)(DAT_08008e48 + 0x3c) = uVar5;
      }
    }
    else {
      *(undefined1 *)(DAT_08008e48 + 99) = 2;
      iVar1 = DAT_08008e4c;
      *(undefined1 *)(DAT_08008e4c + 0x2c) = 0;
      *(undefined4 *)(iVar1 + 0x14) = 0xfffffffe;
      *(undefined4 *)(DAT_08008e48 + 0x3c) = 0;
    }
  }
  FUN_08012fe0(0);
  FUN_08012f7c(*(undefined4 *)(DAT_08008e4c + 0x14));
  return;
}


/* 0x08008E50 | fichier +0x06E50 | 358 octets | FUN_08008e50 */

void FUN_08008e50(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  
  FUN_08012fec(1);
  iVar1 = FUN_08018534();
  uVar5 = iVar1 - *(int *)(DAT_08008fb8 + 0x1c);
  uVar2 = FUN_08018534();
  iVar1 = DAT_08008fb8;
  if (uVar2 < uVar5) {
    uVar5 = 0;
  }
  if (*(char *)(DAT_08008fb8 + 0x60) == '\0') {
    *(undefined1 *)(DAT_08008fb8 + 0x60) = 1;
    *(undefined1 *)(iVar1 + 0x61) = 1;
    FUN_08012f3c(*(undefined4 *)(DAT_08008fbc + 4));
    FUN_0800adc0();
    FUN_08012e74();
  }
  else if (*(char *)(DAT_08008fb8 + 0x61) == '\x01') {
    *(undefined1 *)(DAT_08008fb8 + 0x61) = 2;
    if (0x13 < uVar5) {
      uVar5 = 0;
    }
    iVar1 = FUN_0800adc0();
    uVar5 = iVar1 + uVar5;
    uVar2 = FUN_0800adc0();
    if (uVar5 < uVar2) {
      uVar5 = 0xffffffff;
    }
    FUN_08012f3c(uVar5);
    FUN_0800adc0();
    FUN_08012e74();
  }
  else {
    if (0x13 < uVar5) {
      uVar5 = 0;
    }
    iVar1 = FUN_0800adc0();
    uVar5 = iVar1 + uVar5;
    uVar2 = FUN_0800adc0();
    if (uVar5 < uVar2) {
      uVar5 = 0xffffffff;
    }
    FUN_08012f3c(uVar5);
    FUN_0800adc0();
    FUN_08012e74();
  }
  iVar3 = FUN_08018540();
  iVar1 = DAT_08008fb8;
  uVar2 = iVar3 - *(int *)(DAT_08008fb8 + 0x20);
  if (*(char *)(DAT_08008fb8 + 0x5e) == '\0') {
    *(undefined1 *)(DAT_08008fb8 + 0x5e) = 1;
    *(undefined1 *)(iVar1 + 0x5f) = 1;
    FUN_08012f48(*(undefined4 *)(DAT_08008fbc + 8));
    FUN_0800adcc();
    FUN_08012e80();
  }
  else if (*(char *)(DAT_08008fb8 + 0x5f) == '\x01') {
    *(undefined1 *)(DAT_08008fb8 + 0x5f) = 2;
    if (0x13 < uVar2) {
      uVar2 = 0;
    }
    iVar1 = FUN_0800adcc();
    uVar2 = iVar1 + uVar2;
    uVar5 = FUN_0800adcc();
    if (uVar2 < uVar5) {
      uVar2 = 0xffffffff;
    }
    FUN_08012f48(uVar2);
    FUN_0800adcc();
    FUN_08012e80();
  }
  else {
    if (0x13 < uVar2) {
      uVar2 = 0;
    }
    iVar1 = FUN_0800adcc();
    uVar2 = iVar1 + uVar2;
    uVar5 = FUN_0800adcc();
    if (uVar2 < uVar5) {
      uVar2 = 0xffffffff;
    }
    FUN_08012f48(uVar2);
    FUN_0800adcc();
    FUN_08012e80();
  }
  uVar4 = FUN_08018534();
  *(undefined4 *)(DAT_08008fb8 + 0x1c) = uVar4;
  uVar4 = FUN_08018540();
  *(undefined4 *)(DAT_08008fb8 + 0x20) = uVar4;
  FUN_08012fec(0);
  return;
}


/* 0x08008FC0 | fichier +0x06FC0 | 274 octets | FUN_08008fc0 */

void FUN_08008fc0(undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  undefined1 uVar1;
  undefined2 uVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 local_18;
  uint local_14;
  
  local_18 = param_3;
  local_14 = param_4;
  FUN_08012ff8(1);
  iVar3 = FUN_0800ae90();
  if (iVar3 == 0) {
    uVar4 = FUN_0800aecc();
    FUN_080103ec(uVar4,&local_14);
    iVar3 = (int)(short)local_14;
    uVar4 = FUN_0800aee8();
    FUN_080103ec(uVar4,&local_14);
    FUN_0801036c(iVar3,(int)(short)local_14,&local_18);
    FUN_08013098((int)(short)local_18);
    uVar4 = FUN_0800af58();
    FUN_0801017c((int)(short)local_18,uVar4,&local_14);
    if ((short)local_14 < 0x2711) {
      if ((short)local_14 < 0) {
        FUN_080130e4(0);
      }
      else {
        FUN_080130e4(local_14 & 0xffff);
      }
    }
    else {
      FUN_080130e4(10000);
    }
  }
  else {
    FUN_08013098(5000);
    FUN_080130e4(5000);
  }
  iVar5 = FUN_0800ae38();
  iVar3 = DAT_080090d4;
  if (iVar5 == 1) {
    *(undefined4 *)(DAT_080090d4 + 4) = 0;
    *(undefined4 *)(iVar3 + 8) = 0;
  }
  else {
    uVar4 = FUN_0800aba4();
    *(undefined4 *)(DAT_080090d4 + 4) = uVar4;
    uVar4 = FUN_0800abb0();
    *(undefined4 *)(DAT_080090d4 + 8) = uVar4;
  }
  iVar5 = FUN_0800ae2c();
  iVar3 = DAT_080090d4;
  if (iVar5 == 1) {
    *(undefined4 *)(DAT_080090d4 + 0xc) = 0;
    *(undefined2 *)(iVar3 + 0x22) = 0;
    *(undefined4 *)(iVar3 + 0x10) = 0;
  }
  else {
    uVar4 = FUN_0800abbc();
    *(undefined4 *)(DAT_080090d4 + 0xc) = uVar4;
    uVar2 = FUN_0800abc8();
    *(undefined2 *)(DAT_080090d4 + 0x22) = uVar2;
    uVar4 = FUN_0800ab98();
    *(undefined4 *)(DAT_080090d4 + 0x10) = uVar4;
  }
  iVar5 = FUN_0800ae44();
  iVar3 = DAT_080090d4;
  if (iVar5 == 1) {
    *(undefined2 *)(DAT_080090d4 + 0x20) = 1000;
    *(undefined1 *)(iVar3 + 0x2b) = 0;
  }
  else {
    uVar2 = FUN_0800abd4();
    *(undefined2 *)(DAT_080090d4 + 0x20) = uVar2;
    uVar1 = FUN_0800abe0();
    *(undefined1 *)(DAT_080090d4 + 0x2b) = uVar1;
  }
  FUN_08012ff8(0);
  return;
}


/* 0x080090D8 | fichier +0x070D8 | 944 octets | FUN_080090d8 */

/* WARNING: Removing unreachable block (ram,0x080091c6) */

void FUN_080090d8(void)

{
  bool bVar1;
  ushort uVar2;
  char cVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  
  FUN_08013004(1);
  if (*(byte *)(DAT_08009488 + 0x59) < 0x1f) {
    *(char *)(DAT_08009488 + 0x59) = *(char *)(DAT_08009488 + 0x59) + '\x01';
  }
  iVar7 = DAT_08009488;
  if (*(char *)(DAT_08009488 + 0x57) == '\0') {
    *(undefined1 *)(DAT_08009488 + 0x57) = 1;
    *(undefined1 *)(iVar7 + 0x58) = 2;
    FUN_08012f24((short)DAT_0800948c[8]);
    uVar5 = FUN_0800ada8();
    *(undefined2 *)((int)DAT_0800948c + 0x1e) = uVar5;
    bVar1 = false;
  }
  else {
    cVar3 = *(char *)(DAT_08009488 + 0x58);
    if (cVar3 == '\x01') {
      if ((*(uint *)(DAT_08009488 + 0x30) < 0x515) && (299 < *(uint *)(DAT_08009488 + 0x30))) {
        *(undefined1 *)(DAT_08009488 + 0x58) = 3;
        *(undefined1 *)(iVar7 + 0x59) = 0;
        uVar5 = (undefined2)*(undefined4 *)(iVar7 + 0x30);
        if (0xffff < *(uint *)(iVar7 + 0x30)) {
          uVar5 = 0xffff;
        }
        FUN_08012f24(uVar5);
        uVar5 = FUN_0800ada8();
        *(undefined2 *)((int)DAT_0800948c + 0x1e) = uVar5;
        bVar1 = true;
      }
      else {
        *(undefined1 *)(DAT_08009488 + 0x58) = 4;
        bVar1 = false;
      }
    }
    else if (cVar3 == '\x02') {
      *(undefined1 *)(DAT_08009488 + 0x58) = 4;
      bVar1 = false;
    }
    else if (cVar3 == '\x03') {
      bVar1 = *(byte *)(DAT_08009488 + 0x59) < 0x14;
      if (!bVar1) {
        *(undefined1 *)(DAT_08009488 + 0x58) = 4;
      }
    }
    else {
      bVar1 = false;
      if ((char)DAT_0800948c[0xb] == '\x01') {
        *(undefined1 *)(DAT_08009488 + 0x58) = 1;
        uVar6 = FUN_0801851c();
        uVar9 = FUN_08019150(uVar6,1000);
        *(uint *)(DAT_08009488 + 0x30) = uVar9 / 0x262c;
      }
      else {
        uVar5 = FUN_0800ada8();
        *(undefined2 *)((int)DAT_0800948c + 0x1e) = uVar5;
      }
    }
  }
  iVar7 = DAT_08009488;
  if (*(char *)(DAT_08009488 + 0x5c) == '\0') {
    *(undefined1 *)(DAT_08009488 + 0x5c) = 1;
    *(undefined1 *)(iVar7 + 0x5d) = 2;
    *DAT_0800948c = DAT_0800948c[4];
  }
  else if (*(char *)(DAT_08009488 + 0x5d) == '\x01') {
    if ((bVar1) || (uVar9 = FUN_080184ec(), uVar9 < *DAT_0800948c)) {
      uVar9 = FUN_080184ec();
      *DAT_0800948c = uVar9;
    }
  }
  else {
    *(undefined1 *)(DAT_08009488 + 0x5d) = 1;
    if ((bVar1) || (uVar9 = FUN_080184ec(), uVar9 < *DAT_0800948c)) {
      uVar9 = FUN_080184ec();
      *DAT_0800948c = uVar9;
    }
  }
  iVar7 = FUN_080184ec();
  iVar8 = FUN_08018b22(iVar7 - *DAT_0800948c,DAT_08009490 + -0x554,DAT_08009490,9);
  iVar7 = DAT_08009488;
  if (699 < iVar8) {
    iVar8 = 700;
  }
  uVar9 = (uint)*(ushort *)((int)DAT_0800948c + 0x1e) - iVar8;
  uVar11 = uVar9 & 0xffff;
  uVar5 = (undefined2)uVar9;
  if (*(char *)(DAT_08009488 + 0x5a) == '\0') {
    *(undefined1 *)(DAT_08009488 + 0x5a) = 1;
    *(undefined1 *)(iVar7 + 0x5b) = 2;
    FUN_08012f54(*(undefined1 *)((int)DAT_0800948c + 0x2b));
    uVar4 = FUN_0800add8();
    *(undefined1 *)((int)DAT_0800948c + 0x2a) = uVar4;
    *(undefined2 *)(DAT_08009488 + 0x4a) = uVar5;
  }
  else if (*(char *)(DAT_08009488 + 0x5b) == '\x01') {
    if ((uVar11 < *(ushort *)(DAT_08009488 + 0x4a)) && (*(char *)((int)DAT_0800948c + 0x2a) != '\0')
       ) {
      uVar9 = *(byte *)((int)DAT_0800948c + 0x2a) - 1;
      if ((int)uVar9 < 0) {
        uVar9 = 0;
      }
      FUN_08012f54(uVar9 & 0xff);
    }
    *(undefined2 *)(DAT_08009488 + 0x4a) = uVar5;
    if (bVar1) {
      FUN_08012f54(10);
    }
    uVar4 = FUN_0800add8();
    *(undefined1 *)((int)DAT_0800948c + 0x2a) = uVar4;
  }
  else {
    *(undefined1 *)(DAT_08009488 + 0x5b) = 1;
    if ((uVar11 < *(ushort *)(iVar7 + 0x4a)) && (*(char *)((int)DAT_0800948c + 0x2a) != '\0')) {
      uVar9 = *(byte *)((int)DAT_0800948c + 0x2a) - 1;
      if ((int)uVar9 < 0) {
        uVar9 = 0;
      }
      FUN_08012f54(uVar9 & 0xff);
    }
    *(undefined2 *)(DAT_08009488 + 0x4a) = uVar5;
    if (bVar1) {
      FUN_08012f54(10);
    }
    uVar4 = FUN_0800add8();
    *(undefined1 *)((int)DAT_0800948c + 0x2a) = uVar4;
  }
  if (*(byte *)((int)DAT_0800948c + 0x2a) < 10) {
    uVar9 = (uint)*(byte *)((int)DAT_0800948c + 0x2a);
  }
  else {
    uVar9 = 10;
  }
  uVar2 = *(ushort *)((int)DAT_0800948c + 0x1e);
  if (*(byte *)((int)DAT_0800948c + 0x2a) < 10) {
    uVar10 = (uint)*(byte *)((int)DAT_0800948c + 0x2a);
  }
  else {
    uVar10 = 10;
  }
  iVar7 = FUN_0800ae9c();
  if (iVar7 < 0x3e9) {
    iVar7 = FUN_0800ae9c();
    if (iVar7 < 800) {
      iVar7 = 800;
    }
    else {
      iVar7 = FUN_0800ae9c();
    }
  }
  else {
    iVar7 = 1000;
  }
  FUN_08013004(0);
  FUN_08018266((uint)*(ushort *)((int)DAT_0800948c + 0x1e) * 0x262c,1000);
  FUN_08013034();
  FUN_08012e68(*DAT_0800948c);
  FUN_080130a4((uVar9 * uVar2 & 0xffff) + (10 - uVar9) * uVar11 & 0xffff);
  uVar11 = (1000 - iVar7) + uVar11;
  if (0xffff < uVar11) {
    uVar11 = 0xffff;
  }
  if (*(ushort *)((int)DAT_0800948c + 0x1e) < 0x3e9) {
    if (*(ushort *)((int)DAT_0800948c + 0x1e) < 300) {
      uVar9 = 300;
    }
    else {
      uVar9 = (uint)*(ushort *)((int)DAT_0800948c + 0x1e);
    }
  }
  else {
    uVar9 = 1000;
  }
  uVar9 = FUN_0801838a(uVar9 * 1000,iVar7);
  if (uVar9 < 0x3e9) {
    if (uVar9 < 300) {
      uVar9 = 300;
    }
  }
  else {
    uVar9 = 1000;
  }
  if ((uVar11 & 0xffff) < 0x3e9) {
    if ((uVar11 & 0xffff) < 300) {
      uVar11 = 300;
    }
    else {
      uVar11 = uVar11 & 0xffff;
    }
  }
  else {
    uVar11 = 1000;
  }
  FUN_080130b0(uVar9 * uVar10 + uVar11 * (10 - uVar10) & 0xffff);
  FUN_08012eb8(*(undefined2 *)((int)DAT_0800948c + 0x1e));
  FUN_08012ec4(*(undefined1 *)((int)DAT_0800948c + 0x2a));
  return;
}


/* 0x08009494 | fichier +0x07494 | 1264 octets | FUN_08009494 */

void FUN_08009494(void)

{
  short sVar1;
  int *piVar2;
  int *piVar3;
  byte bVar4;
  ushort uVar5;
  undefined2 uVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  ushort uVar11;
  char cVar12;
  short sVar13;
  uint local_2c;
  undefined4 local_28;
  int local_24;
  
  iVar7 = FUN_0800af04();
  if (iVar7 < 0x1389) {
    iVar7 = FUN_0800af04();
    if (iVar7 < 1000) {
      local_28 = 1000;
    }
    else {
      local_28 = FUN_0800af04();
    }
  }
  else {
    local_28 = 5000;
  }
  iVar7 = FUN_0800aecc();
  if (iVar7 < 0x1389) {
    iVar7 = FUN_0800aecc();
    if (iVar7 < 1000) {
      local_2c = 1000;
    }
    else {
      local_2c = FUN_0800aecc();
    }
  }
  else {
    local_2c = 5000;
  }
  iVar7 = FUN_0800aee8();
  if (iVar7 < 0x1389) {
    iVar7 = FUN_0800aee8();
    if (iVar7 < 1000) {
      uVar5 = 1000;
    }
    else {
      uVar5 = FUN_0800aee8();
    }
  }
  else {
    uVar5 = 5000;
  }
  piVar2 = DAT_08009924;
  uVar11 = uVar5;
  if ((short)(ushort)local_2c <= (short)uVar5) {
    uVar11 = (ushort)local_2c;
  }
  if ((short)uVar5 <= (short)(ushort)local_2c) {
    uVar5 = (ushort)local_2c;
  }
  *(ushort *)(DAT_08009924 + 2) = uVar5 - uVar11;
  *(short *)(piVar2 + 1) = 1000 - (short)piVar2[2];
  *(ushort *)((int)piVar2 + 10) = uVar11 - 0xc80;
  if ((short)piVar2[1] == 0) {
    if ((int)(short)piVar2[2] * (int)*(short *)((int)piVar2 + 10) < 0) {
      *DAT_08009924 = -0x80000000;
    }
    else {
      *DAT_08009924 = 0x7fffffff;
    }
  }
  else {
    *DAT_08009924 =
         ((int)(short)DAT_08009924[2] * (int)*(short *)((int)DAT_08009924 + 10)) /
         (int)(uint)*(ushort *)(DAT_08009924 + 1);
  }
  if (*DAT_08009924 < 0x8000) {
    if (*DAT_08009924 < -0x8000) {
      sVar13 = (short)DAT_08009928;
    }
    else {
      sVar13 = (short)*DAT_08009924;
    }
  }
  else {
    sVar13 = 0x7fff;
  }
  *(ushort *)(DAT_08009924 + 3) = sVar13 + uVar11;
  if ((0xc80 < (short)uVar11) && (uVar11 = uVar5, (short)uVar5 < 0x1068)) {
    uVar11 = *(ushort *)(DAT_08009924 + 3);
  }
  local_2c = (uint)uVar11;
  if ((int)((uint)*(byte *)(DAT_0800992c + 4) << 0x1c) < 0) {
    *(ushort *)(DAT_0800992c + 0x12) = uVar11;
  }
  iVar7 = FUN_0800af24();
  if (iVar7 < 500) {
    *(ushort *)(DAT_0800992c + 0x12) = uVar11;
  }
  else if (*(ushort *)(DAT_0800992c + 0x12) < uVar11) {
    *(ushort *)(DAT_0800992c + 0x12) = uVar11;
  }
  if ((int)((uint)*(byte *)(DAT_0800992c + 4) << 0x1b) < 0) {
    uVar6 = FUN_0800ae50();
    *(undefined2 *)(DAT_0800992c + 6) = uVar6;
  }
  if ((int)((uint)*(byte *)(DAT_0800992c + 4) << 0x1a) < 0) {
    uVar6 = FUN_0800ae50();
    *(undefined2 *)(DAT_0800992c + 8) = uVar6;
  }
  if ((int)((uint)*(byte *)(DAT_0800992c + 4) << 0x19) < 0) {
    uVar6 = FUN_0800ae50();
    *(undefined2 *)(DAT_0800992c + 10) = uVar6;
  }
  if (*(short *)(DAT_0800992c + 6) == *(short *)(DAT_0800992c + 8)) {
    sVar13 = *(short *)(DAT_0800992c + 8);
  }
  else {
    sVar13 = *(short *)(DAT_0800992c + 6);
    *(undefined2 *)(DAT_0800992c + 10) = *(undefined2 *)(DAT_0800992c + 8);
  }
  if ((short)(sVar13 - *(short *)(DAT_0800992c + 10)) < 0) {
    uVar8 = FUN_0800ae50();
    FUN_08011024(uVar8,(int)sVar13,DAT_0800992c + 6);
  }
  else {
    uVar8 = FUN_0800ae50();
    FUN_08011010(uVar8,(int)sVar13,DAT_0800992c + 6);
  }
  if (*(char *)(DAT_0800992c + 4) < '\0') {
    uVar6 = FUN_0800ae70();
    *(undefined2 *)(DAT_0800992c + 0xc) = uVar6;
  }
  if ((*(byte *)(DAT_0800992c + 5) & 1) != 0) {
    uVar6 = FUN_0800ae70();
    *(undefined2 *)(DAT_0800992c + 0xe) = uVar6;
  }
  if ((int)((uint)*(byte *)(DAT_0800992c + 5) << 0x1e) < 0) {
    uVar6 = FUN_0800ae70();
    *(undefined2 *)(DAT_0800992c + 0x10) = uVar6;
  }
  if (*(short *)(DAT_0800992c + 0xc) == *(short *)(DAT_0800992c + 0xe)) {
    sVar1 = *(short *)(DAT_0800992c + 0xe);
  }
  else {
    sVar1 = *(short *)(DAT_0800992c + 0xc);
    *(undefined2 *)(DAT_0800992c + 0x10) = *(undefined2 *)(DAT_0800992c + 0xe);
  }
  if ((short)(sVar1 - *(short *)(DAT_0800992c + 0x10)) < 0) {
    uVar8 = FUN_0800ae70();
    FUN_08011024(uVar8,(int)sVar1,DAT_0800992c + 0xc);
  }
  else {
    uVar8 = FUN_0800ae70();
    FUN_08011010(uVar8,(int)sVar1,DAT_0800992c + 0xc);
  }
  iVar7 = FUN_08018fde(*(undefined2 *)(DAT_0800992c + 0x12),(int)*(short *)(DAT_0800992c + 6),
                       DAT_08009930 + 0xe0,DAT_08009930 + 0xce,DAT_08009930 + 8,DAT_08009930,0xb);
  FUN_08018fde(*(undefined2 *)(DAT_0800992c + 0x12),(int)*(short *)(DAT_0800992c + 0xc),
               DAT_08009930 + 0xe0,DAT_08009930 + 0xce,DAT_08009930 + 8,DAT_08009930,0xb);
  FUN_0801308c();
  iVar9 = FUN_0800af18();
  if (iVar7 <= iVar9) {
    FUN_0801308c(iVar7);
  }
  iVar7 = FUN_0800af40();
  if (iVar7 < 0x2711) {
    iVar7 = FUN_0800af40();
    if (iVar7 < 5000) {
      iVar7 = 5000;
    }
    else {
      iVar7 = FUN_0800af40();
    }
  }
  else {
    iVar7 = 10000;
  }
  iVar10 = FUN_0800af18();
  iVar9 = DAT_0800992c;
  local_24 = (iVar7 * iVar10) / 100;
  if ((int)((uint)*(byte *)(DAT_0800992c + 5) << 0x1d) < 0) {
    bVar4 = *(byte *)(DAT_0800992c + 4) & 7;
    if (bVar4 == 1) {
      if (*(char *)(DAT_0800992c + 0x14) < '\n') {
        if ((uVar11 < (ushort)local_28) || ((ushort)local_28 < 0xc80)) {
          *(undefined1 *)(DAT_0800992c + 0x14) = 0;
        }
        else {
          *(char *)(DAT_0800992c + 0x14) = *(char *)(DAT_0800992c + 0x14) + '\x01';
        }
      }
      else {
        *(undefined1 *)(DAT_0800992c + 0x14) = 0;
        *(byte *)(iVar9 + 4) = (*(byte *)(iVar9 + 4) & 0xf8) + 3;
        iVar7 = FUN_0800af24();
        if (iVar7 <= local_24) {
          local_24 = FUN_0800af24();
        }
      }
    }
    else if (bVar4 == 2) {
      if (*(char *)(DAT_0800992c + 0x14) < '\n') {
        FUN_08010e48(&local_28,&local_2c,&local_24);
      }
      else {
        *(undefined1 *)(DAT_0800992c + 0x14) = 0;
        *(byte *)(iVar9 + 4) = (*(byte *)(iVar9 + 4) & 0xf8) + 1;
        if (((ushort)local_28 <= uVar11) && (0xc7f < (ushort)local_28)) {
          *(undefined1 *)(DAT_0800992c + 0x14) = 1;
        }
      }
    }
    else if (bVar4 == 3) {
      *(byte *)(DAT_0800992c + 4) = (*(byte *)(DAT_0800992c + 4) & 0xf8) + 2;
      FUN_08010e48(&local_28,&local_2c,&local_24);
    }
    else {
      *(byte *)(DAT_0800992c + 4) = (*(byte *)(DAT_0800992c + 4) & 0xf8) + 1;
      if ((uVar11 < (ushort)local_28) || ((ushort)local_28 < 0xc80)) {
        *(undefined1 *)(DAT_0800992c + 0x14) = 0;
      }
      else {
        cVar12 = *(char *)(DAT_0800992c + 0x14) + '\x01';
        if (0x7f < *(char *)(DAT_0800992c + 0x14) + 1) {
          cVar12 = '\x7f';
        }
        *(char *)(DAT_0800992c + 0x14) = cVar12;
      }
    }
  }
  else {
    *(byte *)(DAT_0800992c + 5) = (*(byte *)(DAT_0800992c + 5) & 0xfb) + 4;
    *(byte *)(iVar9 + 4) = (*(byte *)(iVar9 + 4) & 0xf8) + 4;
    *(undefined1 *)(iVar9 + 0x14) = 0;
  }
  iVar7 = local_24 / 100;
  if (iVar7 < 0x2711) {
    if (iVar7 < 0) {
      *(undefined2 *)((int)DAT_08009924 + 6) = 0;
    }
    else {
      *(short *)((int)DAT_08009924 + 6) = (short)iVar7;
    }
  }
  else {
    *(undefined2 *)((int)DAT_08009924 + 6) = 10000;
  }
  iVar7 = FUN_0800ade4();
  if (iVar7 == 0) {
    FUN_080130d8(*(undefined2 *)((int)DAT_08009924 + 6));
  }
  else {
    FUN_080130d8(0);
  }
  piVar2 = DAT_08009998;
  *(byte *)(DAT_08009998 + 1) = *(byte *)(DAT_08009998 + 1) & 0xf7;
  *(byte *)(piVar2 + 1) = *(byte *)(piVar2 + 1) & 0xef;
  *(byte *)(piVar2 + 1) = *(byte *)(piVar2 + 1) & 0xdf;
  *(short *)(piVar2 + 2) = sVar13;
  *(byte *)(piVar2 + 1) = *(byte *)(piVar2 + 1) & 0xbf;
  *(byte *)(piVar2 + 1) = *(byte *)(piVar2 + 1) & 0x7f;
  piVar3 = DAT_08009998;
  *(byte *)((int)DAT_08009998 + 5) = *(byte *)((int)piVar2 + 5) & 0xfe;
  *(short *)((int)piVar3 + 0xe) = sVar1;
  *(byte *)((int)DAT_08009998 + 5) = *(byte *)((int)piVar3 + 5) & 0xfd;
  *DAT_08009998 = local_24;
  return;
}


/* 0x0800999C | fichier +0x0799C | 144 octets | FUN_0800999c */

void FUN_0800999c(void)

{
  short sVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int in_r3;
  int local_18;
  
  local_18 = in_r3;
  FUN_08013010(1);
  uVar2 = FUN_0800af58();
  FUN_08010160(uVar2,&local_18);
  FUN_08013010(0);
  iVar3 = FUN_08018222(0,10000);
  iVar3 = local_18 - iVar3;
  iVar4 = FUN_080184f8();
  iVar4 = FUN_08018222((10000 - iVar4) * 0x98b,10000);
  local_18 = FUN_080182ce((local_18 - iVar4) * 10000,iVar3);
  if (local_18 < 0x2711) {
    if (local_18 < DAT_08009a2c) {
      local_18 = DAT_08009a2c;
    }
  }
  else {
    local_18 = 10000;
  }
  sVar1 = FUN_08018222(local_18 * 10000,10000);
  FUN_080130cc((int)sVar1);
  return;
}


/* 0x08009A30 | fichier +0x07A30 | 812 octets | FUN_08009a30 */

void FUN_08009a30(void)

{
  bool bVar1;
  int *piVar2;
  undefined2 uVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  uint uVar9;
  
  FUN_0801301c(1);
  if (*(char *)((int)DAT_08009d64 + 0x53) != '\0') {
    iVar4 = FUN_08018528();
    *DAT_08009d64 = iVar4;
  }
  iVar5 = FUN_08018528();
  piVar2 = DAT_08009d64;
  iVar5 = iVar5 - *DAT_08009d64;
  iVar4 = iVar5;
  if (iVar5 < 0) {
    iVar4 = -iVar5;
  }
  if (iVar4 < 0x32) {
    iVar4 = (int)(short)iVar5;
  }
  else {
    iVar4 = 0;
  }
  if ((char)DAT_08009d64[0x15] == '\0') {
    *(undefined1 *)(DAT_08009d64 + 0x15) = 1;
    *(undefined1 *)((int)piVar2 + 0x55) = 4;
    FUN_0801857c();
    FUN_08012f18();
    uVar3 = FUN_0800ad9c();
    *(undefined2 *)(DAT_08009d68 + 0x1c) = uVar3;
  }
  else {
    bVar1 = false;
    switch(*(undefined1 *)((int)DAT_08009d64 + 0x55)) {
    default:
      iVar5 = FUN_08018510();
      if (iVar5 == 0) {
        *(undefined1 *)((int)DAT_08009d64 + 0x55) = 1;
        uVar6 = FUN_0801854c();
        uVar7 = FUN_08018570();
        uVar8 = FUN_0800ad9c();
        FUN_08010408(uVar8,uVar7,iVar4,uVar6,*(undefined1 *)(DAT_08009d68 + 0x2d),
                     DAT_08009d68 + 0x1c,(int)DAT_08009d64 + 0x71);
        FUN_08012f18(*(undefined2 *)(DAT_08009d68 + 0x1c));
        FUN_08010704();
      }
      break;
    case 1:
      iVar5 = FUN_0800ae20();
      if (iVar5 == 1) {
        *(undefined1 *)((int)DAT_08009d64 + 0x55) = 3;
        FUN_08012f18(0);
        uVar3 = FUN_0800ad9c();
        *(undefined2 *)(DAT_08009d68 + 0x1c) = uVar3;
      }
      else {
        iVar5 = FUN_08018510();
        if (iVar5 == 1) {
          iVar4 = FUN_0800ad9c();
          if ((((int)(*(ushort *)(DAT_08009d68 + 0x28) + 500) < iVar4) ||
              (iVar4 = FUN_0800ad9c(), iVar4 <= (int)(uint)*(ushort *)(DAT_08009d68 + 0x28))) &&
             ((iVar4 = FUN_0800ad9c(), iVar4 + 1000 < (int)(uint)*(ushort *)(DAT_08009d68 + 0x28) ||
              (iVar4 = FUN_0800ad9c(), (int)(uint)*(ushort *)(DAT_08009d68 + 0x28) <= iVar4)))) {
            bVar1 = true;
          }
          else {
            piVar2 = DAT_08009d64;
            uVar9 = *(byte *)((int)DAT_08009d64 + 0x56) + 1;
            if (0xff < uVar9) {
              uVar9 = 0xff;
            }
            *(char *)((int)DAT_08009d64 + 0x56) = (char)uVar9;
            if (*(byte *)((int)piVar2 + 0x56) < 0x78) {
              *(undefined1 *)((int)DAT_08009d64 + 0x55) = 6;
            }
            else {
              bVar1 = true;
            }
          }
        }
        else {
          iVar5 = FUN_0800ae14();
          if (iVar5 == 1) {
            *(undefined1 *)((int)DAT_08009d64 + 0x55) = 2;
            FUN_08012f18(10000);
            uVar3 = FUN_0800ad9c();
            *(undefined2 *)(DAT_08009d68 + 0x1c) = uVar3;
          }
          else {
            uVar6 = FUN_0801854c();
            uVar7 = FUN_08018570();
            uVar8 = FUN_0800ad9c();
            FUN_08010408(uVar8,uVar7,iVar4,uVar6,*(undefined1 *)(DAT_08009d68 + 0x2d),
                         DAT_08009d68 + 0x1c,(int)DAT_08009d64 + 0x71);
            FUN_08012f18(*(undefined2 *)(DAT_08009d68 + 0x1c));
            FUN_08010704();
          }
        }
      }
      break;
    case 2:
      iVar5 = FUN_0800ae14();
      if (iVar5 == 0) {
        *(undefined1 *)((int)DAT_08009d64 + 0x55) = 1;
        uVar6 = FUN_0801854c();
        uVar7 = FUN_08018570();
        uVar8 = FUN_0800ad9c();
        FUN_08010408(uVar8,uVar7,iVar4,uVar6,*(undefined1 *)(DAT_08009d68 + 0x2d),
                     DAT_08009d68 + 0x1c,(int)DAT_08009d64 + 0x71);
        FUN_08012f18(*(undefined2 *)(DAT_08009d68 + 0x1c));
        FUN_08010704();
      }
      break;
    case 3:
      iVar5 = FUN_0800ae20();
      if (iVar5 == 0) {
        *(undefined1 *)((int)DAT_08009d64 + 0x55) = 1;
        uVar6 = FUN_0801854c();
        uVar7 = FUN_08018570();
        uVar8 = FUN_0800ad9c();
        FUN_08010408(uVar8,uVar7,iVar4,uVar6,*(undefined1 *)(DAT_08009d68 + 0x2d),
                     DAT_08009d68 + 0x1c,(int)DAT_08009d64 + 0x71);
        FUN_08012f18(*(undefined2 *)(DAT_08009d68 + 0x1c));
        FUN_08010704();
      }
      break;
    case 4:
      *(undefined1 *)((int)DAT_08009d64 + 0x55) = 1;
      uVar6 = FUN_0801854c();
      uVar7 = FUN_08018570();
      uVar8 = FUN_0800ad9c();
      FUN_08010408(uVar8,uVar7,iVar4,uVar6,*(undefined1 *)(DAT_08009d68 + 0x2d),DAT_08009d68 + 0x1c,
                   (int)DAT_08009d64 + 0x71);
      FUN_08012f18(*(undefined2 *)(DAT_08009d68 + 0x1c));
      FUN_08010704();
      break;
    case 5:
      iVar5 = FUN_08018510();
      if (iVar5 == 0) {
        *(undefined1 *)((int)DAT_08009d64 + 0x55) = 1;
        uVar6 = FUN_0801854c();
        uVar7 = FUN_08018570();
        uVar8 = FUN_0800ad9c();
        FUN_08010408(uVar8,uVar7,iVar4,uVar6,*(undefined1 *)(DAT_08009d68 + 0x2d),
                     DAT_08009d68 + 0x1c,(int)DAT_08009d64 + 0x71);
        FUN_08012f18(*(undefined2 *)(DAT_08009d68 + 0x1c));
        FUN_08010704();
      }
    }
    piVar2 = DAT_08009d64;
    if (bVar1) {
      *(undefined1 *)((int)DAT_08009d64 + 0x55) = 5;
      *(undefined1 *)((int)piVar2 + 0x56) = 0;
      FUN_08012f18(*(undefined2 *)(DAT_08009d68 + 0x28));
      uVar3 = FUN_0800ad9c();
      *(undefined2 *)(DAT_08009d68 + 0x1c) = uVar3;
    }
  }
  *(undefined1 *)((int)DAT_08009d64 + 0x53) = 0;
  iVar4 = FUN_08018528();
  *DAT_08009d64 = iVar4;
  FUN_0801301c(0);
  FUN_08012ed0(*(undefined2 *)(DAT_08009d68 + 0x1c));
  return;
}


/* 0x08009D6C | fichier +0x07D6C | 250 octets | FUN_08009d6c */

/* Recopie des données entre zones de mémoire interne dans une routine de
 * gestion persistante.
 */


/* 0x08009E70 | fichier +0x07E70 | 40 octets | FUN_08009e70 */

/* Adapte les paramètres avant une opération du pilote de mémoire interne.
 */


/* 0x08009E98 | fichier +0x07E98 | 52 octets | FUN_08009e98 */

/* Enveloppe une opération d'effacement et restaure l'état de contrôle.
 */


/* 0x08009ED4 | fichier +0x07ED4 | 18 octets | FUN_08009ed4 */

bool FUN_08009ed4(void)

{
  int iVar1;
  
  iVar1 = FUN_080081e4();
  return iVar1 != 1;
}


/* 0x08009EE8 | fichier +0x07EE8 | 196 octets | FUN_08009ee8 */

bool FUN_08009ee8(int param_1,int param_2,int param_3,int param_4)

{
  uint uVar1;
  bool bVar2;
  undefined4 local_828;
  undefined1 auStack_824 [2046];
  ushort local_26;
  
  FUN_080031d6(auStack_824,0x800);
  if ((param_1 + param_3 < 0x801) && (param_2 != 0)) {
    if (param_4 == 1) {
      local_828 = DAT_08009fac;
    }
    else if (param_4 == 2) {
      local_828 = DAT_08009fb0;
    }
    else {
      local_828 = DAT_08009fac;
    }
    FUN_08009fb8(local_828,auStack_824,0x800);
    uVar1 = FUN_0800aa50(auStack_824,0x7fe);
    bVar2 = local_26 == uVar1;
    if (bVar2) {
      FUN_080031a4(param_2,auStack_824 + param_1,param_3);
      *DAT_08009fb4 = *DAT_08009fb4 & 0xfd;
    }
    else {
      *DAT_08009fb4 = (*DAT_08009fb4 & 0xfd) + 2;
    }
  }
  else {
    bVar2 = false;
  }
  return bVar2;
}


/* 0x08009FB8 | fichier +0x07FB8 | 28 octets | FUN_08009fb8 */

undefined4 FUN_08009fb8(int param_1,int param_2,int param_3)

{
  uint uVar1;
  
  for (uVar1 = 0; (int)uVar1 < param_3; uVar1 = uVar1 + 1 & 0xffff) {
    *(undefined1 *)(param_2 + uVar1) = *(undefined1 *)(param_1 + uVar1);
  }
  return 1;
}


/* 0x08009FD4 | fichier +0x07FD4 | 6 octets | FUN_08009fd4 */

undefined1 FUN_08009fd4(undefined1 *param_1)

{
  return *param_1;
}


/* 0x08009FDC | fichier +0x07FDC | 194 octets | FUN_08009fdc */

/* Prépare un enregistrement intègre et demande sa sauvegarde en mémoire
 * interne.
 */
