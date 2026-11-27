/* DEPRD5C, extrait classé par adresse Thumb.
 * Adresses de 0x0800C000 à 0x0800DFFF.
 * Les déclarations, types et avertissements du décompilateur restent visibles.
 * Voir README.md pour la cartographie et les liens vers le pseudo-C annoté.
 */

/* 0x0800C0A0 | fichier +0x0A0A0 | 160 octets | FUN_0800c0a0 */

void FUN_0800c0a0(void)

{
  undefined2 *puVar1;
  int iVar2;
  undefined1 *puVar3;
  
  *(undefined2 *)(DAT_0800c144 + 0xe) = *DAT_0800c140;
  iVar2 = DAT_0800c144;
  *(ushort *)(DAT_0800c144 + 0x10) = (ushort)DAT_0800c140[1] / 10;
  *(undefined1 *)(iVar2 + 0x12) = *(undefined1 *)(DAT_0800c140 + 2);
  *(undefined1 *)(iVar2 + 0x13) = *(undefined1 *)((int)DAT_0800c140 + 5);
  *(undefined1 *)(iVar2 + 0x14) = *(undefined1 *)(DAT_0800c140 + 3);
  puVar1 = DAT_0800c140;
  *(char *)((int)DAT_0800c140 + 7) = *(char *)((int)DAT_0800c140 + 7) << 2;
  *(char *)(puVar1 + 4) = *(char *)(puVar1 + 4) << 2;
  puVar3 = DAT_0800c148;
  DAT_0800c148[3] = *(undefined1 *)((int)puVar1 + 9);
  puVar3[4] = *(undefined1 *)(DAT_0800c140 + 5);
  iVar2 = DAT_0800c144;
  *(undefined2 *)(DAT_0800c144 + 0x17) = *(undefined2 *)((int)DAT_0800c140 + 0xb);
  *(undefined1 *)(iVar2 + 0x19) = *(undefined1 *)((int)DAT_0800c140 + 0xd);
  *(undefined2 *)(iVar2 + 0x1a) = DAT_0800c140[7];
  *(undefined1 *)(iVar2 + 0x1c) = *(undefined1 *)(DAT_0800c140 + 8);
  *(ushort *)(DAT_0800c144 + 0x1d) = *(ushort *)((int)DAT_0800c140 + 0x11) / 10;
  *(char *)(DAT_0800c144 + 0x1f) = (char)(*(ushort *)((int)DAT_0800c140 + 0x13) / 10);
  *DAT_0800c148 = (char)(*(ushort *)((int)DAT_0800c140 + 0x13) / 10 >> 8);
  return;
}


/* 0x0800C14C | fichier +0x0A14C | 522 octets | FUN_0800c14c */

void FUN_0800c14c(void)

{
  int iVar1;
  undefined1 *puVar2;
  
  iVar1 = DAT_0800c35c;
  *(undefined1 *)(DAT_0800c35c + 4) = *DAT_0800c358;
  *(undefined2 *)(iVar1 + 5) = *(undefined2 *)(DAT_0800c358 + 1);
  *(undefined1 *)(iVar1 + 10) = DAT_0800c358[3];
  *(undefined1 *)(iVar1 + 7) = DAT_0800c358[4];
  *(undefined2 *)(iVar1 + 8) = *(undefined2 *)(DAT_0800c358 + 5);
  *(undefined1 *)(iVar1 + 0xb) = DAT_0800c358[7];
  *(undefined1 *)(iVar1 + 0xc) = DAT_0800c358[8];
  *(undefined1 *)(iVar1 + 0xd) = DAT_0800c358[9];
  *(undefined1 *)(iVar1 + 0xe) = DAT_0800c358[10];
  iVar1 = DAT_0800c35c;
  *(char *)(DAT_0800c35c + 0xf) = (char)((int)(uint)(byte)DAT_0800c358[0xb] >> 1);
  *(undefined1 *)(iVar1 + 0x10) = DAT_0800c358[0xc];
  *(undefined2 *)(iVar1 + 0x17) = *(undefined2 *)(DAT_0800c358 + 0xd);
  DAT_0800c360[0x1f] = (char)(*(ushort *)(DAT_0800c358 + 0xf) / 10);
  *DAT_0800c364 = (char)(*(ushort *)(DAT_0800c358 + 0xf) / 10 >> 8);
  *(char *)(iVar1 + 0x11) = (char)((int)(uint)(byte)DAT_0800c358[0x11] >> 1);
  *(undefined1 *)(iVar1 + 0x12) = DAT_0800c358[0x12];
  *(char *)(iVar1 + 0x13) = (char)((int)(uint)(byte)DAT_0800c358[0x13] >> 1);
  *(undefined1 *)(iVar1 + 0x14) = DAT_0800c358[0x14];
  *(undefined1 *)(iVar1 + 0x15) = DAT_0800c358[0x15];
  *(char *)(iVar1 + 0x16) = DAT_0800c358[0x16] + '\x01';
  DAT_0800c360[3] = DAT_0800c358[0x17];
  *(undefined2 *)(iVar1 + 0x19) = *(undefined2 *)(DAT_0800c358 + 0x18);
  *(undefined1 *)(iVar1 + 0x1b) = DAT_0800c358[0x1a];
  *(undefined2 *)(iVar1 + 0x1c) = *(undefined2 *)(DAT_0800c358 + 0x1b);
  *(undefined1 *)(iVar1 + 0x1e) = DAT_0800c358[0x1d];
  *(undefined1 *)(iVar1 + 0x1f) = DAT_0800c358[0x1e];
  puVar2 = DAT_0800c360;
  *DAT_0800c360 = DAT_0800c358[0x1f];
  *(undefined2 *)(puVar2 + 1) = *(undefined2 *)(DAT_0800c358 + 0x20);
  puVar2[4] = DAT_0800c358[0x22];
  puVar2[5] = DAT_0800c358[0x23];
  puVar2[6] = DAT_0800c358[0x24];
  *(undefined2 *)(puVar2 + 7) = *(undefined2 *)(DAT_0800c358 + 0x25);
  puVar2[9] = DAT_0800c358[0x27];
  puVar2[10] = DAT_0800c358[0x28];
  puVar2[0xb] = DAT_0800c358[0x29];
  puVar2[0xc] = DAT_0800c358[0x2a];
  puVar2[0xd] = DAT_0800c358[0x2b];
  puVar2[0xe] = DAT_0800c358[0x2c];
  puVar2[0xf] = DAT_0800c358[0x2d];
  puVar2[0x10] = DAT_0800c358[0x2e];
  puVar2[0x11] = DAT_0800c358[0x2f];
  puVar2[0x12] = DAT_0800c358[0x30];
  puVar2[0x13] = DAT_0800c358[0x31];
  puVar2[0x14] = DAT_0800c358[0x32];
  puVar2[0x15] = DAT_0800c358[0x33];
  puVar2[0x16] = DAT_0800c358[0x34];
  puVar2[0x17] = DAT_0800c358[0x35];
  puVar2[0x18] = DAT_0800c358[0x36];
  puVar2[0x19] = DAT_0800c358[0x37];
  puVar2[0x1a] = DAT_0800c358[0x38];
  puVar2[0x1b] = DAT_0800c358[0x39];
  puVar2[0x1c] = DAT_0800c358[0x3a];
  puVar2[0x1d] = DAT_0800c358[0x3b];
  puVar2[0x1e] = DAT_0800c358[0x3c];
  puVar2 = DAT_0800c364;
  *(undefined2 *)(DAT_0800c364 + 1) = *(undefined2 *)(DAT_0800c358 + 0x3d);
  puVar2[3] = DAT_0800c358[0x3f];
  puVar2[4] = DAT_0800c358[0x40];
  *(undefined2 *)(puVar2 + 5) = *(undefined2 *)(DAT_0800c358 + 0x41);
  *(undefined2 *)(puVar2 + 9) = *(undefined2 *)(DAT_0800c358 + 0x43);
  *(undefined2 *)(puVar2 + 0xb) = *(undefined2 *)(DAT_0800c358 + 0x45);
  *(undefined2 *)(puVar2 + 0xd) = *(undefined2 *)(DAT_0800c358 + 0x47);
  return;
}


/* 0x0800C368 | fichier +0x0A368 | 42 octets | FUN_0800c368 */

void FUN_0800c368(void)

{
  int iVar1;
  
  iVar1 = DAT_0800c398;
  *(undefined1 *)(DAT_0800c398 + 5) = *DAT_0800c394;
  *(undefined2 *)(iVar1 + 6) = *(undefined2 *)(DAT_0800c394 + 1);
  *(undefined2 *)(iVar1 + 8) = *(undefined2 *)(DAT_0800c394 + 3);
  *(undefined2 *)(iVar1 + 10) = *(undefined2 *)(DAT_0800c394 + 5);
  *(undefined2 *)(iVar1 + 0xc) = *(undefined2 *)(DAT_0800c394 + 7);
  return;
}


/* 0x0800C39C | fichier +0x0A39C | 656 octets | FUN_0800c39c */

void FUN_0800c39c(void)

{
  ushort *puVar1;
  int iVar2;
  undefined1 *puVar3;
  
  puVar1 = DAT_0800c630;
  *DAT_0800c630 = *DAT_0800c62c / 10;
  *(char *)(puVar1 + 1) = (char)DAT_0800c62c[1];
  *(undefined2 *)((int)puVar1 + 3) = *(undefined2 *)((int)DAT_0800c62c + 3);
  *(undefined1 *)((int)puVar1 + 5) = *(undefined1 *)((int)DAT_0800c62c + 5);
  *(char *)(puVar1 + 3) = (char)DAT_0800c62c[3];
  *(undefined1 *)((int)puVar1 + 7) = *(undefined1 *)((int)DAT_0800c62c + 7);
  *(char *)(puVar1 + 4) = (char)DAT_0800c62c[4];
  *(undefined1 *)((int)puVar1 + 9) = *(undefined1 *)((int)DAT_0800c62c + 9);
  *(char *)((int)puVar1 + 0xb) = (char)DAT_0800c62c[5];
  *(undefined1 *)(puVar1 + 6) = *(undefined1 *)((int)DAT_0800c62c + 0xb);
  iVar2 = DAT_0800c634;
  *(char *)(DAT_0800c634 + 9) = (char)DAT_0800c62c[6];
  *(undefined1 *)(iVar2 + 10) = *(undefined1 *)((int)DAT_0800c62c + 0xd);
  *(char *)(iVar2 + 0xb) = (char)DAT_0800c62c[7];
  *(undefined1 *)(iVar2 + 0xc) = *(undefined1 *)((int)DAT_0800c62c + 0xf);
  *(char *)(iVar2 + 0xd) = (char)DAT_0800c62c[8];
  *(undefined1 *)(iVar2 + 0xe) = *(undefined1 *)((int)DAT_0800c62c + 0x11);
  *(char *)(iVar2 + 0xf) = (char)DAT_0800c62c[9];
  *(undefined1 *)(iVar2 + 0x10) = *(undefined1 *)((int)DAT_0800c62c + 0x13);
  *(char *)(iVar2 + 0x11) = (char)DAT_0800c62c[10];
  *(undefined1 *)(iVar2 + 0x12) = *(undefined1 *)((int)DAT_0800c62c + 0x15);
  *(ushort *)(iVar2 + 0x13) = DAT_0800c62c[0xb];
  *(char *)(iVar2 + 0x16) = (char)DAT_0800c62c[0xc];
  iVar2 = DAT_0800c638;
  *(undefined2 *)(DAT_0800c638 + 0xe) = *(undefined2 *)((int)DAT_0800c62c + 0x19);
  *(undefined1 *)(iVar2 + 0x10) = *(undefined1 *)((int)DAT_0800c62c + 0x1b);
  *(char *)(iVar2 + 0x11) = (char)DAT_0800c62c[0xe];
  *(undefined1 *)(iVar2 + 0x12) = *(undefined1 *)((int)DAT_0800c62c + 0x1d);
  *(char *)(iVar2 + 0x14) = (char)DAT_0800c62c[0xf];
  *(undefined1 *)(iVar2 + 0x15) = *(undefined1 *)((int)DAT_0800c62c + 0x1f);
  *(char *)(iVar2 + 0x16) = (char)DAT_0800c62c[0x10];
  *(undefined1 *)(iVar2 + 0x18) = *(undefined1 *)((int)DAT_0800c62c + 0x21);
  *(char *)(iVar2 + 0x19) = (char)DAT_0800c62c[0x11];
  *(undefined1 *)(iVar2 + 0x1a) = *(undefined1 *)((int)DAT_0800c62c + 0x23);
  *(ushort *)(DAT_0800c63c + 2) = DAT_0800c62c[0x12];
  iVar2 = DAT_0800c638;
  *(ushort *)(DAT_0800c638 + 0x1c) = DAT_0800c62c[0x13];
  *(char *)(iVar2 + 0x1e) = (char)DAT_0800c62c[0x14];
  *(undefined1 *)(iVar2 + 0x1f) = *(undefined1 *)((int)DAT_0800c62c + 0x29);
  *DAT_0800c63c = (char)DAT_0800c62c[0x15];
  iVar2 = DAT_0800c640;
  *(undefined1 *)(DAT_0800c640 + 0x13) = *(undefined1 *)((int)DAT_0800c62c + 0x2b);
  *(char *)(iVar2 + 0x14) = (char)DAT_0800c62c[0x16];
  *(undefined1 *)(iVar2 + 0x15) = *(undefined1 *)((int)DAT_0800c62c + 0x2d);
  *(char *)(iVar2 + 0x16) = (char)DAT_0800c62c[0x17];
  *(undefined1 *)(iVar2 + 0xf) = *(undefined1 *)((int)DAT_0800c62c + 0x2f);
  *(char *)(iVar2 + 0x10) = (char)DAT_0800c62c[0x18];
  *(undefined1 *)(iVar2 + 0x11) = *(undefined1 *)((int)DAT_0800c62c + 0x31);
  *(char *)(iVar2 + 0x12) = (char)DAT_0800c62c[0x19];
  iVar2 = DAT_0800c634;
  *(undefined1 *)(DAT_0800c634 + 0x17) = *(undefined1 *)((int)DAT_0800c62c + 0x33);
  *(char *)(iVar2 + 0x18) = (char)DAT_0800c62c[0x1a];
  *(undefined2 *)(iVar2 + 0x19) = *(undefined2 *)((int)DAT_0800c62c + 0x35);
  *(undefined2 *)(iVar2 + 0x1b) = *(undefined2 *)((int)DAT_0800c62c + 0x37);
  *(undefined1 *)(iVar2 + 0x1d) = *(undefined1 *)((int)DAT_0800c62c + 0x39);
  *(char *)(iVar2 + 0x1e) = (char)DAT_0800c62c[0x1d];
  *(undefined1 *)(iVar2 + 0x1f) = *(undefined1 *)((int)DAT_0800c62c + 0x3b);
  puVar3 = DAT_0800c644;
  *DAT_0800c644 = (char)((ushort)*(undefined2 *)((int)DAT_0800c62c + 0x3b) >> 8);
  *(undefined2 *)(puVar3 + 1) = *(undefined2 *)((int)DAT_0800c62c + 0x3d);
  puVar3[3] = *(undefined1 *)((int)DAT_0800c62c + 0x3f);
  *(ushort *)(puVar3 + 4) = DAT_0800c62c[0x20];
  *(ushort *)(puVar3 + 6) = DAT_0800c62c[0x21];
  *(ushort *)(puVar3 + 8) = DAT_0800c62c[0x22];
  *(ushort *)(puVar3 + 10) = DAT_0800c62c[0x23];
  *(ushort *)(puVar3 + 0xc) = DAT_0800c62c[0x24];
  *(ushort *)(puVar3 + 0xe) = DAT_0800c62c[0x25];
  *(ushort *)(puVar3 + 0x10) = DAT_0800c62c[0x26];
  *(ushort *)(puVar3 + 0x12) = DAT_0800c62c[0x27];
  *(ushort *)(puVar3 + 0x14) = DAT_0800c62c[0x28];
  *(ushort *)(puVar3 + 0x16) = DAT_0800c62c[0x29];
  *(ushort *)(puVar3 + 0x18) = DAT_0800c62c[0x2a];
  *(ushort *)(puVar3 + 0x1a) = DAT_0800c62c[0x2b];
  *(ushort *)(puVar3 + 0x1c) = DAT_0800c62c[0x2c];
  *(ushort *)(puVar3 + 0x1e) = DAT_0800c62c[0x2d];
  puVar1 = DAT_0800c648;
  *DAT_0800c648 = DAT_0800c62c[0x2e];
  puVar1[1] = DAT_0800c62c[0x2f];
  puVar1[9] = DAT_0800c62c[0x30];
  *(char *)(puVar1 + 2) = (char)DAT_0800c62c[0x31];
  *(undefined1 *)((int)puVar1 + 5) = *(undefined1 *)((int)DAT_0800c62c + 99);
  *(char *)(puVar1 + 3) = (char)DAT_0800c62c[0x32];
  *(undefined1 *)((int)puVar1 + 7) = *(undefined1 *)((int)DAT_0800c62c + 0x65);
  *(char *)(puVar1 + 4) = (char)DAT_0800c62c[0x33];
  *(undefined1 *)((int)puVar1 + 9) = *(undefined1 *)((int)DAT_0800c62c + 0x67);
  puVar1[5] = DAT_0800c62c[0x34];
  *(char *)(puVar1 + 6) = (char)DAT_0800c62c[0x35];
  *(undefined1 *)((int)puVar1 + 0xd) = *(undefined1 *)((int)DAT_0800c62c + 0x6b);
  puVar1[7] = DAT_0800c62c[0x36];
  *(char *)(puVar1 + 8) = (char)DAT_0800c62c[0x37];
  *(undefined1 *)((int)puVar1 + 0x11) = *(undefined1 *)((int)DAT_0800c62c + 0x6f);
  return;
}


/* 0x0800C64C | fichier +0x0A64C | 64 octets | FUN_0800c64c */

void FUN_0800c64c(void)

{
  int iVar1;
  
  iVar1 = DAT_0800c68c;
  *(undefined1 *)(DAT_0800c68c + 10) = 4;
  *(undefined1 *)(iVar1 + 0xd) = 1;
  *(undefined1 *)(iVar1 + 0x15) = 0x62;
  *(undefined1 *)(DAT_0800c68c + 0x16) = 2;
  iVar1 = DAT_0800c690;
  *(undefined1 *)(DAT_0800c690 + 0x13) = 0;
  *(undefined1 *)(iVar1 + 0x17) = 0;
  *(undefined1 *)(iVar1 + 0x1b) = 0;
  *(undefined1 *)(DAT_0800c694 + 1) = 0;
  *(undefined1 *)(DAT_0800c698 + 7) = 0x90;
  *(undefined1 *)(DAT_0800c698 + 8) = 1;
  *(undefined1 *)(DAT_0800c69c + 0x15) = 0;
  iVar1 = DAT_0800c6a0;
  *(undefined4 *)(DAT_0800c6a0 + 0x14) = 0;
  *(undefined4 *)(iVar1 + 0x18) = 0;
  *(undefined4 *)(iVar1 + 0x1c) = 0;
  return;
}


/* 0x0800C6A4 | fichier +0x0A6A4 | 6 octets | FUN_0800c6a4 */

undefined1 FUN_0800c6a4(void)

{
  return *DAT_0800c6ac;
}


/* 0x0800C6B0 | fichier +0x0A6B0 | 146 octets | FUN_0800c6b0 */

/* Sélectionne les callbacks de décodage, traitement et construction de
 * réponse.
 */


/* 0x0800C788 | fichier +0x0A788 | 96 octets | FUN_0800c788 */

void FUN_0800c788(void)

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
    iVar2 = FUN_0800eee0(8,0x91a4,&local_10,2);
    if (iVar2 != 0) {
      *(ushort *)(DAT_0800c7e8 + 0x1c) = (ushort)local_10;
      if ((31999 < (ushort)local_10) && ((ushort)local_10 < 0x8ca1)) {
        return;
      }
      local_10 = 34000;
      iVar2 = FUN_080175ac(8,0x91a4,34000,2);
      if (iVar2 != 0) {
        return;
      }
    }
    bVar1 = bVar1 + 1;
  } while( true );
}


/* 0x0800C7EC | fichier +0x0A7EC | 184 octets | FUN_0800c7ec */

void FUN_0800c7ec(void)

{
  byte *pbVar1;
  byte *pbVar2;
  
  *(undefined2 *)(DAT_0800c8a8 + 0x24) = *(undefined2 *)(DAT_0800c8a4 + 0x36);
  if ((*DAT_0800c8ac == '\0') && (2 < *DAT_0800c8b0)) {
    FUN_08003bdc(0x9e);
    pbVar2 = DAT_0800c8c0;
    pbVar1 = DAT_0800c8b8;
    if ((*(byte *)(DAT_0800c8b4 + 1) & 1) == 0) {
      if ((uint)*(ushort *)(DAT_0800c8a4 + 0x36) * 10 < 4000) {
        *DAT_0800c8b8 = *DAT_0800c8b8 + 1;
        if (10 < *pbVar1) {
          *pbVar1 = 0;
          *DAT_0800c8bc = 1;
        }
        *DAT_0800c8c0 = 0;
      }
      else {
        *DAT_0800c8c0 = *DAT_0800c8c0 + 1;
        if (10 < *pbVar2) {
          *pbVar2 = 0;
          *DAT_0800c8bc = 0;
        }
        *DAT_0800c8b8 = 0;
      }
    }
    else {
      *DAT_0800c8b8 = 0;
      *DAT_0800c8c0 = 0;
      *DAT_0800c8bc = 2;
    }
  }
  else {
    FUN_08003bdc(0x9f);
    *DAT_0800c8b8 = 0;
    *DAT_0800c8c0 = 0;
    *DAT_0800c8bc = 2;
  }
  return;
}


/* 0x0800C8C4 | fichier +0x0A8C4 | 66 octets | FUN_0800c8c4 */

char FUN_0800c8c4(int param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  cVar1 = '\0';
  iVar4 = DAT_0800c908;
  if ((param_1 != 0) && (param_1 == 1)) {
    iVar4 = DAT_0800c90c;
  }
  uVar3 = 0;
  while ((uVar3 < 0x40 && (iVar2 = FUN_08009fd4(iVar4 + uVar3 * 0x20), iVar2 == 0xaa))) {
    cVar1 = cVar1 + '\x01';
    uVar3 = uVar3 + 1 & 0xff;
  }
  return cVar1;
}


/* 0x0800C910 | fichier +0x0A910 | 70 octets | FUN_0800c910 */

char FUN_0800c910(int param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  cVar1 = '\0';
  iVar4 = DAT_0800c958;
  if ((param_1 != 0) && (param_1 == 1)) {
    iVar4 = DAT_0800c95c;
  }
  uVar3 = 0;
  while ((uVar3 < 0x24 && (iVar2 = FUN_08009fd4(iVar4 + uVar3 * 0x38), iVar2 == 0xaa))) {
    cVar1 = cVar1 + '\x01';
    uVar3 = uVar3 + 1 & 0xff;
  }
  return cVar1;
}


/* 0x0800C960 | fichier +0x0A960 | 170 octets | FUN_0800c960 */

/* Programme un enregistrement de données internes et vérifie le retour du
 * pilote.
 */


/* 0x0800CA18 | fichier +0x0AA18 | 170 octets | FUN_0800ca18 */

/* Programme une variante d'enregistrement de données internes.
 */


/* 0x0800CAD0 | fichier +0x0AAD0 | 58 octets | FUN_0800cad0 */

uint FUN_0800cad0(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  for (uVar2 = 0; uVar2 < param_2; uVar2 = uVar2 + 1) {
    uVar1 = ((int)uVar1 >> 8 | (uVar1 & 0xff) << 8) ^ (uint)*(byte *)(param_1 + uVar2);
    uVar1 = uVar1 ^ (uVar1 & 0xff) >> 4;
    uVar1 = uVar1 ^ (uVar1 & 0xf) << 0xc ^ (uVar1 & 0xff) << 5;
  }
  return uVar1;
}


/* 0x0800CB0C | fichier +0x0AB0C | 220 octets | FUN_0800cb0c */

/* Lit les copies de données internes et vérifie leur intégrité. Certaines
 * branches réorganisent les copies.
 */


/* 0x0800CBF0 | fichier +0x0ABF0 | 212 octets | FUN_0800cbf0 */

/* Lit et contrôle une seconde famille d'enregistrements. Certaines branches
 * réorganisent les copies.
 */


/* 0x0800CCCC | fichier +0x0ACCC | 196 octets | FUN_0800cccc */

/* Sauvegarde un enregistrement interne et gère la rotation des copies.
 */


/* 0x0800CD9C | fichier +0x0AD9C | 188 octets | FUN_0800cd9c */

/* Sauvegarde une autre variante d'enregistrement avec contrôle et rotation.
 */


/* 0x0800CE64 | fichier +0x0AE64 | 52 octets | FUN_0800ce64 */

undefined4 FUN_0800ce64(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  
  FUN_0800b7ca(param_1,1);
  iVar2 = 0x10000;
  do {
    iVar1 = FUN_0800b874(param_1,0x20000);
    if (iVar1 == 0) {
      return 0;
    }
    bVar3 = iVar2 != 0;
    iVar2 = iVar2 + -1;
  } while (bVar3);
  return 2;
}


/* 0x0800CE98 | fichier +0x0AE98 | 52 octets | FUN_0800ce98 */

void FUN_0800ce98(undefined4 param_1)

{
  undefined4 in_stack_00000000;
  char in_stack_00000008;
  undefined4 in_stack_0000000c;
  undefined4 in_stack_00000010;
  char in_stack_00000014;
  undefined4 in_stack_00000018;
  undefined4 in_stack_0000001c;
  
  FUN_0800b7f4(param_1);
  if (in_stack_00000000._3_1_ != '\x01') {
    FUN_0800dc5c((int)in_stack_00000008,in_stack_0000000c,in_stack_00000010,0);
    FUN_0800dc5c((int)in_stack_00000014,in_stack_00000018,in_stack_0000001c,0);
  }
  return;
}


/* 0x0800CECC | fichier +0x0AECC | 200 octets | FUN_0800cecc */

void FUN_0800cecc(undefined4 param_1,undefined4 param_2,undefined4 param_3,uint param_4,uint param_5
                 )

{
  bool bVar1;
  int local_28;
  undefined2 local_24;
  undefined1 local_21;
  undefined1 local_20;
  undefined4 local_1c;
  uint local_18;
  undefined2 local_4;
  undefined2 local_2;
  
  FUN_0800a7b0(&local_24);
  local_4 = (undefined2)param_4;
  local_24 = local_4;
  local_20 = 0;
  local_1c = 1;
  local_21 = 0;
  FUN_0800a5c8(param_2,&local_24);
  local_2 = (undefined2)(param_4 >> 0x10);
  local_24 = local_2;
  local_20 = 0;
  local_1c = 1;
  local_21 = 0;
  FUN_0800a5c8(param_3,&local_24);
  FUN_0800a7e2(param_2,param_4 & 0xffff,0);
  FUN_0800a7e2(param_3,local_2,0);
  local_28 = 1000;
  do {
    bVar1 = local_28 != 0;
    local_28 = local_28 + -1;
  } while (bVar1);
  local_24 = local_4;
  local_21 = 0;
  local_1c = 0x12;
  local_18 = param_5 & 0xff;
  local_20 = 1;
  FUN_0800a5c8(param_2,&local_24);
  local_24 = local_2;
  local_21 = 0;
  local_1c = 0x12;
  local_18 = param_5 >> 8 & 0xff;
  local_20 = 1;
  FUN_0800a5c8(param_3,&local_24);
  return;
}


/* 0x0800CF94 | fichier +0x0AF94 | 250 octets | FUN_0800cf94 */

void FUN_0800cf94(int *param_1)

{
  undefined1 auStack_30 [36];
  
  FUN_080031a4(auStack_30,param_1 + 4,0x24);
  FUN_0800ce98(*param_1,param_1[1],param_1[2],param_1[3]);
  if (*(char *)((int)param_1 + 0x13) == '\x02') {
    FUN_080031d6(DAT_0800d090,0x848);
    FUN_0800e464(DAT_0800d094,DAT_0800d090,0x6a,0x14);
  }
  else {
    FUN_080031a4(auStack_30,param_1 + 4,0x24);
    FUN_0800d300(*param_1,param_1[1],param_1[2],param_1[3]);
  }
  FUN_080031a4(auStack_30,param_1 + 4,0x24);
  FUN_0800ce98(*param_1,param_1[1],param_1[2],param_1[3]);
  FUN_080031a4(auStack_30,param_1 + 4,0x24);
  FUN_0800d0f8(*param_1,param_1[1],param_1[2],param_1[3]);
  if (*(char *)((int)param_1 + 0x13) != '\x01') {
    FUN_0800dc5c((int)(char)param_1[6],param_1[7],param_1[8],1);
    FUN_0800dc5c((int)(char)param_1[9],param_1[10],param_1[0xb],1);
    FUN_0800b7e2(*param_1,0x700,1);
  }
  FUN_080031a4(auStack_30,param_1 + 4,0x24);
  FUN_0800cecc(*param_1,param_1[1],param_1[2],param_1[3]);
  FUN_080031a4(auStack_30,param_1 + 4,0x24);
  FUN_0800d098(*param_1,param_1[1],param_1[2],param_1[3]);
  if (((*(ushort *)(*param_1 + 4) & 0x700) == 0x700) && ((*(ushort *)*param_1 & 0x401) == 0x401)) {
    *(undefined1 *)(param_1 + 0x43) = 1;
  }
  else {
    *(undefined1 *)(param_1 + 0x43) = 0;
  }
  return;
}


/* 0x0800D098 | fichier +0x0B098 | 96 octets | FUN_0800d098 */

undefined8
FUN_0800d098(ushort *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5,undefined4 param_6)

{
  ushort uVar1;
  undefined2 in_stack_00000020;
  undefined4 local_28;
  undefined2 local_24;
  undefined2 local_22;
  ushort local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 uStack_1a;
  
  if (param_5._3_1_ == '\x02') {
    uVar1 = (ushort)param_5._2_1_;
  }
  else {
    uVar1 = 0;
    *param_1 = *param_1 & 0xf7ff;
  }
  local_24 = 0;
  local_22 = 0xbfff;
  _local_20 = CONCAT22(0x400,uVar1);
  _local_1c = CONCAT22((short)((uint)param_4 >> 0x10),in_stack_00000020);
  local_28 = param_6;
  FUN_0800b8c8(param_1,&local_28);
  FUN_0800b82c(param_1,1);
  return CONCAT26(local_22,CONCAT24(local_24,local_28));
}


/* 0x0800D0F8 | fichier +0x0B0F8 | 60 octets | FUN_0800d0f8 */

void FUN_0800d0f8(int param_1)

{
  if (param_1 == DAT_0800d134) {
    FUN_0800e6a4(8,1);
    FUN_0800e664(0x200000);
  }
  else {
    FUN_0800e6a4(4,1);
    FUN_0800e664(0x400000);
  }
  FUN_0800e6a4(1);
  return;
}


/* 0x0800D138 | fichier +0x0B138 | 446 octets | FUN_0800d138 */

undefined4 FUN_0800d138(ushort *param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined1 *puVar3;
  int iVar4;
  bool bVar5;
  undefined1 *in_stack_00000024;
  uint in_stack_00000028;
  
  if (in_stack_00000028 == 1) {
    FUN_0800b7ca(param_1,0);
    FUN_0800b85c(param_1,1);
  }
  else if (in_stack_00000028 == 2) {
    *param_1 = *param_1 | 0x800;
    FUN_0800b7ca(param_1,0);
  }
  iVar4 = 0x10000;
  do {
    while( true ) {
      while( true ) {
        puVar3 = in_stack_00000024;
        if ((int)in_stack_00000028 < 1) {
          return 0;
        }
        if ((int)in_stack_00000028 < 4) break;
        while (iVar2 = FUN_0800b794(param_1,DAT_0800d2fc), iVar2 == 0) {
          bVar5 = iVar4 == 0;
          iVar4 = iVar4 + -1;
          if (bVar5) {
            FUN_0800b85c(param_1,1);
            return 3;
          }
        }
        uVar1 = FUN_0800b9b4(param_1);
        *puVar3 = uVar1;
        in_stack_00000028 = in_stack_00000028 - 1 & 0xff;
        iVar2 = FUN_0800b874(param_1,DAT_0800d2f8 + -0x3c);
        in_stack_00000024 = puVar3 + 1;
        if (iVar2 != 0) {
          uVar1 = FUN_0800b9b4(param_1);
          puVar3[1] = uVar1;
          in_stack_00000028 = in_stack_00000028 - 1 & 0xff;
          in_stack_00000024 = puVar3 + 2;
        }
      }
      if (in_stack_00000028 == 1) break;
      if (in_stack_00000028 == 2) {
        while (iVar2 = FUN_0800b874(param_1,DAT_0800d2f8 + -0x3c), iVar2 == 0) {
          bVar5 = iVar4 == 0;
          iVar4 = iVar4 + -1;
          if (bVar5) {
            FUN_0800b85c(param_1,1);
            return 3;
          }
        }
        FUN_0800b85c(param_1,1);
        uVar1 = FUN_0800b9b4(param_1);
        *puVar3 = uVar1;
        uVar1 = FUN_0800b9b4(param_1);
        puVar3[1] = uVar1;
        in_stack_00000028 = 0;
        in_stack_00000024 = puVar3 + 2;
      }
      else {
        while (iVar2 = FUN_0800b874(param_1,DAT_0800d2f8 + -0x3c), iVar2 == 0) {
          bVar5 = iVar4 == 0;
          iVar4 = iVar4 + -1;
          if (bVar5) {
            FUN_0800b85c(param_1,1);
            return 3;
          }
        }
        FUN_0800b7ca(param_1,0);
        uVar1 = FUN_0800b9b4(param_1);
        *puVar3 = uVar1;
        while (iVar2 = FUN_0800b874(param_1,DAT_0800d2f8 + -0x3c), iVar2 == 0) {
          bVar5 = iVar4 == 0;
          iVar4 = iVar4 + -1;
          if (bVar5) {
            FUN_0800b85c(param_1,1);
            return 3;
          }
        }
        FUN_0800b85c(param_1,1);
        uVar1 = FUN_0800b9b4(param_1);
        puVar3[1] = uVar1;
        uVar1 = FUN_0800b9b4(param_1);
        puVar3[2] = uVar1;
        in_stack_00000028 = ((in_stack_00000028 - 1 & 0xff) - 1 & 0xff) - 1 & 0xff;
        in_stack_00000024 = puVar3 + 3;
      }
    }
    while (iVar2 = FUN_0800b874(param_1,DAT_0800d2f8), iVar2 == 0) {
      bVar5 = iVar4 == 0;
      iVar4 = iVar4 + -1;
      if (bVar5) {
        FUN_0800b85c(param_1,1);
        return 3;
      }
    }
    uVar1 = FUN_0800b9b4(param_1);
    *puVar3 = uVar1;
    in_stack_00000028 = 0;
    in_stack_00000024 = puVar3 + 1;
  } while( true );
}


/* 0x0800D300 | fichier +0x0B300 | 130 octets | FUN_0800d300 */

void FUN_0800d300(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined2 param_4)

{
  byte bVar1;
  bool bVar2;
  int local_2c;
  undefined2 local_28 [4];
  undefined4 local_20;
  undefined4 local_1c;
  
  FUN_0800a7b0(local_28);
  local_20 = 1;
  local_1c = 0xf;
  local_28[0] = param_4;
  FUN_0800a5c8(param_2,local_28);
  local_2c = 1000;
  do {
    bVar2 = local_2c != 0;
    local_2c = local_2c + -1;
  } while (bVar2);
  for (bVar1 = 0; bVar1 < 9; bVar1 = bVar1 + 1) {
    FUN_0800a7e2(param_2,param_4,0);
    local_2c = 0x14;
    do {
      bVar2 = local_2c != 0;
      local_2c = local_2c + -1;
    } while (bVar2);
    FUN_0800a7e2(param_2,param_4,1);
    local_2c = 0x14;
    do {
      bVar2 = local_2c != 0;
      local_2c = local_2c + -1;
    } while (bVar2);
  }
  return;
}


/* 0x0800D384 | fichier +0x0B384 | 232 octets | FUN_0800d384 */

void FUN_0800d384(int *param_1)

{
  undefined1 auStack_30 [40];
  
  if ((char)param_1[0x43] == '\0') {
    if (*(char *)((int)param_1 + 0x13) != '\x02') {
      FUN_0800b85c(*param_1,1);
    }
    FUN_0800b82c(*param_1,0);
    FUN_080031a4(auStack_30,param_1 + 4,0x24);
    FUN_0800dc84(*param_1,param_1[1],param_1[2],param_1[3]);
    if (*param_1 == DAT_0800d46c) {
      FUN_0800e684(0x400000);
      FUN_0800e684(0x400000,0);
      FUN_0800e664(0x400000,0);
      *(uint *)param_1[1] = *(uint *)param_1[1] | 0xf;
      FUN_0800e6a4(1,0);
      FUN_0800e6a4(4,0);
      FUN_0800e684(0x400000);
      FUN_0800e684(0x400000,0);
    }
    else if (*param_1 == DAT_0800d470) {
      FUN_0800e684(0x200000);
      FUN_0800e684(0x200000,0);
      FUN_0800e664(0x200000,0);
      *(uint *)param_1[1] = *(uint *)param_1[1] | 0xf;
      FUN_0800e6a4(1,0);
      FUN_0800e6a4(8,0);
      FUN_0800e684(0x200000);
      FUN_0800e684(0x200000,0);
    }
    FUN_0800cf94(param_1);
  }
  return;
}


/* 0x0800D474 | fichier +0x0B474 | 82 octets | FUN_0800d474 */

undefined4 FUN_0800d474(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  undefined1 *in_stack_00000024;
  uint in_stack_00000028;
  
  do {
    if ((int)in_stack_00000028 < 1) {
      return 0;
    }
    FUN_0800b9ce(param_1,*in_stack_00000024);
    in_stack_00000024 = in_stack_00000024 + 1;
    in_stack_00000028 = in_stack_00000028 - 1 & 0xff;
    iVar2 = 0x10000;
    while (iVar1 = FUN_0800b794(param_1,DAT_0800d4c8), iVar1 == 0) {
      bVar3 = iVar2 == 0;
      iVar2 = iVar2 + -1;
      if (bVar3) {
        FUN_0800b7ca(param_1,0);
        FUN_0800b85c(param_1,1);
        return 3;
      }
    }
  } while( true );
}


/* 0x0800D4CC | fichier +0x0B4CC | 98 octets | FUN_0800d4cc */

undefined4 FUN_0800d4cc(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  bool bVar4;
  undefined4 in_stack_00000024;
  int in_stack_00000028;
  
  uVar3 = DAT_0800d530;
  if ((in_stack_00000028 != 0) && (uVar3 = 0, in_stack_00000028 == 1)) {
    uVar3 = DAT_0800d534;
  }
  FUN_0800b9bc(param_1,in_stack_00000024,in_stack_00000028);
  iVar2 = 0x10000;
  do {
    iVar1 = FUN_0800b794(param_1,uVar3);
    if (iVar1 != 0) {
      return 0;
    }
    bVar4 = iVar2 != 0;
    iVar2 = iVar2 + -1;
  } while (bVar4);
  FUN_0800b7ca(param_1,0);
  FUN_0800b85c(param_1,1);
  return 3;
}


/* 0x0800D538 | fichier +0x0B538 | 66 octets | FUN_0800d538 */

undefined4 FUN_0800d538(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  
  FUN_0800b844(param_1,1);
  iVar2 = 0x10000;
  do {
    iVar1 = FUN_0800b794(param_1,DAT_0800d57c);
    if (iVar1 != 0) {
      return 0;
    }
    bVar3 = iVar2 != 0;
    iVar2 = iVar2 + -1;
  } while (bVar3);
  FUN_0800b7ca(param_1,0);
  FUN_0800b85c(param_1,1);
  return 3;
}


/* 0x0800D580 | fichier +0x0B580 | 28 octets | FUN_0800d580 */

undefined4 FUN_0800d580(undefined4 param_1)

{
  FUN_0800b7ca(param_1,0);
  FUN_0800b85c(param_1,1);
  return 0;
}


/* 0x0800D59C | fichier +0x0B59C | 118 octets | FUN_0800d59c */

void FUN_0800d59c(undefined4 *param_1)

{
  byte *pbVar1;
  int iVar2;
  
  FUN_0800d8c8(param_1);
  iVar2 = FUN_0800d968(param_1);
  if (iVar2 == 0) {
    FUN_0800b7ca(*param_1,0);
    *(undefined1 *)(param_1 + 0x43) = 0;
    FUN_0800b7e2(*param_1,0x700,0);
  }
  else if (*(char *)((int)param_1 + 0x13) == '\0') {
    FUN_0800b8ae(*param_1);
    pbVar1 = DAT_0800d614;
    *DAT_0800d614 = *DAT_0800d614 + 1;
    if (99 < *pbVar1) {
      FUN_0800b85c(*param_1,1);
      *DAT_0800d614 = 0;
      FUN_0800b7ca(*param_1,0);
      *(undefined1 *)(param_1 + 0x43) = 0;
      FUN_0800b7e2(*param_1,0x700,0);
    }
  }
  return;
}


/* 0x0800D618 | fichier +0x0B618 | 538 octets | FUN_0800d618 */

void FUN_0800d618(undefined4 *param_1)

{
  short sVar1;
  ushort uVar2;
  bool bVar3;
  undefined1 uVar4;
  int iVar5;
  uint uVar6;
  
  bVar3 = false;
  FUN_0800d8c8(param_1);
  iVar5 = FUN_0800d968(param_1);
  if (iVar5 == 0) {
    FUN_0800b7ca(*param_1,0);
    *(undefined1 *)(param_1 + 0x43) = 0;
    FUN_0800b7e2(*param_1,0x700,0);
  }
  else {
    uVar6 = FUN_0800b8ae(*param_1);
    if (*(char *)((int)param_1 + 0x13) == '\0') {
      *DAT_0800d834 = 0;
      if ((((DAT_0800d838 & uVar6) == 0) && ((uVar6 & 0x1000100) == 0)) &&
         ((DAT_0800d83c & uVar6) == 0)) {
        if ((DAT_0800d840 & uVar6) == 0) {
          if ((DAT_0800d840 + 0x7f & uVar6) == 0) {
            if ((DAT_0800d840 + 1 & uVar6) == 0) {
              if ((DAT_0800d840 + 0x3f & uVar6) == 0) {
                bVar3 = true;
              }
              else if (*(ushort *)((int)param_1 + 0x36) < 100) {
                uVar4 = FUN_0800b9b4(*param_1);
                uVar2 = *(ushort *)((int)param_1 + 0x36);
                *(ushort *)((int)param_1 + 0x36) = uVar2 + 1;
                *(undefined1 *)((int)param_1 + uVar2 + 0x39) = uVar4;
                if ((uint)*(ushort *)((int)param_1 + 0x36) == *(ushort *)(param_1 + 0xd) - 1) {
                  FUN_0800b7ca(*param_1,0);
                  if (*(char *)(param_1 + 0x43) == '\x01') {
                    *(undefined1 *)(param_1 + 0x43) = 2;
                    FUN_0800b85c(*param_1,1);
                  }
                }
                else if (*(short *)((int)param_1 + 0x36) == *(short *)(param_1 + 0xd)) {
                  *(undefined1 *)(param_1 + 0x43) = 3;
                }
              }
            }
            else {
              *(undefined1 *)(param_1 + 0x43) = 1;
              if (*DAT_0800d844 != '\0') {
                if (*(short *)(param_1 + 0xd) == 1) {
                  *(undefined1 *)(param_1 + 0x43) = 2;
                  FUN_0800b7ca(*param_1,0);
                  FUN_0800b85c(*param_1,1);
                }
                else if (*(short *)(param_1 + 0xd) == 2) {
                  *(ushort *)*param_1 = *(ushort *)*param_1 | 0x800;
                  FUN_0800b7ca(*param_1,0);
                }
              }
            }
          }
          else {
            if ((DAT_0800d840 + 1 & uVar6) != 0) {
              *(undefined1 *)(param_1 + 0x43) = 1;
            }
            if (*(ushort *)(param_1 + 0x28) < *(ushort *)((int)param_1 + 0x9e)) {
              uVar2 = *(ushort *)(param_1 + 0x28);
              *(ushort *)(param_1 + 0x28) = uVar2 + 1;
              FUN_0800b9ce(*param_1,*(undefined1 *)((int)param_1 + uVar2 + 0xa3));
            }
            else if (((*(short *)(param_1 + 0x28) == *(short *)((int)param_1 + 0x9e)) &&
                     ((DAT_0800d840 + 3 & uVar6) != 0)) && (*(char *)(param_1 + 0x43) == '\x01')) {
              if (*DAT_0800d84c == '\0') {
                FUN_0800b85c(*param_1,1);
              }
              else {
                *DAT_0800d844 = '\x01';
                FUN_0800b7ca(*param_1,1);
                FUN_0800b844(*param_1,1);
              }
              *(undefined1 *)(param_1 + 0x43) = 4;
            }
          }
        }
        else if (*DAT_0800d844 == '\0') {
          FUN_0800b9bc(*param_1,*DAT_0800d848,0);
        }
        else {
          FUN_0800b9bc(*param_1,*DAT_0800d848,1);
        }
      }
      else {
        FUN_0800b82c(*param_1,0);
        FUN_0800b82c(*param_1,1);
        bVar3 = true;
      }
      if (bVar3) {
        sVar1 = *DAT_0800d850;
        *DAT_0800d850 = *DAT_0800d850 + -1;
        if (sVar1 == 0) {
          FUN_0800b85c(*param_1,1);
          FUN_0800b7ca(*param_1,0);
          *(undefined1 *)(param_1 + 0x43) = 0;
          FUN_0800b7e2(*param_1,0x700,0);
        }
      }
      else {
        *DAT_0800d850 = 1000;
      }
    }
  }
  return;
}


/* 0x0800D854 | fichier +0x0B854 | 10 octets | FUN_0800d854 */

void FUN_0800d854(int param_1)

{
  *(undefined4 *)(param_1 + 0x108) = 0x10000;
  return;
}


/* 0x0800D860 | fichier +0x0B860 | 94 octets | FUN_0800d860 */

undefined4 FUN_0800d860(int param_1)

{
  int iVar1;
  
  *DAT_0800d8c0 = 0x10000;
  do {
    if (*(char *)(param_1 + 0x10c) == '\x03') {
      *DAT_0800d8c0 = 0x10000;
      do {
        iVar1 = FUN_0800b874(DAT_0800d8c4,0x20000);
        if (iVar1 == 0) {
          return 0;
        }
        iVar1 = *DAT_0800d8c0;
        *DAT_0800d8c0 = iVar1 + -1;
      } while ((iVar1 != 0) && (*(char *)(param_1 + 0x10c) != '\0'));
      return 3;
    }
    iVar1 = *DAT_0800d8c0;
    *DAT_0800d8c0 = iVar1 + -1;
  } while ((iVar1 != 0) && (*(char *)(param_1 + 0x10c) != '\0'));
  return 3;
}


/* 0x0800D8C8 | fichier +0x0B8C8 | 18 octets | FUN_0800d8c8 */

void FUN_0800d8c8(int param_1)

{
  if (*(int *)(param_1 + 0x108) != 0) {
    *(int *)(param_1 + 0x108) = *(int *)(param_1 + 0x108) + -1;
  }
  return;
}


/* 0x0800D8DC | fichier +0x0B8DC | 128 octets | FUN_0800d8dc */

undefined4 FUN_0800d8dc(undefined4 *param_1)

{
  int iVar1;
  
  *DAT_0800d95c = 0;
  if (*(char *)(param_1 + 0x43) == '\x01') {
    *(undefined1 *)(param_1 + 0x43) = 2;
    FUN_0800b844(*param_1,1);
  }
  *DAT_0800d960 = 0x10000;
  do {
    if (*(char *)(param_1 + 0x43) == '\x04') {
      if (*DAT_0800d964 == '\0') {
        *DAT_0800d960 = 0x10000;
        while (iVar1 = FUN_0800b874(*param_1,0x20000), iVar1 != 0) {
          iVar1 = *DAT_0800d960;
          *DAT_0800d960 = iVar1 + -1;
          if ((iVar1 == 0) || (*(char *)(param_1 + 0x43) == '\0')) {
            return 3;
          }
        }
      }
      return 0;
    }
    iVar1 = *DAT_0800d960;
    *DAT_0800d960 = iVar1 + -1;
  } while ((iVar1 != 0) && (*(char *)(param_1 + 0x43) != '\0'));
  return 3;
}


/* 0x0800D968 | fichier +0x0B968 | 16 octets | FUN_0800d968 */

bool FUN_0800d968(int param_1)

{
  return *(int *)(param_1 + 0x108) != 0;
}


/* 0x0800D978 | fichier +0x0B978 | 396 octets | FUN_0800d978 */

uint FUN_0800d978(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,int *param_6)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  undefined1 auStack_58 [36];
  undefined4 *local_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  
  uVar7 = 0;
  if (*param_6 == 0) {
    uVar7 = 1;
  }
  else {
    uStack_2c = param_1;
    uStack_28 = param_2;
    uStack_24 = param_3;
    uStack_20 = param_4;
    if (*(char *)((int)param_6 + 0x13) == '\0') {
      *DAT_0800db04 = 1;
      *(undefined2 *)((int)param_6 + 0x36) = 0;
      *(short *)(param_6 + 0xd) = (short)param_5;
      *(short *)((int)param_6 + 0x9e) = (short)param_3;
      *(undefined2 *)(param_6 + 0x28) = 0;
      FUN_080031a4((int)param_6 + 0xa3,&uStack_28,param_3);
      *DAT_0800db08 = (char)param_1;
      *DAT_0800db0c = *DAT_0800db0c & 0xf7ff;
      uVar7 = FUN_0800d8dc(param_6);
      if ((uVar7 == 0) || ((char)param_6[0x43] != '\0')) {
        *(undefined1 *)(param_6 + 0x43) = 1;
      }
      if ((uVar7 == 0) &&
         ((uVar7 = FUN_0800d860(param_6), uVar7 == 0 || ((char)param_6[0x43] != '\0')))) {
        *(undefined1 *)(param_6 + 0x43) = 1;
      }
      if (uVar7 == 0) {
        FUN_080031a4(param_4,(int)param_6 + 0x39,param_5);
      }
    }
    else if (*(char *)((int)param_6 + 0x13) == '\x01') {
      FUN_08004d1c();
      FUN_080031a4(auStack_58,param_6 + 4,0x24);
      uVar1 = FUN_0800ce64(*param_6,param_6[1],param_6[2],param_6[3]);
      *(ushort *)*param_6 = *(ushort *)*param_6 & 0xf7ff;
      FUN_080031a4(auStack_58,param_6 + 4,0x24);
      uVar2 = FUN_0800d538(*param_6,param_6[1],param_6[2],param_6[3]);
      uStack_30 = 0;
      local_34 = (undefined4 *)param_1;
      FUN_080031a4(auStack_58,param_6 + 4,0x24);
      uVar3 = FUN_0800d4cc(*param_6,param_6[1],param_6[2],param_6[3]);
      local_34 = &uStack_28;
      uStack_30 = param_3;
      FUN_080031a4(auStack_58,param_6 + 4,0x24);
      uVar4 = FUN_0800d474(*param_6,param_6[1],param_6[2],param_6[3]);
      FUN_080031a4(auStack_58,param_6 + 4,0x24);
      uVar5 = FUN_0800d538(*param_6,param_6[1],param_6[2],param_6[3]);
      uStack_30 = 1;
      local_34 = (undefined4 *)param_1;
      FUN_080031a4(auStack_58,param_6 + 4,0x24);
      uVar6 = FUN_0800d4cc(*param_6,param_6[1],param_6[2],param_6[3]);
      uStack_30 = param_5;
      local_34 = (undefined4 *)param_4;
      FUN_080031a4(auStack_58,param_6 + 4,0x24);
      uVar7 = FUN_0800d138(*param_6,param_6[1],param_6[2],param_6[3]);
      uVar7 = uVar1 | uVar2 | uVar3 | uVar4 | uVar5 | uVar6 | uVar7;
      FUN_08004d34();
    }
    if (uVar7 == 0) {
      *DAT_0800db10 = 0;
    }
    else {
      *DAT_0800db10 = *DAT_0800db10 + 1;
    }
    if (2 < *DAT_0800db10) {
      *(undefined1 *)(param_6 + 0x43) = 0;
      *DAT_0800db10 = 0;
    }
  }
  return uVar7;
}


/* 0x0800DB14 | fichier +0x0BB14 | 316 octets | FUN_0800db14 */

uint FUN_0800db14(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,
                 undefined4 param_5,int *param_6)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined1 auStack_58 [36];
  undefined4 *local_34;
  int iStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  int iStack_24;
  undefined4 uStack_20;
  
  uVar6 = 0;
  if (*param_6 == 0) {
    uVar6 = 1;
  }
  else {
    uStack_2c = param_1;
    uStack_28 = param_2;
    iStack_24 = param_3;
    uStack_20 = param_4;
    if (*(char *)((int)param_6 + 0x13) == '\0') {
      *DAT_0800dc50 = 0;
      *(short *)((int)param_6 + 0x9e) = (short)param_3 + (short)param_5;
      *(undefined2 *)(param_6 + 0x28) = 0;
      *DAT_0800dc54 = (char)param_1;
      FUN_080031a4((int)param_6 + 0xa3,&uStack_28,param_3);
      FUN_080031a4((int)param_6 + param_3 + 0xa3,param_4,param_5);
      uVar6 = FUN_0800d8dc(param_6);
      if ((uVar6 == 0) || ((char)param_6[0x43] != '\0')) {
        *(undefined1 *)(param_6 + 0x43) = 1;
      }
    }
    else if (*(char *)((int)param_6 + 0x13) == '\x01') {
      FUN_08004d1c();
      FUN_080031a4(auStack_58,param_6 + 4,0x24);
      uVar1 = FUN_0800ce64(*param_6,param_6[1],param_6[2],param_6[3]);
      FUN_080031a4(auStack_58,param_6 + 4,0x24);
      uVar2 = FUN_0800d538(*param_6,param_6[1],param_6[2],param_6[3]);
      iStack_30 = 0;
      local_34 = (undefined4 *)param_1;
      FUN_080031a4(auStack_58,param_6 + 4,0x24);
      uVar3 = FUN_0800d4cc(*param_6,param_6[1],param_6[2],param_6[3]);
      local_34 = &uStack_28;
      iStack_30 = param_3;
      FUN_080031a4(auStack_58,param_6 + 4,0x24);
      uVar4 = FUN_0800d474(*param_6,param_6[1],param_6[2],param_6[3]);
      iStack_30 = param_5;
      local_34 = (undefined4 *)param_4;
      FUN_080031a4(auStack_58,param_6 + 4,0x24);
      uVar5 = FUN_0800d474(*param_6,param_6[1],param_6[2],param_6[3]);
      FUN_080031a4(auStack_58,param_6 + 4,0x24);
      uVar6 = FUN_0800d580(*param_6,param_6[1],param_6[2],param_6[3]);
      uVar6 = uVar1 | uVar2 | uVar3 | uVar4 | uVar5 | uVar6;
      FUN_08004d34();
    }
    if (uVar6 == 0) {
      *DAT_0800dc58 = 0;
    }
    else {
      *DAT_0800dc58 = *DAT_0800dc58 + 1;
    }
    if (2 < *DAT_0800dc58) {
      *(undefined1 *)(param_6 + 0x43) = 0;
      *DAT_0800dc58 = 0;
    }
  }
  return uVar6;
}


/* 0x0800DC5C | fichier +0x0BC5C | 40 octets | FUN_0800dc5c */

void FUN_0800dc5c(undefined1 param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4)

{
  undefined1 local_18;
  undefined1 local_17;
  undefined1 local_16;
  undefined1 local_15;
  
  _local_18 = CONCAT13(param_4,CONCAT12(param_3,CONCAT11(param_2,param_1)));
  FUN_0800e0b4(&local_18);
  return;
}


/* 0x0800DC84 | fichier +0x0BC84 | 54 octets | FUN_0800dc84 */

undefined8 FUN_0800dc84(undefined4 param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  ushort local_28;
  undefined1 uStack_26;
  undefined1 local_25;
  uint local_24;
  undefined4 local_20;
  undefined4 uStack_1c;
  ushort local_4;
  ushort local_2;
  
  local_28 = (ushort)param_1;
  uStack_26 = (undefined1)((uint)param_1 >> 0x10);
  local_25 = (undefined1)((uint)param_1 >> 0x18);
  local_24 = param_2;
  local_20 = param_3;
  uStack_1c = param_4;
  FUN_0800a7b0(&local_28);
  local_4 = (ushort)param_4;
  local_2 = (ushort)((uint)param_4 >> 0x10);
  local_28 = local_4 | local_2;
  local_24 = local_24 & 0xffffff00;
  local_20 = 3;
  local_25 = 1;
  FUN_0800a5c8(param_2,&local_28);
  return CONCAT44(local_24,CONCAT13(local_25,CONCAT12(uStack_26,local_28)));
}


/* 0x0800DCBA | fichier +0x0BCBA | 2 octets | thunk_FUN_0800dcbc */

/* Transfère le contrôle à une entrée locale utilisée par la sélection
 * série.
 */


/* 0x0800DCBC | fichier +0x0BCBC | 2 octets | FUN_0800dcbc */

/* Entrée locale référencée par la couche série. La récupération des
 * frontières est partielle.
 */


/* 0x0800DD50 | fichier +0x0BD50 | 280 octets | FUN_0800dd50 */

/* Décode les variantes d'une famille de messages et copie les champs
 * retenus.
 */


/* 0x0800DE6C | fichier +0x0BE6C | 142 octets | FUN_0800de6c */

/* Encode les réponses de cette famille et ajoute le contrôle d'intégrité.
 */


/* 0x0800DEFC | fichier +0x0BEFC | 74 octets | FUN_0800defc */

int FUN_0800defc(int param_1,undefined1 *param_2)

{
  uint uVar1;
  
  *param_2 = 0;
  uVar1 = 0;
  while( true ) {
    if (1 < uVar1) {
      return 0;
    }
    if (((int)(uint)*(byte *)(DAT_0800df48 + uVar1 * 8 + 4) <= param_1) &&
       (param_1 < (int)((uint)*(byte *)(DAT_0800df48 + uVar1 * 8 + 4) +
                       (uint)*(byte *)(*(int *)(DAT_0800df48 + uVar1 * 8) + 8)))) break;
    uVar1 = uVar1 + 1 & 0xffff;
  }
  *param_2 = 1;
  return DAT_0800df48 + uVar1 * 8;
}


/* 0x0800DF58 | fichier +0x0BF58 | 210 octets | FUN_0800df58 */

undefined4 FUN_0800df58(byte *param_1,int param_2,int param_3)

{
  uint uVar1;
  undefined4 uVar2;
  
  if (param_3 == 1) {
    uVar1 = ~(((*param_1 & 3) >> 1) << 3 | (*param_1 & 1) << 2 | ((*param_1 & 0xf) >> 3) << 1 |
             (*param_1 & 7) >> 2);
    if (param_2 == 3) {
      uVar1 = uVar1 & 0xf7;
    }
    else if (param_2 == 2) {
      uVar1 = uVar1 & 0xfb;
    }
    else if (param_2 == 1) {
      uVar1 = uVar1 & 0xfd;
    }
    else if (param_2 == 0) {
      uVar1 = uVar1 & 0xfe;
    }
    else {
      uVar1 = 0xff;
    }
  }
  else if (param_3 == 0) {
    uVar1 = ~(((*param_1 & 3) >> 1) << 3 | (*param_1 & 1) << 2 | ((*param_1 & 0xf) >> 3) << 1 |
             (*param_1 & 7) >> 2) & 0xff;
    if (param_2 == 3) {
      uVar1 = uVar1 | 8;
    }
    else if (param_2 == 2) {
      uVar1 = uVar1 | 4;
    }
    else if (param_2 == 1) {
      uVar1 = uVar1 | 2;
    }
    else if (param_2 == 0) {
      uVar1 = uVar1 | 1;
    }
    else {
      uVar1 = 0xff;
    }
  }
  else {
    uVar1 = 0xff;
  }
  uVar2 = FUN_080175ac(8,0x97,uVar1,1);
  return uVar2;
}
