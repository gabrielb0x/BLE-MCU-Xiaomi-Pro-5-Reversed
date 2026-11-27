/* DEPRD5C, extrait classé par adresse Thumb.
 * Adresses de 0x08012000 à 0x08013FFF.
 * Les déclarations, types et avertissements du décompilateur restent visibles.
 * Voir README.md pour la cartographie et les liens vers le pseudo-C annoté.
 */

/* 0x080123B8 | fichier +0x103B8 | 158 octets | FUN_080123b8 */

void FUN_080123b8(void)

{
  ushort *puVar1;
  
  puVar1 = DAT_08012460;
  if ((int)((uint)*(byte *)(DAT_08012458 + 6) << 0x1c) < 0) {
    *DAT_08012460 = 0;
  }
  else if (*(char *)(DAT_08012458 + 2) < *(char *)(DAT_0801245c + 0x18)) {
    *DAT_08012460 = 0;
  }
  else {
    *DAT_08012460 = *DAT_08012460 + 1;
    if (*(ushort *)(DAT_0801245c + 0x19) <= *puVar1) {
      *(byte *)(DAT_08012458 + 6) = (*(byte *)(DAT_08012458 + 6) & 0xf7) + 8;
      *DAT_08012460 = 0;
    }
  }
  puVar1 = DAT_08012464;
  if ((int)((uint)*(byte *)(DAT_08012458 + 6) << 0x1c) < 0) {
    if (*(char *)(DAT_0801245c + 0x1b) < *(char *)(DAT_08012458 + 2)) {
      *DAT_08012464 = 0;
    }
    else {
      *DAT_08012464 = *DAT_08012464 + 1;
      if (*(ushort *)(DAT_0801245c + 0x1c) <= *puVar1) {
        *(byte *)(DAT_08012458 + 6) = *(byte *)(DAT_08012458 + 6) & 0xf7;
        *DAT_08012464 = 0;
      }
    }
  }
  return;
}


/* 0x08012468 | fichier +0x10468 | 166 octets | FUN_08012468 */

void FUN_08012468(void)

{
  ushort *puVar1;
  
  puVar1 = DAT_0801251c;
  if (((*DAT_08012510 == '\x01') || (*DAT_08012510 == '\x02')) &&
     (-1 < (int)((uint)*(byte *)(DAT_08012514 + 6) << 0x1a))) {
    if (*(char *)(DAT_08012518 + 0x1e) < *(char *)(DAT_08012514 + 1)) {
      *DAT_0801251c = 0;
    }
    else {
      *DAT_0801251c = *DAT_0801251c + 1;
      if (*(ushort *)(DAT_08012518 + 0x1f) <= *puVar1) {
        *(byte *)(DAT_08012514 + 6) = (*(byte *)(DAT_08012514 + 6) & 0xdf) + 0x20;
        *DAT_0801251c = 0;
      }
    }
  }
  puVar1 = DAT_08012520;
  if ((int)((uint)*(byte *)(DAT_08012514 + 6) << 0x1a) < 0) {
    if (*(char *)(DAT_08012514 + 1) < *(char *)(DAT_08012518 + 0x21)) {
      *DAT_08012520 = 0;
    }
    else {
      *DAT_08012520 = *DAT_08012520 + 1;
      if (*(ushort *)(DAT_08012518 + 0x22) <= *puVar1) {
        *(byte *)(DAT_08012514 + 6) = *(byte *)(DAT_08012514 + 6) & 0xdf;
        *DAT_08012520 = 0;
      }
    }
  }
  return;
}


/* 0x08012524 | fichier +0x10524 | 142 octets | FUN_08012524 */

void FUN_08012524(void)

{
  ushort *puVar1;
  ushort *puVar2;
  
  puVar2 = DAT_080125c0;
  puVar1 = DAT_080125bc;
  if ((int)((uint)*(byte *)(DAT_080125b4 + 9) << 0x1e) < 0) {
    if (*(char *)(DAT_080125b8 + 0x33) < *(char *)(DAT_080125b4 + 8)) {
      *DAT_080125c0 = 0;
    }
    else {
      *DAT_080125c0 = *DAT_080125c0 + 1;
      if (*(ushort *)(DAT_080125b8 + 0x34) <= *puVar2) {
        *(byte *)(DAT_080125b4 + 9) = *(byte *)(DAT_080125b4 + 9) & 0xfd;
        *DAT_080125c0 = 0;
      }
    }
  }
  else if (*(char *)(DAT_080125b4 + 8) < *(char *)(DAT_080125b8 + 0x30)) {
    *DAT_080125bc = 0;
  }
  else {
    *DAT_080125bc = *DAT_080125bc + 1;
    if (*(ushort *)(DAT_080125b8 + 0x31) <= *puVar1) {
      *(byte *)(DAT_080125b4 + 9) = (*(byte *)(DAT_080125b4 + 9) & 0xfd) + 2;
      *DAT_080125bc = 0;
    }
  }
  return;
}


/* 0x080125C4 | fichier +0x105C4 | 194 octets | FUN_080125c4 */

void FUN_080125c4(void)

{
  ushort *puVar1;
  
  puVar1 = DAT_08012694;
  if (((*DAT_08012688 == '\x01') || (*DAT_08012688 == '\x02')) &&
     (-1 < (int)((uint)*(byte *)(DAT_0801268c + 0xc) << 0x19))) {
    if (*(ushort *)(DAT_08012690 + 0x32) < *(ushort *)(DAT_0801268c + 4)) {
      *DAT_08012694 = 0;
    }
    else {
      *DAT_08012694 = *DAT_08012694 + 1;
      if (*(ushort *)(DAT_08012690 + 0x36) <= *puVar1) {
        *(byte *)(DAT_0801268c + 0xc) = (*(byte *)(DAT_0801268c + 0xc) & 0xbf) + 0x40;
        *DAT_08012694 = 0;
        *DAT_08012698 = 0;
      }
    }
  }
  puVar1 = DAT_08012698;
  if ((int)((uint)*(byte *)(DAT_0801268c + 0xc) << 0x19) < 0) {
    if ((*DAT_08012688 == '\0') && (99 < *(uint *)(DAT_0801269c + 4))) {
      *(byte *)(DAT_0801268c + 0xc) = *(byte *)(DAT_0801268c + 0xc) & 0xbf;
      *DAT_08012698 = 0;
    }
    else if (*(ushort *)(DAT_0801268c + 4) < *(ushort *)(DAT_08012690 + 0x34)) {
      *DAT_08012698 = 0;
    }
    else {
      *DAT_08012698 = *DAT_08012698 + 1;
      if (*(ushort *)(DAT_08012690 + 0x38) <= *puVar1) {
        *(byte *)(DAT_0801268c + 0xc) = *(byte *)(DAT_0801268c + 0xc) & 0xbf;
        *DAT_08012698 = 0;
      }
    }
  }
  return;
}


/* 0x080126A0 | fichier +0x106A0 | 24 octets | FUN_080126a0 */

void FUN_080126a0(ushort *param_1,int param_2)

{
  if (param_2 == 0) {
    *param_1 = *param_1 & 0xffbf;
  }
  else {
    *param_1 = *param_1 | 0x40;
  }
  return;
}


/* 0x080126B8 | fichier +0x106B8 | 28 octets | FUN_080126b8 */

void FUN_080126b8(void)

{
  FUN_080126a0(DAT_080126d4,0);
  FUN_080126d8(DAT_080126d4);
  FUN_0800e6a4(0x1000,0);
  return;
}


/* 0x080126D8 | fichier +0x106D8 | 54 octets | FUN_080126d8 */

void FUN_080126d8(int param_1)

{
  if (param_1 == DAT_08012710) {
    FUN_0800e6c4(DAT_08012710 >> 0x12,1);
    FUN_0800e6c4(param_1 >> 0x12,0);
  }
  else if (param_1 == DAT_08012714) {
    FUN_0800e6c4(0x80000);
    FUN_0800e6c4(0x80000,0);
  }
  return;
}


/* 0x08012718 | fichier +0x10718 | 18 octets | FUN_08012718 */

bool FUN_08012718(int param_1,ushort param_2)

{
  return (*(ushort *)(param_1 + 8) & param_2) != 0;
}


/* 0x0801272A | fichier +0x1072A | 6 octets | FUN_0801272a */

undefined2 FUN_0801272a(int param_1)

{
  return *(undefined2 *)(param_1 + 0xc);
}


/* 0x08012730 | fichier +0x10730 | 4 octets | FUN_08012730 */

void FUN_08012730(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0xc) = param_2;
  return;
}


/* 0x08012734 | fichier +0x10734 | 60 octets | FUN_08012734 */

void FUN_08012734(ushort *param_1,ushort *param_2)

{
  *param_1 = *param_1 & 0x3040 |
             *param_2 | param_2[1] | param_2[2] | param_2[3] | param_2[4] | param_2[5] | param_2[6]
             | param_2[7];
  param_1[0xe] = param_1[0xe] & 0xf7ff;
  param_1[8] = param_2[8];
  return;
}


/* 0x08012770 | fichier +0x10770 | 16 octets | FUN_08012770 */

void FUN_08012770(void)

{
  FUN_0800e624(1);
  FUN_080126b8();
  return;
}


/* 0x08012780 | fichier +0x10780 | 8 octets | FUN_08012780 */

void FUN_08012780(void)

{
  FUN_08012788();
  return;
}


/* 0x08012788 | fichier +0x10788 | 92 octets | FUN_08012788 */

void FUN_08012788(void)

{
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  undefined2 local_10;
  undefined2 local_e;
  undefined2 local_c;
  undefined2 local_a;
  undefined2 local_8;
  
  FUN_080127ec();
  FUN_0800a7de(DAT_080127e4,0x10);
  local_18 = 0;
  local_16 = 0x104;
  local_14 = 0;
  local_12 = 2;
  local_10 = 1;
  local_e = 0x200;
  local_c = 8;
  local_a = 0;
  local_8 = 7;
  FUN_08012734(DAT_080127e8,&local_18);
  FUN_080126a0(DAT_080127e8,1);
  return;
}


/* 0x080127EC | fichier +0x107EC | 126 octets | FUN_080127ec */

undefined8 FUN_080127ec(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 local_18;
  undefined1 uStack_16;
  undefined1 local_15;
  undefined4 uStack_14;
  undefined4 local_10;
  undefined4 local_c;
  
  local_18 = (undefined2)param_1;
  uStack_16 = (undefined1)((uint)param_1 >> 0x10);
  local_15 = (undefined1)((uint)param_1 >> 0x18);
  uStack_14 = param_2;
  local_10 = param_3;
  local_c = param_4;
  FUN_0800a7b0(&local_18);
  FUN_0800e6a4(4,1);
  FUN_0800e6a4(0x1001,1);
  local_18 = 0x20;
  local_15 = 0;
  local_10 = 2;
  local_c = 0;
  FUN_0800a5c8(DAT_0801286c,&local_18);
  local_18 = 0x80;
  local_15 = 0;
  local_10 = 2;
  FUN_0800a5c8(DAT_0801286c,&local_18);
  local_18 = 0x40;
  local_15 = 0;
  local_10 = 0;
  FUN_0800a5c8(DAT_0801286c,&local_18);
  local_18 = 0x10;
  local_15 = 0;
  local_10 = 1;
  FUN_0800a5c8(DAT_0801286c,&local_18);
  return CONCAT44(uStack_14,CONCAT13(local_15,CONCAT12(uStack_16,local_18)));
}


/* 0x08012870 | fichier +0x10870 | 98 octets | FUN_08012870 */

undefined1 FUN_08012870(undefined4 param_1)

{
  undefined1 uVar1;
  ushort uVar2;
  int iVar3;
  bool bVar4;
  undefined4 local_10;
  
  uVar2 = 0;
  do {
    iVar3 = FUN_08012718(DAT_080128d4,2);
    if (iVar3 != 0) break;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x8001);
  FUN_08012730(DAT_080128d4,param_1);
  local_10 = 10;
  do {
    bVar4 = local_10 != 0;
    local_10 = local_10 + -1;
  } while (bVar4);
  uVar2 = 0;
  do {
    iVar3 = FUN_08012718(DAT_080128d4,1);
    if (iVar3 != 0) break;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x8001);
  uVar1 = FUN_0801272a(DAT_080128d4);
  return uVar1;
}


/* 0x080128D8 | fichier +0x108D8 | 26 octets | FUN_080128d8 */

void FUN_080128d8(void)

{
  if (*(uint *)(DAT_080128f4 + 0x24) >> 0x18 == 0) {
    *DAT_080128f8 = 1;
  }
  else {
    *DAT_080128f8 = 0;
  }
  return;
}


/* 0x080128FC | fichier +0x108FC | 2 octets | SVC_Handler */

void SVC_Handler(void)

{
  return;
}


/* 0x08012900 | fichier +0x10900 | 52 octets | FUN_08012900 */

void FUN_08012900(void)

{
  byte *pbVar1;
  int iVar2;
  
  pbVar1 = DAT_08012934;
  *DAT_08012934 = *DAT_08012934 & 0xfe;
  *pbVar1 = *pbVar1 & 0xfd;
  *pbVar1 = *pbVar1 & 0xfb;
  *pbVar1 = *pbVar1 & 0xf7;
  iVar2 = DAT_08012938;
  *(undefined1 *)(DAT_08012938 + 7) = 0x19;
  *(undefined1 *)(iVar2 + 8) = 0x19;
  return;
}


/* 0x0801293C | fichier +0x1093C | 118 octets | FUN_0801293c */

void FUN_0801293c(void)

{
  undefined1 *puVar1;
  byte *pbVar2;
  
  puVar1 = DAT_080129b8;
  *DAT_080129b8 = *DAT_080129b4;
  puVar1[1] = DAT_080129b4[1];
  puVar1[2] = DAT_080129b4[2];
  puVar1[3] = DAT_080129b4[3];
  puVar1[4] = DAT_080129b4[4];
  pbVar2 = DAT_080129bc;
  if ((int)((uint)(byte)puVar1[6] << 0x19) < 0) {
    *DAT_080129bc = 0;
  }
  else if ((char)puVar1[5] < (char)puVar1[2]) {
    *DAT_080129bc = *DAT_080129bc + 1;
    if (10 < *pbVar2) {
      DAT_080129b8[5] = DAT_080129b8[2];
      *DAT_080129c0 = *DAT_080129c0 | 0x1000;
      *DAT_080129bc = 0;
    }
  }
  else {
    *DAT_080129bc = 0;
  }
  return;
}


/* 0x080129C4 | fichier +0x109C4 | 40 octets | FUN_080129c4 */

void FUN_080129c4(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_080129f0;
  *DAT_080129f0 = *DAT_080129ec;
  *(undefined2 *)(puVar1 + 1) = *(undefined2 *)(DAT_080129ec + 1);
  *(undefined2 *)((int)puVar1 + 6) = *(undefined2 *)((int)DAT_080129ec + 6);
  *(undefined2 *)(puVar1 + 2) = *(undefined2 *)(DAT_080129ec + 2);
  *(undefined1 *)((int)puVar1 + 10) = *(undefined1 *)((int)DAT_080129ec + 10);
  *(undefined1 *)((int)puVar1 + 0xb) = *(undefined1 *)((int)DAT_080129ec + 0xb);
  return;
}


/* 0x080129F4 | fichier +0x109F4 | 34 octets | FUN_080129f4 */

void FUN_080129f4(void)

{
  if (*DAT_08012a18 != '\0') {
    if (*DAT_08012a1c < 10) {
      *DAT_08012a1c = *DAT_08012a1c + 1;
    }
    else {
      *DAT_08012a18 = '\0';
    }
  }
  return;
}


/* 0x08012A20 | fichier +0x10A20 | 8 octets | FUN_08012a20 */

void FUN_08012a20(void)

{
  FUN_080132bc();
  return;
}


/* 0x08012A28 | fichier +0x10A28 | 40 octets | FUN_08012a28 */

void FUN_08012a28(int param_1,byte param_2)

{
  if (param_1 == DAT_08012a50) {
    *DAT_08012a54 = *DAT_08012a54 & 0xf0 | param_2 & 0xf;
  }
  else if (param_1 == DAT_08012a58) {
    *DAT_08012a54 = *DAT_08012a54 & 0xf | param_2 << 4;
  }
  return;
}


/* 0x08012A5C | fichier +0x10A5C | 96 octets | FUN_08012a5c */

void FUN_08012a5c(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined1 local_14;
  undefined1 local_13;
  undefined1 local_12;
  undefined1 local_11;
  undefined1 local_10;
  undefined1 local_f;
  undefined1 local_e;
  undefined1 local_d;
  undefined4 local_c;
  undefined4 local_8;
  
  local_8._2_1_ = (undefined1)((uint)param_2 >> 0x10);
  local_14 = local_8._2_1_;
  local_8._0_1_ = (undefined1)param_2;
  local_13 = (undefined1)local_8;
  local_c._3_1_ = (undefined1)((uint)param_1 >> 0x18);
  local_12 = local_c._3_1_;
  local_8._1_1_ = (undefined1)((uint)param_2 >> 8);
  local_11 = local_8._1_1_;
  local_c = param_1;
  local_8 = param_2;
  iVar1 = FUN_0800ed80(0,&local_14);
  if (iVar1 != 0) {
    local_10 = local_c._2_1_;
    local_f = local_c._1_1_;
    local_e = (undefined1)local_c;
    local_d = 0x40;
    FUN_0800ea3c(0,&local_10);
  }
  return;
}


/* 0x08012ABC | fichier +0x10ABC | 206 octets | FUN_08012abc */

void FUN_08012abc(void)

{
  uint *puVar1;
  uint *puVar2;
  int iVar3;
  
  iVar3 = 0;
  *DAT_08012b8c = *DAT_08012b8c | 1;
  do {
    iVar3 = iVar3 + 1;
    if ((int)(*DAT_08012b8c << 0x1e) < 0) break;
  } while (iVar3 != 0x500);
  if ((int)(*DAT_08012b8c << 0x1e) < 0) {
    FUN_08006b20();
    puVar1 = DAT_08012b98;
    *DAT_08012b98 = *DAT_08012b98 & 0xfffffffc;
    *puVar1 = *puVar1;
    puVar1 = DAT_08012b8c;
    DAT_08012b8c[1] = DAT_08012b8c[1];
    puVar1[1] = puVar1[1];
    puVar1[1] = puVar1[1];
    puVar2 = DAT_08012b8c;
    DAT_08012b8c[1] = puVar1[1] & DAT_08012b9c;
    puVar2[0x10] = puVar2[0x10] & 0xfffffffc;
    puVar2[1] = puVar2[1];
    puVar2[0x10] = puVar2[0x10] | 1;
    *puVar2 = *puVar2 | 0x1000000;
    puVar1 = DAT_08012b8c;
    do {
    } while ((*DAT_08012b8c & 0x2000000) == 0);
    DAT_08012b8c[1] = DAT_08012b8c[1] & 0xfffffffc;
    puVar1[1] = puVar1[1] | 3;
    do {
    } while ((DAT_08012b8c[1] & 0xc) != 0xc);
  }
  else {
    *DAT_08012b94 = DAT_08012b90;
  }
  return;
}


/* 0x08012BA0 | fichier +0x10BA0 | 308 octets | FUN_08012ba0 */

/* WARNING: Removing unreachable block (ram,0x08012bd8) */
/* WARNING: Removing unreachable block (ram,0x08012bd0) */
/* WARNING: Removing unreachable block (ram,0x08012bd4) */
/* WARNING: Removing unreachable block (ram,0x08012be6) */
/* WARNING: Removing unreachable block (ram,0x08012bda) */

void FUN_08012ba0(void)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 local_28;
  
  uVar2 = DAT_08012cd4;
  bVar1 = false;
  FUN_0800e4cc(0x10000);
  iVar3 = FUN_0800e8a4();
  if (iVar3 == 1) {
    if (DAT_08012cd4 < uVar2) {
      uVar5 = 0x30000;
      iVar3 = 0;
      local_28 = 2;
    }
    else if (uVar2 == DAT_08012cd4) {
      uVar5 = 0x30000;
      iVar3 = 0;
      local_28 = 0;
    }
    else if (DAT_08012cd4 == uVar2 * (DAT_08012cd4 / uVar2)) {
      uVar5 = 0x10000;
      iVar3 = (DAT_08012cd4 / uVar2 - 2) * 0x40000;
      local_28 = 0;
    }
    else {
      uVar5 = 0x30000;
      iVar3 = (DAT_08012cd8 / uVar2 - 2) * 0x40000;
      local_28 = 0;
    }
    iVar4 = FUN_0800e858(99);
    if (iVar4 == 0) {
      FUN_0800e540(4,0x60);
      do {
        iVar4 = FUN_0800e914();
      } while (iVar4 != 1);
      bVar1 = true;
    }
    FUN_0800e60c(0);
    FUN_08008360(0);
    FUN_0800e4b4(0);
    FUN_0800e598(0);
    FUN_0800e580(0);
    FUN_0800e6f0(0);
    FUN_0800e5b0(uVar5,iVar3,local_28);
    FUN_0800e6f0(1);
    do {
      iVar3 = FUN_0800e858(0x39);
    } while (iVar3 == 0);
    FUN_0800e60c(3);
    do {
      iVar3 = FUN_0800e894();
    } while (iVar3 != 0xc);
    if (bVar1) {
      FUN_0800e540(0,0x60);
    }
  }
  else {
    FUN_08012e10();
  }
  return;
}


/* 0x08012CDC | fichier +0x10CDC | 298 octets | FUN_08012cdc */

/* WARNING: Removing unreachable block (ram,0x08012d12) */
/* WARNING: Removing unreachable block (ram,0x08012d0a) */
/* WARNING: Removing unreachable block (ram,0x08012d0e) */
/* WARNING: Removing unreachable block (ram,0x08012d20) */
/* WARNING: Removing unreachable block (ram,0x08012d14) */

void FUN_08012cdc(void)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 local_28;
  
  uVar2 = DAT_08012e08;
  bVar1 = false;
  FUN_0800e518(1);
  iVar3 = FUN_0800e8dc();
  if (iVar3 == 1) {
    if (DAT_08012e08 < uVar2) {
      uVar5 = 1;
      iVar3 = 0;
      local_28 = 2;
    }
    else if (uVar2 == DAT_08012e08) {
      uVar5 = 1;
      iVar3 = 0;
      local_28 = 0;
    }
    else if (DAT_08012e08 == uVar2 * (DAT_08012e08 / uVar2)) {
      uVar5 = 0;
      iVar3 = (DAT_08012e08 / uVar2 - 2) * 0x40000;
      local_28 = 0;
    }
    else {
      uVar5 = 1;
      iVar3 = (DAT_08012e0c / uVar2 - 2) * 0x40000;
      local_28 = 0;
    }
    iVar4 = FUN_0800e858(99);
    if (iVar4 == 0) {
      FUN_0800e540(4,0x60);
      do {
        iVar4 = FUN_0800e914();
      } while (iVar4 != 1);
      bVar1 = true;
    }
    FUN_0800e60c(0);
    FUN_08008360(0);
    FUN_0800e4b4(0);
    FUN_0800e598(0);
    FUN_0800e580(0);
    FUN_0800e6f0(0);
    FUN_0800e5b0(uVar5,iVar3,local_28);
    FUN_0800e6f0(1);
    do {
      iVar3 = FUN_0800e858(0x39);
    } while (iVar3 == 0);
    FUN_0800e60c(3);
    do {
      iVar3 = FUN_0800e894();
    } while (iVar3 != 0xc);
    if (bVar1) {
      FUN_0800e540(0,0x60);
    }
  }
  else {
    FUN_08012e10();
  }
  return;
}


/* 0x08012E10 | fichier +0x10E10 | 74 octets | FUN_08012e10 */

void FUN_08012e10(void)

{
  int iVar1;
  
  iVar1 = FUN_0800e858(99);
  if (iVar1 == 0) {
    FUN_0800e540(4,0x60);
    do {
      iVar1 = FUN_0800e914();
    } while (iVar1 != 1);
  }
  FUN_080082e8(0x10);
  FUN_0800e60c(0);
  do {
    iVar1 = FUN_0800e894();
  } while (iVar1 != 0);
  FUN_08008360();
  FUN_0800e4b4(0);
  FUN_0800e598(0);
  FUN_0800e580(0);
  return;
}


/* 0x08012E5C | fichier +0x10E5C | 6 octets | FUN_08012e5c */

void FUN_08012e5c(undefined4 param_1)

{
  *DAT_08012e64 = param_1;
  return;
}


/* 0x08012E68 | fichier +0x10E68 | 8 octets | FUN_08012e68 */

void FUN_08012e68(undefined4 param_1)

{
  *(undefined4 *)(DAT_08012e70 + 0x46) = param_1;
  return;
}


/* 0x08012E74 | fichier +0x10E74 | 8 octets | FUN_08012e74 */

void FUN_08012e74(undefined4 param_1)

{
  *(undefined4 *)(DAT_08012e7c + 0x17) = param_1;
  return;
}


/* 0x08012E80 | fichier +0x10E80 | 8 octets | FUN_08012e80 */

void FUN_08012e80(undefined4 param_1)

{
  *(undefined4 *)(DAT_08012e88 + 0x1b) = param_1;
  return;
}


/* 0x08012E8C | fichier +0x10E8C | 12 octets | FUN_08012e8c */

void FUN_08012e8c(undefined4 param_1)

{
  *(short *)(DAT_08012e98 + 2) = (short)param_1;
  *(undefined4 *)(DAT_08012e9c + 0x2f) = param_1;
  return;
}


/* 0x08012EA0 | fichier +0x10EA0 | 8 octets | FUN_08012ea0 */

void FUN_08012ea0(undefined2 param_1)

{
  *(undefined2 *)(DAT_08012ea8 + 0x2d) = param_1;
  return;
}


/* 0x08012EAC | fichier +0x10EAC | 6 octets | FUN_08012eac */

void FUN_08012eac(undefined2 param_1)

{
  *(undefined2 *)(DAT_08012eb4 + 0x20) = param_1;
  return;
}


/* 0x08012EB8 | fichier +0x10EB8 | 8 octets | FUN_08012eb8 */

void FUN_08012eb8(undefined2 param_1)

{
  *(undefined2 *)(DAT_08012ec0 + 0x41) = param_1;
  return;
}


/* 0x08012EC4 | fichier +0x10EC4 | 8 octets | FUN_08012ec4 */

void FUN_08012ec4(undefined1 param_1)

{
  *(undefined1 *)(DAT_08012ecc + 0x43) = param_1;
  return;
}


/* 0x08012ED0 | fichier +0x10ED0 | 62 octets | FUN_08012ed0 */

void FUN_08012ed0(int param_1)

{
  byte *pbVar1;
  
  pbVar1 = DAT_08012f10;
  *DAT_08012f10 = (char)(param_1 / 100) + (0x32 < param_1 % 100);
  *(uint *)(DAT_08012f10 + 0xc) = (uint)*DAT_08012f10 * (*(uint *)(pbVar1 + 8) / 100);
  *(short *)(DAT_08012f14 + 0x27) = (short)param_1;
  return;
}


/* 0x08012F18 | fichier +0x10F18 | 8 octets | FUN_08012f18 */

void FUN_08012f18(undefined2 param_1)

{
  *(undefined2 *)(DAT_08012f20 + 0x13) = param_1;
  return;
}


/* 0x08012F24 | fichier +0x10F24 | 6 octets | FUN_08012f24 */

void FUN_08012f24(undefined2 param_1)

{
  *(undefined2 *)(DAT_08012f2c + 0x10) = param_1;
  return;
}


/* 0x08012F30 | fichier +0x10F30 | 6 octets | FUN_08012f30 */

void FUN_08012f30(undefined4 param_1)

{
  *(undefined4 *)(DAT_08012f38 + 4) = param_1;
  return;
}


/* 0x08012F3C | fichier +0x10F3C | 6 octets | FUN_08012f3c */

void FUN_08012f3c(undefined4 param_1)

{
  *(undefined4 *)(DAT_08012f44 + 8) = param_1;
  return;
}


/* 0x08012F48 | fichier +0x10F48 | 6 octets | FUN_08012f48 */

void FUN_08012f48(undefined4 param_1)

{
  *(undefined4 *)(DAT_08012f50 + 0xc) = param_1;
  return;
}


/* 0x08012F54 | fichier +0x10F54 | 6 octets | FUN_08012f54 */

void FUN_08012f54(undefined1 param_1)

{
  *(undefined1 *)(DAT_08012f5c + 0x12) = param_1;
  return;
}


/* 0x08012F60 | fichier +0x10F60 | 18 octets | FUN_08012f60 */

void FUN_08012f60(int param_1)

{
  *(char *)(DAT_08012f74 + 0x22) = (char)param_1;
  if (param_1 == 1) {
    *DAT_08012f78 = 0;
  }
  return;
}


/* 0x08012F7C | fichier +0x10F7C | 6 octets | FUN_08012f7c */

void FUN_08012f7c(undefined4 param_1)

{
  *(undefined4 *)(DAT_08012f84 + 0x34) = param_1;
  return;
}


/* 0x08012F88 | fichier +0x10F88 | 20 octets | FUN_08012f88 */

void FUN_08012f88(undefined1 param_1)

{
  int iVar1;
  
  iVar1 = DAT_08012f9c;
  *(undefined1 *)(DAT_08012f9c + 0x45) = param_1;
  if (*(char *)(iVar1 + 0x45) == '\x01') {
    *DAT_08012fa0 = 1;
  }
  return;
}


/* 0x08012FA4 | fichier +0x10FA4 | 6 octets | FUN_08012fa4 */

void FUN_08012fa4(undefined1 param_1)

{
  *(undefined1 *)(DAT_08012fac + 0x1f) = param_1;
  return;
}


/* 0x08012FB0 | fichier +0x10FB0 | 6 octets | FUN_08012fb0 */

void FUN_08012fb0(undefined1 param_1)

{
  *(undefined1 *)(DAT_08012fb8 + 5) = param_1;
  return;
}


/* 0x08012FBC | fichier +0x10FBC | 8 octets | FUN_08012fbc */

void FUN_08012fbc(undefined1 param_1)

{
  *(undefined1 *)(DAT_08012fc4 + 0x2c) = param_1;
  return;
}


/* 0x08012FC8 | fichier +0x10FC8 | 8 octets | FUN_08012fc8 */

void FUN_08012fc8(undefined1 param_1)

{
  *(undefined1 *)(DAT_08012fd0 + 0x44) = param_1;
  return;
}


/* 0x08012FD4 | fichier +0x10FD4 | 8 octets | FUN_08012fd4 */

void FUN_08012fd4(undefined1 param_1)

{
  *(undefined1 *)(DAT_08012fdc + 0x29) = param_1;
  return;
}


/* 0x08012FE0 | fichier +0x10FE0 | 8 octets | FUN_08012fe0 */

void FUN_08012fe0(undefined1 param_1)

{
  *(undefined1 *)(DAT_08012fe8 + 0x33) = param_1;
  return;
}


/* 0x08012FEC | fichier +0x10FEC | 6 octets | FUN_08012fec */

void FUN_08012fec(undefined1 param_1)

{
  *(undefined1 *)(DAT_08012ff4 + 0x16) = param_1;
  return;
}


/* 0x08012FF8 | fichier +0x10FF8 | 6 octets | FUN_08012ff8 */

void FUN_08012ff8(undefined1 param_1)

{
  *DAT_08013000 = param_1;
  return;
}


/* 0x08013004 | fichier +0x11004 | 8 octets | FUN_08013004 */

void FUN_08013004(undefined1 param_1)

{
  *(undefined1 *)(DAT_0801300c + 0x38) = param_1;
  return;
}


/* 0x08013010 | fichier +0x11010 | 8 octets | FUN_08013010 */

void FUN_08013010(undefined1 param_1)

{
  *(undefined1 *)(DAT_08013018 + 0x23) = param_1;
  return;
}


/* 0x0801301C | fichier +0x1101C | 8 octets | FUN_0801301c */

void FUN_0801301c(undefined1 param_1)

{
  *(undefined1 *)(DAT_08013024 + 0x26) = param_1;
  return;
}


/* 0x08013028 | fichier +0x11028 | 6 octets | FUN_08013028 */

void FUN_08013028(undefined2 param_1)

{
  *(undefined2 *)(DAT_08013030 + 0x2a) = param_1;
  return;
}


/* 0x08013034 | fichier +0x11034 | 30 octets | FUN_08013034 */

void FUN_08013034(undefined4 param_1)

{
  byte *pbVar1;
  
  pbVar1 = DAT_08013054;
  *(undefined4 *)(DAT_08013054 + 8) = param_1;
  *(uint *)(DAT_08013054 + 0xc) = (uint)*DAT_08013054 * (*(uint *)(pbVar1 + 8) / 100);
  *(undefined4 *)(DAT_08013058 + 0x39) = param_1;
  return;
}


/* 0x0801305C | fichier +0x1105C | 8 octets | FUN_0801305c */

void FUN_0801305c(undefined4 param_1)

{
  *(undefined4 *)(DAT_08013064 + 0x12) = param_1;
  return;
}


/* 0x08013068 | fichier +0x11068 | 8 octets | FUN_08013068 */

void FUN_08013068(undefined4 param_1)

{
  *(undefined4 *)(DAT_08013070 + 10) = param_1;
  return;
}


/* 0x08013074 | fichier +0x11074 | 8 octets | FUN_08013074 */

void FUN_08013074(undefined4 param_1)

{
  *(undefined4 *)(DAT_0801307c + 0xe) = param_1;
  return;
}


/* 0x08013080 | fichier +0x11080 | 8 octets | FUN_08013080 */

void FUN_08013080(undefined4 param_1)

{
  *(undefined4 *)(DAT_08013088 + 6) = param_1;
  return;
}


/* 0x0801308C | fichier +0x1108C | 6 octets | FUN_0801308c */

void FUN_0801308c(undefined2 param_1)

{
  *DAT_08013094 = param_1;
  return;
}


/* 0x08013098 | fichier +0x11098 | 8 octets | FUN_08013098 */

void FUN_08013098(undefined2 param_1)

{
  *(undefined2 *)(DAT_080130a0 + 1) = param_1;
  return;
}


/* 0x080130A4 | fichier +0x110A4 | 8 octets | FUN_080130a4 */

void FUN_080130a4(undefined2 param_1)

{
  *(undefined2 *)(DAT_080130ac + 0x3d) = param_1;
  return;
}


/* 0x080130B0 | fichier +0x110B0 | 18 octets | FUN_080130b0 */

void FUN_080130b0(int param_1)

{
  *(char *)(DAT_080130c4 + 1) = (char)(param_1 / 100);
  *(short *)(DAT_080130c8 + 0x3f) = (short)param_1;
  return;
}


/* 0x080130CC | fichier +0x110CC | 6 octets | FUN_080130cc */

void FUN_080130cc(undefined2 param_1)

{
  *(undefined2 *)(DAT_080130d4 + 0x24) = param_1;
  return;
}


/* 0x080130D8 | fichier +0x110D8 | 6 octets | FUN_080130d8 */

void FUN_080130d8(undefined2 param_1)

{
  *DAT_080130e0 = param_1;
  return;
}


/* 0x080130E4 | fichier +0x110E4 | 8 octets | FUN_080130e4 */

void FUN_080130e4(undefined2 param_1)

{
  *(undefined2 *)(DAT_080130ec + 3) = param_1;
  return;
}


/* 0x080130F0 | fichier +0x110F0 | 10 octets | FUN_080130f0 */

void FUN_080130f0(void)

{
  FUN_08007b8c(0);
  return;
}


/* 0x080130FC | fichier +0x110FC | 398 octets | FUN_080130fc */

void FUN_080130fc(void)

{
  char cVar1;
  ushort *puVar2;
  byte *pbVar3;
  
  cVar1 = *DAT_0801328c;
  if (cVar1 == '\0') {
    *DAT_08013290 = 0;
    *DAT_08013294 = 3;
    FUN_08007bc4(0);
    *DAT_0801328c = '\x01';
    FUN_08007cd0(5);
  }
  else if (cVar1 == '\x01') {
    *DAT_08013294 = 3;
    puVar2 = DAT_080132a4;
    if (*DAT_08013298 == '\x02') {
      *DAT_08013298 = '\0';
      FUN_08007c9c();
      *DAT_0801329c = *DAT_0801329c + 1;
      *DAT_080132a0 = *DAT_080132a0 + 1;
      *DAT_0801328c = '\x03';
      *DAT_080132a4 = 0;
    }
    else if (*DAT_08013298 == '\x01') {
      *DAT_08013298 = '\0';
      FUN_08007cc0();
      *DAT_0801328c = '\x02';
      *DAT_080132a4 = 0;
    }
    else {
      *DAT_080132a4 = *DAT_080132a4 + 1;
      if (5999 < *puVar2) {
        *DAT_080132a4 = 0;
        FUN_0800e94c(1);
        FUN_0800f938(6);
        DataSynchronizationBarrier(0xf);
        *DAT_080132a8 = (*DAT_080132a8 & 0x700 | DAT_080132ac) + 4;
        DataSynchronizationBarrier(0xf);
        do {
                    /* WARNING: Do nothing block with infinite loop */
        } while( true );
      }
    }
  }
  else if (cVar1 == '\x02') {
    *DAT_08013294 = 2;
    pbVar3 = DAT_080132b0;
    *DAT_080132b0 = *DAT_080132b0 + 1;
    if (5 < *pbVar3) {
      *DAT_080132b4 = '\x02';
      *DAT_080132b0 = 0;
      *DAT_08013294 = 3;
      FUN_08007bc4(2);
      *DAT_0801328c = '\x01';
      FUN_08007cd0(5);
    }
    if (*DAT_080132b4 == '\0') {
      FUN_080042f4();
      FUN_0800abec();
    }
    *DAT_080132b4 = *DAT_080132b4 + -1;
  }
  else if (cVar1 == '\x03') {
    *DAT_08013294 = 1;
    puVar2 = DAT_080132b8;
    *DAT_080132b8 = *DAT_080132b8 + 1;
    if (699 < *puVar2) {
      *DAT_08013294 = 3;
      *DAT_080132b8 = 0;
      FUN_08007bc4(3);
      *DAT_0801328c = '\x01';
      FUN_08007cd0(5);
    }
  }
  return;
}


/* 0x080132BC | fichier +0x112BC | 126 octets | FUN_080132bc */

int FUN_080132bc(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  if (0x86f < *DAT_0801333c) {
    *DAT_0801333c = 0;
    iVar1 = DAT_08013348;
    if (*DAT_08013340 < *DAT_08013344) {
      iVar2 = *DAT_08013344 - *DAT_08013340;
      *(uint *)(DAT_08013348 + 0x11) = (uint)(iVar2 * 10000) / 0x4718;
      if (*(uint *)(iVar1 + 0x11) < 0x28) {
        *(undefined4 *)(iVar1 + 0x11) = 0x28;
      }
      if (10000 < *(uint *)(DAT_08013348 + 0x11)) {
        *(undefined4 *)(DAT_08013348 + 0x11) = 10000;
      }
      *DAT_0801334c = *DAT_0801334c | 0x8000;
    }
    else {
      *DAT_08013344 = *DAT_08013340;
    }
  }
  return iVar2;
}


/* 0x08013350 | fichier +0x11350 | 608 octets | FUN_08013350 */

void FUN_08013350(void)

{
  byte *pbVar1;
  
  pbVar1 = DAT_080135cc;
  if (*(char *)(DAT_080135b0 + 0xc) < '\0') {
    *DAT_080135b4 = 0;
    *DAT_080135b8 = 0;
    *DAT_080135bc = 0;
    *DAT_080135c0 = 0;
  }
  else {
    if (((*DAT_080135c4 == '\x02') || (*DAT_080135c4 == '\x01')) &&
       (*(ushort *)(DAT_080135b0 + 8) < 0x109a)) {
      if ((((int)((uint)*(byte *)(DAT_080135b0 + 0xc) << 0x1c) < 0 ||
           (int)((uint)*(byte *)(DAT_080135b0 + 0xc) << 0x1b) < 0) ||
           (int)((uint)*(byte *)(DAT_080135b0 + 0xc) << 0x19) < 0) &&
         (*(char *)(DAT_080135c8 + 3) == '\0')) {
        *DAT_080135cc = *DAT_080135cc + 1;
        if (*(ushort *)(DAT_080135d0 + 0x12) < (ushort)*pbVar1) {
          *DAT_080135b4 = 0;
          *DAT_080135cc = 0;
          *(undefined1 *)(DAT_080135d4 + 0x24) = 1;
        }
      }
      else if (((*(ushort *)(DAT_080135d0 + 0xe) < *(ushort *)(DAT_080135b0 + 6)) &&
               (*(ushort *)(DAT_080135d0 + 0x10) < *(ushort *)(DAT_080135b0 + 4))) ||
              (*(char *)(DAT_080135c8 + 3) != '\0')) {
        *DAT_080135cc = 0;
        *DAT_080135b4 = 0;
      }
      else {
        *DAT_080135cc = 0;
        pbVar1 = DAT_080135b4;
        *DAT_080135b4 = *DAT_080135b4 + 1;
        if (*(ushort *)(DAT_080135d0 + 0x12) <= (ushort)*pbVar1) {
          *DAT_080135b4 = 0;
          *(undefined1 *)(DAT_080135d4 + 0x24) = 1;
        }
      }
    }
    else {
      *DAT_080135cc = 0;
      *DAT_080135b4 = 0;
    }
    pbVar1 = DAT_080135d8;
    if (((*DAT_080135c4 == '\x02') || (*DAT_080135c4 == '\0')) &&
       ((0xe0f < *(ushort *)(DAT_080135b0 + 6) && (3999 < *(ushort *)(DAT_080135b0 + 4))))) {
      if (((*(byte *)(DAT_080135b0 + 0xc) & 1) == 0 &&
          -1 < (int)((uint)*(byte *)(DAT_080135b0 + 0xc) << 0x1e)) &&
          (*(byte *)(DAT_080135b0 + 0x17) & 1) == 0) {
        if (((*(ushort *)(DAT_080135b0 + 8) < *(ushort *)(DAT_080135d0 + 8)) ||
            ((uint)(int)*(short *)(DAT_080135d0 + 10) < *(uint *)(DAT_080135dc + 4))) ||
           (*DAT_080135c4 != '\0')) {
          *DAT_080135d8 = 0;
          *DAT_080135b8 = 0;
        }
        else {
          *DAT_080135b8 = *DAT_080135b8 + 1;
          *DAT_080135d8 = 0;
          if (*(ushort *)(DAT_080135d0 + 0xc) <= *DAT_080135b8) {
            *DAT_080135b8 = 0;
            *(undefined1 *)(DAT_080135d4 + 0x1f) = 1;
          }
        }
      }
      else {
        *DAT_080135d8 = *DAT_080135d8 + 1;
        if (10 < *pbVar1) {
          *pbVar1 = 0;
          *DAT_080135b8 = 0;
          *(undefined1 *)(DAT_080135d4 + 0x1f) = 1;
        }
      }
    }
    else {
      *DAT_080135d8 = 0;
      *DAT_080135b8 = 0;
    }
    pbVar1 = DAT_080135c0;
    if (*(char *)(DAT_080135d4 + 0x24) == '\x01') {
      *DAT_080135c0 = *DAT_080135c0 + 1;
      if (0x13 < *pbVar1) {
        *(undefined1 *)(DAT_080135d4 + 0x24) = 0;
      }
    }
    else {
      *DAT_080135c0 = 0;
    }
    pbVar1 = DAT_080135bc;
    if (*(char *)(DAT_080135d4 + 0x1f) == '\x01') {
      *DAT_080135bc = *DAT_080135bc + 1;
      if (0x13 < *pbVar1) {
        *(undefined1 *)(DAT_080135d4 + 0x1f) = 0;
      }
    }
    else {
      *DAT_080135bc = 0;
    }
    if (*(ushort *)(DAT_080135e0 + 0x13) < 0x251d) {
      *DAT_080135e4 = 1;
    }
    if (499 < *(ushort *)(DAT_080135e0 + 0x13)) {
      *DAT_080135e8 = 1;
    }
    if ((*DAT_080135e4 == 1) && (*(char *)(DAT_080135d4 + 0x1f) == '\x01')) {
      *DAT_080135e4 = 0;
      FUN_0800f938(8);
    }
    if ((*DAT_080135e8 == 1) && (*(char *)(DAT_080135d4 + 0x24) == '\x01')) {
      *DAT_080135e8 = 0;
      FUN_0800f938(9);
    }
  }
  return;
}


/* 0x080135EC | fichier +0x115EC | 108 octets | FUN_080135ec */

void FUN_080135ec(void)

{
  if (*DAT_08013658 == '\0') {
    *DAT_0801365c = *DAT_0801365c + 1;
    *DAT_08013660 = 0;
    if (5 < *DAT_0801365c) {
      *DAT_0801365c = 0;
      *DAT_08013664 = 0;
    }
  }
  else if (*DAT_08013658 == '\x01') {
    *DAT_08013660 = *DAT_08013660 + 1;
    *DAT_0801365c = 0;
    if (5 < *DAT_08013660) {
      *DAT_08013660 = 0;
      *DAT_08013664 = 0;
    }
  }
  else {
    *DAT_0801365c = 0;
    *DAT_08013660 = 0;
    *DAT_08013664 = *DAT_08013664 + 1;
  }
  return;
}


/* 0x08013668 | fichier +0x11668 | 12 octets | FUN_08013668 */

void FUN_08013668(undefined4 param_1)

{
  FUN_08012e5c(param_1);
  return;
}


/* 0x08013674 | fichier +0x11674 | 168 octets | FUN_08013674 */

undefined4 FUN_08013674(undefined4 param_1)

{
  byte bVar1;
  int iVar2;
  undefined1 auStack_60 [36];
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 uStack_30;
  undefined2 local_2c;
  undefined2 local_2a;
  ushort local_28;
  undefined2 local_26;
  
  bVar1 = 0;
  FUN_080031d6(&local_3c,0x30);
  while ((bVar1 < 3 && (iVar2 = FUN_0800cb0c(&local_3c), iVar2 != 1))) {
    bVar1 = bVar1 + 1;
  }
  local_3c = *(undefined4 *)(DAT_0801371c + 0x17);
  local_38 = *(undefined4 *)(DAT_0801371c + 0x1b);
  local_2c = 0;
  local_2a = *(undefined2 *)(DAT_0801371c + 0x41);
  local_28 = (ushort)*(byte *)(DAT_0801371c + 0x43);
  local_34 = param_1;
  local_26 = FUN_0800aa50(&local_3c,0x16);
  bVar1 = 0;
  while( true ) {
    if (2 < bVar1) {
      return 0;
    }
    FUN_080031a4(auStack_60,&local_2c,0x20);
    iVar2 = FUN_0800cccc(local_3c,local_38,local_34,uStack_30);
    if ((iVar2 != 0) && (iVar2 = FUN_0800cb0c(&local_3c), iVar2 != 0)) break;
    bVar1 = bVar1 + 1;
  }
  *DAT_08013720 = 1;
  FUN_08012f30(local_34);
  FUN_08012f30(local_34);
  return 1;
}


/* 0x08013724 | fichier +0x11724 | 166 octets | FUN_08013724 */

undefined4 FUN_08013724(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  int iVar2;
  undefined1 auStack_60 [32];
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined2 local_30;
  undefined2 local_2e;
  ushort local_2c;
  undefined2 local_2a;
  
  bVar1 = 0;
  FUN_080031d6(&local_40,0x30);
  while ((bVar1 < 3 && (iVar2 = FUN_0800cb0c(&local_40), iVar2 != 1))) {
    bVar1 = bVar1 + 1;
  }
  local_38 = *(undefined4 *)(DAT_080137cc + 0x2f);
  local_30 = *(undefined2 *)(DAT_080137cc + 0x2d);
  local_2e = *(undefined2 *)(DAT_080137cc + 0x41);
  local_2c = (ushort)*(byte *)(DAT_080137cc + 0x43);
  local_40 = param_1;
  local_3c = param_2;
  local_2a = FUN_0800aa50(&local_40,0x16);
  bVar1 = 0;
  while( true ) {
    if (2 < bVar1) {
      return 0;
    }
    FUN_080031a4(auStack_60,&local_30,0x20);
    iVar2 = FUN_0800cccc(local_40,local_3c,local_38,uStack_34);
    if ((iVar2 != 0) && (iVar2 = FUN_0800cb0c(&local_40), iVar2 != 0)) break;
    bVar1 = bVar1 + 1;
  }
  *DAT_080137d0 = 1;
  FUN_08012f3c(local_40);
  FUN_08012f48(local_3c);
  return 1;
}


/* 0x080137D4 | fichier +0x117D4 | 172 octets | FUN_080137d4 */

undefined4 FUN_080137d4(undefined2 param_1,undefined2 param_2)

{
  byte bVar1;
  int iVar2;
  undefined1 auStack_60 [32];
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined2 local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  undefined2 local_2a;
  
  bVar1 = 0;
  FUN_080031d6(&local_40,0x30);
  while ((bVar1 < 3 && (iVar2 = FUN_0800cb0c(&local_40), iVar2 != 1))) {
    bVar1 = bVar1 + 1;
  }
  local_40 = *(undefined4 *)(DAT_08013880 + 0x17);
  local_3c = *(undefined4 *)(DAT_08013880 + 0x1b);
  local_38 = *(undefined4 *)(DAT_08013880 + 0x2f);
  local_30 = *(undefined2 *)(DAT_08013880 + 0x2d);
  local_2e = param_1;
  local_2c = param_2;
  local_2a = FUN_0800aa50(&local_40,0x16);
  bVar1 = 0;
  while( true ) {
    if (2 < bVar1) {
      return 0;
    }
    FUN_080031a4(auStack_60,&local_30,0x20);
    iVar2 = FUN_0800cccc(local_40,local_3c,local_38,uStack_34);
    if ((iVar2 != 0) && (iVar2 = FUN_0800cb0c(&local_40), iVar2 != 0)) break;
    bVar1 = bVar1 + 1;
  }
  *DAT_08013884 = 1;
  FUN_08012f24(local_2e);
  FUN_08012f54((char)local_2c);
  return 1;
}


/* 0x08013888 | fichier +0x11888 | 12 octets | FUN_08013888 */

void FUN_08013888(undefined4 param_1)

{
  FUN_08012f18(param_1);
  return;
}


/* 0x08013894 | fichier +0x11894 | 198 octets | FUN_08013894 */

void FUN_08013894(void)

{
  ushort *puVar1;
  byte *pbVar2;
  int iVar3;
  
  if (*DAT_08013960 == '\x01') {
    *DAT_08013960 = '\0';
    *DAT_08013964 = 0;
    *DAT_08013968 = 0;
  }
  puVar1 = DAT_0801396c;
  switch(*DAT_08013964) {
  case 0:
    FUN_08010c70();
    FUN_08011038();
    *DAT_08013964 = 1;
    break;
  case 1:
    *DAT_0801396c = *DAT_0801396c + 1;
    if (0x32 < *puVar1) {
      *puVar1 = 0;
      iVar3 = FUN_080064c0();
      pbVar2 = DAT_08013970;
      if (iVar3 == 1) {
        *DAT_08013970 = 0;
        *DAT_08013974 = 0;
        *DAT_08013964 = 2;
      }
      else {
        *DAT_08013970 = *DAT_08013970 + 1;
        if (9 < *pbVar2) {
          *pbVar2 = 0;
          *DAT_08013974 = 1;
          *DAT_08013964 = 3;
        }
      }
    }
    break;
  case 2:
    *DAT_0801396c = *DAT_0801396c + 1;
    if (100 < *puVar1) {
      *puVar1 = 0;
      *DAT_08013964 = 3;
    }
    break;
  case 3:
    FUN_08008fc0();
    *DAT_08013964 = 4;
    break;
  case 4:
    *DAT_08013968 = 1;
    break;
  default:
    *DAT_08013964 = 0;
  }
  return;
}


/* 0x08013978 | fichier +0x11978 | 32 octets | FUN_08013978 */

void FUN_08013978(void)

{
  FUN_080111ec();
  FUN_0801140c();
  FUN_08011290();
  FUN_08011304();
  FUN_08011694();
  FUN_080115c4();
  FUN_0801136c();
  return;
}


/* 0x08013998 | fichier +0x11998 | 44 octets | FUN_08013998 */

void FUN_08013998(void)

{
  FUN_08011bf8();
  FUN_08011cd0();
  FUN_080125c4();
  FUN_08011dac();
  FUN_08011e74();
  FUN_08012468();
  FUN_080123b8();
  FUN_08012524();
  FUN_08011994();
  FUN_08011f3c();
  return;
}


/* 0x080139C4 | fichier +0x119C4 | 32 octets | FUN_080139c4 */

void FUN_080139c4(void)

{
  FUN_08016a54();
  FUN_08016df8();
  FUN_08016b2c();
  FUN_08016bec();
  FUN_08016cac();
  FUN_08016d58();
  FUN_080169a4();
  return;
}


/* 0x080139E4 | fichier +0x119E4 | 434 octets | FUN_080139e4 */

/* Accumule le bloc et traite une page complète ou finale. Programme le
 * stockage de transit, compare la relecture et réessaie une fois.
 */


/* 0x08013BAC | fichier +0x11BAC | 130 octets | FUN_08013bac */

void FUN_08013bac(undefined4 *param_1,uint param_2)

{
  undefined2 local_8;
  
  local_8 = CONCAT11((char)param_2 + (char)(param_2 / 0x3c) * -0x3c,(char)((param_2 % 0xe10) / 0x3c)
                    );
  *param_1 = CONCAT13((char)((param_2 - DAT_08013c38 * (param_2 / DAT_08013c38)) / 0xe10),
                      CONCAT12((char)((param_2 - DAT_08013c34 * (param_2 / DAT_08013c34)) /
                                     DAT_08013c38),
                               CONCAT11((char)((param_2 - DAT_08013c30 * (param_2 / DAT_08013c30)) /
                                              DAT_08013c34),(char)(param_2 / DAT_08013c30))));
  *(undefined2 *)(param_1 + 1) = local_8;
  return;
}


/* 0x08013C3C | fichier +0x11C3C | 34 octets | FUN_08013c3c */

undefined4 FUN_08013c3c(void)

{
  undefined4 uVar1;
  bool bVar2;
  undefined4 local_10;
  
  uVar1 = FUN_08003c1c(0x29bc);
  local_10 = 10000;
  do {
    bVar2 = local_10 != 0;
    local_10 = local_10 + -1;
  } while (bVar2);
  return uVar1;
}


/* 0x08013C5E | fichier +0x11C5E | 38 octets | FUN_08013c5e */

void FUN_08013c5e(void)

{
  FUN_08007b5a();
  FUN_08004770(0,8,0x9239,0x11,2);
  FUN_08013c3c();
  FUN_08007fb4();
  return;
}


/* 0x08013C84 | fichier +0x11C84 | 40 octets | FUN_08013c84 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08013c84(int param_1)

{
  if (param_1 == 4) {
    _DAT_e000e010 = _DAT_e000e010 | 4;
  }
  else {
    _DAT_e000e010 = _DAT_e000e010 & 0xfffffffb;
  }
  return;
}


/* 0x08013CAC | fichier +0x11CAC | 8 octets | SysTick_Handler */

void SysTick_Handler(void)

{
  FUN_08006c14();
  return;
}


/* 0x08013CB4 | fichier +0x11CB4 | 188 octets | Early_System_Init */

void Early_System_Init(void)

{
  uint *puVar1;
  uint *puVar2;
  
  *DAT_08013d70 = *DAT_08013d70 | 0xf00000;
  puVar1 = DAT_08013d74;
  DAT_08013d74[9] = DAT_08013d74[9] | 4;
  puVar2 = DAT_08013d74;
  DAT_08013d74[1] = puVar1[1] & DAT_08013d78;
  puVar1 = DAT_08013d74;
  *DAT_08013d74 = *puVar2 & DAT_08013d7c;
  *puVar1 = *puVar1 & 0xfffbffff;
  puVar2 = DAT_08013d74;
  DAT_08013d74[1] = puVar1[1] & DAT_08013d80;
  puVar2[0xb] = 0;
  puVar2[0xc] = 0x3800;
  puVar2[0xd] = 0;
  puVar2[0x10] = 0;
  puVar2[2] = DAT_08013d84;
  puVar2[7] = puVar2[7] | 0x10000000;
  puVar1 = DAT_08013d8c;
  if ((*DAT_08013d88 & 0x400) == 0x400) {
    *DAT_08013d8c = *DAT_08013d8c & 0xfdffffff;
    *puVar1 = *puVar1 | 0x2000000;
  }
  puVar1 = DAT_08013d90;
  *DAT_08013d90 = *DAT_08013d90 | 0x90;
  if ((*puVar1 & 0x100) != 0) {
    *puVar1 = *puVar1 & 0xfffffdff;
  }
  FUN_08012abc();
  DAT_08013d70[-0x20] = DAT_08013d94;
  return;
}


/* 0x08013D98 | fichier +0x11D98 | 58 octets | FUN_08013d98 */

void FUN_08013d98(void)

{
  int iVar1;
  
  if (((*DAT_08013dd4 == '\0') || (*DAT_08013dd4 == '\x04')) || (*DAT_08013dd4 == '\x01')) {
    *DAT_08013dd8 = 1;
    FUN_08016ed0();
  }
  else {
    *DAT_08013dd8 = 0;
  }
  iVar1 = DAT_08013de0;
  *(undefined1 *)(DAT_08013de0 + 6) = *DAT_08013ddc;
  *(undefined1 *)(iVar1 + 5) = *DAT_08013de4;
  return;
}


/* 0x08013DE8 | fichier +0x11DE8 | 1284 octets | FUN_08013de8 */

void FUN_08013de8(void)

{
  ushort *puVar1;
  uint *puVar2;
  ushort *puVar3;
  int iVar4;
  bool bVar5;
  int local_8;
  
  switch(*DAT_080141e4) {
  case 0:
    *DAT_080141e8 = 0;
    FUN_080194fc();
    iVar4 = FUN_08017c7c();
    if (iVar4 == 0) {
      if ((*DAT_080141ec == '\x01') &&
         (iVar4 = FUN_0800a7c8(DAT_080141f0,0x100), puVar1 = DAT_080141f4, iVar4 != 0)) {
        *DAT_080141f4 = *DAT_080141f4 + 1;
        if (4 < *puVar1) {
          *DAT_080141ec = '\0';
        }
      }
      else {
        *DAT_080141f4 = 0;
      }
      puVar3 = DAT_08014208;
      puVar1 = DAT_08014204;
      if (((*DAT_080141f8 == '\0') || (DAT_080141fc[1] != '\0')) || (*DAT_080141fc != '\0')) {
        if (((*DAT_08014214 == '\x01') || (*DAT_08014218 == '\x01')) ||
           ((*DAT_0801421c == '\0' &&
            ((*DAT_080141f8 == '\x02' && ((int)((uint)*(byte *)(DAT_08014220 + 0xc) << 0x1b) < 0))))
           )) {
          *DAT_08014208 = *DAT_08014208 + 1;
          if ((2999 < *puVar3) || ((*DAT_08014214 == '\x01' || (*DAT_08014218 == '\x01')))) {
            *DAT_08014200 = 0;
            *DAT_08014204 = 0;
            *DAT_08014208 = 0;
            *DAT_08014214 = '\0';
            *DAT_08014218 = '\0';
            FUN_080159ac();
            FUN_0800f878();
            *DAT_080141e4 = 3;
            *DAT_08014224 = 0;
          }
        }
        else if (((((int)((uint)*(byte *)(DAT_08014220 + 0xc) << 0x1c) < 0) ||
                  ((int)((uint)*(byte *)(DAT_08014220 + 0xc) << 0x19) < 0)) &&
                 (*DAT_0801421c == '\0')) && (*DAT_080141f8 == '\x02')) {
          *DAT_08014204 = *DAT_08014204 + 1;
          if (11999 < *puVar1) {
            *DAT_08014200 = 0;
            *DAT_08014204 = 0;
            *DAT_08014208 = 0;
            *DAT_080141e4 = 1;
            *DAT_0801420c = 0;
          }
        }
        else {
          iVar4 = FUN_0800a878();
          puVar2 = DAT_08014200;
          if (((iVar4 == 0) && (DAT_080141fc[1] == '\0')) &&
             ((*DAT_0801421c == '\0' && (*DAT_080141f8 == '\x02')))) {
            *DAT_08014200 = *DAT_08014200 + 1;
            if (2999 < *puVar2) {
              *DAT_08014200 = 0;
              *DAT_08014204 = 0;
              *DAT_08014208 = 0;
              *DAT_080141e4 = 1;
              *DAT_0801420c = 0;
            }
          }
          else {
            *DAT_080141fc = '\x01';
            *DAT_0801421c = '\0';
            *DAT_08014210 = '\0';
            *DAT_08014208 = 0;
            *DAT_08014200 = 0;
            *DAT_08014204 = 0;
          }
        }
      }
      else {
        *DAT_080141fc = '\x01';
        *DAT_08014200 = 0;
        *DAT_08014204 = 0;
        *DAT_08014208 = 0;
        *DAT_080141e4 = 1;
        *DAT_0801420c = 0;
        *DAT_08014210 = '\0';
      }
    }
    else {
      *DAT_080141e4 = 4;
    }
    break;
  case 1:
    FUN_08006994();
    iVar4 = FUN_0800a834();
    if (((iVar4 == 1) || (*DAT_0801421c == '\x01')) ||
       ((*DAT_08014210 == '\x01' || ((2 < *DAT_08014228 || (200 < *(uint *)(DAT_0801422c + 4)))))))
    {
      *DAT_08014230 = 0;
      *DAT_080141e4 = 2;
      FUN_080052f4();
    }
    else {
      if (((int)((uint)*(byte *)(DAT_08014220 + 0xc) << 0x1b) < 0) ||
         (iVar4 = FUN_08019524(), iVar4 == 1)) {
        puVar1 = DAT_08014230;
        *DAT_08014230 = *DAT_08014230 + 1;
        if ((499 < *puVar1) || (iVar4 = FUN_08019524(), iVar4 == 1)) {
          FUN_08007b98();
          *DAT_08014230 = 0;
          FUN_080159ac();
          FUN_0800f878();
          *DAT_080141e4 = 3;
          *DAT_08014224 = 0;
        }
      }
      else {
        *DAT_08014230 = 0;
      }
      *DAT_08014228 = 0;
      FUN_080130fc();
    }
    break;
  case 2:
    *DAT_080141e8 = 2;
    puVar1 = DAT_08014234;
    *DAT_08014234 = *DAT_08014234 + 1;
    puVar3 = DAT_08014238;
    if (*puVar1 < 500) {
      if (((*DAT_08014210 == '\x01') || (2 < *DAT_08014228)) || (200 < *(uint *)(DAT_0801422c + 4)))
      {
        *DAT_08014238 = *DAT_08014238 + 1;
        if (3 < *puVar3) {
          *DAT_080141ec = '\0';
          *DAT_08014234 = 0;
          *DAT_08014238 = 0;
          *DAT_0801423c = 0;
          FUN_08007dbc();
          *DAT_08014210 = '\0';
          *DAT_0801421c = '\0';
          *DAT_08014228 = 0;
          *DAT_080141e4 = 0;
        }
      }
      else {
        *DAT_08014238 = 0;
      }
      iVar4 = FUN_0800a7c8(DAT_08014240,0x200);
      puVar1 = DAT_0801423c;
      if ((iVar4 == 0) || (*DAT_08014244 == '\x01')) {
        *DAT_0801423c = *DAT_0801423c + 1;
        if (4 < *puVar1) {
          *DAT_08014248 = 1;
          *DAT_080141ec = '\x01';
          *DAT_08014234 = 0;
          *DAT_08014238 = 0;
          *DAT_0801423c = 0;
          FUN_08007dbc();
          *DAT_08014210 = '\0';
          *DAT_0801421c = '\0';
          *DAT_08014228 = 0;
          *DAT_080141e4 = 0;
        }
      }
      else {
        *DAT_0801423c = 0;
      }
    }
    else {
      *puVar1 = 0;
      *DAT_08014238 = 0;
      *DAT_0801423c = 0;
      *DAT_080141e4 = 1;
      *DAT_0801420c = 0;
      *DAT_0801421c = '\0';
      *DAT_08014228 = 0;
    }
    break;
  case 3:
    *DAT_080141e8 = 5;
    FUN_080130f0();
    *DAT_0801424c = 0xaaaa;
    FUN_0800532c(DAT_08014250,2);
    FUN_08003bdc(0x9f);
    local_8 = 10000;
    do {
      bVar5 = local_8 != 0;
      local_8 = local_8 + -1;
    } while (bVar5);
    FUN_08003c60(8,0x38,DAT_08014254,2);
    puVar1 = DAT_08014258;
    local_8 = 10000;
    do {
      bVar5 = local_8 != 0;
      local_8 = local_8 + -1;
    } while (bVar5);
    if (*DAT_08014254 < 0x28) {
      *DAT_08014258 = *DAT_08014258 + 1;
      if (500 < *puVar1) {
        *puVar1 = 0;
        *(undefined4 *)(DAT_08014240 + 0x18) = 2;
        local_8 = DAT_0801436c;
        do {
          bVar5 = local_8 != 0;
          local_8 = local_8 + -1;
        } while (bVar5);
        FUN_08003bdc(0x10);
        local_8 = 10000;
        do {
          bVar5 = local_8 != 0;
          local_8 = local_8 + -1;
        } while (bVar5);
        FUN_08003bdc(0x10);
      }
    }
    else {
      *DAT_08014370 = 0;
    }
    puVar1 = DAT_08014378;
    if (*DAT_08014374 == '\x01') {
      *DAT_08014378 = *DAT_08014378 + 1;
      if (500 < *puVar1) {
        *puVar1 = 0;
        *DAT_08014374 = '\0';
      }
      iVar4 = FUN_0800a7c8(DAT_0801437c,0x200);
      puVar1 = DAT_08014380;
      if (iVar4 == 0) {
        *DAT_08014380 = *DAT_08014380 + 1;
        if (4 < *puVar1) {
          *puVar1 = 0;
          *DAT_08014374 = '\0';
          FUN_08007dbc();
          *DAT_08014384 = 0;
          *(undefined4 *)(DAT_0801437c + 0x18) = 2;
          local_8 = 10000;
          do {
            bVar5 = local_8 != 0;
            local_8 = local_8 + -1;
          } while (bVar5);
          *(undefined4 *)(DAT_0801437c + 0x28) = 2;
          FUN_08003bdc(0x12);
          local_8 = 10000;
          do {
            bVar5 = local_8 != 0;
            local_8 = local_8 + -1;
          } while (bVar5);
          FUN_08003bdc(0x12);
        }
      }
      else {
        *DAT_08014380 = 0;
      }
    }
    else {
      *DAT_08014378 = 0;
      *DAT_08014380 = 0;
    }
    break;
  case 4:
    *DAT_08014388 = 4;
    iVar4 = FUN_08017c7c();
    if (iVar4 == 0) {
      *DAT_08014384 = 0;
    }
    break;
  default:
    *DAT_08014384 = 0;
  }
  return;
}
