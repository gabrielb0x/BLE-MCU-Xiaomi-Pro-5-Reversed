/* DEPRD5C, extrait classé par adresse Thumb.
 * Adresses de 0x08006000 à 0x08007FFF.
 * Les déclarations, types et avertissements du décompilateur restent visibles.
 * Voir README.md pour la cartographie et les liens vers le pseudo-C annoté.
 */

/* 0x080062B8 | fichier +0x042B8 | 118 octets | FUN_080062b8 */

void FUN_080062b8(void)

{
  byte *pbVar1;
  ushort *puVar2;
  int iVar3;
  
  if (*DAT_08006330 == '\x01') {
    iVar3 = FUN_0800a7c8(DAT_08006334,0x800);
    pbVar1 = DAT_08006338;
    if (iVar3 == 0) {
      *DAT_08006338 = 0;
    }
    else {
      *DAT_08006338 = *DAT_08006338 + 1;
      if (5 < *pbVar1) {
        *pbVar1 = 0;
        *DAT_0800633c = 1;
        *DAT_08006330 = '\0';
      }
    }
    puVar2 = DAT_08006340;
    *DAT_08006340 = *DAT_08006340 + 1;
    if (1000 < *puVar2) {
      *puVar2 = 0;
      *DAT_0800633c = 0;
      *DAT_08006330 = '\0';
    }
  }
  else {
    *DAT_08006340 = 0;
    *DAT_08006338 = 0;
  }
  return;
}


/* 0x08006344 | fichier +0x04344 | 324 octets | FUN_08006344 */

void FUN_08006344(void)

{
  uint *puVar1;
  byte *pbVar2;
  ushort *puVar3;
  int iVar4;
  
  puVar1 = DAT_0800648c;
  *DAT_0800648c = (uint)*(ushort *)(DAT_08006488 + 0x34) * 10;
  if (*DAT_08006490 == '\0') {
    if (((((int)((uint)*(byte *)(DAT_08006494 + 1) << 0x1d) < 0) || (0xe09b < *puVar1)) ||
        (*DAT_08006498 != '\x01')) ||
       (iVar4 = FUN_0800a7c8(DAT_0800649c,0x200), pbVar2 = DAT_080064a0, iVar4 != 0)) {
      *DAT_080064a0 = 0;
    }
    else {
      *DAT_080064a0 = *DAT_080064a0 + 1;
      if (0x3c < *pbVar2) {
        *pbVar2 = 0;
        *DAT_08006490 = '\x01';
      }
    }
    pbVar2 = DAT_080064a8;
    if ((((int)((uint)*(byte *)(DAT_08006494 + 1) << 0x1d) < 0) || (0xe09b < *DAT_0800648c)) ||
       (*DAT_0800648c + 0x5dc < *DAT_080064a4)) {
      *DAT_080064a8 = 0;
    }
    else {
      *DAT_080064a8 = *DAT_080064a8 + 1;
      if (0x96 < *pbVar2) {
        *pbVar2 = 0;
        *DAT_08006490 = '\x01';
      }
    }
    *DAT_080064ac = 0;
  }
  else {
    if ((*DAT_080064b0 == '\0') ||
       (((*DAT_08006498 != '\x01' || (iVar4 = FUN_0800a7c8(DAT_0800649c,0x200), iVar4 == 0)) &&
        ((*DAT_08006498 != '\0' || (*DAT_080064a4 <= *DAT_0800648c + 0x5dc)))))) {
      *DAT_080064ac = 0;
    }
    else {
      puVar3 = DAT_080064ac;
      *DAT_080064ac = *DAT_080064ac + 1;
      if (0x14 < *puVar3) {
        FUN_0800532c(DAT_080064b4,1);
        FUN_0800532c(DAT_080064b8,1);
        *DAT_08006498 = '\0';
        *DAT_080064bc = 1;
        *DAT_08006490 = '\0';
        *DAT_080064ac = 0;
      }
    }
    *DAT_080064a0 = 0;
    *DAT_080064a8 = 0;
  }
  return;
}


/* 0x080064C0 | fichier +0x044C0 | 58 octets | FUN_080064c0 */

undefined4 FUN_080064c0(void)

{
  undefined4 uVar1;
  
  if ((((*DAT_080064fc == '\0') || (*(ushort *)(DAT_08006500 + 6) < 0x7d1)) ||
      (0x1193 < *(ushort *)(DAT_08006500 + 8))) ||
     ((*(char *)(DAT_08006504 + 1) < -0x27 || ('c' < *(char *)(DAT_08006504 + 2))))) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}


/* 0x08006508 | fichier +0x04508 | 264 octets | FUN_08006508 */

void FUN_08006508(void)

{
  char cVar1;
  ushort *puVar2;
  byte *pbVar3;
  ushort *puVar4;
  
  puVar4 = DAT_0800662c;
  puVar2 = DAT_0800661c;
  cVar1 = *DAT_08006614;
  if (cVar1 == '\0') {
    if (*DAT_08006618 == '\x01') {
      *DAT_0800661c = *DAT_0800661c + 1;
      if (9 < *puVar2) {
        *puVar2 = 0;
        FUN_0800f670();
        *DAT_08006614 = '\x01';
      }
    }
    else {
      *DAT_0800661c = 0;
    }
    pbVar3 = DAT_08006624;
    if (*DAT_08006620 == '\x01') {
      *DAT_08006624 = *DAT_08006624 + 1;
      if (1 < *pbVar3) {
        *DAT_08006620 = '\0';
        *DAT_08006624 = 0;
        *DAT_08006628 = *DAT_08006614;
        *DAT_08006614 = '\x02';
      }
    }
    else {
      *DAT_08006624 = 0;
    }
  }
  else if (cVar1 == '\x01') {
    if (*DAT_08006618 == '\x01') {
      *DAT_0800662c = 0;
    }
    else {
      *DAT_0800662c = *DAT_0800662c + 1;
      if (9 < *puVar4) {
        *puVar4 = 0;
        FUN_0800f5d4();
        *DAT_08006614 = '\0';
      }
    }
    pbVar3 = DAT_08006624;
    if (*DAT_08006620 == '\x01') {
      *DAT_08006624 = *DAT_08006624 + 1;
      if (1 < *pbVar3) {
        *DAT_08006620 = '\0';
        *DAT_08006624 = 0;
        *DAT_08006628 = *DAT_08006614;
        *DAT_08006614 = '\x02';
      }
    }
    else {
      *DAT_08006624 = 0;
    }
  }
  else if (cVar1 == '\x02') {
    FUN_0800f534();
    *DAT_08006614 = *DAT_08006628;
  }
  else {
    *DAT_08006628 = '\0';
    *DAT_08006614 = '\0';
  }
  return;
}


/* 0x08006630 | fichier +0x04630 | 146 octets | FUN_08006630 */

void FUN_08006630(void)

{
  int iVar1;
  
  *DAT_080066c4 = 1;
  if ((((*DAT_080066c8 == '\x02') || (*DAT_080066c8 == '\x03')) && (*DAT_080066cc == '\x01')) &&
     (iVar1 = FUN_0800ae14(), iVar1 == 0)) {
    *DAT_080066d0 = 1;
  }
  else {
    *DAT_080066d0 = 0;
  }
  if (((*DAT_080066d4 == '\x01') || (*DAT_080066d8 == '\x01')) ||
     ((*DAT_080066dc == '\0' || (iVar1 = FUN_0800c6a4(), iVar1 == 1)))) {
    *DAT_080066d0 = 0;
  }
  if (((*DAT_080066e0 == '\x01') || (*DAT_080066d8 == '\x01')) ||
     ((*DAT_080066dc == '\0' ||
      ((*DAT_080066e4 == '\x01' || (iVar1 = FUN_0800a7c8(DAT_080066e8,0x100), iVar1 == 0)))))) {
    *DAT_080066c4 = 0;
  }
  return;
}


/* 0x080066EC | fichier +0x046EC | 452 octets | FUN_080066ec */

void FUN_080066ec(void)

{
  if (((((((((*(byte *)(DAT_080068b0 + 2) & 1) == 0 && (*(byte *)(DAT_080068b0 + 2) & 3) >> 1 == 0)
           && (*(byte *)(DAT_080068b0 + 2) & 7) >> 2 == 0) &&
          (*(byte *)(DAT_080068b0 + 2) & 0xf) >> 3 == 0) && -1 < *(char *)(DAT_080068b4 + 0xc)) &&
        (*(byte *)(DAT_080068b8 + 9) & 3) >> 1 == 0) &&
       (*(byte *)(DAT_080068b8 + 9) & 0xf) >> 3 == 0) &&
      -1 < (int)((uint)*(byte *)(DAT_080068b8 + 6) << 0x19)) &&
      -1 < (int)((uint)*(byte *)(DAT_080068b0 + 3) << 0x1d)) {
    *DAT_080068bc = '\0';
  }
  else {
    *DAT_080068bc = '\x01';
  }
  if (((int)((uint)*(byte *)(DAT_080068b4 + 0xc) << 0x1c |
             (uint)*(byte *)(DAT_080068b4 + 0xc) << 0x19 |
             (uint)*(byte *)(DAT_080068b4 + 0xc) << 0x1b | (uint)*(byte *)(DAT_080068c0 + 8) << 0x1c
             | (uint)*(byte *)(DAT_080068c0 + 8) << 0x1b | (uint)*(byte *)(DAT_080068c0 + 8) << 0x1a
            | (uint)*(byte *)(DAT_080068c0 + 8) << 0x19) < 0 ||
      (int)((uint)*(byte *)(DAT_080068b8 + 6) << 0x1c) < 0) ||
      (int)((uint)*(byte *)(DAT_080068b8 + 6) << 0x1a) < 0) {
    *DAT_080068c4 = '\x01';
  }
  else {
    *DAT_080068c4 = '\0';
  }
  if (((((((*(byte *)(DAT_080068b4 + 0xc) & 1) == 0 && (*(byte *)(DAT_080068b4 + 0x17) & 1) == 0) &&
         (*(byte *)(DAT_080068b4 + 0xc) & 3) >> 1 == 0) && (*(byte *)(DAT_080068c0 + 8) & 1) == 0)
       && (*(byte *)(DAT_080068c0 + 8) & 3) >> 1 == 0) && (*(byte *)(DAT_080068b8 + 6) & 1) == 0) &&
      -1 < (int)((uint)*(byte *)(DAT_080068b8 + 6) << 0x1e)) {
    *DAT_080068c8 = '\0';
  }
  else {
    *DAT_080068c8 = '\x01';
  }
  if ((*DAT_080068bc == '\0' && *DAT_080068c4 == '\0') && *DAT_080068c8 == '\0') {
    *DAT_080068cc = 0;
  }
  else {
    *DAT_080068cc = 1;
  }
  if ((((((((*(byte *)(DAT_080068b0 + 2) & 1) == 0 && (*(byte *)(DAT_080068b0 + 2) & 3) >> 1 == 0)
          && (*(byte *)(DAT_080068b0 + 2) & 7) >> 2 == 0) &&
         (*(byte *)(DAT_080068b0 + 2) & 0xf) >> 3 == 0) && -1 < *(char *)(DAT_080068b4 + 0xc)) &&
       (*(byte *)(DAT_080068b8 + 9) & 0xf) >> 3 == 0) &&
      -1 < (int)((uint)*(byte *)(DAT_080068b8 + 6) << 0x19)) &&
      -1 < (int)((uint)*(byte *)(DAT_080068b0 + 3) << 0x1d)) {
    *DAT_080068d0 = 0;
  }
  else {
    *DAT_080068d0 = 1;
  }
  if (((int)((uint)*(byte *)(DAT_080068b8 + 9) << 0x1e) < 0 || *DAT_080068c8 != '\0') ||
      *DAT_080068c4 != '\0') {
    *DAT_080068d4 = 1;
  }
  else {
    *DAT_080068d4 = 0;
  }
  return;
}


/* 0x080068D8 | fichier +0x048D8 | 32 octets | FUN_080068d8 */

byte FUN_080068d8(int param_1,int param_2)

{
  uint uVar1;
  byte bVar2;
  
  bVar2 = 0;
  for (uVar1 = 0; (int)uVar1 < param_2; uVar1 = uVar1 + 1 & 0xff) {
    bVar2 = *(char *)(param_1 + uVar1) + bVar2;
  }
  return ~bVar2;
}


/* 0x080068F8 | fichier +0x048F8 | 142 octets | FUN_080068f8 */

uint FUN_080068f8(void)

{
  int iVar1;
  uint uVar2;
  int in_r3;
  uint uVar3;
  bool bVar4;
  
  uVar3 = 1;
  if ((*DAT_08006988 == '\x01') && (-1 < (int)((uint)*(byte *)(DAT_0800698c + 1) << 0x1e))) {
    iVar1 = FUN_0800b400();
    if (iVar1 == 0) {
      uVar3 = FUN_0800df58(DAT_08006990,2,1);
      uVar3 = uVar3 & 1;
      iVar1 = 500;
      do {
        bVar4 = iVar1 != 0;
        iVar1 = iVar1 + -1;
      } while (bVar4);
      in_r3 = -1;
    }
  }
  else if ((*DAT_08006988 == '\0') && ((int)((uint)*(byte *)(DAT_0800698c + 1) << 0x1e) < 0)) {
    uVar3 = FUN_08003bdc(0x94);
    uVar3 = uVar3 & 1;
    iVar1 = 500;
    do {
      in_r3 = iVar1 + -1;
      bVar4 = iVar1 != 0;
      iVar1 = in_r3;
    } while (bVar4);
  }
  uVar2 = FUN_08003c60(8,0x7f,DAT_08006990,1,in_r3);
  *(byte *)(DAT_0800698c + 1) = *(byte *)(DAT_0800698c + 1) & 0xfd | (*DAT_08006990 & 1) << 1;
  return uVar3 & uVar2;
}


/* 0x08006994 | fichier +0x04994 | 18 octets | FUN_08006994 */

void FUN_08006994(void)

{
  undefined1 *puVar1;
  
  FUN_080069ac();
  puVar1 = DAT_080069a8;
  DAT_080069a8[1] = 0;
  *puVar1 = 1;
  return;
}


/* 0x080069AC | fichier +0x049AC | 8 octets | FUN_080069ac */

void FUN_080069ac(void)

{
  *DAT_080069b4 = 1;
  return;
}


/* 0x080069B8 | fichier +0x049B8 | 70 octets | FUN_080069b8 */

void FUN_080069b8(int param_1)

{
  bool bVar1;
  int local_10;
  
  if ((param_1 != 0) && ((param_1 == 1 || (param_1 == 2)))) {
    FUN_080036d4();
    FUN_0800a348();
    FUN_08012770();
    FUN_08004a6c();
    FUN_08006e08();
    local_10 = DAT_08006a00;
    do {
      bVar1 = local_10 != 0;
      local_10 = local_10 + -1;
    } while (bVar1);
    FUN_08003bdc(0x99);
  }
  return;
}


/* 0x08006A04 | fichier +0x04A04 | 24 octets | FUN_08006a04 */

void FUN_08006a04(void)

{
  *DAT_08006a1c = 0;
  *DAT_08006a20 = 0;
  *DAT_08006a24 = 0;
  *DAT_08006a28 = 0;
  *DAT_08006a2c = 0;
  return;
}


/* 0x08006A30 | fichier +0x04A30 | 26 octets | FUN_08006a30 */

void FUN_08006a30(void)

{
  int iVar1;
  undefined1 auStack_9c [152];
  
  FUN_08006a04();
  iVar1 = FUN_08014f44(auStack_9c);
  if (iVar1 != 0) {
    FUN_0800ff10(auStack_9c);
  }
  return;
}


/* 0x08006A4C | fichier +0x04A4C | 160 octets | FUN_08006a4c */

/* Sélectionne le traitement de mise à jour pour une entrée reconnue. Les
 * autres messages passent par les callbacks du protocole courant.
 */


/* 0x08006B04 | fichier +0x04B04 | 28 octets | FUN_08006b04 */

void FUN_08006b04(void)

{
  int iVar1;
  undefined1 auStack_9c [152];
  
  FUN_08006a04();
  iVar1 = FUN_08014d04(auStack_9c);
  if (iVar1 != 0) {
    FUN_08006a4c(0,auStack_9c);
  }
  return;
}


/* 0x08006B20 | fichier +0x04B20 | 150 octets | FUN_08006b20 */

void FUN_08006b20(void)

{
  uint *puVar1;
  int iVar2;
  bool bVar3;
  
  iVar2 = 10000;
  do {
    if ((DAT_08006bb8[4] & 2) == 2) break;
    bVar3 = iVar2 != 0;
    iVar2 = iVar2 + -1;
  } while (bVar3);
  thunk_FUN_0800726e(100);
  puVar1 = DAT_08006bbc;
  *DAT_08006bbc = *DAT_08006bbc & 0xfdffffff;
  *puVar1 = *puVar1 | 0x2000000;
  puVar1 = DAT_08006bb8;
  *DAT_08006bb8 = *DAT_08006bb8 & 0xfffff9ff;
  *puVar1 = *puVar1 | 0x400;
  iVar2 = 10000;
  do {
    if ((DAT_08006bb8[4] & 2) == 0) break;
    bVar3 = iVar2 != 0;
    iVar2 = iVar2 + -1;
  } while (bVar3);
  iVar2 = 10000;
  do {
    if ((DAT_08006bb8[4] & 2) == 2) {
      return;
    }
    bVar3 = iVar2 != 0;
    iVar2 = iVar2 + -1;
  } while (bVar3);
  return;
}


/* 0x08006BC0 | fichier +0x04BC0 | 36 octets | FUN_08006bc0 */

void FUN_08006bc0(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  if (param_1 < 6) {
    FUN_08004d1c();
    iVar1 = DAT_08006be4 + param_1 * 0x10;
    *(undefined4 *)(iVar1 + 8) = param_2;
    *(undefined4 *)(iVar1 + 0xc) = param_3;
    FUN_08004d34();
  }
  return;
}


/* 0x08006BE8 | fichier +0x04BE8 | 36 octets | FUN_08006be8 */

void FUN_08006be8(void)

{
  undefined1 *puVar1;
  byte bVar2;
  
  *DAT_08006c0c = 0;
  puVar1 = DAT_08006c10;
  for (bVar2 = 0; bVar2 < 6; bVar2 = bVar2 + 1) {
    *puVar1 = 0;
    *(undefined4 *)(puVar1 + 4) = 0xffffffff;
    puVar1[1] = 0;
    puVar1 = puVar1 + 0x10;
  }
  return;
}


/* 0x08006C14 | fichier +0x04C14 | 100 octets | FUN_08006c14 */

void FUN_08006c14(void)

{
  uint *puVar1;
  char *pcVar2;
  byte bVar3;
  
  puVar1 = DAT_08006c78;
  *DAT_08006c78 = *DAT_08006c78 + 1;
  if (DAT_08006c80 <= *puVar1) {
    pcVar2 = DAT_08006c7c;
    for (bVar3 = 0; bVar3 < 6; bVar3 = bVar3 + 1) {
      if (*(int *)(pcVar2 + 4) != -1) {
        *(uint *)(pcVar2 + 4) = *(int *)(pcVar2 + 4) - DAT_08006c80;
      }
      pcVar2 = pcVar2 + 0x10;
    }
    *DAT_08006c78 = *DAT_08006c78 - DAT_08006c80;
  }
  pcVar2 = DAT_08006c7c;
  for (bVar3 = 0; bVar3 < 6; bVar3 = bVar3 + 1) {
    if ((*pcVar2 == '\x01') && (*(uint *)(pcVar2 + 4) <= *DAT_08006c78)) {
      pcVar2[1] = '\x01';
    }
    pcVar2 = pcVar2 + 0x10;
  }
  return;
}


/* 0x08006C84 | fichier +0x04C84 | 48 octets | FUN_08006c84 */

void FUN_08006c84(int param_1,int param_2)

{
  undefined1 *puVar1;
  
  if (param_1 < 6) {
    puVar1 = (undefined1 *)(DAT_08006cb4 + param_1 * 0x10);
    FUN_08004d1c();
    *(int *)(puVar1 + 4) = *DAT_08006cb8 + param_2;
    *puVar1 = 1;
    if (param_2 == 0) {
      puVar1[1] = 1;
    }
    else {
      puVar1[1] = 0;
    }
    FUN_08004d34();
  }
  return;
}


/* 0x08006CBC | fichier +0x04CBC | 122 octets | FUN_08006cbc */

void FUN_08006cbc(void)

{
  byte bVar1;
  char *pcVar2;
  code *pcVar3;
  undefined4 uVar4;
  
  pcVar2 = DAT_08006d38;
  *DAT_08006d3c = *DAT_08006d3c + 1;
  FUN_08004d1c();
  bVar1 = 0;
  while( true ) {
    if (5 < bVar1) {
      FUN_08004d34();
      return;
    }
    if ((pcVar2[1] == '\x01') && (*pcVar2 == '\x01')) break;
    pcVar2 = pcVar2 + 0x10;
    bVar1 = bVar1 + 1;
  }
  if (*DAT_08006d44 < (uint)(*DAT_08006d40 - *(int *)(pcVar2 + 4))) {
    *DAT_08006d44 = *DAT_08006d40 - *(int *)(pcVar2 + 4);
  }
  pcVar3 = *(code **)(pcVar2 + 8);
  uVar4 = *(undefined4 *)(pcVar2 + 0xc);
  pcVar2[4] = -1;
  pcVar2[5] = -1;
  pcVar2[6] = -1;
  pcVar2[7] = -1;
  *pcVar2 = '\x02';
  pcVar2[1] = '\0';
  if (pcVar3 != (code *)0x0) {
    FUN_08004d34();
    (*pcVar3)(uVar4);
    FUN_08004d1c();
  }
  FUN_08004d34();
  return;
}


/* 0x08006D48 | fichier +0x04D48 | 138 octets | FUN_08006d48 */

int FUN_08006d48(undefined4 param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = 0;
  if (*DAT_08006dd4 < 10) {
    bVar1 = *DAT_08006dd4;
    *DAT_08006dd4 = *DAT_08006dd4 + 1;
    *(undefined4 *)(DAT_08006dd8 + (uint)bVar1 * 4) = param_1;
    for (uVar3 = 0; uVar3 < *DAT_08006dd4; uVar3 = uVar3 + 1 & 0xff) {
      iVar2 = iVar2 + *(int *)(DAT_08006dd8 + uVar3 * 4);
    }
    iVar2 = iVar2 / (int)(uint)*DAT_08006dd4;
  }
  else {
    bVar1 = *DAT_08006ddc;
    *DAT_08006ddc = *DAT_08006ddc + 1;
    *(undefined4 *)(DAT_08006dd8 + (uint)bVar1 * 4) = param_1;
    for (uVar3 = 0; uVar3 < *DAT_08006dd4; uVar3 = uVar3 + 1 & 0xff) {
      iVar2 = iVar2 + *(int *)(DAT_08006dd8 + uVar3 * 4);
    }
    iVar2 = iVar2 / (int)(uint)*DAT_08006dd4;
    if (*DAT_08006ddc == *DAT_08006dd4) {
      *DAT_08006ddc = 0;
    }
  }
  return iVar2;
}


/* 0x08006DE0 | fichier +0x04DE0 | 40 octets | FUN_08006de0 */

void FUN_08006de0(void)

{
  bool bVar1;
  undefined4 local_10;
  
  FUN_08003bdc(0x93);
  FUN_08003bdc(0x94);
  local_10 = 500;
  do {
    bVar1 = local_10 != 0;
    local_10 = local_10 + -1;
  } while (bVar1);
  return;
}


/* 0x08006E08 | fichier +0x04E08 | 32 octets | FUN_08006e08 */

void FUN_08006e08(void)

{
  bool bVar1;
  undefined4 local_10;
  
  FUN_08003bdc(0x94);
  local_10 = 500;
  do {
    bVar1 = local_10 != 0;
    local_10 = local_10 + -1;
  } while (bVar1);
  return;
}


/* 0x08006E28 | fichier +0x04E28 | 8 octets | IRQ_15 */

void IRQ_15(void)

{
  FUN_08007000();
  return;
}


/* 0x08006E30 | fichier +0x04E30 | 8 octets | IRQ_17 */

void IRQ_17(void)

{
  FUN_08006fc0();
  return;
}


/* 0x08006E38 | fichier +0x04E38 | 4 octets | FUN_08006e38 */

void FUN_08006e38(undefined4 param_1,int param_2)

{
  *(undefined4 *)(param_2 + 4) = param_1;
  return;
}


/* 0x08006E3C | fichier +0x04E3C | 18 octets | FUN_08006e3c */

void FUN_08006e3c(uint *param_1,uint param_2,int param_3)

{
  if (param_3 == 0) {
    *param_1 = *param_1 & ~param_2;
  }
  else {
    *param_1 = *param_1 | param_2;
  }
  return;
}


/* 0x08006E50 | fichier +0x04E50 | 226 octets | FUN_08006e50 */

void FUN_08006e50(uint *param_1)

{
  *param_1 = *param_1 & 0xfffe;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  if (param_1 == DAT_08006f34) {
    DAT_08006f34[-1] = DAT_08006f34[-1] | 0xf;
  }
  else if (param_1 == DAT_08006f34 + 5) {
    DAT_08006f34[-1] = DAT_08006f34[-1] | 0xf0;
  }
  else if (param_1 == DAT_08006f34 + 10) {
    DAT_08006f34[-1] = DAT_08006f34[-1] | 0xf00;
  }
  else if (param_1 == DAT_08006f34 + 0xf) {
    DAT_08006f34[-1] = DAT_08006f34[-1] | 0xf000;
  }
  else if (param_1 == DAT_08006f34 + 0x14) {
    DAT_08006f34[-1] = DAT_08006f34[-1] | 0xf0000;
  }
  else if (param_1 == DAT_08006f34 + 0x19) {
    DAT_08006f34[-1] = DAT_08006f34[-1] | 0xf00000;
  }
  else if (param_1 == DAT_08006f34 + 0x1e) {
    DAT_08006f34[-1] = DAT_08006f34[-1] | 0xf000000;
  }
  else if (param_1 == DAT_08006f34 + 0x23) {
    DAT_08006f34[-1] = DAT_08006f34[-1] | 0xf0000000;
  }
  return;
}


/* 0x08006F38 | fichier +0x04F38 | 24 octets | FUN_08006f38 */

void FUN_08006f38(uint *param_1,int param_2)

{
  if (param_2 == 0) {
    *param_1 = *param_1 & 0xfffe;
  }
  else {
    *param_1 = *param_1 | 1;
  }
  return;
}


/* 0x08006F50 | fichier +0x04F50 | 8 octets | FUN_08006f50 */

uint FUN_08006f50(int param_1)

{
  return *(uint *)(param_1 + 4) & 0xffff;
}


/* 0x08006F58 | fichier +0x04F58 | 24 octets | FUN_08006f58 */

bool FUN_08006f58(uint param_1,uint *param_2)

{
  return (*param_2 & param_1) != 0;
}


/* 0x08006F70 | fichier +0x04F70 | 60 octets | FUN_08006f70 */

void FUN_08006f70(uint *param_1,uint *param_2)

{
  *param_1 = *param_1 & 0xffff800f |
             param_2[2] | param_2[8] | param_2[4] | param_2[5] | param_2[6] | param_2[7] |
             param_2[9] | param_2[10];
  param_1[1] = param_2[3];
  param_1[2] = *param_2;
  param_1[3] = param_2[1];
  return;
}


/* 0x08006FAC | fichier +0x04FAC | 14 octets | FUN_08006fac */

void FUN_08006fac(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  if (param_4 == 0) {
    *(undefined4 *)(param_3 + 0x10) = 0;
  }
  else {
    *(undefined4 *)(param_3 + 0x10) = param_1;
  }
  return;
}


/* 0x08006FBA | fichier +0x04FBA | 4 octets | FUN_08006fba */

void FUN_08006fba(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 4) = param_2;
  return;
}


/* 0x08006FC0 | fichier +0x04FC0 | 52 octets | FUN_08006fc0 */

void FUN_08006fc0(void)

{
  int iVar1;
  
  iVar1 = FUN_08006f58(DAT_08006ff4 << 8);
  if (iVar1 != 0) {
    FUN_08006e38(DAT_08006ff4 << 8);
    *DAT_08006ff8 = *DAT_08006ff8 & ~(byte)(1 << DAT_08006ff8[1]);
    *DAT_08006ffc = *DAT_08006ffc & 0xfe;
  }
  return;
}


/* 0x08007000 | fichier +0x05000 | 56 octets | FUN_08007000 */

void FUN_08007000(void)

{
  int iVar1;
  
  iVar1 = FUN_08006f58(0x20000,DAT_08007038);
  if (iVar1 != 0) {
    FUN_08006e38(0x20000,DAT_08007038);
    *DAT_0800703c = *DAT_0800703c & ~(byte)(1 << DAT_0800703c[1]);
    *DAT_08007040 = *DAT_08007040 & 0xfb;
  }
  return;
}


/* 0x08007044 | fichier +0x05044 | 38 octets | FUN_08007044 */

uint FUN_08007044(int param_1,uint param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = 0;
  for (uVar1 = param_2; (int)uVar1 < (int)(param_2 + param_3); uVar1 = uVar1 + 1 & 0xff) {
    uVar2 = uVar2 + *(ushort *)(param_1 + uVar1 * 2);
  }
  return uVar2 / param_3 & 0xffff;
}


/* 0x0800706A | fichier +0x0506A | 70 octets | FUN_0800706a */

int FUN_0800706a(int param_1,int param_2)

{
  undefined2 uVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  for (iVar4 = 0; iVar4 < param_2; iVar4 = (int)(char)((char)iVar4 + '\x01')) {
    cVar2 = (char)param_2 - (char)iVar4;
    while( true ) {
      cVar2 = cVar2 + -1;
      iVar3 = (int)cVar2;
      if (iVar3 < 0) break;
      if (*(ushort *)(param_1 + (iVar3 + 1) * 2) < *(ushort *)(param_1 + iVar3 * 2)) {
        uVar1 = *(undefined2 *)(param_1 + (iVar3 + 1) * 2);
        *(undefined2 *)(param_1 + (iVar3 + 1) * 2) = *(undefined2 *)(param_1 + iVar3 * 2);
        *(undefined2 *)(param_1 + iVar3 * 2) = uVar1;
      }
    }
  }
  return iVar3;
}


/* 0x080070B0 | fichier +0x050B0 | 128 octets | FUN_080070b0 */

void FUN_080070b0(char *param_1,int param_2,undefined1 *param_3)

{
  uint uVar1;
  char cVar2;
  char cVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  iVar4 = 0;
  cVar2 = *param_1;
  cVar3 = *param_1;
  uVar6 = 1;
  uVar5 = 1;
  for (uVar1 = 0; (int)uVar1 < param_2; uVar1 = uVar1 + 1 & 0xff) {
    if (cVar2 < param_1[uVar1]) {
      cVar2 = *(char *)(DAT_08007130 + uVar1);
      uVar6 = uVar1 + 1 & 0xff;
    }
    if (param_1[uVar1] < cVar3) {
      cVar3 = *(char *)(DAT_08007130 + uVar1);
      uVar5 = uVar1 + 1 & 0xff;
    }
    iVar4 = (int)(short)((short)*(char *)(DAT_08007130 + uVar1) + (short)iVar4);
  }
  *param_3 = (char)(iVar4 / param_2);
  param_3[1] = cVar3;
  param_3[2] = cVar2;
  param_3[3] = (char)uVar5;
  param_3[4] = (char)uVar6;
  return;
}


/* 0x08007134 | fichier +0x05134 | 162 octets | FUN_08007134 */

void FUN_08007134(ushort *param_1,uint param_2,uint *param_3)

{
  uint uVar1;
  ushort uVar2;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  short local_48 [16];
  uint local_28;
  
  uVar4 = 0;
  FUN_080031a4(local_48,param_1,param_2 << 1);
  for (uVar1 = 0; (int)uVar1 < (int)param_2; uVar1 = uVar1 + 1 & 0xff) {
    if (local_48[uVar1] < 1) {
      param_1[uVar1] = 300;
    }
  }
  uVar2 = *param_1;
  uVar3 = *param_1;
  uVar5 = 1;
  local_28 = 1;
  for (uVar1 = 0; (int)uVar1 < (int)param_2; uVar1 = uVar1 + 1 & 0xff) {
    if (uVar2 < param_1[uVar1]) {
      uVar2 = param_1[uVar1];
      uVar5 = uVar1 + 1 & 0xff;
    }
    if (param_1[uVar1] < uVar3) {
      uVar3 = param_1[uVar1];
      local_28 = uVar1 + 1 & 0xff;
    }
    uVar4 = uVar4 + param_1[uVar1];
  }
  *param_3 = uVar4;
  *(short *)(param_3 + 1) = (short)(uVar4 / param_2);
  *(ushort *)((int)param_3 + 6) = uVar3;
  *(ushort *)(param_3 + 2) = uVar2;
  *(char *)((int)param_3 + 10) = (char)local_28;
  *(char *)((int)param_3 + 0xb) = (char)uVar5;
  return;
}


/* 0x080071D6 | fichier +0x051D6 | 2 octets | DebugMon_Handler */

void DebugMon_Handler(void)

{
  return;
}


/* 0x080071D8 | fichier +0x051D8 | 106 octets | FUN_080071d8 */

void FUN_080071d8(void)

{
  undefined4 *puVar1;
  uint uVar2;
  
  FUN_080031d6(DAT_08007244,0x25);
  FUN_080031d6(DAT_08007248,0x26);
  puVar1 = DAT_0800724c;
  *DAT_0800724c = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1 = DAT_08007250;
  *DAT_08007250 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  FUN_080031d6(DAT_08007254,0x54);
  FUN_080031d6(DAT_08007258,0x1d);
  for (uVar2 = 0; uVar2 < 0xd; uVar2 = uVar2 + 1 & 0xff) {
    *(undefined2 *)(DAT_0800725c + uVar2 * 2) = 0xe10;
  }
  for (uVar2 = 0; uVar2 < 2; uVar2 = uVar2 + 1 & 0xff) {
    *(undefined1 *)(DAT_08007260 + uVar2) = 0x19;
  }
  FUN_0800baa4();
  *(undefined4 *)(DAT_08007264 + 4) = 10000;
  return;
}


/* 0x08007268 | fichier +0x05268 | 2 octets | thunk_FUN_0800726e */

void thunk_FUN_0800726e(uint param_1)

{
  for (; 0 < (int)param_1; param_1 = param_1 - 1 & 0xffff) {
  }
  return;
}


/* 0x0800726E | fichier +0x0526E | 10 octets | FUN_0800726e */

void FUN_0800726e(uint param_1)

{
  for (; 0 < (int)param_1; param_1 = param_1 - 1 & 0xffff) {
  }
  return;
}


/* 0x08007274 | fichier +0x05274 | 174 octets | FUN_08007274 */

void FUN_08007274(void)

{
  int iVar1;
  int in_r3;
  bool bVar2;
  
  if (*DAT_08007324 == '\x01') {
    if ((*(byte *)(DAT_08007328 + 1) & 1) == 0) {
      iVar1 = FUN_0800b438();
      if (iVar1 == 0) {
        FUN_0800df58(DAT_0800732c,0,1);
        iVar1 = 500;
        do {
          in_r3 = iVar1 + -1;
          bVar2 = iVar1 != 0;
          iVar1 = in_r3;
        } while (bVar2);
      }
      FUN_08003c60(8,0x7f,DAT_0800732c,1,in_r3);
      *(byte *)(DAT_08007328 + 1) = *(byte *)(DAT_08007328 + 1) & 0xfe | *DAT_0800732c >> 2 & 1;
    }
  }
  else if ((*(byte *)(DAT_08007328 + 1) & 1) != 0) {
    FUN_08003bdc(0x93);
    iVar1 = 500;
    do {
      bVar2 = iVar1 != 0;
      iVar1 = iVar1 + -1;
    } while (bVar2);
    FUN_08003c60(8,0x7f,DAT_0800732c,1);
    *(byte *)(DAT_08007328 + 1) = *(byte *)(DAT_08007328 + 1) & 0xfe | *DAT_0800732c >> 2 & 1;
  }
  return;
}


/* 0x08007330 | fichier +0x05330 | 186 octets | FUN_08007330 */

void FUN_08007330(void)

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
  if (*DAT_080073ec == 1) {
    while ((bVar1 < 3 && (iVar2 = FUN_0800cb0c(&local_38), iVar2 != 1))) {
      bVar1 = bVar1 + 1;
    }
    local_30 = *(undefined4 *)(DAT_080073f0 + 4);
    local_2c = *(undefined4 *)(DAT_080073f0 + 4);
    local_28 = 0;
    local_26 = *(undefined2 *)(DAT_080073f0 + 0x10);
    local_24 = (ushort)*(byte *)(DAT_080073f4 + 0x43);
    local_38 = *(undefined4 *)(DAT_080073f4 + 0x17);
    local_34 = *(undefined4 *)(DAT_080073f4 + 0x1b);
    local_22 = FUN_0800aa50(&local_38,0x16);
    for (bVar1 = 0; bVar1 < 3; bVar1 = bVar1 + 1) {
      FUN_080031a4(auStack_58,&local_28,0x20);
      iVar2 = FUN_0800cccc(local_38,local_34,local_30,local_2c);
      if ((iVar2 != 0) && (iVar2 = FUN_0800cb0c(&local_38), iVar2 != 0)) {
        *DAT_080073f8 = 1;
        FUN_08012f30(local_30);
        FUN_08012f24(local_26);
        *DAT_080073ec = 0;
        return;
      }
    }
  }
  return;
}


/* 0x080075C8 | fichier +0x055C8 | 218 octets | FUN_080075c8 */

void FUN_080075c8(void)

{
  int iVar1;
  
  if (*DAT_080076a4 == '\x01') {
    *DAT_080076a4 = '\0';
    iVar1 = DAT_080076a8;
    *(undefined4 *)(DAT_080076a8 + 4) = 0;
    *(undefined2 *)(iVar1 + 0x10) = 1000;
    *DAT_080076ac = 1;
    FUN_0800f534();
    *(byte *)(DAT_080076b0 + 2) = *(byte *)(DAT_080076b0 + 2) & 0xfd;
    FUN_080176ac();
    FUN_08016368();
    *(undefined2 *)(DAT_080076b4 + 0x15) = 0;
    *DAT_080076b8 = *DAT_080076b8 | 0x400;
    *(undefined4 *)(DAT_080076b0 + 9) = 0;
    *DAT_080076b8 = *DAT_080076b8 | 0x2000;
    *(undefined4 *)(DAT_080076b0 + 0xd) = 0;
    *DAT_080076b8 = *DAT_080076b8 | 0x4000;
    *(undefined4 *)(DAT_080076b0 + 0x11) = 0x78;
    *DAT_080076b8 = *DAT_080076b8 | 0x8000;
    *(undefined4 *)(DAT_080076b0 + 0x15) = 0;
    *DAT_080076b8 = *DAT_080076b8 | 0x10000;
    *(undefined4 *)(DAT_080076b0 + 0x1f) = 0;
    *DAT_080076b8 = *DAT_080076b8 | 0x20000;
    if (*(ushort *)(DAT_080076b0 + 0x23) < 60000) {
      *(short *)(DAT_080076b0 + 0x23) = *(short *)(DAT_080076b0 + 0x23) + 1;
    }
    *DAT_080076b8 = *DAT_080076b8 | 0x40000;
  }
  return;
}


/* 0x080076BC | fichier +0x056BC | 174 octets | FUN_080076bc */

/* Construit une réponse applicative selon la classe du message.
 */


/* 0x0800783C | fichier +0x0583C | 52 octets | FUN_0800783c */

int FUN_0800783c(uint param_1,undefined1 *param_2)

{
  uint uVar1;
  
  *param_2 = 0;
  uVar1 = 0;
  while( true ) {
    if (0x10 < uVar1) {
      return 0;
    }
    if (*(byte *)(DAT_08007870 + uVar1 * 8 + 4) == param_1) break;
    uVar1 = uVar1 + 1 & 0xffff;
  }
  *param_2 = 1;
  return DAT_08007870 + uVar1 * 8;
}


/* 0x08007874 | fichier +0x05874 | 18 octets | IRQ_6 */

void IRQ_6(void)

{
  int iVar1;
  
  iVar1 = FUN_0800797c(1);
  if (iVar1 != 0) {
    FUN_08007970(1);
  }
  return;
}


/* 0x08007888 | fichier +0x05888 | 34 octets | IRQ_40 */

void IRQ_40(void)

{
  int iVar1;
  
  iVar1 = FUN_0800797c(0x800);
  if ((iVar1 != 0) && (*DAT_080078ac == '\0')) {
    *DAT_080078ac = '\x01';
  }
  FUN_08007970(0x800);
  return;
}


/* 0x080078B0 | fichier +0x058B0 | 70 octets | FUN_080078b0 */

void FUN_080078b0(undefined1 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  
  local_18 = param_2;
  local_14 = param_3;
  local_10 = param_4;
  FUN_08007970(0x100000);
  local_14 = 0x100000;
  local_10 = CONCAT13((char)((uint)local_10 >> 0x18),0x10800);
  FUN_080079a4(&local_14);
  local_18 = CONCAT13(param_1,3);
  FUN_0800e0b4(&local_18);
  return;
}


/* 0x080078F6 | fichier +0x058F6 | 18 octets | IRQ_10 */

void IRQ_10(void)

{
  int iVar1;
  
  iVar1 = FUN_0800797c(0x10);
  if (iVar1 != 0) {
    FUN_08007970(0x10);
  }
  return;
}


/* 0x08007908 | fichier +0x05908 | 92 octets | IRQ_23 */

void IRQ_23(void)

{
  byte *pbVar1;
  int iVar2;
  
  iVar2 = FUN_0800797c(0x80);
  pbVar1 = DAT_08007964;
  if (iVar2 != 0) {
    *DAT_08007964 = *DAT_08007964 + 1;
    if (9 < *pbVar1) {
      *pbVar1 = 10;
      FUN_080052f4();
    }
  }
  iVar2 = FUN_0800797c(0x100);
  if (iVar2 != 0) {
    *DAT_08007968 = 1;
  }
  iVar2 = FUN_0800797c(0x200);
  if (iVar2 != 0) {
    *DAT_0800796c = 1;
  }
  FUN_08007970(0x80);
  FUN_08007970(0x100);
  FUN_08007970(0x200);
  return;
}


/* 0x08007970 | fichier +0x05970 | 6 octets | FUN_08007970 */

void FUN_08007970(undefined4 param_1)

{
  *DAT_08007978 = param_1;
  return;
}


/* 0x0800797C | fichier +0x0597C | 34 octets | FUN_0800797c */

undefined4 FUN_0800797c(uint param_1)

{
  undefined4 uVar1;
  
  if (((DAT_080079a0[5] & param_1) == 0) || ((*DAT_080079a0 & param_1) == 0)) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}


/* 0x080079A4 | fichier +0x059A4 | 142 octets | FUN_080079a4 */

void FUN_080079a4(uint *param_1)

{
  uint *puVar1;
  uint *puVar2;
  
  puVar2 = DAT_08007a34;
  if (*(char *)((int)param_1 + 6) == '\0') {
    puVar2 = (uint *)((int)DAT_08007a34 + (uint)(byte)param_1[1]);
    *puVar2 = *puVar2 & ~*param_1;
  }
  else {
    *DAT_08007a34 = *DAT_08007a34 & ~*param_1;
    puVar2[1] = puVar2[1] & ~*param_1;
    puVar2 = (uint *)((int)puVar2 + (uint)(byte)param_1[1]);
    *puVar2 = *puVar2 | *param_1;
    puVar2 = DAT_08007a34;
    DAT_08007a34[2] = DAT_08007a34[2] & ~*param_1;
    puVar1 = DAT_08007a34;
    DAT_08007a34[3] = puVar2[3] & ~*param_1;
    puVar2 = DAT_08007a34;
    if (*(char *)((int)param_1 + 5) == '\x10') {
      DAT_08007a34[2] = puVar1[2] | *param_1;
      DAT_08007a34[3] = puVar2[3] | *param_1;
    }
    else {
      puVar2 = (uint *)((int)DAT_08007a34 + (uint)*(byte *)((int)param_1 + 5));
      *puVar2 = *puVar2 | *param_1;
    }
  }
  return;
}


/* 0x08007A38 | fichier +0x05A38 | 30 octets | FUN_08007a38 */

void FUN_08007a38(void)

{
  FUN_08017588(DAT_08007a5c,*DAT_08007a58,100);
  FUN_08007134(DAT_08007a64,0xd,DAT_08007a60);
  FUN_080129c4();
  return;
}


/* 0x08007A68 | fichier +0x05A68 | 242 octets | FUN_08007a68 */

undefined4 FUN_08007a68(int param_1,int param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  uint uVar2;
  
  if (param_4 == param_3 * (param_4 / param_3)) {
    if (param_3 == 1) {
      FUN_080031a4(param_1,param_2,param_4);
      uVar1 = 1;
    }
    else if (param_3 == 2) {
      for (uVar2 = 0; (int)uVar2 < param_4; uVar2 = uVar2 + 2 & 0xff) {
        *(undefined1 *)(param_1 + uVar2) = *(undefined1 *)(param_2 + uVar2 + 1);
        *(undefined1 *)(param_1 + uVar2 + 1) = *(undefined1 *)(param_2 + uVar2);
      }
      uVar1 = 1;
    }
    else if (param_3 == 4) {
      for (uVar2 = 0; (int)uVar2 < param_4; uVar2 = uVar2 + 4 & 0xff) {
        *(undefined1 *)(param_1 + uVar2) = *(undefined1 *)(param_2 + uVar2 + 3);
        *(undefined1 *)(param_1 + uVar2 + 1) = *(undefined1 *)(param_2 + uVar2 + 2);
        *(undefined1 *)(param_1 + uVar2 + 2) = *(undefined1 *)(param_2 + uVar2 + 1);
        *(undefined1 *)(param_1 + uVar2 + 3) = *(undefined1 *)(param_2 + uVar2);
      }
      uVar1 = 1;
    }
    else if (param_3 == 8) {
      for (uVar2 = 0; (int)uVar2 < param_4; uVar2 = uVar2 + 8 & 0xff) {
        *(undefined1 *)(param_1 + uVar2) = *(undefined1 *)(param_2 + uVar2 + 7);
        *(undefined1 *)(param_1 + uVar2 + 1) = *(undefined1 *)(param_2 + uVar2 + 6);
        *(undefined1 *)(param_1 + uVar2 + 2) = *(undefined1 *)(param_2 + uVar2 + 5);
        *(undefined1 *)(param_1 + uVar2 + 3) = *(undefined1 *)(param_2 + uVar2 + 4);
        *(undefined1 *)(param_1 + uVar2 + 4) = *(undefined1 *)(param_2 + uVar2 + 3);
        *(undefined1 *)(param_1 + uVar2 + 5) = *(undefined1 *)(param_2 + uVar2 + 2);
        *(undefined1 *)(param_1 + uVar2 + 6) = *(undefined1 *)(param_2 + uVar2 + 1);
        *(undefined1 *)(param_1 + uVar2 + 7) = *(undefined1 *)(param_2 + uVar2);
      }
      uVar1 = 1;
    }
    else {
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}


/* 0x08007B5A | fichier +0x05B5A | 50 octets | FUN_08007b5a */

undefined4 FUN_08007b5a(void)

{
  undefined4 uVar1;
  bool bVar2;
  undefined4 local_10;
  
  local_10 = 10000;
  do {
    bVar2 = local_10 != 0;
    local_10 = local_10 + -1;
  } while (bVar2);
  uVar1 = FUN_08003c1c(0x90);
  local_10 = 10000;
  do {
    bVar2 = local_10 != 0;
    local_10 = local_10 + -1;
  } while (bVar2);
  return uVar1;
}


/* 0x08007B8C | fichier +0x05B8C | 10 octets | FUN_08007b8c */

void FUN_08007b8c(void)

{
  FUN_08006de0();
  return;
}


/* 0x08007B98 | fichier +0x05B98 | 30 octets | FUN_08007b98 */

void FUN_08007b98(void)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_08007bb8;
  *DAT_08007bb8 = 0xaaaa;
  *DAT_08007bbc = (int)puVar1 >> 0xf;
  *DAT_08007bc0 = 4;
  FUN_0800e20c(3);
  return;
}


/* 0x08007BC4 | fichier +0x05BC4 | 202 octets | FUN_08007bc4 */

void FUN_08007bc4(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    FUN_080069b8(2);
    FUN_0800532c(DAT_08007c90,0x10);
    iVar1 = FUN_0800a7c8(DAT_08007c94,0x4000);
    if (iVar1 != 0) {
      *(byte *)(DAT_08007c98 + 1) = *(byte *)(DAT_08007c98 + 1) & 0xfb;
      *(undefined4 *)(DAT_08007c94 + 0x28) = 0x4000;
    }
  }
  else if (param_1 == 1) {
    FUN_080069b8(2);
    FUN_0800532c(DAT_08007c90,0x10);
    iVar1 = FUN_0800a7c8(DAT_08007c94,0x4000);
    if (iVar1 != 0) {
      *(byte *)(DAT_08007c98 + 1) = *(byte *)(DAT_08007c98 + 1) & 0xfb;
      *(undefined4 *)(DAT_08007c94 + 0x28) = 0x4000;
    }
  }
  else if ((param_1 != 2) && (param_1 == 3)) {
    FUN_080069b8(1);
    FUN_0800532c(DAT_08007c90,0x10);
    iVar1 = FUN_0800a7c8(DAT_08007c94,0x4000);
    if (iVar1 != 0) {
      *(byte *)(DAT_08007c98 + 1) = *(byte *)(DAT_08007c98 + 1) & 0xfb;
      *(undefined4 *)(DAT_08007c94 + 0x28) = 0x4000;
    }
  }
  return;
}


/* 0x08007C9C | fichier +0x05C9C | 26 octets | FUN_08007c9c */

void FUN_08007c9c(void)

{
  *DAT_08007cb8 = 0xaaaa;
  FUN_0800532c(DAT_08007cbc,2);
  FUN_0800e20c(1);
  return;
}


/* 0x08007CC0 | fichier +0x05CC0 | 10 octets | FUN_08007cc0 */

void FUN_08007cc0(void)

{
  *DAT_08007ccc = 0xaaaa;
  return;
}


/* 0x08007CD0 | fichier +0x05CD0 | 194 octets | FUN_08007cd0 */

void FUN_08007cd0(int param_1)

{
  ushort uVar1;
  bool bVar2;
  undefined1 auStack_30 [32];
  int local_10;
  
  uVar1 = 0;
  FUN_0800e94c(param_1);
  FUN_080031a4(auStack_30,DAT_08007d94,0x24);
  FUN_0800ce98(*(undefined4 *)(DAT_08007d94 + -0x10),*(undefined4 *)(DAT_08007d94 + -0xc),
               *(undefined4 *)(DAT_08007d94 + -8),*(undefined4 *)(DAT_08007d94 + -4));
  *DAT_08007d98 = (char)param_1;
  *DAT_08007d9c = *DAT_08007d9c + param_1;
  *DAT_08007da0 = 0xaaaa;
  while( true ) {
    FUN_080055ec();
    uVar1 = uVar1 + 1;
    if (60000 < uVar1) break;
    FUN_0800e2a8(1,0x1000);
    local_10 = 0xa0;
    do {
      bVar2 = local_10 != 0;
      local_10 = local_10 + -1;
    } while (bVar2);
    local_10 = 0xffffffff;
    if ((((*DAT_08007da4 == '\x01') || (*DAT_08007da4 == '\x02')) || (*DAT_08007da8 != '\0')) ||
       ((*DAT_08007dac != '\0' || (*DAT_08007db0 != '\0')))) break;
  }
  *DAT_08007da0 = 0xaaaa;
  FUN_080050e0();
  FUN_0800532c(DAT_08007db4,1);
  FUN_0800532c(DAT_08007db8,1);
  FUN_0800cf94(DAT_08007d94 + -0x10);
  FUN_08005600();
  return;
}


/* 0x08007DBC | fichier +0x05DBC | 22 octets | FUN_08007dbc */

void FUN_08007dbc(void)

{
  *DAT_08007dd4 = 0xaaaa;
  FUN_08004d5c();
  FUN_0800e20c(4);
  return;
}


/* 0x08007DD8 | fichier +0x05DD8 | 262 octets | FUN_08007dd8 */

/* Applique le traitement indiqué par le descripteur du message.
 */


/* 0x08007EE0 | fichier +0x05EE0 | 206 octets | FUN_08007ee0 */

undefined8 FUN_08007ee0(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  bool bVar4;
  int local_18;
  uint local_14 [2];
  
  local_14[0] = 0;
  local_14[1] = 0;
  iVar3 = 0;
  FUN_08003bdc(0x90);
  local_18 = 30000;
  do {
    bVar4 = local_18 != 0;
    local_18 = local_18 + -1;
  } while (bVar4);
  iVar1 = FUN_08003bdc(0xa1);
  if (iVar1 != 0) {
    local_18 = 1000;
    do {
      bVar4 = local_18 != 0;
      local_18 = local_18 + -1;
    } while (bVar4);
    iVar3 = FUN_08003c60(8,0x3e,local_14,5);
    local_18 = 1000;
    do {
      bVar4 = local_18 != 0;
      local_18 = local_18 + -1;
    } while (bVar4);
  }
  if (iVar3 == 0) {
    FUN_08003bdc(0x92);
    local_18 = 10000;
    do {
      bVar4 = local_18 != 0;
      local_18 = local_18 + -1;
    } while (bVar4);
    uVar2 = 1;
  }
  else if ((local_14[0] & 0x800000) == 0) {
    FUN_08003bdc(0x92);
    local_18 = 10000;
    do {
      bVar4 = local_18 != 0;
      local_18 = local_18 + -1;
    } while (bVar4);
    uVar2 = 1;
  }
  else {
    FUN_08003bdc(0x92);
    local_18 = 10000;
    do {
      bVar4 = local_18 != 0;
      local_18 = local_18 + -1;
    } while (bVar4);
    *DAT_08007fb0 = 1;
    uVar2 = 0;
  }
  return CONCAT44(0xffffffff,uVar2);
}


/* 0x08007FB4 | fichier +0x05FB4 | 32 octets | FUN_08007fb4 */

undefined4 FUN_08007fb4(void)

{
  undefined4 uVar1;
  bool bVar2;
  undefined4 local_10;
  
  uVar1 = FUN_08003c1c(0x92);
  local_10 = 10000;
  do {
    bVar2 = local_10 != 0;
    local_10 = local_10 + -1;
  } while (bVar2);
  return uVar1;
}


/* 0x08007FD4 | fichier +0x05FD4 | 144 octets | FUN_08007fd4 */

void FUN_08007fd4(void)

{
  if (((*DAT_08008064 == '\x01') && (*DAT_08008068 == '\0')) &&
     (((',' < *(char *)(DAT_0800806c + 2) && (*(char *)(DAT_0800806c + 2) < 'd')) ||
      ((*(char *)(DAT_0800806c + 1) < '\x02' && (-0x1e < *(char *)(DAT_0800806c + 1))))))) {
    *DAT_08008070 = *DAT_08008070 + 1;
    *(int *)(DAT_08008074 + 0x15) = *(int *)(DAT_08008074 + 0x15) + 1;
    if (600 < *DAT_08008070) {
      *DAT_08008070 = *DAT_08008070 % 600;
      *DAT_08008078 = *DAT_08008078 | 0x10000;
    }
  }
  if (DAT_0800807c < *(uint *)(DAT_08008074 + 0x15)) {
    *(uint *)(DAT_08008074 + 0x15) = DAT_0800807c;
  }
  return;
}
