/* DEPRD5C, extrait classé par adresse Thumb.
 * Adresses de 0x0800A000 à 0x0800BFFF.
 * Les déclarations, types et avertissements du décompilateur restent visibles.
 * Voir README.md pour la cartographie et les liens vers le pseudo-C annoté.
 */

/* 0x0800A0AC | fichier +0x080AC | 172 octets | FUN_0800a0ac */

/* Gère une sauvegarde en mémoire interne par effacement suivi des
 * opérations de programmation.
 */


/* 0x0800A160 | fichier +0x08160 | 66 octets | FUN_0800a160 */

void FUN_0800a160(void)

{
  byte *pbVar1;
  
  pbVar1 = DAT_0800a1b0;
  if ((*DAT_0800a1a4 == 'd') && (*DAT_0800a1a8 == '\x01')) {
    *DAT_0800a1ac = 1;
    *DAT_0800a1b0 = 0;
  }
  else if ((*DAT_0800a1a4 != 'd') && (*DAT_0800a1b0 = *DAT_0800a1b0 + 1, 5 < *pbVar1)) {
    *DAT_0800a1ac = 0;
    *DAT_0800a1b0 = 0;
  }
  return;
}


/* 0x0800A1B4 | fichier +0x081B4 | 226 octets | FUN_0800a1b4 */

void FUN_0800a1b4(void)

{
  byte *pbVar1;
  ushort *puVar2;
  int iVar3;
  
  iVar3 = FUN_0800a7c8(DAT_0800a298,0x4000);
  puVar2 = DAT_0800a2b0;
  pbVar1 = DAT_0800a2ac;
  if (iVar3 == 0) {
    if (((*(ushort *)(DAT_0800a29c + 0x34) < 0x79f) || (0x157b < *(ushort *)(DAT_0800a29c + 0x34)))
       || ((*DAT_0800a2a0 != '\0' && ((*DAT_0800a2a4 != '\x01' || (*DAT_0800a2a8 != '\x01')))))) {
      *DAT_0800a2ac = 0;
    }
    else {
      *DAT_0800a2ac = *DAT_0800a2ac + 1;
      if (0x3c < *pbVar1) {
        *pbVar1 = 0;
        *DAT_0800a2a4 = '\0';
        *(undefined4 *)(DAT_0800a298 + 0x18) = 0x4000;
      }
    }
    *DAT_0800a2b0 = 0;
  }
  else {
    if (*DAT_0800a2a0 == '\0') {
      *DAT_0800a2b0 = 0;
    }
    else {
      *DAT_0800a2b0 = *DAT_0800a2b0 + 1;
      if (300 < *puVar2) {
        *puVar2 = 0;
        *(undefined4 *)(DAT_0800a298 + 0x28) = 0x4000;
      }
    }
    *DAT_0800a2ac = 0;
  }
  iVar3 = FUN_0800a7c8(DAT_0800a298,0x4000);
  if (iVar3 == 0) {
    *(byte *)(DAT_0800a2b4 + 1) = *(byte *)(DAT_0800a2b4 + 1) & 0xfb;
  }
  else {
    *(byte *)(DAT_0800a2b4 + 1) = (*(byte *)(DAT_0800a2b4 + 1) & 0xfb) + 4;
  }
  return;
}


/* 0x0800A2B8 | fichier +0x082B8 | 44 octets | FUN_0800a2b8 */

void FUN_0800a2b8(void)

{
  int iVar1;
  
  *DAT_0800a2e4 = 0;
  FUN_0800a468();
  iVar1 = FUN_0800a3e4();
  if (((iVar1 != DAT_0800a2e8) && (iVar1 != DAT_0800a2e8 + -1)) && (iVar1 != DAT_0800a2ec)) {
    *DAT_0800a2e4 = 1;
  }
  return;
}


/* 0x0800A2F0 | fichier +0x082F0 | 72 octets | FUN_0800a2f0 */

/* Pilote l'effacement d'une unité de stockage SPI et vérifie le statut.
 */


/* 0x0800A33C | fichier +0x0833C | 6 octets | FUN_0800a33c */

undefined1 FUN_0800a33c(void)

{
  return *DAT_0800a344;
}


/* 0x0800A348 | fichier +0x08348 | 52 octets | FUN_0800a348 */

void FUN_0800a348(void)

{
  int iVar1;
  bool bVar2;
  undefined4 local_8;
  
  iVar1 = FUN_0800a33c();
  if (iVar1 == 0) {
    FUN_0800a7da(DAT_0800a37c,0x10);
    FUN_08012870(0xb9);
    FUN_0800a7de(DAT_0800a37c,0x10);
    local_8 = 0x1e;
    do {
      bVar2 = local_8 != 0;
      local_8 = local_8 + -1;
    } while (bVar2);
  }
  return;
}


/* 0x0800A380 | fichier +0x08380 | 94 octets | FUN_0800a380 */

undefined4 FUN_0800a380(undefined1 *param_1,uint param_2,int param_3)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  bool bVar4;
  
  iVar2 = FUN_0800a33c();
  if (iVar2 == 0) {
    FUN_0800a7da(DAT_0800a3e0,0x10);
    FUN_08012870(3);
    FUN_08012870((param_2 & 0xffffff) >> 0x10);
    FUN_08012870((param_2 & 0xffff) >> 8);
    FUN_08012870(param_2 & 0xff);
    while (bVar4 = param_3 != 0, param_3 = param_3 + -1, bVar4) {
      uVar1 = FUN_08012870(0xff);
      *param_1 = uVar1;
      param_1 = param_1 + 1;
    }
    FUN_0800a7de(DAT_0800a3e0,0x10);
    uVar3 = 1;
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}


/* 0x0800A3E4 | fichier +0x083E4 | 74 octets | FUN_0800a3e4 */

uint FUN_0800a3e4(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  FUN_0800a7da(DAT_0800a430,0x10);
  FUN_08012870(0x9f);
  iVar1 = FUN_08012870(0xff);
  iVar2 = FUN_08012870(0xff);
  uVar3 = FUN_08012870(0xff);
  FUN_0800a7de(DAT_0800a430,0x10);
  return iVar1 << 0x10 | iVar2 << 8 | uVar3;
}


/* 0x0800A434 | fichier +0x08434 | 46 octets | FUN_0800a434 */

/* Exécute une préparation utilisée par les opérations qui modifient la
 * mémoire SPI.
 */


/* 0x0800A468 | fichier +0x08468 | 52 octets | FUN_0800a468 */

void FUN_0800a468(void)

{
  int iVar1;
  bool bVar2;
  undefined4 local_8;
  
  iVar1 = FUN_0800a33c();
  if (iVar1 == 0) {
    FUN_0800a7da(DAT_0800a49c,0x10);
    FUN_08012870(0xab);
    FUN_0800a7de(DAT_0800a49c,0x10);
    local_8 = 0x32;
    do {
      bVar2 = local_8 != 0;
      local_8 = local_8 + -1;
    } while (bVar2);
  }
  return;
}


/* 0x0800A4A0 | fichier +0x084A0 | 92 octets | FUN_0800a4a0 */

/* Répartit une sauvegarde SPI entre opérations de programmation.
 */


/* 0x0800A4FC | fichier +0x084FC | 26 octets | FUN_0800a4fc */

/* Interroge le statut du composant SPI dans un chemin de programmation.
 */


/* 0x0800A51C | fichier +0x0851C | 102 octets | FUN_0800a51c */

/* Pilote une opération de programmation de stockage SPI et en vérifie
 * l'issue.
 */


/* 0x0800A588 | fichier +0x08588 | 58 octets | FUN_0800a588 */

void FUN_0800a588(int param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_0800a5c4;
  iVar2 = (int)param_2 >> 2;
  *(uint *)(DAT_0800a5c4 + iVar2 * 4) =
       *(uint *)(DAT_0800a5c4 + iVar2 * 4) & ~(3 << ((param_2 & 3) << 2));
  *(uint *)(DAT_0800a5c4 + iVar2 * 4) =
       param_1 << ((param_2 & 3) << 2) | *(uint *)(iVar1 + iVar2 * 4);
  return;
}


/* 0x0800A5C8 | fichier +0x085C8 | 484 octets | FUN_0800a5c8 */

uint FUN_0800a5c8(uint *param_1,ushort *param_2)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  
  uVar3 = 0;
  for (uVar4 = 0; (int)(uint)*param_2 >> (uVar4 & 0xff) != 0; uVar4 = uVar4 + 1) {
    if (((uint)*param_2 & 1 << (uVar4 & 0xff)) != 0) {
      uVar3 = uVar4 << 1;
      if ((((*(int *)(param_2 + 4) == 2) || (*(int *)(param_2 + 4) == 0x12)) ||
          (*(int *)(param_2 + 4) == 0)) || (*(int *)(param_2 + 4) == 3)) {
        if ((uVar4 & 8) == 0) {
          param_1[8] = param_1[8] & ~(0xf << ((uVar4 & 7) << 2)) |
                       *(int *)(param_2 + 6) << ((uVar4 & 7) << 2);
        }
        else {
          param_1[9] = param_1[9] & ~(0xf << ((uVar4 & 7) << 2)) |
                       *(int *)(param_2 + 6) << ((uVar4 & 7) << 2);
        }
      }
      *param_1 = *param_1 & ~(3 << (uVar3 & 0xff)) | ((byte)param_2[4] & 0xf) << (uVar3 & 0xff);
      param_1[3] = param_1[3] & ~(3 << (uVar3 & 0xff)) | ((byte)param_2[2] & 3) << (uVar3 & 0xff);
      if (((param_2[4] & 3) != 0) && (*(int *)(param_2 + 4) != 3)) {
        param_1[0xb] = param_1[0xb] & ~(3 << (uVar3 & 0xff)) |
                       ((byte)param_2[1] & 3) << (uVar3 & 0xff);
      }
      uVar3 = param_1[2] & ~(1 << (uVar4 & 0xff)) |
              (*(byte *)((int)param_2 + 3) & 1) << (uVar4 & 0xff);
      param_1[2] = uVar3;
      if ((char)param_2[2] == '\x02') {
        param_1[10] = param_1[10] | 1 << (uVar4 & 0xff);
      }
      else if ((char)param_2[2] == '\x01') {
        param_1[6] = param_1[6] | 1 << (uVar4 & 0xff);
      }
      if (((*(int *)(param_2 + 4) == 1) || (*(int *)(param_2 + 4) == 2)) ||
         ((*(int *)(param_2 + 4) == 0x11 || (*(int *)(param_2 + 4) == 0x12)))) {
        uVar3 = param_1[1] & ~(1 << (uVar4 & 0xff)) |
                (((byte)param_2[4] & 0x1f) >> 4) << (uVar4 & 0xff);
        param_1[1] = uVar3;
      }
      puVar1 = DAT_0800a7ac;
      if ((*(uint *)(param_2 + 4) & 0x10000000) != 0) {
        uVar3 = *DAT_0800a7ac & ~(1 << (uVar4 & 0xff));
        if ((*(uint *)(param_2 + 4) & 0x10000) == 0x10000) {
          uVar3 = uVar3 | 1 << (uVar4 & 0xff);
        }
        *DAT_0800a7ac = uVar3;
        puVar2 = DAT_0800a7ac;
        uVar3 = puVar1[1] & ~(1 << (uVar4 & 0xff));
        if ((*(uint *)(param_2 + 4) & 0x20000) == 0x20000) {
          uVar3 = uVar3 | 1 << (uVar4 & 0xff);
        }
        DAT_0800a7ac[1] = uVar3;
        puVar1 = DAT_0800a7ac;
        uVar3 = puVar2[2] & ~(1 << (uVar4 & 0xff));
        if ((*(uint *)(param_2 + 4) & 0x100000) == 0x100000) {
          uVar3 = uVar3 | 1 << (uVar4 & 0xff);
        }
        DAT_0800a7ac[2] = uVar3;
        uVar3 = puVar1[3] & ~(1 << (uVar4 & 0xff));
        if ((*(uint *)(param_2 + 4) & 0x200000) == 0x200000) {
          uVar3 = uVar3 | 1 << (uVar4 & 0xff);
        }
        DAT_0800a7ac[3] = uVar3;
      }
    }
  }
  return uVar3;
}


/* 0x0800A7B0 | fichier +0x087B0 | 24 octets | FUN_0800a7b0 */

void FUN_0800a7b0(undefined2 *param_1)

{
  *param_1 = 0xffff;
  *(undefined1 *)((int)param_1 + 3) = 0;
  *(undefined4 *)(param_1 + 4) = 0;
  *(undefined4 *)(param_1 + 6) = 0xf;
  *(undefined1 *)(param_1 + 2) = 0;
  *(undefined1 *)(param_1 + 1) = 0;
  return;
}


/* 0x0800A7C8 | fichier +0x087C8 | 18 octets | FUN_0800a7c8 */

bool FUN_0800a7c8(int param_1,uint param_2)

{
  return (*(uint *)(param_1 + 0x10) & param_2) != 0;
}


/* 0x0800A7DA | fichier +0x087DA | 4 octets | FUN_0800a7da */

void FUN_0800a7da(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x28) = param_2;
  return;
}


/* 0x0800A7DE | fichier +0x087DE | 4 octets | FUN_0800a7de */

void FUN_0800a7de(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x18) = param_2;
  return;
}


/* 0x0800A7E2 | fichier +0x087E2 | 10 octets | FUN_0800a7e2 */

void FUN_0800a7e2(int param_1,undefined4 param_2,int param_3)

{
  if (param_3 == 0) {
    *(undefined4 *)(param_1 + 0x28) = param_2;
  }
  else {
    *(undefined4 *)(param_1 + 0x18) = param_2;
  }
  return;
}


/* 0x0800A7EC | fichier +0x087EC | 6 octets | FUN_0800a7ec */

undefined1 FUN_0800a7ec(void)

{
  return *DAT_0800a7f4;
}


/* 0x0800A7F8 | fichier +0x087F8 | 60 octets | FUN_0800a7f8 */

void FUN_0800a7f8(byte *param_1,uint param_2)

{
  byte *pbVar1;
  byte bVar2;
  char cVar3;
  bool bVar4;
  
  bVar2 = 0;
  while (bVar4 = param_2 != 0, param_2 = param_2 - 1 & 0xff, bVar4) {
    pbVar1 = param_1 + 1;
    bVar2 = bVar2 ^ *param_1;
    for (cVar3 = '\b'; param_1 = pbVar1, cVar3 != '\0'; cVar3 = cVar3 + -1) {
      if ((bVar2 & 0x80) == 0) {
        bVar2 = bVar2 << 1;
      }
      else {
        bVar2 = bVar2 << 1 ^ 0x2f;
      }
    }
  }
  return;
}


/* 0x0800A834 | fichier +0x08834 | 50 octets | FUN_0800a834 */

undefined4 FUN_0800a834(void)

{
  int iVar1;
  undefined4 uVar2;
  
  if ((((*DAT_0800a868 == '\x01') && (*DAT_0800a86c == '\x01')) &&
      (iVar1 = FUN_0800c6a4(), iVar1 != 1)) &&
     ((*DAT_0800a870 != '\x01' && (*DAT_0800a874 != '\x01')))) {
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}


/* 0x0800A878 | fichier +0x08878 | 6 octets | FUN_0800a878 */

undefined1 FUN_0800a878(void)

{
  return *DAT_0800a880;
}


/* 0x0800A884 | fichier +0x08884 | 168 octets | FUN_0800a884 */

/* Prépare et sauvegarde une copie de données persistantes après
 * comparaison.
 */


/* 0x0800A938 | fichier +0x08938 | 260 octets | FUN_0800a938 */

int FUN_0800a938(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  undefined4 local_28;
  undefined4 local_24;
  
  iVar5 = 0;
  iVar6 = 0;
  local_28 = param_3;
  local_24 = param_4;
  FUN_0800aa90(&local_28);
  puVar1 = DAT_0800aa3c;
  *DAT_0800aa3c = local_28;
  *(undefined2 *)(puVar1 + 1) = (undefined2)local_24;
  *(undefined1 *)((int)puVar1 + 6) = local_24._2_1_;
  for (uVar4 = 2000; uVar4 < *(byte *)((int)puVar1 + 5) + 2000; uVar4 = uVar4 + 1 & 0xffff) {
    if ((uVar4 == ((int)uVar4 >> 2) * 4) &&
       ((uVar4 != (uVar4 / 100) * 100 || (uVar4 == (uVar4 / 400) * 400)))) {
      iVar5 = iVar5 + 0x2250;
    }
    else {
      iVar5 = iVar5 + 0x2238;
    }
  }
  for (uVar4 = 2000; uVar4 < *DAT_0800aa40; uVar4 = uVar4 + 1 & 0xffff) {
    if ((uVar4 == ((int)uVar4 >> 2) * 4) &&
       ((uVar4 != (uVar4 / 100) * 100 || (uVar4 == (uVar4 / 400) * 400)))) {
      iVar6 = iVar6 + 0x2250;
    }
    else {
      iVar6 = iVar6 + 0x2238;
    }
  }
  iVar2 = FUN_0801847c(*(byte *)((int)DAT_0800aa3c + 5) + 2000,*(undefined1 *)(DAT_0800aa3c + 1),
                       *(undefined1 *)((int)DAT_0800aa3c + 3),*(undefined1 *)((int)DAT_0800aa3c + 2)
                      );
  iVar3 = FUN_0801847c(*DAT_0800aa40,(char)DAT_0800aa40[1],*(undefined1 *)((int)DAT_0800aa40 + 3),
                       (char)DAT_0800aa40[2]);
  if ((uint)(iVar3 + iVar6) < (uint)(iVar2 + iVar5)) {
    iVar5 = (iVar2 + iVar5) - (iVar3 + iVar6);
  }
  else {
    iVar5 = 0;
  }
  return iVar5;
}


/* 0x0800AA44 | fichier +0x08A44 | 8 octets | FUN_0800aa44 */

undefined4 FUN_0800aa44(void)

{
  return *(undefined4 *)(DAT_0800aa4c + 6);
}


/* 0x0800AA50 | fichier +0x08A50 | 54 octets | FUN_0800aa50 */

uint FUN_0800aa50(byte *param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = 0xff;
  uVar3 = 0xff;
  for (; param_2 != 0; param_2 = param_2 - 1 & 0xffff) {
    uVar2 = *param_1 ^ uVar1;
    uVar1 = *(byte *)(DAT_0800aa88 + uVar2) ^ uVar3;
    uVar3 = (uint)*(byte *)(DAT_0800aa8c + uVar2);
    param_1 = param_1 + 1;
  }
  return uVar1 << 8 | uVar3;
}


/* 0x0800AA90 | fichier +0x08A90 | 94 octets | FUN_0800aa90 */

ulonglong FUN_0800aa90(undefined4 *param_1,undefined1 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = param_3;
  local_c = param_4;
  FUN_0800ec1c(0,&local_c,param_3,param_4,(char)param_1,param_2);
  FUN_0800ecbc(0,&local_10);
  *param_1 = CONCAT13(local_c._2_1_,
                      CONCAT12((undefined1)local_10,CONCAT11(local_10._1_1_,local_10._2_1_)));
  *(ushort *)(param_1 + 1) = CONCAT11(local_c._3_1_,local_c._1_1_);
  *(undefined1 *)((int)param_1 + 6) = (undefined1)local_c;
  return (ulonglong)
         CONCAT16((undefined1)local_c,
                  CONCAT15(local_c._3_1_,
                           CONCAT14(local_c._1_1_,
                                    CONCAT13(local_c._2_1_,
                                             CONCAT12((undefined1)local_10,
                                                      CONCAT11(local_10._1_1_,local_10._2_1_))))));
}


/* 0x0800AAF0 | fichier +0x08AF0 | 6 octets | FUN_0800aaf0 */

undefined1 FUN_0800aaf0(void)

{
  return *DAT_0800aaf8;
}


/* 0x0800AAFC | fichier +0x08AFC | 14 octets | FUN_0800aafc */

void FUN_0800aafc(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_0800418c();
  *(undefined4 *)(DAT_0800ab0c + 0xd) = uVar1;
  return;
}


/* 0x0800AB10 | fichier +0x08B10 | 56 octets | FUN_0800ab10 */

void FUN_0800ab10(void)

{
  ushort *puVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = FUN_0800370c(0);
  puVar1 = DAT_0800ab48;
  *DAT_0800ab48 = uVar3;
  cVar2 = FUN_08014804((uint)*puVar1 * 0xce4 >> 0xc);
  *(char *)(DAT_0800ab50 + 1) = cVar2 + *DAT_0800ab4c;
  *DAT_0800ab54 = 0;
  return;
}


/* 0x0800AB58 | fichier +0x08B58 | 50 octets | FUN_0800ab58 */

void FUN_0800ab58(void)

{
  ushort *puVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = FUN_0800370c(1);
  puVar1 = DAT_0800ab8c;
  *DAT_0800ab8c = uVar3;
  cVar2 = FUN_08014804((uint)*puVar1 * 0xce4 >> 0xc);
  *(char *)(DAT_0800ab94 + 8) = cVar2 + *DAT_0800ab90;
  return;
}


/* 0x0800AB98 | fichier +0x08B98 | 8 octets | FUN_0800ab98 */

undefined4 FUN_0800ab98(void)

{
  return *(undefined4 *)(DAT_0800aba0 + 0x27);
}


/* 0x0800ABA4 | fichier +0x08BA4 | 6 octets | FUN_0800aba4 */

undefined4 FUN_0800aba4(void)

{
  return *(undefined4 *)(DAT_0800abac + 8);
}


/* 0x0800ABB0 | fichier +0x08BB0 | 6 octets | FUN_0800abb0 */

undefined4 FUN_0800abb0(void)

{
  return *(undefined4 *)(DAT_0800abb8 + 0xc);
}


/* 0x0800ABBC | fichier +0x08BBC | 8 octets | FUN_0800abbc */

undefined4 FUN_0800abbc(void)

{
  return *(undefined4 *)(DAT_0800abc4 + 0x11);
}


/* 0x0800ABC8 | fichier +0x08BC8 | 8 octets | FUN_0800abc8 */

undefined2 FUN_0800abc8(void)

{
  return *(undefined2 *)(DAT_0800abd0 + 0x15);
}


/* 0x0800ABD4 | fichier +0x08BD4 | 6 octets | FUN_0800abd4 */

undefined2 FUN_0800abd4(void)

{
  return *(undefined2 *)(DAT_0800abdc + 0x18);
}


/* 0x0800ABE0 | fichier +0x08BE0 | 6 octets | FUN_0800abe0 */

undefined1 FUN_0800abe0(void)

{
  return *(undefined1 *)(DAT_0800abe8 + 0x1a);
}


/* 0x0800ABEC | fichier +0x08BEC | 388 octets | FUN_0800abec */

void FUN_0800abec(void)

{
  short sVar1;
  undefined2 *puVar2;
  int iVar3;
  uint uVar4;
  
  if ((int)((uint)*(byte *)(DAT_0800ad70 + 3) << 0x1d) < 0) {
    *DAT_0800ad74 = (*DAT_0800ad74 & 0xfe) + 1;
    for (uVar4 = 0; uVar4 < 0xd; uVar4 = uVar4 + 1 & 0xff) {
      DAT_0800ad78[uVar4] = 0x9c4;
    }
  }
  else {
    iVar3 = FUN_0800aaf0();
    if (iVar3 != 0) {
      *DAT_0800ad74 = *DAT_0800ad74 & 0xfe;
      puVar2 = DAT_0800ad78;
      *DAT_0800ad78 = *(undefined2 *)(DAT_0800ad7c + 0x12);
      puVar2[1] = *(undefined2 *)(DAT_0800ad7c + 0x14);
      puVar2[2] = *(undefined2 *)(DAT_0800ad7c + 0x16);
      puVar2[3] = *(undefined2 *)(DAT_0800ad7c + 0x18);
      puVar2[4] = *(undefined2 *)(DAT_0800ad7c + 0x1a);
      puVar2[5] = *(undefined2 *)(DAT_0800ad7c + 0x1c);
      puVar2[6] = *(undefined2 *)(DAT_0800ad7c + 0x1e);
      puVar2[7] = *(undefined2 *)(DAT_0800ad7c + 0x20);
      puVar2[8] = *(undefined2 *)(DAT_0800ad7c + 0x22);
      puVar2[9] = *(undefined2 *)(DAT_0800ad7c + 0x24);
      puVar2[10] = *(undefined2 *)(DAT_0800ad7c + 0x26);
      puVar2[0xb] = *(undefined2 *)(DAT_0800ad7c + 0x28);
      puVar2[0xc] = *(undefined2 *)(DAT_0800ad7c + 0x2a);
    }
  }
  if ((int)((uint)*(byte *)(DAT_0800ad70 + 3) << 0x1d) < 0) {
    *DAT_0800ad74 = (*DAT_0800ad74 & 0xfd) + 2;
  }
  else {
    *DAT_0800ad74 = *DAT_0800ad74 & 0xfd;
    *DAT_0800ad80 = *(short *)(DAT_0800ad7c + 0x38) * 10;
  }
  if (*DAT_0800ad80 < 1) {
    iVar3 = -*DAT_0800ad80;
  }
  else {
    iVar3 = *DAT_0800ad80;
  }
  if (iVar3 < 0xb) {
    *DAT_0800ad80 = 0;
  }
  if (*DAT_0800ad80 < 0) {
    DAT_0800ad80[1] = -*DAT_0800ad80;
  }
  else {
    DAT_0800ad80[1] = *DAT_0800ad80;
  }
  if ((int)((uint)*(byte *)(DAT_0800ad70 + 3) << 0x1d) < 0) {
    *DAT_0800ad74 = (*DAT_0800ad74 & 0xfb) + 4;
    *DAT_0800ad84 = 0x19;
    *DAT_0800ad88 = 0xfa;
  }
  else {
    iVar3 = FUN_0800aaf0();
    if (iVar3 != 0) {
      *DAT_0800ad74 = *DAT_0800ad74 & 0xfb;
      sVar1 = *(short *)(DAT_0800ad7c + 0x48);
      *DAT_0800ad88 = *(short *)(DAT_0800ad7c + 0x48) + -0xaaf;
      *DAT_0800ad84 = (char)((sVar1 + -0xaaf) / 10);
    }
  }
  *DAT_0800ad8c = (char)((*(short *)(DAT_0800ad7c + 0x40) + -0xaaf) / 10);
  return;
}


/* 0x0800AD90 | fichier +0x08D90 | 6 octets | FUN_0800ad90 */

undefined4 FUN_0800ad90(void)

{
  return *DAT_0800ad98;
}


/* 0x0800AD9C | fichier +0x08D9C | 8 octets | FUN_0800ad9c */

undefined2 FUN_0800ad9c(void)

{
  return *(undefined2 *)(DAT_0800ada4 + 0x13);
}


/* 0x0800ADA8 | fichier +0x08DA8 | 6 octets | FUN_0800ada8 */

undefined2 FUN_0800ada8(void)

{
  return *(undefined2 *)(DAT_0800adb0 + 0x10);
}


/* 0x0800ADB4 | fichier +0x08DB4 | 6 octets | FUN_0800adb4 */

undefined4 FUN_0800adb4(void)

{
  return *(undefined4 *)(DAT_0800adbc + 4);
}


/* 0x0800ADC0 | fichier +0x08DC0 | 6 octets | FUN_0800adc0 */

undefined4 FUN_0800adc0(void)

{
  return *(undefined4 *)(DAT_0800adc8 + 8);
}


/* 0x0800ADCC | fichier +0x08DCC | 6 octets | FUN_0800adcc */

undefined4 FUN_0800adcc(void)

{
  return *(undefined4 *)(DAT_0800add4 + 0xc);
}


/* 0x0800ADD8 | fichier +0x08DD8 | 6 octets | FUN_0800add8 */

undefined1 FUN_0800add8(void)

{
  return *(undefined1 *)(DAT_0800ade0 + 0x12);
}


/* 0x0800ADE4 | fichier +0x08DE4 | 36 octets | FUN_0800ade4 */

undefined1 FUN_0800ade4(void)

{
  if ((*DAT_0800ae08 == '\x01') || (*DAT_0800ae0c == '\x01')) {
    *(undefined1 *)(DAT_0800ae10 + 4) = 1;
  }
  else {
    *(undefined1 *)(DAT_0800ae10 + 4) = 0;
  }
  return *(undefined1 *)(DAT_0800ae10 + 4);
}


/* 0x0800AE14 | fichier +0x08E14 | 6 octets | FUN_0800ae14 */

undefined1 FUN_0800ae14(void)

{
  return *(undefined1 *)(DAT_0800ae1c + 0x1f);
}


/* 0x0800AE20 | fichier +0x08E20 | 8 octets | FUN_0800ae20 */

undefined1 FUN_0800ae20(void)

{
  return *(undefined1 *)(DAT_0800ae28 + 0x24);
}


/* 0x0800AE2C | fichier +0x08E2C | 6 octets | FUN_0800ae2c */

undefined1 FUN_0800ae2c(void)

{
  return *(undefined1 *)(DAT_0800ae34 + 0x10);
}


/* 0x0800AE38 | fichier +0x08E38 | 6 octets | FUN_0800ae38 */

undefined1 FUN_0800ae38(void)

{
  return *(undefined1 *)(DAT_0800ae40 + 7);
}


/* 0x0800AE44 | fichier +0x08E44 | 6 octets | FUN_0800ae44 */

undefined1 FUN_0800ae44(void)

{
  return *(undefined1 *)(DAT_0800ae4c + 0x17);
}


/* 0x0800AE50 | fichier +0x08E50 | 24 octets | FUN_0800ae50 */

int FUN_0800ae50(void)

{
  short *psVar1;
  
  psVar1 = DAT_0800ae6c;
  *DAT_0800ae6c = ((short)*(char *)(DAT_0800ae68 + 2) + *(char *)(DAT_0800ae68 + 2) * 4) * 2;
  return (int)*psVar1;
}


/* 0x0800AE70 | fichier +0x08E70 | 24 octets | FUN_0800ae70 */

int FUN_0800ae70(void)

{
  int iVar1;
  
  iVar1 = DAT_0800ae8c;
  *(short *)(DAT_0800ae8c + 2) =
       ((short)*(char *)(DAT_0800ae88 + 1) + *(char *)(DAT_0800ae88 + 1) * 4) * 2;
  return (int)*(short *)(iVar1 + 2);
}


/* 0x0800AE90 | fichier +0x08E90 | 6 octets | FUN_0800ae90 */

undefined1 FUN_0800ae90(void)

{
  return *DAT_0800ae98;
}


/* 0x0800AE9C | fichier +0x08E9C | 18 octets | FUN_0800ae9c */

undefined2 FUN_0800ae9c(void)

{
  int iVar1;
  
  iVar1 = DAT_0800aeb0;
  *(undefined2 *)(DAT_0800aeb0 + 0x25) = 0x398;
  return *(undefined2 *)(iVar1 + 0x25);
}


/* 0x0800AEB4 | fichier +0x08EB4 | 14 octets | FUN_0800aeb4 */

undefined4 FUN_0800aeb4(void)

{
  int iVar1;
  
  iVar1 = DAT_0800aec8;
  *(undefined4 *)(DAT_0800aec8 + 0x20) = *DAT_0800aec4;
  return *(undefined4 *)(iVar1 + 0x20);
}


/* 0x0800AECC | fichier +0x08ECC | 18 octets | FUN_0800aecc */

undefined2 FUN_0800aecc(void)

{
  int iVar1;
  
  iVar1 = DAT_0800aee4;
  *(undefined2 *)(DAT_0800aee4 + 1) = *(undefined2 *)(DAT_0800aee0 + 8);
  return *(undefined2 *)(iVar1 + 1);
}


/* 0x0800AEE8 | fichier +0x08EE8 | 18 octets | FUN_0800aee8 */

undefined2 FUN_0800aee8(void)

{
  int iVar1;
  
  iVar1 = DAT_0800af00;
  *(undefined2 *)(DAT_0800af00 + 3) = *(undefined2 *)(DAT_0800aefc + 6);
  return *(undefined2 *)(iVar1 + 3);
}


/* 0x0800AF04 | fichier +0x08F04 | 14 octets | FUN_0800af04 */

undefined2 FUN_0800af04(void)

{
  int iVar1;
  
  iVar1 = DAT_0800af14;
  *(undefined2 *)(DAT_0800af14 + 0x10) = 0x1068;
  return *(undefined2 *)(iVar1 + 0x10);
}


/* 0x0800AF18 | fichier +0x08F18 | 8 octets | FUN_0800af18 */

int FUN_0800af18(void)

{
  return (int)*DAT_0800af20;
}


/* 0x0800AF24 | fichier +0x08F24 | 18 octets | FUN_0800af24 */

undefined4 FUN_0800af24(void)

{
  int iVar1;
  
  iVar1 = DAT_0800af3c;
  *(undefined4 *)(DAT_0800af3c + 0x1b) = *DAT_0800af38;
  return *(undefined4 *)(iVar1 + 0x1b);
}


/* 0x0800AF40 | fichier +0x08F40 | 16 octets | FUN_0800af40 */

undefined2 FUN_0800af40(void)

{
  int iVar1;
  
  iVar1 = DAT_0800af54;
  *(undefined2 *)(DAT_0800af54 + 0xe) = *(undefined2 *)(DAT_0800af50 + 0x3f);
  return *(undefined2 *)(iVar1 + 0xe);
}


/* 0x0800AF58 | fichier +0x08F58 | 26 octets | FUN_0800af58 */

int FUN_0800af58(void)

{
  int iVar1;
  
  iVar1 = DAT_0800af78;
  *(short *)(DAT_0800af78 + 5) = (short)*(char *)(DAT_0800af74 + 1);
  return (int)*(short *)(iVar1 + 5);
}


/* 0x0800AF7C | fichier +0x08F7C | 198 octets | FUN_0800af7c */

undefined4 FUN_0800af7c(undefined4 param_1,char param_2,undefined4 param_3,int param_4,uint param_5)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  byte bVar5;
  uint uVar6;
  byte abStack_6d [73];
  
  FUN_080031d6(abStack_6d + 1,0x48);
  uVar6 = (param_5 & 0x7f) * 2;
  if (uVar6 < 0x47) {
    bVar5 = param_2 << 1;
    uVar1 = FUN_08005c7c(bVar5,0);
    uVar1 = FUN_08005c7c(param_3,uVar1);
    uVar1 = FUN_08005c7c(bVar5 | 1,uVar1);
    iVar2 = (**(code **)(DAT_0800b044 + 0x118))(bVar5,param_3,1,abStack_6d + 1,uVar6,DAT_0800b044);
    if (iVar2 == 0) {
      for (uVar4 = 0; uVar4 < uVar6; uVar4 = uVar4 + 1 & 0xff) {
        if (uVar4 == (uVar4 / 2) * 2) {
          *(byte *)(param_4 + uVar4 / 2) = abStack_6d[uVar4 + 1];
        }
        else {
          uVar3 = FUN_08005c7c(abStack_6d[uVar4],uVar1);
          if (abStack_6d[uVar4 + 1] != uVar3) {
            return 0;
          }
          uVar1 = 0;
        }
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


/* 0x0800B048 | fichier +0x09048 | 84 octets | FUN_0800b048 */

bool FUN_0800b048(undefined4 param_1,uint param_2,undefined4 param_3,undefined4 param_4,uint param_5
                 )

{
  int iVar1;
  uint uVar2;
  undefined1 auStack_40 [40];
  
  FUN_080031d6(auStack_40,0x28);
  uVar2 = (param_2 & 0x7fff) << 1;
  FUN_08017640(uVar2,param_3,param_4,auStack_40,param_5);
  iVar1 = (**(code **)(DAT_0800b09c + 0x11c))
                    (uVar2 & 0xff,param_3,1,auStack_40,(param_5 & 0x7f) << 1,DAT_0800b09c);
  return iVar1 == 0;
}


/* 0x0800B0A0 | fichier +0x090A0 | 136 octets | FUN_0800b0a0 */

undefined4
FUN_0800b0a0(int param_1,uint param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)

{
  byte bVar1;
  undefined4 uVar2;
  int iVar3;
  
  if (param_1 == DAT_0800b128) {
    bVar1 = *DAT_0800b12c >> 4;
  }
  else {
    bVar1 = *DAT_0800b12c & 0xf;
  }
  if (bVar1 == 0) {
    FUN_08012a28(param_1,3,param_3,param_4,param_4);
    FUN_08004d1c();
    iVar3 = FUN_08004e84(param_1,(param_2 & 0x7f) << 1,param_3,param_4,param_5);
    FUN_08004d34();
    FUN_08012a28(param_1,1);
    if (iVar3 == 0) {
      FUN_0800b74c(param_1,0);
      uVar2 = 1;
    }
    else {
      FUN_0800b74c(param_1,1);
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}


/* 0x0800B130 | fichier +0x09130 | 2 octets | thunk_FUN_0800b132 */

void thunk_FUN_0800b132(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* 0x0800B132 | fichier +0x09132 | 2 octets | FUN_0800b132 */

void FUN_0800b132(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* 0x0800B134 | fichier +0x09134 | 682 octets | FUN_0800b134 */

void FUN_0800b134(void)

{
  byte *pbVar1;
  
  if (((int)((uint)*(byte *)(DAT_0800b3e0 + 3) << 0x1d) < 0) &&
     (-1 < (int)((uint)*(byte *)(DAT_0800b3e4 + 0xc) << 0x1b))) {
    if ((-1 < (int)((uint)(ushort)*DAT_0800b3e8 << 0x15)) &&
       (-1 < (int)((uint)*(byte *)(DAT_0800b3e4 + 0xc) << 0x1b))) {
      *DAT_0800b3e8 = *DAT_0800b3e8 | 0x400;
      *(short *)(DAT_0800b3e4 + 0x15) = *(short *)(DAT_0800b3e4 + 0x15) + 1;
    }
    *(byte *)(DAT_0800b3e4 + 0xc) = (*(byte *)(DAT_0800b3e4 + 0xc) & 0xef) + 0x10;
    FUN_08003bdc(0x93);
  }
  if ((int)((uint)*(byte *)(DAT_0800b3e0 + 3) << 0x1c) < 0) {
    *(byte *)(DAT_0800b3e4 + 0x17) = (*(byte *)(DAT_0800b3e4 + 0x17) & 0xfe) + 1;
    FUN_08003bdc(0x94);
  }
  pbVar1 = DAT_0800b3ec;
  if (((int)((uint)*(byte *)(DAT_0800b3e0 + 0x11) << 0x1d) < 0) &&
     (-1 < (int)((uint)*(byte *)(DAT_0800b3e4 + 0xc) << 0x1e))) {
    *DAT_0800b3ec = *DAT_0800b3ec + 1;
    if (0x14 < *pbVar1) {
      *(byte *)(DAT_0800b3e4 + 0xc) = (*(byte *)(DAT_0800b3e4 + 0xc) & 0xfd) + 2;
      *DAT_0800b3ec = 0;
      FUN_08003bdc(0x94);
    }
  }
  else {
    *DAT_0800b3ec = 0;
  }
  if ((int)((uint)*(byte *)(DAT_0800b3e0 + 3) << 0x1b) < 0) {
    *DAT_0800b3f0 = (*DAT_0800b3f0 & 0xfb) + 4;
  }
  if (((int)((uint)*(byte *)(DAT_0800b3e0 + 3) << 0x19) < 0) &&
     (-1 < (int)((uint)*(byte *)(DAT_0800b3f4 + 8) << 0x1a))) {
    *(byte *)(DAT_0800b3f4 + 8) = (*(byte *)(DAT_0800b3f4 + 8) & 0xdf) + 0x20;
    FUN_08003bdc(0x93);
  }
  if (*(char *)(DAT_0800b3e0 + 7) < '\0') {
    *DAT_0800b3f0 = (*DAT_0800b3f0 & 0xf7) + 8;
  }
  else {
    *DAT_0800b3f0 = *DAT_0800b3f0 & 0xf7;
  }
  if ((*(char *)(DAT_0800b3e0 + 3) < '\0') &&
     (-1 < (int)((uint)*(byte *)(DAT_0800b3f4 + 8) << 0x19))) {
    *DAT_0800b3e8 = *DAT_0800b3e8 | 0x800;
    *(byte *)(DAT_0800b3f4 + 8) = (*(byte *)(DAT_0800b3f4 + 8) & 0xbf) + 0x40;
    FUN_08003bdc(0x93);
  }
  if ((((*(byte *)(DAT_0800b3e0 + 5) & 1) == 0) ||
      ((int)((uint)*(byte *)(DAT_0800b3f8 + 6) << 0x1e) < 0)) || (*DAT_0800b3fc != '\x01')) {
    if ((*(byte *)(DAT_0800b3e0 + 5) & 1) == 0) {
      *DAT_0800b3f0 = *DAT_0800b3f0 & 0xbf;
    }
  }
  else {
    *(byte *)(DAT_0800b3f8 + 6) = (*(byte *)(DAT_0800b3f8 + 6) & 0xfd) + 2;
    *DAT_0800b3f0 = (*DAT_0800b3f0 & 0xbf) + 0x40;
  }
  if (((int)((uint)*(byte *)(DAT_0800b3e0 + 5) << 0x1e) < 0) &&
     (-1 < (int)((uint)*(byte *)(DAT_0800b3f8 + 6) << 0x1a))) {
    *(byte *)(DAT_0800b3f8 + 6) = (*(byte *)(DAT_0800b3f8 + 6) & 0xdf) + 0x20;
    *DAT_0800b3f0 = (*DAT_0800b3f0 & 0x7f) + 0x80;
  }
  else if (-1 < (int)((uint)*(byte *)(DAT_0800b3e0 + 5) << 0x1e)) {
    *DAT_0800b3f0 = *DAT_0800b3f0 & 0x7f;
  }
  if ((((int)((uint)*(byte *)(DAT_0800b3e0 + 5) << 0x1b) < 0) &&
      ((*(byte *)(DAT_0800b3f8 + 6) & 1) == 0)) && (*DAT_0800b3fc == '\x01')) {
    *(byte *)(DAT_0800b3f8 + 6) = (*(byte *)(DAT_0800b3f8 + 6) & 0xfe) + 1;
    DAT_0800b3f0[1] = (DAT_0800b3f0[1] & 0xfe) + 1;
  }
  else if (-1 < (int)((uint)*(byte *)(DAT_0800b3e0 + 5) << 0x1b)) {
    DAT_0800b3f0[1] = DAT_0800b3f0[1] & 0xfe;
  }
  if (((int)((uint)*(byte *)(DAT_0800b3e0 + 5) << 0x1a) < 0) &&
     (-1 < (int)((uint)*(byte *)(DAT_0800b3f8 + 6) << 0x1c))) {
    *(byte *)(DAT_0800b3f8 + 6) = (*(byte *)(DAT_0800b3f8 + 6) & 0xf7) + 8;
    DAT_0800b3f0[1] = (DAT_0800b3f0[1] & 0xfd) + 2;
  }
  else if (-1 < (int)((uint)*(byte *)(DAT_0800b3e0 + 5) << 0x1a)) {
    DAT_0800b3f0[1] = DAT_0800b3f0[1] & 0xfd;
  }
  if (*(char *)(DAT_0800b3e0 + 5) < '\0') {
    DAT_0800b3f0[1] = (DAT_0800b3f0[1] & 0xfb) + 4;
  }
  else {
    DAT_0800b3f0[1] = DAT_0800b3f0[1] & 0xfb;
  }
  return;
}


/* 0x0800B400 | fichier +0x09400 | 50 octets | FUN_0800b400 */

bool FUN_0800b400(void)

{
  return ((int)((uint)*(byte *)(DAT_0800b434 + 3) << 0x1c |
               (uint)*(byte *)(DAT_0800b434 + 3) << 0x1b) < 0 ||
         (*(byte *)(DAT_0800b434 + 5) & 1) != 0) ||
         (int)((uint)*(byte *)(DAT_0800b434 + 5) << 0x1b) < 0;
}


/* 0x0800B438 | fichier +0x09438 | 66 octets | FUN_0800b438 */

bool FUN_0800b438(void)

{
  return ((((int)((uint)*(byte *)(DAT_0800b47c + 3) << 0x1d |
                 (uint)*(byte *)(DAT_0800b47c + 3) << 0x1a) < 0 ||
           *(char *)(DAT_0800b47c + 7) < '\0') || *(char *)(DAT_0800b47c + 3) < '\0') ||
         (int)((uint)*(byte *)(DAT_0800b47c + 5) << 0x1e) < 0) ||
         (int)((uint)*(byte *)(DAT_0800b47c + 5) << 0x1a) < 0;
}


/* 0x0800B480 | fichier +0x09480 | 2 octets | FUN_0800b480 */

void FUN_0800b480(void)

{
  return;
}


/* 0x0800B482 | fichier +0x09482 | 12 octets | FUN_0800b482 */

void FUN_0800b482(void)

{
  FUN_0800b134();
  FUN_0800b480();
  return;
}


/* 0x0800B490 | fichier +0x09490 | 204 octets | FUN_0800b490 */

void FUN_0800b490(void)

{
  uint *puVar1;
  
  if (((*DAT_0800b55c != '\0') && (*DAT_0800b55c = '\0', *(int *)(DAT_0800b560 + 0x11) != 0)) &&
     (*(uint *)(DAT_0800b564 + 0xd) < 10000)) {
    *(int *)(DAT_0800b564 + 0xd) = *(int *)(DAT_0800b560 + 0x11) * 10000;
    *DAT_0800b568 = *DAT_0800b568 | 0x4000;
  }
  puVar1 = DAT_0800b574;
  if (*DAT_0800b56c == '\x01') {
    *DAT_0800b574 = *(int *)(DAT_0800b570 + 4) + *DAT_0800b574;
    if (0xe10 < *puVar1) {
      *(uint *)(DAT_0800b564 + 0xd) = *puVar1 / 0xe10 + *(int *)(DAT_0800b564 + 0xd);
      *DAT_0800b578 = *DAT_0800b574 / 0xe10 + *DAT_0800b578;
      *DAT_0800b574 = *DAT_0800b574 % 0xe10;
      if (1000 < *DAT_0800b578) {
        *DAT_0800b578 = *DAT_0800b578 % 1000;
        *DAT_0800b568 = *DAT_0800b568 | 0x4000;
      }
    }
  }
  return;
}


/* 0x0800B57C | fichier +0x0957C | 210 octets | FUN_0800b57c */

void FUN_0800b57c(void)

{
  uint *puVar1;
  
  if (((*DAT_0800b650 != '\0') && (*DAT_0800b650 = '\0', *(int *)(DAT_0800b654 + 0x11) != 0)) &&
     (*(uint *)(DAT_0800b658 + 9) < 0x3ba)) {
    *(int *)(DAT_0800b658 + 9) = *(int *)(DAT_0800b654 + 0x11) * 0x3ba;
    *DAT_0800b65c = *DAT_0800b65c | 0x2000;
  }
  puVar1 = DAT_0800b66c;
  if (*DAT_0800b660 == '\x01') {
    *DAT_0800b66c = (uint)(*(int *)(DAT_0800b668 + 4) * *DAT_0800b664) / 1000 + *DAT_0800b66c;
    if (DAT_0800b670 < *puVar1) {
      *(uint *)(DAT_0800b658 + 9) = *DAT_0800b66c / DAT_0800b670 + *(int *)(DAT_0800b658 + 9);
      *DAT_0800b674 = *DAT_0800b66c / DAT_0800b670 + *DAT_0800b674;
      *DAT_0800b66c = *DAT_0800b66c - DAT_0800b670 * (*DAT_0800b66c / DAT_0800b670);
      if (0x28 < *DAT_0800b674) {
        *DAT_0800b674 = *DAT_0800b674 % 0x28;
        *DAT_0800b65c = *DAT_0800b65c | 0x2000;
      }
    }
  }
  return;
}


/* 0x0800B678 | fichier +0x09678 | 86 octets | FUN_0800b678 */

void FUN_0800b678(void)

{
  byte *pbVar1;
  
  pbVar1 = DAT_0800b6d4;
  if ((*DAT_0800b6d0 & 2) == 0) {
    *DAT_0800b6d4 = 0;
  }
  else {
    *DAT_0800b6d4 = *DAT_0800b6d4 + 1;
    if (2 < *pbVar1) {
      *pbVar1 = 0;
      *DAT_0800b6d0 = *DAT_0800b6d0 & 0xfd;
      *DAT_0800b6d8 = (*DAT_0800b6d8 & 0xf) + 0xa0;
    }
  }
  if (*DAT_0800b6d8 >> 4 == 10) {
    FUN_080193cc();
  }
  return;
}


/* 0x0800B6DC | fichier +0x096DC | 52 octets | IRQ_34 */

void IRQ_34(void)

{
  undefined1 auStack_28 [36];
  
  if (DAT_0800b710[0x45] == 0) {
    FUN_080031a4(auStack_28,DAT_0800b710 + 4,0x24);
    FUN_0800ce98(*DAT_0800b710,DAT_0800b710[1],DAT_0800b710[2],DAT_0800b710[3]);
  }
  else {
    (*(code *)DAT_0800b710[0x45])();
  }
  return;
}


/* 0x0800B714 | fichier +0x09714 | 52 octets | IRQ_33 */

void IRQ_33(void)

{
  undefined1 auStack_28 [36];
  
  if (DAT_0800b748[0x44] == 0) {
    FUN_080031a4(auStack_28,DAT_0800b748 + 4,0x24);
    FUN_0800ce98(*DAT_0800b748,DAT_0800b748[1],DAT_0800b748[2],DAT_0800b748[3]);
  }
  else {
    (*(code *)DAT_0800b748[0x44])();
  }
  return;
}


/* 0x0800B74C | fichier +0x0974C | 58 octets | FUN_0800b74c */

void FUN_0800b74c(int param_1,byte param_2)

{
  byte *pbVar1;
  
  pbVar1 = DAT_0800b78c;
  if (param_1 == DAT_0800b788) {
    *DAT_0800b78c = *DAT_0800b78c & 0xfe;
    *pbVar1 = *pbVar1 | param_2;
  }
  else if (param_1 == DAT_0800b790) {
    *DAT_0800b78c = *DAT_0800b78c & 0xfd;
    *pbVar1 = *pbVar1 | param_2 << 1;
  }
  return;
}


/* 0x0800B794 | fichier +0x09794 | 42 octets | FUN_0800b794 */

bool FUN_0800b794(int param_1,uint param_2)

{
  return (CONCAT22(*(undefined2 *)(param_1 + 0x18),*(undefined2 *)(param_1 + 0x14)) & 0xffffff &
         param_2) == param_2;
}


/* 0x0800B7BE | fichier +0x097BE | 12 octets | FUN_0800b7be */

void FUN_0800b7be(int param_1,ushort param_2)

{
  *(ushort *)(param_1 + 0x14) = ~param_2;
  return;
}


/* 0x0800B7CA | fichier +0x097CA | 24 octets | FUN_0800b7ca */

void FUN_0800b7ca(ushort *param_1,int param_2)

{
  if (param_2 == 0) {
    *param_1 = *param_1 & 0xfbff;
  }
  else {
    *param_1 = *param_1 | 0x400;
  }
  return;
}


/* 0x0800B7E2 | fichier +0x097E2 | 18 octets | FUN_0800b7e2 */

void FUN_0800b7e2(int param_1,ushort param_2,int param_3)

{
  if (param_3 == 0) {
    *(ushort *)(param_1 + 4) = *(ushort *)(param_1 + 4) & ~param_2;
  }
  else {
    *(ushort *)(param_1 + 4) = *(ushort *)(param_1 + 4) | param_2;
  }
  return;
}


/* 0x0800B7F4 | fichier +0x097F4 | 50 octets | FUN_0800b7f4 */

void FUN_0800b7f4(int param_1)

{
  if (param_1 == DAT_0800b828) {
    FUN_0800e684(0x200000);
    FUN_0800e684(0x200000,0);
  }
  else {
    FUN_0800e684(0x400000);
    FUN_0800e684(0x400000,0);
  }
  return;
}


/* 0x0800B82C | fichier +0x0982C | 24 octets | FUN_0800b82c */

void FUN_0800b82c(ushort *param_1,int param_2)

{
  if (param_2 == 0) {
    *param_1 = *param_1 & 0xfffe;
  }
  else {
    *param_1 = *param_1 | 1;
  }
  return;
}


/* 0x0800B844 | fichier +0x09844 | 24 octets | FUN_0800b844 */

void FUN_0800b844(ushort *param_1,int param_2)

{
  if (param_2 == 0) {
    *param_1 = *param_1 & 0xfeff;
  }
  else {
    *param_1 = *param_1 | 0x100;
  }
  return;
}


/* 0x0800B85C | fichier +0x0985C | 24 octets | FUN_0800b85c */

void FUN_0800b85c(ushort *param_1,int param_2)

{
  if (param_2 == 0) {
    *param_1 = *param_1 & 0xfdff;
  }
  else {
    *param_1 = *param_1 | 0x200;
  }
  return;
}


/* 0x0800B874 | fichier +0x09874 | 58 octets | FUN_0800b874 */

bool FUN_0800b874(int param_1,uint param_2)

{
  uint uVar1;
  uint *local_c;
  
  uVar1 = param_2 & 0xffffff;
  if (param_2 >> 0x1c == 0) {
    uVar1 = uVar1 >> 0x10;
    local_c = (uint *)(param_1 + 0x18);
  }
  else {
    local_c = (uint *)(param_1 + 0x14);
  }
  return (*local_c & uVar1) != 0;
}


/* 0x0800B8AE | fichier +0x098AE | 26 octets | FUN_0800b8ae */

uint FUN_0800b8ae(int param_1)

{
  return CONCAT22(*(undefined2 *)(param_1 + 0x18),*(undefined2 *)(param_1 + 0x14)) & 0xffffff;
}


/* 0x0800B8C8 | fichier +0x098C8 | 222 octets | FUN_0800b8c8 */

void FUN_0800b8c8(ushort *param_1,uint *param_2)

{
  ushort uVar1;
  uint uVar2;
  ushort uVar3;
  uint uVar4;
  undefined1 auStack_34 [8];
  uint local_2c;
  
  uVar3 = param_1[2];
  FUN_0800e708(auStack_34);
  uVar2 = local_2c / DAT_0800b9ac;
  uVar1 = (ushort)uVar2;
  param_1[2] = uVar3 & 0xffc0 | uVar1;
  *param_1 = *param_1 & 0xfffe;
  if (DAT_0800b9b0 < *param_2) {
    if (*(short *)((int)param_2 + 6) == -0x4001) {
      uVar4 = local_2c / (*param_2 * 3) & 0xffff;
    }
    else {
      uVar4 = local_2c / (*param_2 * 0x19) & 0xffff | 0x4000;
    }
    uVar3 = (ushort)uVar4;
    if ((uVar4 & 0xfff) == 0) {
      uVar3 = uVar3 | 1;
    }
    uVar3 = uVar3 | 0x8000;
    param_1[0x10] = (short)(((uVar2 & 0xffff) * 300) / 1000) + 1;
  }
  else {
    local_2c = local_2c / (*param_2 << 1);
    uVar3 = (ushort)local_2c;
    if ((local_2c & 0xffff) < 4) {
      uVar3 = 4;
    }
    param_1[0x10] = uVar1 + 1;
  }
  param_1[0xe] = uVar3;
  *param_1 = *param_1 | 1;
  *param_1 = *param_1 & 0xfbf5 | (ushort)param_2[1] | *(ushort *)((int)param_2 + 10);
  param_1[4] = (ushort)param_2[3] | (ushort)param_2[2];
  return;
}


/* 0x0800B9B4 | fichier +0x099B4 | 8 octets | FUN_0800b9b4 */

undefined1 FUN_0800b9b4(int param_1)

{
  return (char)*(undefined2 *)(param_1 + 0x10);
}


/* 0x0800B9BC | fichier +0x099BC | 18 octets | FUN_0800b9bc */

void FUN_0800b9bc(int param_1,ushort param_2,int param_3)

{
  if (param_3 == 0) {
    param_2 = param_2 & 0xfffe;
  }
  else {
    param_2 = param_2 | 1;
  }
  *(ushort *)(param_1 + 0x10) = param_2;
  return;
}


/* 0x0800B9CE | fichier +0x099CE | 4 octets | FUN_0800b9ce */

void FUN_0800b9ce(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x10) = param_2;
  return;
}


/* 0x0800B9D4 | fichier +0x099D4 | 6 octets | FUN_0800b9d4 */

void FUN_0800b9d4(undefined4 param_1)

{
  *(undefined4 *)(DAT_0800b9dc + 8) = param_1;
  return;
}


/* 0x0800B9E0 | fichier +0x099E0 | 10 octets | FUN_0800b9e0 */

void FUN_0800b9e0(void)

{
  *DAT_0800b9ec = 0xcccc;
  return;
}


/* 0x0800B9F0 | fichier +0x099F0 | 10 octets | FUN_0800b9f0 */

void FUN_0800b9f0(void)

{
  *DAT_0800b9fc = 0xaaaa;
  return;
}


/* 0x0800BA00 | fichier +0x09A00 | 6 octets | FUN_0800ba00 */

void FUN_0800ba00(undefined4 param_1)

{
  *(undefined4 *)(DAT_0800ba08 + 4) = param_1;
  return;
}


/* 0x0800BA0C | fichier +0x09A0C | 6 octets | FUN_0800ba0c */

void FUN_0800ba0c(undefined4 param_1)

{
  *DAT_0800ba14 = param_1;
  return;
}


/* 0x0800BA18 | fichier +0x09A18 | 8 octets | FUN_0800ba18 */

void FUN_0800ba18(void)

{
  FUN_0800b9f0();
  return;
}


/* 0x0800BA20 | fichier +0x09A20 | 34 octets | FUN_0800ba20 */

void FUN_0800ba20(undefined2 param_1)

{
  FUN_0800ba0c(0x5555);
  FUN_0800ba00(6);
  FUN_0800b9d4(param_1);
  FUN_0800b9f0();
  FUN_0800b9e0();
  return;
}


/* 0x0800BA44 | fichier +0x09A44 | 80 octets | FUN_0800ba44 */

void FUN_0800ba44(void)

{
  FUN_08006be8();
  FUN_08006bc0(0,DAT_0800ba94);
  FUN_08006bc0(1,DAT_0800ba98,0);
  FUN_08006bc0(3,DAT_0800ba9c,0);
  FUN_08006bc0(4,DAT_0800baa0,0);
  FUN_08006c84(0,4);
  FUN_08006c84(1,4);
  FUN_08006c84(3,4);
  FUN_08006c84(4);
  return;
}


/* 0x0800BAA4 | fichier +0x09AA4 | 86 octets | FUN_0800baa4 */

void FUN_0800baa4(void)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  
  puVar1 = DAT_0800bafc;
  *DAT_0800bafc = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  *(undefined2 *)(puVar1 + 4) = 0;
  *(undefined1 *)((int)puVar1 + 0x12) = 0;
  *(undefined2 *)((int)puVar1 + 0x13) = 0;
  puVar2 = DAT_0800bb00;
  *DAT_0800bb00 = 0;
  *(undefined2 *)(puVar2 + 1) = 0;
  *(undefined2 *)(puVar2 + 3) = 0;
  *(undefined2 *)(puVar2 + 5) = 0;
  puVar2[7] = 0;
  *(undefined4 *)(puVar2 + 8) = 0;
  *(undefined4 *)(puVar2 + 0xc) = 0;
  puVar2[0x10] = 0;
  *(undefined4 *)(puVar2 + 0x11) = 0;
  *(undefined2 *)(puVar2 + 0x15) = 0;
  puVar2[0x17] = 0;
  *(undefined2 *)(puVar2 + 0x18) = 0;
  puVar2[0x1a] = 0;
  *(undefined4 *)(puVar2 + 0x1b) = 0;
  puVar2[0x1f] = 0;
  *(undefined4 *)(puVar2 + 0x20) = 0;
  puVar2[0x24] = 0;
  *(undefined2 *)(puVar2 + 0x25) = 0;
  FUN_080031d6(DAT_0800bb04,0x4a);
  return;
}


/* 0x0800BB08 | fichier +0x09B08 | 54 octets | FUN_0800bb08 */

void FUN_0800bb08(void)

{
  byte bVar1;
  int iVar2;
  
  bVar1 = 0;
  do {
    iVar2 = FUN_08004a5c();
    if (iVar2 != 0) {
      *DAT_0800bb40 = *DAT_0800bb40 & 0xf7;
      return;
    }
    *DAT_0800bb40 = (*DAT_0800bb40 & 0xf7) + 8;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 2);
  return;
}


/* 0x0800BB44 | fichier +0x09B44 | 24 octets | FUN_0800bb44 */

void FUN_0800bb44(void)

{
  FUN_0800bddc();
  FUN_0800bc18();
  FUN_0800bc64();
  FUN_0800bb5c();
  FUN_0800bdb4();
  return;
}


/* 0x0800BB5C | fichier +0x09B5C | 184 octets | FUN_0800bb5c */

void FUN_0800bb5c(void)

{
  undefined2 *puVar1;
  
  puVar1 = DAT_0800bc14;
  *DAT_0800bc14 = 0x5dc;
  *(undefined1 *)(puVar1 + 1) = 2;
  *(undefined2 *)((int)puVar1 + 3) = 0x898;
  *(undefined1 *)((int)puVar1 + 5) = 5;
  puVar1[3] = 0x1194;
  *(undefined1 *)(puVar1 + 4) = 5;
  *(undefined2 *)((int)puVar1 + 9) = 500;
  *(undefined1 *)((int)puVar1 + 0xb) = 5;
  puVar1[6] = 10000;
  *(undefined1 *)(puVar1 + 7) = 5;
  *(undefined2 *)((int)puVar1 + 0xf) = 0x8300;
  *(undefined1 *)((int)puVar1 + 0x11) = 5;
  *(undefined1 *)(puVar1 + 9) = 0x41;
  *(undefined1 *)((int)puVar1 + 0x13) = 5;
  *(undefined1 *)(puVar1 + 10) = 0x55;
  *(undefined1 *)((int)puVar1 + 0x15) = 5;
  puVar1[0xb] = 0xdac;
  puVar1[0xc] = 10;
  puVar1[0xd] = 500;
  *(undefined1 *)(puVar1 + 0xe) = 5;
  *(undefined2 *)((int)puVar1 + 0x1d) = 100;
  *(undefined2 *)((int)puVar1 + 0x1f) = 0xe74;
  *(undefined2 *)((int)puVar1 + 0x21) = 0x32;
  *(undefined2 *)((int)puVar1 + 0x23) = 200;
  *(undefined1 *)((int)puVar1 + 0x25) = 5;
  puVar1[0x13] = 0x14;
  *(undefined1 *)(puVar1 + 0x14) = 5;
  *(undefined2 *)((int)puVar1 + 0x29) = 0xffec;
  *(undefined1 *)((int)puVar1 + 0x2b) = 5;
  puVar1[0x16] = 100;
  *(undefined1 *)(puVar1 + 0x17) = 5;
  *(undefined1 *)((int)puVar1 + 0x2f) = 5;
  *(undefined1 *)(puVar1 + 0x18) = 5;
  *(undefined1 *)((int)puVar1 + 0x31) = 5;
  return;
}


/* 0x0800BC18 | fichier +0x09C18 | 72 octets | FUN_0800bc18 */

void FUN_0800bc18(void)

{
  undefined2 *puVar1;
  
  puVar1 = DAT_0800bc60;
  *DAT_0800bc60 = 0;
  puVar1[1] = 6000;
  *(undefined1 *)(puVar1 + 2) = 10;
  *(undefined1 *)((int)puVar1 + 5) = 0x55;
  *(undefined1 *)(puVar1 + 3) = 10;
  *(undefined1 *)((int)puVar1 + 7) = 0;
  *(undefined1 *)(puVar1 + 4) = 0;
  *(undefined1 *)((int)puVar1 + 9) = 0;
  *(undefined1 *)(puVar1 + 5) = 5;
  *(undefined2 *)((int)puVar1 + 0xb) = 0x14;
  *(undefined1 *)((int)puVar1 + 0xd) = 5;
  puVar1[7] = 500;
  *(undefined1 *)(puVar1 + 8) = 10;
  *(undefined2 *)((int)puVar1 + 0x11) = 30000;
  *(undefined2 *)((int)puVar1 + 0x13) = 100;
  return;
}


/* 0x0800BC64 | fichier +0x09C64 | 330 octets | FUN_0800bc64 */

void FUN_0800bc64(void)

{
  undefined1 *puVar1;
  
  puVar1 = DAT_0800bdb0;
  *DAT_0800bdb0 = 0x36;
  *(undefined2 *)(puVar1 + 1) = 0x12f;
  puVar1[3] = 0xb;
  puVar1[4] = 0x54;
  *(undefined2 *)(puVar1 + 5) = 0x25e;
  puVar1[7] = 3;
  puVar1[8] = 0;
  puVar1[9] = 10;
  puVar1[10] = 0xf;
  puVar1[0xb] = 4;
  puVar1[0xc] = 4;
  *(undefined2 *)(puVar1 + 0xd) = 0xff38;
  *(undefined2 *)(puVar1 + 0xf) = 2000;
  puVar1[0x11] = 8;
  puVar1[0x12] = 1;
  puVar1[0x13] = 0x1e;
  puVar1[0x14] = 0xf;
  puVar1[0x15] = 5;
  puVar1[0x16] = 0x1e;
  puVar1[0x17] = 6;
  *(undefined2 *)(puVar1 + 0x18) = 0xf060;
  puVar1[0x1a] = 2;
  *(undefined2 *)(puVar1 + 0x1b) = 0xff9c;
  puVar1[0x1d] = 0;
  puVar1[0x1e] = 10;
  puVar1[0x1f] = 0xf;
  *(undefined2 *)(puVar1 + 0x20) = 200;
  puVar1[0x22] = 0;
  puVar1[0x23] = 10;
  puVar1[0x24] = 0xf;
  *(undefined2 *)(puVar1 + 0x25) = 200;
  puVar1[0x27] = 0x2d;
  puVar1[0x28] = 3;
  puVar1[0x29] = 0x28;
  puVar1[0x2a] = 0x41;
  puVar1[0x2b] = 5;
  puVar1[0x2c] = 0x3c;
  puVar1[0x2d] = 0x50;
  puVar1[0x2e] = 2;
  puVar1[0x2f] = 0x41;
  puVar1[0x30] = 0x55;
  puVar1[0x31] = 2;
  puVar1[0x32] = 0x50;
  puVar1[0x33] = 2;
  puVar1[0x34] = 3;
  puVar1[0x35] = 5;
  puVar1[0x36] = 0xee;
  puVar1[0x37] = 5;
  puVar1[0x38] = 0xf0;
  puVar1[0x39] = 0xec;
  puVar1[0x3a] = 2;
  puVar1[0x3b] = 0xf1;
  puVar1[0x3c] = 2;
  *(undefined2 *)(puVar1 + 0x3d) = 700;
  puVar1[0x3f] = 0;
  puVar1[0x40] = 0;
  *(undefined2 *)(puVar1 + 0x41) = 0;
  *(undefined2 *)(puVar1 + 0x43) = 0xfa;
  *(undefined2 *)(puVar1 + 0x45) = 0x708;
  *(undefined2 *)(puVar1 + 0x47) = 1;
  return;
}


/* 0x0800BDB4 | fichier +0x09DB4 | 36 octets | FUN_0800bdb4 */

void FUN_0800bdb4(void)

{
  undefined1 *puVar1;
  
  puVar1 = DAT_0800bdd8;
  *DAT_0800bdd8 = 0;
  *(undefined2 *)(puVar1 + 1) = 0x414;
  *(undefined2 *)(puVar1 + 3) = 0x3672;
  *(undefined2 *)(puVar1 + 5) = 0xffff;
  *(undefined2 *)(puVar1 + 7) = 0xffff;
  return;
}


/* 0x0800BDDC | fichier +0x09DDC | 386 octets | FUN_0800bddc */

void FUN_0800bddc(void)

{
  undefined2 *puVar1;
  
  puVar1 = DAT_0800bf60;
  *DAT_0800bf60 = 56000;
  *(undefined1 *)(puVar1 + 1) = 0x1e;
  *(undefined2 *)((int)puVar1 + 3) = 0x28a4;
  *(undefined1 *)((int)puVar1 + 5) = 0xd;
  *(undefined1 *)(puVar1 + 3) = 1;
  *(undefined1 *)((int)puVar1 + 7) = 0x24;
  *(undefined1 *)(puVar1 + 4) = 0x11;
  *(undefined1 *)((int)puVar1 + 9) = 0;
  *(undefined1 *)(puVar1 + 5) = 0;
  *(undefined1 *)((int)puVar1 + 0xb) = 0;
  *(undefined1 *)(puVar1 + 6) = 0;
  *(undefined1 *)((int)puVar1 + 0xd) = 0;
  *(undefined1 *)(puVar1 + 7) = 0xaa;
  *(undefined1 *)((int)puVar1 + 0xf) = 7;
  *(undefined1 *)(puVar1 + 8) = 0;
  *(undefined1 *)((int)puVar1 + 0x11) = 0;
  *(undefined1 *)(puVar1 + 9) = 0;
  *(undefined1 *)((int)puVar1 + 0x13) = 0;
  *(undefined1 *)(puVar1 + 10) = 0;
  *(undefined1 *)((int)puVar1 + 0x15) = 6;
  puVar1[0xb] = 0x8fff;
  *(undefined1 *)(puVar1 + 0xc) = 0x50;
  *(undefined2 *)((int)puVar1 + 0x19) = 0;
  *(undefined1 *)((int)puVar1 + 0x1b) = 0xcc;
  *(undefined1 *)(puVar1 + 0xe) = 0x33;
  *(undefined1 *)((int)puVar1 + 0x1d) = 2;
  *(undefined1 *)(puVar1 + 0xf) = 0x98;
  *(undefined1 *)((int)puVar1 + 0x1f) = 0x11;
  *(undefined1 *)(puVar1 + 0x10) = 2;
  *(undefined1 *)((int)puVar1 + 0x21) = 0xe4;
  *(undefined1 *)(puVar1 + 0x11) = 0x22;
  *(undefined1 *)((int)puVar1 + 0x23) = 2;
  puVar1[0x12] = 100;
  puVar1[0x13] = 1;
  *(undefined1 *)(puVar1 + 0x14) = 0;
  *(undefined1 *)((int)puVar1 + 0x29) = 0;
  *(undefined1 *)(puVar1 + 0x15) = 0;
  *(undefined1 *)((int)puVar1 + 0x2b) = 0;
  *(undefined1 *)(puVar1 + 0x16) = 0;
  *(undefined1 *)((int)puVar1 + 0x2d) = 0;
  *(undefined1 *)(puVar1 + 0x17) = 0;
  *(undefined1 *)((int)puVar1 + 0x2f) = 0;
  *(undefined1 *)(puVar1 + 0x18) = 0;
  *(undefined1 *)((int)puVar1 + 0x31) = 0xf;
  *(undefined1 *)(puVar1 + 0x19) = 0;
  *(undefined1 *)((int)puVar1 + 0x33) = 0x2e;
  *(undefined1 *)(puVar1 + 0x1a) = 1;
  *(undefined2 *)((int)puVar1 + 0x35) = 0;
  *(undefined2 *)((int)puVar1 + 0x37) = 0;
  *(undefined1 *)((int)puVar1 + 0x39) = 0;
  *(undefined1 *)(puVar1 + 0x1d) = 0;
  *(undefined2 *)((int)puVar1 + 0x3b) = 10;
  *(undefined2 *)((int)puVar1 + 0x3d) = 10;
  *(undefined1 *)((int)puVar1 + 0x3f) = 0x14;
  puVar1[0x20] = 0;
  puVar1[0x21] = 0;
  puVar1[0x22] = 0;
  puVar1[0x23] = 0;
  puVar1[0x24] = 0;
  puVar1[0x25] = 0;
  puVar1[0x26] = 0;
  puVar1[0x27] = 0;
  puVar1[0x28] = 0;
  puVar1[0x29] = 0;
  puVar1[0x2a] = 0;
  puVar1[0x2b] = 0;
  puVar1[0x2c] = 0;
  puVar1[0x2d] = 0;
  puVar1[0x2e] = 0;
  puVar1[0x2f] = 0;
  puVar1[0x30] = 0x50;
  *(undefined1 *)(puVar1 + 0x31) = 3;
  *(undefined1 *)((int)puVar1 + 99) = 0xec;
  *(undefined1 *)(puVar1 + 0x32) = 0x3c;
  *(undefined1 *)((int)puVar1 + 0x65) = 0x46;
  *(undefined1 *)(puVar1 + 0x33) = 0x14;
  *(undefined1 *)((int)puVar1 + 0x67) = 6;
  puVar1[0x34] = 0xed8;
  *(undefined1 *)(puVar1 + 0x35) = 0x32;
  *(undefined1 *)((int)puVar1 + 0x6b) = 0x14;
  puVar1[0x36] = 0xed8;
  *(undefined1 *)(puVar1 + 0x37) = 0x32;
  *(undefined1 *)((int)puVar1 + 0x6f) = 0x14;
  return;
}


/* 0x0800BF64 | fichier +0x09F64 | 12 octets | FUN_0800bf64 */

void FUN_0800bf64(void)

{
  FUN_0800bb44();
  FUN_0800bf70();
  return;
}


/* 0x0800BF70 | fichier +0x09F70 | 28 octets | FUN_0800bf70 */

void FUN_0800bf70(void)

{
  FUN_0800c39c();
  FUN_0800c0a0();
  FUN_0800c14c();
  FUN_0800bf8c();
  FUN_0800c368();
  FUN_0800c64c();
  return;
}


/* 0x0800BF8C | fichier +0x09F8C | 258 octets | FUN_0800bf8c */

void FUN_0800bf8c(void)

{
  int iVar1;
  undefined2 *puVar2;
  
  iVar1 = DAT_0800c094;
  *(undefined2 *)(DAT_0800c094 + 0x17) = *DAT_0800c090;
  *(undefined1 *)(iVar1 + 0x19) = *(undefined1 *)(DAT_0800c090 + 1);
  *(undefined2 *)(iVar1 + 0x1a) = *(undefined2 *)((int)DAT_0800c090 + 3);
  *(undefined1 *)(iVar1 + 0x1c) = *(undefined1 *)((int)DAT_0800c090 + 5);
  *(undefined2 *)(iVar1 + 0x1d) = DAT_0800c090[3];
  *(undefined1 *)(iVar1 + 0x1f) = *(undefined1 *)(DAT_0800c090 + 4);
  puVar2 = DAT_0800c098;
  *DAT_0800c098 = *(undefined2 *)((int)DAT_0800c090 + 9);
  *(undefined1 *)(puVar2 + 1) = *(undefined1 *)((int)DAT_0800c090 + 0xb);
  *(undefined2 *)((int)puVar2 + 3) = DAT_0800c090[6];
  *(undefined1 *)((int)puVar2 + 5) = *(undefined1 *)(DAT_0800c090 + 7);
  puVar2[3] = *(undefined2 *)((int)DAT_0800c090 + 0xf);
  *(undefined1 *)(puVar2 + 4) = *(undefined1 *)((int)DAT_0800c090 + 0x11);
  *(undefined1 *)((int)puVar2 + 9) = *(undefined1 *)(DAT_0800c090 + 9);
  *(undefined1 *)(puVar2 + 5) = *(undefined1 *)((int)DAT_0800c090 + 0x13);
  *(undefined1 *)((int)puVar2 + 0xb) = *(undefined1 *)(DAT_0800c090 + 10);
  *(undefined1 *)(puVar2 + 6) = *(undefined1 *)((int)DAT_0800c090 + 0x15);
  *(undefined2 *)((int)puVar2 + 0xd) = DAT_0800c090[0xb];
  *(undefined2 *)((int)puVar2 + 0xf) = DAT_0800c090[0xc];
  *(undefined2 *)((int)puVar2 + 0x11) = DAT_0800c090[0xd];
  *(undefined1 *)((int)puVar2 + 0x13) = *(undefined1 *)(DAT_0800c090 + 0xe);
  puVar2[10] = *(undefined2 *)((int)DAT_0800c090 + 0x1d);
  puVar2[0xb] = *(undefined2 *)((int)DAT_0800c090 + 0x1f);
  puVar2[0xc] = *(undefined2 *)((int)DAT_0800c090 + 0x21);
  puVar2[0xd] = *(undefined2 *)((int)DAT_0800c090 + 0x23);
  *(undefined1 *)(puVar2 + 0xe) = *(undefined1 *)((int)DAT_0800c090 + 0x25);
  *(undefined2 *)((int)puVar2 + 0x1d) = DAT_0800c090[0x13];
  *(undefined1 *)((int)puVar2 + 0x1f) = *(undefined1 *)(DAT_0800c090 + 0x14);
  puVar2 = DAT_0800c09c;
  *DAT_0800c09c = *(undefined2 *)((int)DAT_0800c090 + 0x29);
  *(undefined1 *)(puVar2 + 1) = *(undefined1 *)((int)DAT_0800c090 + 0x2b);
  *(undefined2 *)((int)puVar2 + 3) = DAT_0800c090[0x16];
  *(undefined1 *)((int)puVar2 + 5) = *(undefined1 *)(DAT_0800c090 + 0x17);
  *(undefined1 *)(puVar2 + 3) = *(undefined1 *)((int)DAT_0800c090 + 0x2f);
  *(undefined1 *)((int)puVar2 + 7) = *(undefined1 *)(DAT_0800c090 + 0x18);
  *(undefined1 *)(puVar2 + 4) = *(undefined1 *)((int)DAT_0800c090 + 0x31);
  return;
}
