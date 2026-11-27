/* DEPRD5C, extrait classé par adresse Thumb.
 * Adresses de 0x08016000 à 0x08017FFF.
 * Les déclarations, types et avertissements du décompilateur restent visibles.
 * Voir README.md pour la cartographie et les liens vers le pseudo-C annoté.
 */

/* 0x08016368 | fichier +0x14368 | 66 octets | FUN_08016368 */

/* Transmet un enregistrement à la routine de stockage SPI.
 */


/* 0x080163B0 | fichier +0x143B0 | 112 octets | FUN_080163b0 */

void FUN_080163b0(void)

{
  ushort *puVar1;
  int iVar2;
  bool bVar3;
  int local_8;
  
  iVar2 = FUN_08015b60();
  if (iVar2 == 0) {
    local_8 = 1000;
    do {
      bVar3 = local_8 != 0;
      local_8 = local_8 + -1;
    } while (bVar3);
    FUN_08015b60();
  }
  puVar1 = DAT_08016420;
  if ((((0x200 < *DAT_08016420) || (*(uint *)(DAT_08016420 + 1) < 0x41000)) ||
      (0x45000 < *(uint *)(DAT_08016420 + 1))) ||
     ((*(uint *)(DAT_08016420 + 3) < 0x41000 || (0x45000 < *(uint *)(DAT_08016420 + 3))))) {
    *DAT_08016420 = 0;
    puVar1[1] = 0x1000;
    puVar1[2] = 4;
    puVar1[3] = 0x1000;
    puVar1[4] = 4;
    FUN_080167ac();
  }
  return;
}


/* 0x08016424 | fichier +0x14424 | 880 octets | FUN_08016424 */

void FUN_08016424(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  if ((((*(byte *)(DAT_08016798 + 0xc) & 1) == 0) &&
      (-1 < (int)((uint)*(byte *)(DAT_08016798 + 0xc) << 0x1c))) &&
     (-1 < (int)((uint)*(byte *)(DAT_08016794 + 2) << 0x1b))) {
    iVar5 = 0;
  }
  else {
    iVar5 = 1;
  }
  if ((((((*(byte *)(DAT_0801679c + 6) & 1) == 0) &&
        (-1 < (int)((uint)*(byte *)(DAT_0801679c + 6) << 0x1e))) &&
       ((-1 < (int)((uint)*(byte *)(DAT_0801679c + 6) << 0x1c) &&
        ((-1 < (int)((uint)*(byte *)(DAT_0801679c + 6) << 0x1a) &&
         (-1 < (int)((uint)*(byte *)(DAT_0801679c + 9) << 0x1e))))))) &&
      (-1 < (int)((uint)*(byte *)(DAT_0801679c + 9) << 0x1d))) &&
     ((-1 < (int)((uint)*(byte *)(DAT_0801679c + 9) << 0x1c) &&
      (-1 < (int)((uint)*(byte *)(DAT_0801679c + 6) << 0x19))))) {
    iVar6 = 0;
  }
  else {
    iVar6 = 1;
  }
  if (((*(byte *)(DAT_080167a0 + 8) & 1) == 0) &&
     (-1 < (int)((uint)*(byte *)(DAT_080167a0 + 8) << 0x1e))) {
    iVar7 = 0;
  }
  else {
    iVar7 = 1;
  }
  if (((int)((uint)*(byte *)(DAT_080167a0 + 8) << 0x1c) < 0) ||
     ((int)((uint)*(byte *)(DAT_080167a0 + 8) << 0x1b) < 0)) {
    iVar8 = 1;
  }
  else {
    iVar8 = 0;
  }
  if ((uint)*DAT_080167a4 <
      (*(byte *)(DAT_08016794 + 2) & 8 | ((*(byte *)(DAT_08016794 + 2) & 7) >> 2) << 4 |
       ((*(byte *)(DAT_08016798 + 0xc) & 0x7f) >> 6) << 5 |
       ((*(byte *)(DAT_08016798 + 0xc) & 0x1f) >> 4) << 6 | iVar5 << 7 |
       ((*(byte *)(DAT_08016794 + 3) & 7) >> 2) << 10 | iVar6 << 0xb | iVar7 << 0xc |
       ((*(byte *)(DAT_080167a0 + 8) & 0x7f) >> 6) << 0xd |
       ((*(byte *)(DAT_080167a0 + 8) & 0x3f) >> 5) << 0xe | iVar8 << 0xf)) {
    *DAT_080167a8 = 1;
  }
  else {
    if ((((*(byte *)(DAT_08016798 + 0xc) & 1) == 0) &&
        (-1 < (int)((uint)*(byte *)(DAT_08016798 + 0xc) << 0x1c))) &&
       (-1 < (int)((uint)*(byte *)(DAT_08016794 + 2) << 0x1b))) {
      iVar5 = 0;
    }
    else {
      iVar5 = 1;
    }
    if (((((*(byte *)(DAT_0801679c + 6) & 1) == 0) &&
         (-1 < (int)((uint)*(byte *)(DAT_0801679c + 6) << 0x1e))) &&
        ((-1 < (int)((uint)*(byte *)(DAT_0801679c + 6) << 0x1c) &&
         ((-1 < (int)((uint)*(byte *)(DAT_0801679c + 6) << 0x1a) &&
          (-1 < (int)((uint)*(byte *)(DAT_0801679c + 9) << 0x1e))))))) &&
       ((-1 < (int)((uint)*(byte *)(DAT_0801679c + 9) << 0x1d) &&
        ((-1 < (int)((uint)*(byte *)(DAT_0801679c + 9) << 0x1c) &&
         (-1 < (int)((uint)*(byte *)(DAT_0801679c + 6) << 0x19))))))) {
      iVar6 = 0;
    }
    else {
      iVar6 = 1;
    }
    if (((*(byte *)(DAT_080167a0 + 8) & 1) == 0) &&
       (-1 < (int)((uint)*(byte *)(DAT_080167a0 + 8) << 0x1e))) {
      iVar7 = 0;
    }
    else {
      iVar7 = 1;
    }
    if (((int)((uint)*(byte *)(DAT_080167a0 + 8) << 0x1c) < 0) ||
       ((int)((uint)*(byte *)(DAT_080167a0 + 8) << 0x1b) < 0)) {
      iVar8 = 1;
    }
    else {
      iVar8 = 0;
    }
    if ((*(byte *)(DAT_08016794 + 2) & 8 | ((*(byte *)(DAT_08016794 + 2) & 7) >> 2) << 4 |
         ((*(byte *)(DAT_08016798 + 0xc) & 0x7f) >> 6) << 5 |
         ((*(byte *)(DAT_08016798 + 0xc) & 0x1f) >> 4) << 6 | iVar5 << 7 |
         ((*(byte *)(DAT_08016794 + 3) & 7) >> 2) << 10 | iVar6 << 0xb | iVar7 << 0xc |
         ((*(byte *)(DAT_080167a0 + 8) & 0x7f) >> 6) << 0xd |
         ((*(byte *)(DAT_080167a0 + 8) & 0x3f) >> 5) << 0xe | iVar8 << 0xf) < (uint)*DAT_080167a4) {
      *DAT_080167a8 = 2;
    }
  }
  if ((((*(byte *)(DAT_08016798 + 0xc) & 1) == 0) &&
      (-1 < (int)((uint)*(byte *)(DAT_08016798 + 0xc) << 0x1c))) &&
     (-1 < (int)((uint)*(byte *)(DAT_08016794 + 2) << 0x1b))) {
    sVar1 = 0;
  }
  else {
    sVar1 = 1;
  }
  if (((((*(byte *)(DAT_0801679c + 6) & 1) == 0) &&
       (-1 < (int)((uint)*(byte *)(DAT_0801679c + 6) << 0x1e))) &&
      ((-1 < (int)((uint)*(byte *)(DAT_0801679c + 6) << 0x1c) &&
       ((-1 < (int)((uint)*(byte *)(DAT_0801679c + 6) << 0x1a) &&
        (-1 < (int)((uint)*(byte *)(DAT_0801679c + 9) << 0x1e))))))) &&
     ((-1 < (int)((uint)*(byte *)(DAT_0801679c + 9) << 0x1d) &&
      ((-1 < (int)((uint)*(byte *)(DAT_0801679c + 9) << 0x1c) &&
       (-1 < (int)((uint)*(byte *)(DAT_0801679c + 6) << 0x19))))))) {
    sVar2 = 0;
  }
  else {
    sVar2 = 1;
  }
  if (((*(byte *)(DAT_080167a0 + 8) & 1) == 0) &&
     (-1 < (int)((uint)*(byte *)(DAT_080167a0 + 8) << 0x1e))) {
    sVar3 = 0;
  }
  else {
    sVar3 = 1;
  }
  if (((int)((uint)*(byte *)(DAT_080167a0 + 8) << 0x1c) < 0) ||
     ((int)((uint)*(byte *)(DAT_080167a0 + 8) << 0x1b) < 0)) {
    sVar4 = 1;
  }
  else {
    sVar4 = 0;
  }
  *DAT_080167a4 =
       *(byte *)(DAT_08016794 + 2) & 8 | (ushort)(((*(byte *)(DAT_08016794 + 2) & 7) >> 2) << 4) |
       (ushort)(((*(byte *)(DAT_08016798 + 0xc) & 0x7f) >> 6) << 5) |
       (ushort)(((*(byte *)(DAT_08016798 + 0xc) & 0x1f) >> 4) << 6) | sVar1 << 7 |
       (ushort)(((*(byte *)(DAT_08016794 + 3) & 7) >> 2) << 10) | sVar2 << 0xb | sVar3 << 0xc |
       (ushort)(((*(byte *)(DAT_080167a0 + 8) & 0x7f) >> 6) << 0xd) |
       (ushort)(((*(byte *)(DAT_080167a0 + 8) & 0x3f) >> 5) << 0xe) | sVar4 << 0xf;
  FUN_0801595c();
  FUN_08015c78(DAT_080167a8);
  return;
}


/* 0x080167AC | fichier +0x147AC | 78 octets | FUN_080167ac */

/* Prépare des données persistantes, puis commande leur stockage.
 */


/* 0x08016800 | fichier +0x14800 | 286 octets | FUN_08016800 */

/* Enveloppe des opérations de sauvegarde d'enregistrements SPI.
 */


/* 0x08016924 | fichier +0x14924 | 48 octets | FUN_08016924 */

void FUN_08016924(void)

{
  byte bVar1;
  int iVar2;
  undefined4 local_10;
  
  local_10 = 0;
  bVar1 = 0;
  while( true ) {
    if (2 < bVar1) {
      return;
    }
    iVar2 = FUN_0800eee0(8,0x91b2,&local_10,2);
    if (iVar2 != 0) break;
    bVar1 = bVar1 + 1;
  }
  *(undefined2 *)(DAT_08016954 + 0x1e) = (undefined2)local_10;
  return;
}


/* 0x08016958 | fichier +0x14958 | 76 octets | FUN_08016958 */

void FUN_08016958(int param_1)

{
  if (param_1 == 1) {
    FUN_0800eb10(0);
  }
  else if (param_1 == 2) {
    FUN_0800eb10(1);
  }
  else if (param_1 == 3) {
    FUN_0800eb10(2);
  }
  else if (param_1 == 4) {
    FUN_0800eb10(3);
  }
  else if (param_1 == 5) {
    FUN_0800eb10(4);
  }
  else if (param_1 == 6) {
    FUN_0800eb10(6);
  }
  return;
}


/* 0x080169A4 | fichier +0x149A4 | 160 octets | FUN_080169a4 */

void FUN_080169a4(void)

{
  ushort *puVar1;
  ushort *puVar2;
  
  puVar2 = DAT_08016a50;
  puVar1 = DAT_08016a4c;
  if ((int)((uint)*(byte *)(DAT_08016a44 + 9) << 0x1d) < 0) {
    if ((int)*(char *)(DAT_08016a48 + 0x3f) <
        (int)*(char *)(DAT_08016a44 + 2) - (int)*(char *)(DAT_08016a44 + 1)) {
      *DAT_08016a50 = 0;
    }
    else {
      *DAT_08016a50 = *DAT_08016a50 + 1;
      if (*(ushort *)(DAT_08016a48 + 0x40) <= *puVar2) {
        *(byte *)(DAT_08016a44 + 9) = *(byte *)(DAT_08016a44 + 9) & 0xfb;
        *DAT_08016a50 = 0;
      }
    }
  }
  else if ((int)*(char *)(DAT_08016a44 + 2) - (int)*(char *)(DAT_08016a44 + 1) <
           (int)*(char *)(DAT_08016a48 + 0x3c)) {
    *DAT_08016a4c = 0;
  }
  else {
    *DAT_08016a4c = *DAT_08016a4c + 1;
    if (*(ushort *)(DAT_08016a48 + 0x3d) <= *puVar1) {
      *(byte *)(DAT_08016a44 + 9) = (*(byte *)(DAT_08016a44 + 9) & 0xfb) + 4;
      *DAT_08016a4c = 0;
    }
  }
  return;
}


/* 0x08016A54 | fichier +0x14A54 | 190 octets | FUN_08016a54 */

void FUN_08016a54(void)

{
  ushort *puVar1;
  
  puVar1 = DAT_08016b20;
  if (((*DAT_08016b14 == '\x01') || (*DAT_08016b14 == '\x02')) &&
     (-1 < (int)((uint)*(byte *)(DAT_08016b18 + 0xc) << 0x1d))) {
    if (*(ushort *)(DAT_08016b1c + 0x2a) < *(ushort *)(DAT_08016b18 + 6)) {
      *DAT_08016b20 = 0;
    }
    else {
      *DAT_08016b20 = *DAT_08016b20 + 1;
      if (*(ushort *)(DAT_08016b1c + 0x2e) <= *puVar1) {
        *(byte *)(DAT_08016b18 + 0xc) = (*(byte *)(DAT_08016b18 + 0xc) & 0xfb) + 4;
        *DAT_08016b20 = 0;
      }
    }
  }
  puVar1 = DAT_08016b28;
  if ((int)((uint)*(byte *)(DAT_08016b18 + 0xc) << 0x1d) < 0) {
    if ((*DAT_08016b14 == '\0') && (99 < *(uint *)(DAT_08016b24 + 4))) {
      *(byte *)(DAT_08016b18 + 0xc) = *(byte *)(DAT_08016b18 + 0xc) & 0xfb;
      *DAT_08016b28 = 0;
    }
    else if (*(ushort *)(DAT_08016b18 + 6) < *(ushort *)(DAT_08016b1c + 0x2c)) {
      *DAT_08016b28 = 0;
    }
    else {
      *DAT_08016b28 = *DAT_08016b28 + 1;
      if (*(ushort *)(DAT_08016b1c + 0x30) <= *puVar1) {
        *(byte *)(DAT_08016b18 + 0xc) = *(byte *)(DAT_08016b18 + 0xc) & 0xfb;
        *DAT_08016b28 = 0;
      }
    }
  }
  return;
}


/* 0x08016B2C | fichier +0x14B2C | 166 octets | FUN_08016b2c */

void FUN_08016b2c(void)

{
  ushort *puVar1;
  
  puVar1 = DAT_08016be4;
  if (((*DAT_08016bd4 == '\x01') && (99 < *(uint *)(DAT_08016bd8 + 4))) &&
     (-1 < (int)((uint)*(byte *)(DAT_08016bdc + 6) << 0x1d))) {
    if (*(char *)(DAT_08016bdc + 2) < *(char *)(DAT_08016be0 + 0x24)) {
      *DAT_08016be4 = 0;
    }
    else {
      *DAT_08016be4 = *DAT_08016be4 + 1;
      if (*(ushort *)(DAT_08016be0 + 0x25) <= *puVar1) {
        *(byte *)(DAT_08016bdc + 6) = (*(byte *)(DAT_08016bdc + 6) & 0xfb) + 4;
        *DAT_08016be4 = 0;
      }
    }
  }
  puVar1 = DAT_08016be8;
  if ((int)((uint)*(byte *)(DAT_08016bdc + 6) << 0x1d) < 0) {
    if (*(char *)(DAT_08016be0 + 0x27) < *(char *)(DAT_08016bdc + 2)) {
      *DAT_08016be8 = 0;
    }
    else {
      *DAT_08016be8 = *DAT_08016be8 + 1;
      if (*(ushort *)(DAT_08016be0 + 0x28) <= *puVar1) {
        *(byte *)(DAT_08016bdc + 6) = *(byte *)(DAT_08016bdc + 6) & 0xfb;
        *DAT_08016be8 = 0;
      }
    }
  }
  return;
}


/* 0x08016BEC | fichier +0x14BEC | 166 octets | FUN_08016bec */

void FUN_08016bec(void)

{
  ushort *puVar1;
  
  puVar1 = DAT_08016ca4;
  if (((*DAT_08016c94 == '\x01') && (99 < *(uint *)(DAT_08016c98 + 4))) &&
     (-1 < (int)((uint)*(byte *)(DAT_08016c9c + 6) << 0x1b))) {
    if (*(char *)(DAT_08016ca0 + 0x2a) < *(char *)(DAT_08016c9c + 1)) {
      *DAT_08016ca4 = 0;
    }
    else {
      *DAT_08016ca4 = *DAT_08016ca4 + 1;
      if (*(ushort *)(DAT_08016ca0 + 0x2b) <= *puVar1) {
        *(byte *)(DAT_08016c9c + 6) = (*(byte *)(DAT_08016c9c + 6) & 0xef) + 0x10;
        *DAT_08016ca4 = 0;
      }
    }
  }
  puVar1 = DAT_08016ca8;
  if ((int)((uint)*(byte *)(DAT_08016c9c + 6) << 0x1b) < 0) {
    if (*(char *)(DAT_08016c9c + 1) < *(char *)(DAT_08016ca0 + 0x2d)) {
      *DAT_08016ca8 = 0;
    }
    else {
      *DAT_08016ca8 = *DAT_08016ca8 + 1;
      if (*(ushort *)(DAT_08016ca0 + 0x2e) <= *puVar1) {
        *(byte *)(DAT_08016c9c + 6) = *(byte *)(DAT_08016c9c + 6) & 0xef;
        *DAT_08016ca8 = 0;
      }
    }
  }
  return;
}


/* 0x08016CAC | fichier +0x14CAC | 152 octets | FUN_08016cac */

void FUN_08016cac(void)

{
  ushort *puVar1;
  
  puVar1 = DAT_08016d50;
  if (*DAT_08016d44 == '\x01') {
    if (-1 < (int)((uint)*(byte *)(DAT_08016d48 + 8) << 0x1d)) {
      if (*(uint *)(DAT_08016d48 + 4) < *(uint *)(DAT_08016d4c + 0x26)) {
        *DAT_08016d50 = 0;
      }
      else {
        *DAT_08016d50 = *DAT_08016d50 + 1;
        if (*(ushort *)(DAT_08016d4c + 0x2a) <= *puVar1) {
          *(byte *)(DAT_08016d48 + 8) = (*(byte *)(DAT_08016d48 + 8) & 0xfb) + 4;
          *DAT_08016d50 = 0;
        }
      }
    }
  }
  else {
    *DAT_08016d50 = 0;
  }
  if ((((int)((uint)*(byte *)(DAT_08016d48 + 8) << 0x1d) < 0) &&
      (*DAT_08016d54 = *DAT_08016d54 + 1,
      *(uint *)(DAT_08016d48 + 4) <= (uint)*(ushort *)(DAT_08016d4c + 0x2c))) &&
     (*(ushort *)(DAT_08016d4c + 0x2e) <= *DAT_08016d54)) {
    *DAT_08016d54 = 0;
    *(byte *)(DAT_08016d48 + 8) = *(byte *)(DAT_08016d48 + 8) & 0xfb;
  }
  return;
}


/* 0x08016D58 | fichier +0x14D58 | 142 octets | FUN_08016d58 */

void FUN_08016d58(void)

{
  ushort *puVar1;
  ushort *puVar2;
  
  puVar2 = DAT_08016df4;
  puVar1 = DAT_08016df0;
  if ((*(byte *)(DAT_08016de8 + 9) & 1) == 0) {
    if (*(char *)(DAT_08016de8 + 8) < *(char *)(DAT_08016dec + 0x36)) {
      *DAT_08016df0 = 0;
    }
    else {
      *DAT_08016df0 = *DAT_08016df0 + 1;
      if (*(ushort *)(DAT_08016dec + 0x37) <= *puVar1) {
        *(byte *)(DAT_08016de8 + 9) = (*(byte *)(DAT_08016de8 + 9) & 0xfe) + 1;
        *DAT_08016df0 = 0;
      }
    }
  }
  else if (*(char *)(DAT_08016dec + 0x39) < *(char *)(DAT_08016de8 + 8)) {
    *DAT_08016df4 = 0;
  }
  else {
    *DAT_08016df4 = *DAT_08016df4 + 1;
    if (*(ushort *)(DAT_08016dec + 0x3a) <= *puVar2) {
      *(byte *)(DAT_08016de8 + 9) = *(byte *)(DAT_08016de8 + 9) & 0xfe;
      *DAT_08016df4 = 0;
    }
  }
  return;
}


/* 0x08016DF8 | fichier +0x14DF8 | 190 octets | FUN_08016df8 */

void FUN_08016df8(void)

{
  ushort *puVar1;
  
  puVar1 = DAT_08016ec4;
  if (((*DAT_08016eb8 == '\x01') || (*DAT_08016eb8 == '\x02')) &&
     (-1 < (int)((uint)*(byte *)(DAT_08016ebc + 0xc) << 0x1a))) {
    if (*(ushort *)(DAT_08016ec0 + 0x1c) < *(ushort *)(DAT_08016ebc + 4)) {
      *DAT_08016ec4 = 0;
    }
    else {
      *DAT_08016ec4 = *DAT_08016ec4 + 1;
      if (*(ushort *)(DAT_08016ec0 + 0x20) <= *puVar1) {
        *(byte *)(DAT_08016ebc + 0xc) = (*(byte *)(DAT_08016ebc + 0xc) & 0xdf) + 0x20;
        *DAT_08016ec4 = 0;
      }
    }
  }
  puVar1 = DAT_08016ecc;
  if ((int)((uint)*(byte *)(DAT_08016ebc + 0xc) << 0x1a) < 0) {
    if ((*DAT_08016eb8 == '\0') && (99 < *(uint *)(DAT_08016ec8 + 4))) {
      *(byte *)(DAT_08016ebc + 0xc) = *(byte *)(DAT_08016ebc + 0xc) & 0xdf;
      *DAT_08016ecc = 0;
    }
    else if (*(ushort *)(DAT_08016ebc + 4) < *(ushort *)(DAT_08016ec0 + 0x1e)) {
      *DAT_08016ecc = 0;
    }
    else {
      *DAT_08016ecc = *DAT_08016ecc + 1;
      if (*(ushort *)(DAT_08016ec0 + 0x22) <= *puVar1) {
        *(byte *)(DAT_08016ebc + 0xc) = *(byte *)(DAT_08016ebc + 0xc) & 0xdf;
        *DAT_08016ecc = 0;
      }
    }
  }
  return;
}


/* 0x08016ED0 | fichier +0x14ED0 | 110 octets | FUN_08016ed0 */

void FUN_08016ed0(void)

{
  byte *pbVar1;
  int iVar2;
  
  if (*DAT_08016f40 == '\0') {
    if ((*DAT_08016f44 == '\x01') && (*DAT_08016f48 == '\0')) {
      *DAT_08016f40 = '\x01';
    }
  }
  else if (*DAT_08016f40 == '\x01') {
    iVar2 = FUN_0800ae14();
    pbVar1 = DAT_08016f4c;
    if (iVar2 == 1) {
      *DAT_08016f40 = '\0';
      *DAT_08016f4c = 0;
    }
    else if (*DAT_08016f48 == '\0') {
      *DAT_08016f4c = 0;
    }
    else {
      *DAT_08016f4c = *DAT_08016f4c + 1;
      if (0x32 < *pbVar1) {
        *pbVar1 = 0;
        *DAT_08016f40 = '\0';
      }
    }
  }
  else {
    *DAT_08016f40 = '\0';
  }
  return;
}


/* 0x08016F50 | fichier +0x14F50 | 1520 octets | FUN_08016f50 */

void FUN_08016f50(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  bool bVar2;
  ushort *puVar3;
  byte *pbVar4;
  undefined2 *puVar5;
  undefined4 *puVar6;
  int iVar7;
  undefined4 local_18;
  undefined4 local_14;
  
  bVar2 = false;
  cVar1 = *DAT_08017350;
  local_18 = param_3;
  local_14 = param_4;
  if (cVar1 == '\0') {
    *DAT_0801735c = 0;
    puVar3 = DAT_08017354;
    if ((*DAT_08017358 & 1) != 0) {
      *DAT_08017354 = *DAT_08017354 + 1;
      if ((((int)((uint)(byte)*DAT_08017358 << 0x18) < 0) && (100 < (uint)DAT_08017368[1])) &&
         (9 < *puVar3)) {
        *DAT_0801736c = 0;
        FUN_0800aa90(&local_18);
        puVar6 = DAT_08017370;
        *DAT_08017370 = local_18;
        *(undefined2 *)(puVar6 + 1) = (undefined2)local_14;
        *(undefined1 *)((int)puVar6 + 6) = local_14._2_1_;
        *(undefined1 *)((int)DAT_0801736c + 7) = *(undefined1 *)((int)puVar6 + 5);
        *(undefined1 *)(DAT_0801736c + 3) = *(undefined1 *)(DAT_08017370 + 1);
        *(undefined1 *)((int)DAT_0801736c + 5) = *(undefined1 *)((int)DAT_08017370 + 3);
        *(undefined1 *)(DAT_0801736c + 2) = *(undefined1 *)((int)DAT_08017370 + 2);
        *(undefined1 *)((int)DAT_0801736c + 3) = *(undefined1 *)((int)DAT_08017370 + 1);
        *(undefined1 *)(DAT_0801736c + 1) = *(undefined1 *)DAT_08017370;
        FUN_0800f84c();
        puVar5 = DAT_0801736c;
        *(undefined4 *)(DAT_0801736c + 4) = *DAT_08017374;
        puVar5[6] = *(undefined2 *)(DAT_08017374 + 2);
        puVar5[7] = *(undefined2 *)((int)DAT_08017374 + 6);
        *(undefined4 *)(puVar5 + 8) = *DAT_08017368;
        *(undefined1 *)(puVar5 + 10) = *(undefined1 *)(DAT_08017378 + 2);
        *(undefined1 *)((int)puVar5 + 0x15) = *(undefined1 *)(DAT_08017378 + 1);
        puVar5[0xb] = *(undefined2 *)(DAT_08017360 + 2);
        *(undefined4 *)(puVar5 + 0xc) = *(undefined4 *)(DAT_08017360 + 0xc);
        *(undefined4 *)(puVar5 + 0xe) = *(undefined4 *)(DAT_08017360 + 8);
        puVar5 = DAT_0801736c;
        if (((int)((uint)*(byte *)(DAT_08017378 + 6) << 0x19) < 0) ||
           ((int)((uint)*(byte *)(DAT_08017378 + 9) << 0x1c) < 0)) {
          iVar7 = 1;
        }
        else {
          iVar7 = 0;
        }
        *(uint *)(DAT_0801736c + 0x10) =
             *(byte *)(DAT_08017374 + 3) & 1 | *(byte *)(DAT_08017374 + 3) & 2 |
             (*(byte *)((int)DAT_08017374 + 0x17) & 1) << 2 | *(byte *)(DAT_08017374 + 3) & 8 |
             *(byte *)(DAT_08017374 + 3) & 0x10 | ((*(byte *)(DAT_08017374 + 3) & 0x7f) >> 6) << 5 |
             (*(byte *)(DAT_0801737c + 2) & 1) << 7 | (*(byte *)(DAT_08017368 + 2) & 1) << 8 |
             ((*(byte *)(DAT_08017368 + 2) & 3) >> 1) << 9 |
             ((*(byte *)(DAT_08017368 + 2) & 0xf) >> 3) << 10 |
             ((*(byte *)(DAT_08017368 + 2) & 0x1f) >> 4) << 0xb |
             ((*(byte *)(DAT_08017368 + 2) & 0x3f) >> 5) << 0xc |
             ((*(byte *)(DAT_08017368 + 2) & 0x7f) >> 6) << 0xe |
             (*(byte *)(DAT_08017378 + 6) & 1) << 0xf |
             ((*(byte *)(DAT_08017378 + 6) & 3) >> 1) << 0x11 |
             ((*(byte *)(DAT_08017378 + 6) & 0xf) >> 3) << 0x13 |
             ((*(byte *)(DAT_08017378 + 6) & 0x3f) >> 5) << 0x15 |
             ((*(byte *)(DAT_08017378 + 9) & 3) >> 1) << 0x17 | iVar7 << 0x18 |
             (uint)(*(byte *)(DAT_08017374 + 3) >> 7) << 0x19 |
             ((*(byte *)(DAT_0801737c + 2) & 3) >> 1) << 0x1a |
             ((*(byte *)(DAT_0801737c + 2) & 7) >> 2) << 0x1b |
             ((*(byte *)(DAT_0801737c + 2) & 0xf) >> 3) << 0x1c |
             ((*(byte *)(DAT_0801737c + 3) & 0x1f) >> 4) << 0x1d |
             ((*(byte *)(DAT_0801737c + 3) & 7) >> 2) << 0x1e |
             (uint)(*(byte *)(DAT_0801737c + 3) >> 3) << 0x1f;
        puVar5[0x12] = 0;
        puVar5[0x13] = 0;
        *DAT_08017358 = *DAT_08017358 & 0xff7f;
      }
      puVar3 = DAT_08017358;
      if (0x707 < *DAT_08017354) {
        *DAT_08017358 = *DAT_08017358 & 0xfffe;
        *puVar3 = *puVar3 | 2;
        *DAT_08017380 = *DAT_08017380 | 0x200;
        *(short *)(DAT_0801737c + 7) = *(short *)(DAT_0801737c + 7) + 1;
        FUN_0800f938(0);
        *DAT_08017354 = 0;
      }
    }
  }
  else if ((cVar1 == '\x01') || (cVar1 == '\x02')) {
    *DAT_08017354 = 0;
    puVar3 = DAT_08017358;
    *DAT_08017358 = *DAT_08017358 | 0x80;
    pbVar4 = DAT_0801735c;
    if (((int)((uint)(byte)*puVar3 << 0x1e) < 0) && (*DAT_0801735c = *DAT_0801735c + 1, 4 < *pbVar4)
       ) {
      *pbVar4 = 0;
      puVar3 = DAT_08017358;
      *DAT_08017358 = *DAT_08017358 & 0xfffd;
      *puVar3 = *puVar3 | 1;
      *puVar3 = *puVar3 | 4;
      FUN_0800f938(1);
      bVar2 = true;
      if (-1 < (int)((uint)(byte)*DAT_08017358 << 0x1c)) {
        *DAT_08017358 = *DAT_08017358 | 8;
      }
    }
    pbVar4 = DAT_08017364;
    if ((int)((uint)(byte)*DAT_08017358 << 0x1c) < 0) {
      if (*DAT_08017360 < 0x1f) {
        *DAT_08017364 = *DAT_08017364 + 1;
        puVar3 = DAT_08017358;
        if ((10 < *pbVar4) && (!bVar2)) {
          *DAT_08017358 = *DAT_08017358 & 0xfff7;
          *puVar3 = *puVar3 | 1;
          *puVar3 = *puVar3 | 4;
          FUN_0800f938(3);
          *DAT_08017364 = 0;
          bVar2 = true;
        }
      }
      else {
        *DAT_08017364 = 0;
      }
    }
  }
  else {
    *DAT_08017354 = 0;
    *DAT_0801735c = 0;
  }
  if (((int)((uint)*(byte *)(DAT_08017574 + 6) << 0x19) < 0) ||
     ((int)((uint)*(byte *)(DAT_08017574 + 9) << 0x1c) < 0)) {
    iVar7 = 1;
  }
  else {
    iVar7 = 0;
  }
  if ((*DAT_08017580 <
       (*(byte *)(DAT_08017374 + 3) & 1 | *(byte *)(DAT_08017374 + 3) & 2 |
        (*(byte *)((int)DAT_08017374 + 0x17) & 1) << 2 | *(byte *)(DAT_08017374 + 3) & 8 |
        *(byte *)(DAT_08017374 + 3) & 0x10 | ((*(byte *)(DAT_08017374 + 3) & 0x7f) >> 6) << 5 |
        (*(byte *)(DAT_0801737c + 2) & 1) << 7 | (*(byte *)(DAT_08017368 + 2) & 1) << 8 |
        ((*(byte *)(DAT_08017368 + 2) & 3) >> 1) << 9 |
        ((*(byte *)(DAT_08017368 + 2) & 0xf) >> 3) << 10 |
        ((*(byte *)(DAT_08017368 + 2) & 0x1f) >> 4) << 0xb |
        ((*(byte *)(DAT_08017368 + 2) & 0x3f) >> 5) << 0xc |
        ((*(byte *)(DAT_08017368 + 2) & 0x7f) >> 6) << 0xe |
        (*(byte *)(DAT_08017378 + 6) & 1) << 0xf | ((*(byte *)(DAT_08017378 + 6) & 3) >> 1) << 0x11
        | ((*(byte *)(DAT_08017574 + 6) & 0xf) >> 3) << 0x13 |
        ((*(byte *)(DAT_08017574 + 6) & 0x3f) >> 5) << 0x15 |
        ((*(byte *)(DAT_08017574 + 9) & 3) >> 1) << 0x17 | iVar7 << 0x18 |
        (uint)(*(byte *)(DAT_08017578 + 0xc) >> 7) << 0x19 |
        ((*(byte *)(DAT_0801757c + 2) & 3) >> 1) << 0x1a |
        ((*(byte *)(DAT_0801757c + 2) & 7) >> 2) << 0x1b |
        ((*(byte *)(DAT_0801757c + 2) & 0xf) >> 3) << 0x1c |
        ((*(byte *)(DAT_0801757c + 3) & 0x1f) >> 4) << 0x1d |
        ((*(byte *)(DAT_0801757c + 3) & 7) >> 2) << 0x1e |
       (uint)(*(byte *)(DAT_0801757c + 3) >> 3) << 0x1f)) && (!bVar2)) {
    FUN_0800f938(4);
  }
  if (((int)((uint)*(byte *)(DAT_08017574 + 6) << 0x19) < 0) ||
     ((int)((uint)*(byte *)(DAT_08017574 + 9) << 0x1c) < 0)) {
    iVar7 = 1;
  }
  else {
    iVar7 = 0;
  }
  *DAT_08017580 =
       *(byte *)(DAT_08017578 + 0xc) & 1 | *(byte *)(DAT_08017578 + 0xc) & 2 |
       (*(byte *)(DAT_08017578 + 0x17) & 1) << 2 | *(byte *)(DAT_08017578 + 0xc) & 8 |
       *(byte *)(DAT_08017578 + 0xc) & 0x10 | ((*(byte *)(DAT_08017578 + 0xc) & 0x7f) >> 6) << 5 |
       (*(byte *)(DAT_0801757c + 2) & 1) << 7 | (*(byte *)(DAT_08017584 + 8) & 1) << 8 |
       ((*(byte *)(DAT_08017584 + 8) & 3) >> 1) << 9 |
       ((*(byte *)(DAT_08017584 + 8) & 0xf) >> 3) << 10 |
       ((*(byte *)(DAT_08017584 + 8) & 0x1f) >> 4) << 0xb |
       ((*(byte *)(DAT_08017584 + 8) & 0x3f) >> 5) << 0xc |
       ((*(byte *)(DAT_08017584 + 8) & 0x7f) >> 6) << 0xe | (*(byte *)(DAT_08017574 + 6) & 1) << 0xf
       | ((*(byte *)(DAT_08017574 + 6) & 3) >> 1) << 0x11 |
       ((*(byte *)(DAT_08017574 + 6) & 0xf) >> 3) << 0x13 |
       ((*(byte *)(DAT_08017574 + 6) & 0x3f) >> 5) << 0x15 |
       ((*(byte *)(DAT_08017574 + 9) & 3) >> 1) << 0x17 | iVar7 << 0x18 |
       (uint)(*(byte *)(DAT_08017578 + 0xc) >> 7) << 0x19 |
       ((*(byte *)(DAT_0801757c + 2) & 3) >> 1) << 0x1a |
       ((*(byte *)(DAT_0801757c + 2) & 7) >> 2) << 0x1b |
       ((*(byte *)(DAT_0801757c + 2) & 0xf) >> 3) << 0x1c |
       ((*(byte *)(DAT_0801757c + 3) & 0x1f) >> 4) << 0x1d |
       ((*(byte *)(DAT_0801757c + 3) & 7) >> 2) << 0x1e |
       (uint)(*(byte *)(DAT_0801757c + 3) >> 3) << 0x1f;
  return;
}


/* 0x08017588 | fichier +0x15588 | 36 octets | FUN_08017588 */

void FUN_08017588(undefined1 *param_1,int param_2,int param_3)

{
  int iVar1;
  
  iVar1 = param_2;
  if (param_2 < 1) {
    iVar1 = -param_2;
  }
  if (iVar1 < param_3) {
    *param_1 = 2;
  }
  else if (param_2 < 1) {
    *param_1 = 1;
  }
  else {
    *param_1 = 0;
  }
  return;
}


/* 0x080175AC | fichier +0x155AC | 148 octets | FUN_080175ac */

undefined8 FUN_080175ac(undefined4 param_1,undefined2 param_2,undefined4 param_3,char param_4)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  bool bVar4;
  uint local_20;
  undefined4 local_1c;
  undefined4 local_18;
  
  local_1c = 0;
  local_18 = CONCAT13((char)((uint)param_3 >> 8),CONCAT12((char)param_3,param_2));
  local_20 = (uint)(byte)(param_4 + 2);
  iVar2 = FUN_08003e72(param_1,0x3e,1,&local_18);
  if (iVar2 == 0) {
    uVar3 = 0;
  }
  else {
    local_20 = 1000;
    do {
      bVar4 = local_20 != 0;
      local_20 = local_20 + -1;
    } while (bVar4);
    uVar1 = FUN_080068d8(&local_18,param_4 + '\x02');
    local_1c._0_2_ = CONCAT11(param_4 + '\x04',uVar1);
    local_20 = 2;
    iVar2 = FUN_08003e72(param_1,0x60,1,&local_1c);
    if (iVar2 == 0) {
      uVar3 = 0;
    }
    else {
      local_20 = 1000;
      do {
        bVar4 = local_20 != 0;
        local_20 = local_20 + -1;
      } while (bVar4);
      uVar3 = 1;
      local_20 = 0xffffffff;
    }
  }
  return CONCAT44(local_20,uVar3);
}


/* 0x08017640 | fichier +0x15640 | 108 octets | FUN_08017640 */

void FUN_08017640(undefined1 param_1,undefined1 param_2,undefined1 *param_3,undefined1 *param_4,
                 int param_5)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar1 = FUN_08005c7c(param_1,0);
  uVar1 = FUN_08005c7c(param_2,uVar1);
  for (uVar2 = 0; (int)uVar2 < param_5; uVar2 = uVar2 + 1 & 0xff) {
    if (uVar2 == 0) {
      *param_4 = *param_3;
      uVar1 = FUN_08005c7c(*param_3,uVar1);
      param_4[1] = (char)uVar1;
    }
    else {
      param_4[uVar2 * 2] = param_3[uVar2];
      uVar1 = FUN_08005c7c(param_3[uVar2],0);
      param_4[uVar2 * 2 + 1] = (char)uVar1;
    }
  }
  return;
}


/* 0x080176AC | fichier +0x156AC | 92 octets | FUN_080176ac */

undefined4 FUN_080176ac(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  undefined1 auStack_60 [32];
  undefined4 local_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined1 auStack_30 [29];
  byte local_13;
  undefined2 local_12;
  
  bVar1 = 0;
  while ((bVar1 < 3 && (iVar2 = FUN_0800cb0c(&local_40), iVar2 != 1))) {
    bVar1 = bVar1 + 1;
  }
  local_13 = (byte)(((uint)*(byte *)(DAT_08017708 + 2) << 0x1e) >> 0x1f);
  local_12 = FUN_0800aa50(&local_13,1);
  FUN_080031a4(auStack_60,auStack_30,0x20);
  uVar3 = FUN_0800cccc(local_40,uStack_3c,uStack_38,uStack_34);
  return uVar3;
}


/* 0x0801770C | fichier +0x1570C | 72 octets | FUN_0801770c */

/* Calcule le contrôle d'intégrité d'un enregistrement et sauvegarde la
 * copie SPI.
 */


/* 0x08017758 | fichier +0x15758 | 48 octets | FUN_08017758 */

/* Réinitialise les tampons de travail après une page acceptée.
 */


/* 0x080177E0 | fichier +0x157E0 | 266 octets | FUN_080177e0 */

/* Gère l'enregistrement en SPI et une copie redondante.
 */


/* 0x080178F8 | fichier +0x158F8 | 22 octets | FUN_080178f8 */

/* Transmet une demande de gestion de l'inactivité à la routine de
 * temporisation.
 */


/* 0x08017918 | fichier +0x15918 | 242 octets | FUN_08017918 */

/* Compare l'identité de l'image principale et vérifie l'alignement de la
 * longueur annoncée.
 */


/* 0x08017A1C | fichier +0x15A1C | 58 octets | FUN_08017a1c */

/* Réinitialise l'état transitoire de réception et les indicateurs de
 * progression.
 */


/* 0x08017A60 | fichier +0x15A60 | 280 octets | FUN_08017a60 */

/* Reconnaît la classe de message de mise à jour et contrôle l'intégrité des
 * blocs binaires.
 */


/* 0x08017B84 | fichier +0x15B84 | 236 octets | FUN_08017b84 */

/* Répartit le traitement selon la classe reconnue et prépare le statut de
 * réponse.
 */


/* 0x08017C7C | fichier +0x15C7C | 6 octets | FUN_08017c7c */

/* Lit l'indicateur de réception de mise à jour.
 */


/* 0x08017C88 | fichier +0x15C88 | 6 octets | FUN_08017c88 */

/* Lit un indicateur d'état associé au transfert.
 */


/* 0x08017C94 | fichier +0x15C94 | 66 octets | FUN_08017c94 */

/* Recopie la réponse préparée vers le tampon d'émission.
 */


/* 0x08017CE0 | fichier +0x15CE0 | 44 octets | FUN_08017ce0 */

/* Compte les observations de la fin du transfert. Sauvegarde l'horloge
 * avant le redémarrage demandé.
 */


/* 0x08017D14 | fichier +0x15D14 | 216 octets | FUN_08017d14 */

/* Interprète les informations d'en-tête utilisées par le suivi de
 * réception.
 */


/* 0x08017DF4 | fichier +0x15DF4 | 242 octets | FUN_08017df4 */

/* Avance le contrôle d'intégrité après acceptation du bloc. Finalise
 * l'enregistrement local si les contrôles de fin aboutissent.
 */


/* 0x08017F00 | fichier +0x15F00 | 188 octets | FUN_08017f00 */

/* Distingue le bloc attendu, le bloc déjà reçu et le défaut de séquence.
 */


/* 0x08017FC8 | fichier +0x15FC8 | 48 octets | FUN_08017fc8 */

/* Met à jour un statut de transfert après un cas du répartiteur.
 */


/* 0x08017FFC | fichier +0x15FFC | 56 octets | FUN_08017ffc */

/* Avance le délai d'inactivité et remet à zéro l'état transitoire à
 * l'expiration.
 */
