/* MCU secondaire SZMC-ES-ZM-0283M, reconstruction Ghidra ARM Thumb.
 * Adresse de code + 0x19880 = offset dans le fichier original.
 * Voir README.md et ../image_secondaire_pseudo.c pour le contexte.
 */

/* 0x796C FUN_0000796c */
void FUN_0000796c(undefined4 param_1)

{
  *(undefined4 *)(DAT_00007974 + 4) = param_1;
  return;
}

/* 0x7978 FUN_00007978 */
void FUN_00007978(void)

{
  byte bVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  char cVar6;
  char cVar7;
  byte bVar8;
  char cVar9;
  ushort uVar10;
  ushort uVar11;
  undefined2 uVar12;
  short sVar13;
  short sVar14;
  undefined1 uVar15;
  undefined1 uVar17;
  byte bVar18;
  int iVar19;
  char *pcVar20;
  byte *pbVar21;
  char *pcVar22;
  byte bVar23;
  char cVar24;
  char cVar25;
  int iVar26;
  int iVar27;
  undefined1 uVar28;
  uint uVar29;
  uint uVar30;
  char cVar31;
  byte bVar32;
  byte bVar33;
  byte bVar34;
  char cVar35;
  uint uVar36;
  uint uVar37;
  byte bVar16;
  
  pcVar22 = DAT_00007dc0;
  iVar19 = DAT_00007d60;
  cVar31 = '\0';
  if (*DAT_00007d58 == '\0' && *DAT_00007d5c == '\0') {
    cVar35 = *(char *)(DAT_00007d60 + 0x1a);
    bVar23 = *DAT_00007d74 << 4 | *DAT_00007d78 & 0xf;
    cVar24 = (*DAT_00007d7c & 1) << 2;
    bVar1 = *DAT_00007d84;
    bVar18 = *DAT_00007d80 << 7 | (bVar1 & 1) << 6 | (*DAT_00007d64 & 1) << 5 |
             (*DAT_00007d68 & 1) << 3 | (*DAT_00007d6c & 1) << 1;
    cVar2 = *DAT_00007d70;
    bVar32 = bVar18 | 4;
    sVar13 = *DAT_00007d88;
    bVar33 = (byte)sVar13;
    sVar14 = *DAT_00007d8c;
    bVar34 = (byte)sVar14;
    uVar10 = *DAT_00007d90;
    cVar3 = *DAT_00007d94;
    cVar4 = *DAT_00007d98;
    uVar11 = *DAT_00007d9c;
    cVar5 = *DAT_00007da0;
    cVar6 = *DAT_00007da4;
    cVar7 = *DAT_00007da8;
    uVar17 = (undefined1)*DAT_00007dac;
    cVar25 = (*DAT_00007db0 & 1) << 5;
    uVar29 = *DAT_00007db4 + 1;
    uVar30 = uVar29 & 0xff;
    bVar8 = *DAT_00007db8;
    uVar36 = *DAT_00007dc4;
    uVar37 = DAT_00007dc4[1];
    cVar9 = *DAT_00007dbc;
    iVar26 = (uint)*DAT_00007db4 * 0x96;
    iVar27 = iVar26 + DAT_00007dc8;
    uVar15 = (undefined1)((ushort)*DAT_00007dac >> 8);
    bVar16 = (byte)uVar29;
    if (cVar35 == '\0') {
      *(undefined1 *)(DAT_00007dc8 + iVar26) = 0xf;
      *(undefined1 *)(iVar27 + 1) = 0x61;
      *(undefined1 *)(iVar27 + 2) = 0x30;
      *(undefined1 *)(iVar27 + 3) = 10;
      *(byte *)(iVar27 + 4) = bVar23;
      *(char *)(iVar27 + 5) = cVar24;
      *(byte *)(iVar27 + 6) = bVar18;
      if (((bVar1 != 1) || (cVar9 != '\x01')) && (cVar2 == '\0')) {
        bVar32 = bVar18;
      }
      *(byte *)(iVar27 + 6) = bVar32;
      if (sVar13 < 0) {
        bVar33 = -bVar33 | 0x80;
      }
      *(byte *)(iVar27 + 7) = bVar33;
      if (sVar14 < 0) {
        bVar34 = -bVar34 | 0x80;
      }
      *(byte *)(iVar27 + 8) = bVar34;
      if ((int)((uint)uVar10 << 0x1a) < 0) {
        cVar35 = '\x10';
      }
      else if (cVar3 == '\x01') {
        cVar35 = '\x11';
      }
      else if (cVar4 == '\x01') {
        cVar35 = '\x18';
      }
      else if ((int)((uint)uVar11 << 0x1e) < 0) {
        cVar35 = '$';
      }
      else if ((bVar8 & 1) == 0) {
        if ((int)((uint)bVar8 << 0x1e) < 0) {
          cVar35 = ')';
        }
        else if ((sVar13 < -0x27) || (0x6e < sVar13)) {
          cVar35 = 'E';
        }
        else if (cVar5 == '\x01') {
          cVar35 = '!';
        }
        else if (cVar9 == '\x01') {
          cVar35 = '\x02';
        }
        else {
          cVar35 = '\x01';
        }
      }
      else {
        cVar35 = '(';
      }
      *pcVar22 = cVar35;
      pcVar20 = DAT_00007da4;
      if (cVar6 == '\0') {
        cVar35 = *pcVar22;
        if (cVar7 == cVar35) {
          *(char *)(iVar27 + 9) = cVar35;
        }
        else {
          *DAT_00007da8 = cVar35;
          if (cVar9 == '\x01') {
            uVar28 = 2;
          }
          else {
            uVar28 = 1;
          }
          *(undefined1 *)(iVar27 + 9) = uVar28;
          *pcVar20 = '\x01';
        }
      }
      else if (cVar6 == '\x01') {
        if (cVar9 == '\x01') {
          uVar28 = 2;
        }
        else {
          uVar28 = 1;
        }
        *(undefined1 *)(iVar27 + 9) = uVar28;
        *pcVar20 = '\0';
      }
      *(undefined1 *)(iVar27 + 10) = uVar15;
      *(undefined1 *)(iVar27 + 0xb) = uVar17;
      *(undefined1 *)(iVar27 + 0xc) = 0;
      pbVar21 = DAT_00007db4;
      *(char *)(iVar27 + 0xd) = cVar25;
      uVar29 = 1;
      do {
        cVar31 = *(char *)(iVar27 + uVar29) + cVar31;
        uVar29 = uVar29 + 1 & 0xff;
      } while (uVar29 < 0xe);
      *(char *)(iVar27 + 0xe) = cVar31;
      *(undefined1 *)(iVar27 + 0xf) = 0x9e;
      *pbVar21 = bVar16;
      if (7 < uVar30) {
        *pbVar21 = 0;
      }
      iVar19 = DAT_00007d60;
      *(uint *)(DAT_00007d60 + 0x54) = uVar37;
      *(uint *)(iVar19 + 0x50) = uVar36;
      *(uint *)(iVar19 + 0x58) = uVar36;
      *(uint *)(iVar19 + 0x5c) = uVar37;
      *(undefined1 *)(iVar19 + 0x1a) = 1;
    }
    else if (cVar35 == '\x01') {
      if ((uint)(uVar36 - *(uint *)(DAT_00007d60 + 0x50) < 0xc81) <=
          -((uVar37 - *(int *)(DAT_00007d60 + 0x54)) -
           (uint)(uVar36 < *(uint *)(DAT_00007d60 + 0x50)))) {
        *(undefined1 *)(DAT_00007dc8 + iVar26) = 0xe;
        *(undefined1 *)(iVar27 + 1) = 0x61;
        *(undefined1 *)(iVar27 + 2) = 0x31;
        *(undefined1 *)(iVar27 + 3) = 9;
        pbVar21 = DAT_00007db4;
        *(undefined1 *)(iVar27 + 4) = *DAT_00007dcc;
        *(undefined1 *)(iVar27 + 5) = *DAT_00007dd0;
        uVar12 = *DAT_00007dd4;
        *(char *)(iVar27 + 6) = (char)((ushort)uVar12 >> 8);
        *(char *)(iVar27 + 7) = (char)uVar12;
        uVar12 = *DAT_00007dd8;
        *(char *)(iVar27 + 8) = (char)((ushort)uVar12 >> 8);
        *(char *)(iVar27 + 9) = (char)uVar12;
        *(undefined1 *)(iVar27 + 10) = *DAT_00007ddc;
        uVar12 = *DAT_00007de0;
        *(char *)(iVar27 + 0xb) = (char)((ushort)uVar12 >> 8);
        *(char *)(iVar27 + 0xc) = (char)uVar12;
        uVar29 = 1;
        do {
          cVar31 = *(char *)(iVar27 + uVar29) + cVar31;
          uVar29 = uVar29 + 1 & 0xff;
        } while (uVar29 < 0xd);
        *(char *)(iVar27 + 0xd) = cVar31;
        *(undefined1 *)(iVar27 + 0xe) = 0x9e;
        *pbVar21 = bVar16;
        if (7 < uVar30) {
          *pbVar21 = 0;
        }
        *(uint *)(iVar19 + 0x54) = uVar37;
        *(uint *)(iVar19 + 0x50) = uVar36;
      }
      *(undefined1 *)(iVar19 + 0x1a) = 2;
    }
    else if (cVar35 == '\x02') {
      if ((uint)(uVar36 - *(uint *)(DAT_00007d60 + 0x58) < 0x641) <=
          -((uVar37 - *(int *)(DAT_00007d60 + 0x5c)) -
           (uint)(uVar36 < *(uint *)(DAT_00007d60 + 0x58)))) {
        *(undefined1 *)(DAT_00007dc8 + iVar26) = 0xf;
        *(undefined1 *)(iVar27 + 1) = 0x61;
        *(undefined1 *)(iVar27 + 2) = 0x30;
        *(undefined1 *)(iVar27 + 3) = 10;
        *(byte *)(iVar27 + 4) = bVar23;
        *(char *)(iVar27 + 5) = cVar24;
        *(byte *)(iVar27 + 6) = bVar18;
        if (((bVar1 != 1) || (cVar9 != '\x01')) && (cVar2 == '\0')) {
          bVar32 = bVar18;
        }
        *(byte *)(iVar27 + 6) = bVar32;
        if (sVar13 < 0) {
          bVar33 = -bVar33 | 0x80;
        }
        *(byte *)(iVar27 + 7) = bVar33;
        if (sVar14 < 0) {
          bVar34 = -bVar34 | 0x80;
        }
        *(byte *)(iVar27 + 8) = bVar34;
        if ((int)((uint)uVar10 << 0x1a) < 0) {
          cVar35 = '\x10';
        }
        else if (cVar3 == '\x01') {
          cVar35 = '\x11';
        }
        else if (cVar4 == '\x01') {
          cVar35 = '\x18';
        }
        else if ((int)((uint)uVar11 << 0x1e) < 0) {
          cVar35 = '$';
        }
        else if ((bVar8 & 1) == 0) {
          if ((int)((uint)bVar8 << 0x1e) < 0) {
            cVar35 = ')';
          }
          else if ((sVar13 < -0x27) || (0x6e < sVar13)) {
            cVar35 = 'E';
          }
          else if (cVar5 == '\x01') {
            cVar35 = '!';
          }
          else if (cVar9 == '\x01') {
            cVar35 = '\x02';
          }
          else {
            cVar35 = '\x01';
          }
        }
        else {
          cVar35 = '(';
        }
        *pcVar22 = cVar35;
        pcVar20 = DAT_00007da4;
        if (cVar6 == '\0') {
          cVar35 = *pcVar22;
          if (cVar7 == cVar35) {
            *(char *)(iVar27 + 9) = cVar35;
          }
          else {
            *DAT_00007e58 = cVar35;
            if (cVar9 == '\x01') {
              uVar28 = 2;
            }
            else {
              uVar28 = 1;
            }
            *(undefined1 *)(iVar27 + 9) = uVar28;
            *pcVar20 = '\x01';
          }
        }
        else if (cVar6 == '\x01') {
          if (cVar9 == '\x01') {
            uVar28 = 2;
          }
          else {
            uVar28 = 1;
          }
          *(undefined1 *)(iVar27 + 9) = uVar28;
          *pcVar20 = '\0';
        }
        *(undefined1 *)(iVar27 + 10) = uVar15;
        *(undefined1 *)(iVar27 + 0xb) = uVar17;
        *(undefined1 *)(iVar27 + 0xc) = 0;
        pbVar21 = DAT_00007e5c;
        *(char *)(iVar27 + 0xd) = cVar25;
        uVar29 = 1;
        do {
          cVar31 = *(char *)(iVar27 + uVar29) + cVar31;
          uVar29 = uVar29 + 1 & 0xff;
        } while (uVar29 < 0xe);
        *(char *)(iVar27 + 0xe) = cVar31;
        *(undefined1 *)(iVar27 + 0xf) = 0x9e;
        *pbVar21 = bVar16;
        if (7 < uVar30) {
          *pbVar21 = 0;
        }
        iVar19 = DAT_00007e60;
        *(uint *)(DAT_00007e60 + 0x5c) = uVar37;
        *(uint *)(iVar19 + 0x58) = uVar36;
      }
      *(undefined1 *)(DAT_00007e60 + 0x1a) = 1;
    }
  }
  return;
}

/* 0x7E64 FUN_00007e64 */
void FUN_00007e64(void)

{
  int *piVar1;
  byte bVar2;
  byte *pbVar3;
  int iVar4;
  uint *puVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  
  iVar4 = DAT_00007f74;
  pbVar3 = DAT_00007f64;
  if (*DAT_00007f64 == *DAT_00007f68) {
    return;
  }
  uVar10 = *DAT_00007f64 + 1;
  iVar6 = (uint)*DAT_00007f64 * 0x96;
  iVar7 = iVar6 + DAT_00007f70;
  uVar8 = *(uint *)(DAT_00007f74 + 0x48);
  piVar1 = (int *)(DAT_00007f74 + 0x4c);
  iVar9 = uVar8 + 1;
  iVar11 = *piVar1 + (uint)(0xfffffffe < uVar8);
  uVar12 = (uint)*(byte *)(DAT_00007f74 + 0x19);
  if (*DAT_00007f6c == '\x01') {
    if (-DAT_00007f7c[1] < (uint)(*DAT_00007f7c < 0x51)) {
      return;
    }
    bVar2 = *(byte *)(DAT_00007f70 + iVar6);
    *(byte *)(DAT_00007f74 + 0x18) = bVar2;
    if (uVar12 < bVar2 + 1) goto LAB_00007f56;
    *(undefined1 *)(iVar4 + 0x19) = 1;
    *(undefined4 *)(iVar4 + 0x4c) = 0;
    *(undefined4 *)(iVar4 + 0x48) = 0xb;
    puVar5 = DAT_00007f7c;
    *DAT_00007f7c = 0;
    puVar5[1] = 0;
LAB_00007ef2:
    *pbVar3 = (byte)uVar10;
    if (7 < (uVar10 & 0xff)) {
      *pbVar3 = 0;
    }
  }
  else {
    if (*DAT_00007f6c != '\0') {
      return;
    }
    uVar14 = *DAT_00007f78;
    uVar13 = DAT_00007f78[1];
    if (-((uVar13 - *(int *)(DAT_00007f74 + 0x44)) - (uint)(uVar14 < *(uint *)(DAT_00007f74 + 0x40))
         ) < (uint)(uVar14 - *(uint *)(DAT_00007f74 + 0x40) < 0x1b1)) {
      return;
    }
    bVar2 = *(byte *)(DAT_00007f70 + iVar6);
    *(byte *)(DAT_00007f74 + 0x18) = bVar2;
    if (bVar2 + 1 <= uVar12) {
      *(undefined1 *)(iVar4 + 0x19) = 1;
      *(undefined4 *)(iVar4 + 0x4c) = 0;
      *(undefined4 *)(iVar4 + 0x48) = 0xb;
      *(uint *)(iVar4 + 0x44) = uVar13;
      *(uint *)(iVar4 + 0x40) = uVar14;
      goto LAB_00007ef2;
    }
LAB_00007f56:
    if ((uint)-*piVar1 < (uint)(uVar8 < 9)) goto LAB_00007f4e;
    if (*(int *)(DAT_00007f80 + 0x28) << 0x11 < 0) {
      return;
    }
    FUN_0000796c(*(undefined1 *)(iVar7 + uVar12),8 - uVar8);
    *(char *)(iVar4 + 0x19) = *(char *)(iVar4 + 0x19) + '\x01';
  }
  iVar9 = 0;
  iVar11 = 0;
LAB_00007f4e:
  *(int *)(iVar4 + 0x4c) = iVar11;
  *(int *)(iVar4 + 0x48) = iVar9;
  return;
}

/* 0x7F84 FUN_00007f84 */
void FUN_00007f84(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined1 local_98;
  undefined1 local_97;
  undefined1 local_96;
  undefined1 local_95;
  undefined1 local_94;
  undefined1 local_93;
  undefined1 local_92;
  int local_90 [3];
  undefined1 local_84;
  
  uVar1 = DAT_00007fe4;
  local_98 = 2;
  local_97 = 0;
  local_96 = 0;
  local_95 = 0;
  local_94 = 0;
  local_93 = 0;
  local_92 = 1;
  FUN_00008780(DAT_00007fe4,0x400,&local_98);
  FUN_00008780(uVar1,0x800,&local_98);
  iVar2 = DAT_00007fe8;
  local_90[1] = 0x4b00;
  local_90[0] = DAT_00007fe8;
  local_90[2] = 0;
  local_84 = 0;
  FUN_00009908(local_90);
  FUN_00008348(0x1e,2);
  FUN_000082ec(0x1e);
  *(uint *)(iVar2 + 0x2c) = *(uint *)(iVar2 + 0x2c) | 0x400;
  return;
}

/* 0x7FEC FUN_00007fec */
void FUN_00007fec(void)

{
  byte bVar1;
  ushort uVar2;
  byte *pbVar3;
  byte *pbVar4;
  ushort *puVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  int extraout_r1;
  int extraout_r1_00;
  int extraout_r1_01;
  int extraout_r1_02;
  undefined4 in_r3;
  byte *pbVar9;
  
  if (*DAT_00008160 < 1000) {
    return;
  }
  *DAT_00008160 = 0;
  pbVar3 = DAT_00008164;
  bVar1 = *DAT_00008164;
  *DAT_00008164 = bVar1 + 1;
  if ((byte)(bVar1 + 1) < 0x3c) {
    return;
  }
  *pbVar3 = 0;
  pbVar3 = DAT_00008168;
  bVar1 = *DAT_00008168;
  *DAT_00008168 = bVar1 + 1;
  if ((byte)(bVar1 + 1) < 0x3c) {
    return;
  }
  *pbVar3 = 0;
  puVar5 = DAT_00008180;
  pbVar3 = DAT_00008174;
  bVar8 = *DAT_0000816c + 1;
  *DAT_0000816c = bVar8;
  uVar2 = *puVar5;
  bVar6 = *pbVar3 + 1;
  bVar7 = *DAT_00008178 + 1;
  bVar1 = *DAT_0000817c;
  if (*DAT_00008170 == '\x01') {
    if (bVar8 < 0x18) {
      return;
    }
    *DAT_0000816c = 0;
    pbVar9 = DAT_00008178;
    *pbVar3 = bVar6;
    *pbVar9 = bVar7;
    if (7 < bVar7) {
      *pbVar9 = 1;
    }
    pbVar4 = DAT_0000817c;
    if (bVar1 == 2) {
      if ((((uVar2 & 3) == 0) && (FUN_000000e8(uVar2,100,3,pbVar9,in_r3), extraout_r1 != 0)) ||
         (FUN_000000e8(uVar2,400), extraout_r1_00 == 0)) {
        if (bVar6 < 0x1e) {
          return;
        }
      }
      else if (bVar6 < 0x1d) {
        return;
      }
      pbVar9 = DAT_0000817c;
      *pbVar3 = 1;
      *pbVar9 = 3;
      return;
    }
    if (((bVar1 == 4) || (bVar1 == 6)) || ((bVar1 == 9 || (bVar1 == 0xb)))) {
      if (0x1e < bVar6) goto LAB_0000809e;
    }
    else if (0x1f < bVar6) {
LAB_0000809e:
      *pbVar3 = 1;
      *pbVar4 = bVar1 + 1;
    }
    if (*pbVar4 < 0xd) {
      return;
    }
    *pbVar4 = 1;
    goto LAB_0000811a;
  }
  if (bVar8 < 0xc) {
    return;
  }
  *DAT_0000816c = 0;
  pbVar9 = (byte *)(*DAT_00008184 + 1 & 1);
  *DAT_00008184 = (byte)pbVar9;
  if (pbVar9 == (byte *)0x0) {
    *pbVar3 = bVar6;
    pbVar9 = DAT_00008178;
    *DAT_00008178 = bVar7;
    if (7 < bVar7) {
      *pbVar9 = 1;
    }
  }
  pbVar4 = DAT_0000817c;
  if (bVar1 == 2) {
    if ((((uVar2 & 3) == 0) && (FUN_000000e8(uVar2,100,3,pbVar9,in_r3), extraout_r1_01 != 0)) ||
       (FUN_000000e8(uVar2,400), extraout_r1_02 == 0)) {
      if (*pbVar3 < 0x1e) {
        return;
      }
    }
    else if (*pbVar3 < 0x1d) {
      return;
    }
    *pbVar3 = 1;
    *pbVar4 = 3;
    return;
  }
  if ((((bVar1 == 4) || (bVar1 == 6)) || (bVar1 == 9)) || (bVar1 == 0xb)) {
    if (0x1e < *pbVar3) goto LAB_0000810e;
  }
  else if (0x1f < *pbVar3) {
LAB_0000810e:
    *pbVar3 = 1;
    *pbVar4 = bVar1 + 1;
  }
  if (*pbVar4 < 0xd) {
    return;
  }
  *pbVar4 = 1;
LAB_0000811a:
  *DAT_00008180 = uVar2 + 1;
  return;
}
