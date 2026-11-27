/* MCU secondaire SZMC-ES-ZM-0283M, reconstruction Ghidra ARM Thumb.
 * Adresse de code + 0x19880 = offset dans le fichier original.
 * Voir README.md et ../image_secondaire_pseudo.c pour le contexte.
 */

/* 0x4018 FUN_00004018 */
void FUN_00004018(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  char *pcVar2;
  uint *puVar3;
  uint *puVar4;
  short *psVar5;
  ushort *puVar6;
  short sVar7;
  ushort uVar8;
  uint uVar9;
  undefined4 uVar10;
  int iVar11;
  int iVar12;
  short *psVar13;
  uint uVar14;
  int iVar15;
  uint uVar16;
  short sVar17;
  uint uVar18;
  uint uVar19;
  bool bVar20;
  
  iVar11 = DAT_0000441c;
  pcVar2 = DAT_00004418;
  uVar9 = (uint)(*DAT_00004414 * 8000) >> 0x10;
  *(short *)(DAT_00004418 + 0x20) = (short)((uint)(*DAT_00004414 * 8000) >> 0x10);
  uVar10 = FUN_00000114(iVar11 * uVar9,500 - uVar9,iVar11,param_4,param_2,param_3,param_4);
  *(undefined4 *)(pcVar2 + 0x40) = uVar10;
  FUN_00004704();
  sVar7 = FUN_00000790();
  *DAT_00004420 = sVar7;
  iVar11 = (*(int *)(pcVar2 + 0x3c) + (int)*DAT_00004424) - (int)*(short *)(pcVar2 + 0x14);
  *(int *)(pcVar2 + 0x3c) = iVar11;
  *(short *)(pcVar2 + 0x14) = (short)(iVar11 >> 10);
  uVar10 = FUN_00000114(DAT_0000442c * (uint)*DAT_00004428,0x1000 - (uint)*DAT_00004428);
  *DAT_00004430 = uVar10;
  FUN_0000458c();
  sVar7 = FUN_00000790();
  *DAT_00004434 = sVar7;
  iVar11 = DAT_0000441c;
  iVar12 = (*DAT_00004438 + (int)sVar7) - (int)*DAT_0000443c;
  *DAT_00004438 = iVar12;
  *DAT_0000443c = (short)(iVar12 >> 6);
  uVar10 = FUN_00000114(iVar11 * (uint)*DAT_00004440,0x1000 - (uint)*DAT_00004440);
  *DAT_00004444 = uVar10;
  FUN_00000db8();
  sVar7 = FUN_00000790();
  *DAT_00004448 = sVar7;
  puVar3 = DAT_00004458;
  psVar13 = DAT_00004450;
  iVar11 = (*DAT_0000444c + (int)sVar7) - (int)*DAT_00004450;
  *DAT_0000444c = iVar11;
  sVar7 = (short)(iVar11 >> 6);
  iVar11 = (int)sVar7;
  *psVar13 = sVar7;
  puVar4 = DAT_0000446c;
  if (*DAT_00004454 == '\x01') {
    *DAT_00004474 = *DAT_00004470;
  }
  else {
    uVar9 = *DAT_0000445c & 0x2c00 | (uint)*DAT_00004460;
    psVar13 = DAT_00004478;
    if (uVar9 == 0) {
      uVar9 = (uint)*DAT_00004468;
      if (uVar9 == 0xb) goto LAB_00004114;
      if (uVar9 == 2) {
        uVar9 = (uint)*DAT_00004480;
        if (((int)uVar9 < -5) || (psVar13 = DAT_0000447c, 1 < (int)uVar9)) goto LAB_00004164;
        iVar12 = (int)*DAT_00004478 * (2 - uVar9);
        uVar9 = (uint)(iVar12 >> 0x1f) >> 0x1d;
        sVar7 = *DAT_0000447c - (short)((int)(uVar9 + iVar12) >> 3);
        goto LAB_00004166;
      }
      if (uVar9 != 3) {
LAB_00004164:
        sVar7 = *psVar13;
        goto LAB_00004166;
      }
      uVar9 = (uint)*DAT_00004480;
      psVar13 = DAT_0000447c;
      if (((int)uVar9 < -5) || (psVar13 = DAT_00004470, 1 < (int)uVar9)) {
        sVar7 = *psVar13;
      }
      else {
        iVar12 = 2 - uVar9;
        uVar9 = (uint)*DAT_0000447c;
        iVar12 = uVar9 * iVar12;
        sVar7 = *DAT_00004470 - (short)((int)(((uint)(iVar12 >> 0x1f) >> 0x1d) + iVar12) >> 3);
      }
      *(short *)(pcVar2 + 0x1e) = sVar7;
      uVar10 = DAT_0000449c;
      if (*DAT_00004484 == '\x01') {
        if (*pcVar2 == '\0') {
          if (*DAT_00004490 < *(short *)(pcVar2 + 0x14)) {
            uVar14 = *puVar3;
            uVar16 = puVar3[1];
            uVar19 = uVar14 - *(uint *)(pcVar2 + 0x78);
            uVar9 = DAT_0000448c - uVar19;
            if (-((uVar16 - *(int *)(pcVar2 + 0x7c)) - (uint)(uVar14 < *(uint *)(pcVar2 + 0x78))) <
                (uint)(uVar19 <= DAT_0000448c)) {
              *pcVar2 = '\0';
            }
            else {
              *pcVar2 = '\x01';
            }
            *puVar4 = uVar14;
            puVar4[1] = uVar16;
          }
          else {
            *pcVar2 = '\0';
            uVar14 = *puVar3;
            uVar16 = uVar14 - *puVar4;
            uVar9 = 16000 - uVar16;
            if ((uint)(uVar16 < 0x3e81) <= -((puVar3[1] - puVar4[1]) - (uint)(uVar14 < *puVar4))) {
              *(uint *)(pcVar2 + 0x7c) = puVar3[1];
              *(uint *)(pcVar2 + 0x78) = uVar14;
            }
          }
          *(undefined2 *)(pcVar2 + 0x1e) = *(undefined2 *)(pcVar2 + 0x1e);
          uVar16 = puVar3[1];
        }
        else {
          uVar14 = *puVar3;
          uVar16 = puVar3[1];
          uVar18 = uVar14 - *(uint *)(pcVar2 + 0x78);
          uVar9 = uVar16 - *(int *)(pcVar2 + 0x7c);
          uVar19 = (uint)(uVar14 < *(uint *)(pcVar2 + 0x78));
          if (uVar9 == uVar19 && (uint)(DAT_0000448c <= uVar18) <= uVar9 - uVar19) {
            sVar7 = *(short *)(pcVar2 + 0x1e);
LAB_0000429e:
            *(short *)(pcVar2 + 0x1e) = sVar7;
          }
          else {
            if (uVar9 != uVar19 || uVar9 - uVar19 < (uint)(DAT_00004494 <= uVar18)) {
              sVar7 = *DAT_00004478;
              goto LAB_0000429e;
            }
            iVar12 = (int)*DAT_00004498 * (uVar18 - DAT_0000448c);
            *(int *)(pcVar2 + 0x44) = iVar12;
            sVar7 = FUN_00000114(iVar12,uVar10);
            sVar7 = *DAT_00004470 - sVar7;
            *(short *)(pcVar2 + 0x12) = sVar7;
            if (sVar7 < *(short *)(pcVar2 + 0x1e)) goto LAB_0000429e;
            *(short *)(pcVar2 + 0x1e) = *(short *)(pcVar2 + 0x1e);
          }
          uVar9 = (uint)*DAT_00004498;
          if ((int)*DAT_00004424 < (int)uVar9) {
            iVar12 = (uVar16 - puVar4[3]) - (uint)(uVar14 < puVar4[2]);
            bVar20 = uVar14 - puVar4[2] < 0x3e81;
            uVar9 = -(uint)!bVar20 - iVar12;
            if ((uint)bVar20 <= (uint)-iVar12) {
              *pcVar2 = '\0';
              *(undefined2 *)(pcVar2 + 0x1e) = *(undefined2 *)(pcVar2 + 0x1e);
            }
            goto LAB_000041ac;
          }
          *pcVar2 = '\x01';
        }
        puVar4[3] = uVar16;
        puVar4[2] = uVar14;
      }
      else {
        *(undefined2 *)(pcVar2 + 0x1e) = *(undefined2 *)(pcVar2 + 0x1e);
        *pcVar2 = '\0';
        uVar14 = *puVar3;
        uVar16 = puVar3[1];
        *(uint *)(pcVar2 + 0x7c) = uVar16;
        *(uint *)(pcVar2 + 0x78) = uVar14;
        puVar4[3] = uVar16;
        puVar4[2] = uVar14;
      }
    }
    else {
      if (*DAT_00004468 != 0xb) goto LAB_00004164;
LAB_00004114:
      sVar7 = *DAT_00004464;
LAB_00004166:
      *(short *)(pcVar2 + 0x1e) = sVar7;
      *pcVar2 = '\0';
      uVar14 = *puVar3;
      uVar16 = puVar3[1];
      *(uint *)(pcVar2 + 0x7c) = uVar16;
      *(uint *)(pcVar2 + 0x78) = uVar14;
      *puVar4 = uVar14;
      puVar4[1] = uVar16;
    }
LAB_000041ac:
    puVar6 = DAT_00004488;
    iVar12 = (int)*DAT_00004420;
    if (iVar12 < 0x6f) {
      if (iVar12 < 0x5b) {
        if (iVar12 < -0x27) goto LAB_000042f4;
        sVar7 = *(short *)(pcVar2 + 0x1e);
      }
      else {
        iVar15 = (int)*(short *)(pcVar2 + 0x1e);
        sVar7 = FUN_00000114(iVar15,0x14,uVar9);
        sVar7 = (short)iVar15 - ((short)iVar12 + -0x5a) * sVar7;
      }
      *(short *)(pcVar2 + 0x18) = sVar7;
      *puVar6 = *puVar6 & 0xffbf;
    }
    else {
LAB_000042f4:
      pcVar2[0x18] = '\0';
      pcVar2[0x19] = '\0';
      *puVar6 = *puVar6 | 0x40;
    }
    uVar9 = (uint)*DAT_000044a0;
    if (uVar9 < 10) {
      sVar7 = *DAT_00004478;
    }
    else if (uVar9 < 0x14) {
      iVar12 = (int)*(short *)(pcVar2 + 0x1e);
      sVar7 = FUN_00000114((0x14 - uVar9) * (iVar12 - *DAT_00004478),10);
      sVar7 = (short)iVar12 - sVar7;
    }
    else {
      sVar7 = *(short *)(pcVar2 + 0x1e);
    }
    *(short *)(pcVar2 + 0x16) = sVar7;
    if (*DAT_000044a4 == '\x01') {
      iVar12 = (int)*DAT_0000443c;
      if (iVar12 < 0x83) {
        if (iVar12 < 0x79) {
          sVar7 = *(short *)(pcVar2 + 0x1e);
        }
        else {
          iVar15 = (int)*(short *)(pcVar2 + 0x1e);
          sVar7 = FUN_00000114(iVar15,10);
          sVar7 = (short)iVar15 - ((short)iVar12 + -0x78) * sVar7;
        }
        *(short *)(pcVar2 + 0x1a) = sVar7;
        *puVar6 = *puVar6 & 0xfdff;
      }
      else {
        pcVar2[0x1a] = '\0';
        pcVar2[0x1b] = '\0';
        *puVar6 = *puVar6 | 0x200;
      }
      if (iVar11 < 0x47) {
        *(undefined2 *)(pcVar2 + 0x1c) = *(undefined2 *)(pcVar2 + 0x1e);
        if (0x40 < iVar11) goto LAB_00004350;
        uVar8 = *puVar6 & 0x7fff;
      }
      else {
        pcVar2[0x1c] = '\0';
        pcVar2[0x1d] = '\0';
        uVar8 = *puVar6 | 0x8000;
      }
      *puVar6 = uVar8;
    }
    else {
      *(undefined2 *)(pcVar2 + 0x1a) = *(undefined2 *)(pcVar2 + 0x1e);
      *(undefined2 *)(pcVar2 + 0x1c) = *(undefined2 *)(pcVar2 + 0x1e);
    }
LAB_00004350:
    psVar13 = DAT_000044a8;
    sVar7 = *(short *)(pcVar2 + 0x18);
    sVar17 = *(short *)(pcVar2 + 0x16);
    if (sVar7 < sVar17) {
      sVar17 = *(short *)(pcVar2 + 0x1a);
      if (sVar17 <= sVar7) goto LAB_000043da;
LAB_00004366:
      sVar17 = *(short *)(pcVar2 + 0x1c);
      if (sVar7 < sVar17) goto LAB_000043e2;
LAB_000043f0:
      *DAT_000044a8 = sVar17;
    }
    else {
      sVar7 = *(short *)(pcVar2 + 0x1a);
      if (sVar7 <= sVar17) goto LAB_00004366;
LAB_000043da:
      sVar7 = *(short *)(pcVar2 + 0x1c);
      if (sVar17 < sVar7) goto LAB_000043f0;
LAB_000043e2:
      *DAT_000044a8 = sVar7;
    }
    cVar1 = pcVar2[1];
    pcVar2[1] = cVar1 + 1U;
    if (4 < (byte)(cVar1 + 1U)) {
      pcVar2[1] = '\0';
      psVar5 = DAT_00004474;
      sVar7 = *DAT_00004474;
      if (sVar7 < *psVar13) {
        *DAT_00004474 = sVar7 + 1;
      }
      else {
        *DAT_00004474 = sVar7 + -1;
        if ((short)(sVar7 + -1) < 0) {
          *psVar5 = 0;
        }
      }
    }
  }
  if (*(short *)(DAT_00004500 + 8) < 0x68) {
    if (-1 < (int)((uint)*DAT_00004508 << 0x1a)) {
LAB_000044d2:
      *DAT_00004504 = 0;
      return;
    }
  }
  else {
    if (-1 < (int)((uint)*DAT_00004508 << 0x1a)) {
      *DAT_00004504 = 0;
      uVar9 = *puVar3;
      *(uint *)(pcVar2 + 0x74) = puVar3[1];
      *(uint *)(pcVar2 + 0x70) = uVar9;
      return;
    }
    if (-((puVar3[1] - *(int *)(pcVar2 + 0x74)) - (uint)(*puVar3 < *(uint *)(pcVar2 + 0x70))) <
        (uint)(*puVar3 - *(uint *)(pcVar2 + 0x70) < 0x3e81)) goto LAB_000044d2;
  }
  *DAT_00004504 = 1;
  return;
}

/* 0x450C FUN_0000450c */
void FUN_0000450c(int param_1)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  
  uVar6 = 0;
  do {
    iVar7 = uVar6 * 4;
    iVar5 = iVar7 + param_1;
    bVar3 = *(byte *)(param_1 + iVar7);
    bVar1 = bVar3 ^ *(byte *)(iVar5 + 1);
    bVar4 = bVar1 ^ *(byte *)(iVar5 + 2) ^ *(byte *)(iVar5 + 3);
    *(byte *)(param_1 + iVar7) = bVar3 ^ bVar1 << 1 ^ ((char)bVar1 >> 7) * -0x1b ^ bVar4;
    bVar1 = *(byte *)(iVar5 + 2);
    bVar2 = *(byte *)(iVar5 + 1) ^ bVar1;
    *(byte *)(iVar5 + 1) = *(byte *)(iVar5 + 1) ^ bVar2 << 1 ^ ((char)bVar2 >> 7) * -0x1b ^ bVar4;
    bVar2 = *(byte *)(iVar5 + 3);
    *(byte *)(iVar5 + 2) =
         bVar1 ^ (bVar1 ^ bVar2) << 1 ^ ((char)(bVar1 ^ bVar2) >> 7) * -0x1b ^ bVar4;
    uVar6 = uVar6 + 1 & 0xff;
    *(byte *)(iVar5 + 3) =
         bVar2 ^ (bVar2 ^ bVar3) << 1 ^ ((char)(bVar2 ^ bVar3) >> 7) * -0x1b ^ bVar4;
  } while (uVar6 < 4);
  return;
}

/* 0x458C FUN_0000458c */
uint FUN_0000458c(uint param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if (*(uint *)(uVar1 * 4 + DAT_000045d0 + 4) < param_1) {
      uVar1 = FUN_000045de((int)*(short *)(DAT_000045d0 + -0x5c + uVar1 * 2),
                           *(undefined4 *)(DAT_000045d0 + uVar1 * 4),
                           (int)*(short *)(uVar1 * 2 + DAT_000045d0 + -0x5c + 2),
                           *(undefined4 *)(uVar1 * 4 + DAT_000045d0 + 4),param_1);
      if (DAT_000045d4 < uVar1) {
        uVar1 = DAT_000045d4;
      }
      return uVar1;
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x2d);
  return DAT_000045d8;
}

/* 0x45DC NMI_Handler */
void NMI_Handler(void)

{
  return;
}

/* 0x45DE FUN_000045de */
void FUN_000045de(int param_1,int param_2,int param_3,int param_4,undefined4 param_5)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  FUN_000000e8(param_2 - param_4,param_3 - param_1,param_3,param_4,param_4);
  uVar1 = FUN_0000073e();
  uVar2 = FUN_0000073e(param_2);
  uVar3 = FUN_00000728(param_1);
  uVar3 = FUN_000002e2(uVar3,uVar1);
  uVar2 = FUN_00000230(uVar3,uVar2);
  uVar3 = FUN_0000073e(param_5);
  uVar2 = FUN_000002da(uVar3,uVar2);
  FUN_0000035c(uVar2,uVar1);
  return;
}

/* 0x4624 FUN_00004624 */
void FUN_00004624(int param_1,undefined2 *param_2,undefined2 *param_3)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  char local_48 [40];
  int local_20;
  undefined2 *local_1c;
  undefined2 *local_18;
  
  local_20 = param_1;
  local_1c = param_2;
  local_18 = param_3;
  FUN_000001e8(local_48,DAT_000046e0,0x24);
  iVar2 = DAT_000046e4;
  *(undefined1 *)(DAT_000046e4 + 4) = 0;
  do {
    *(undefined1 *)(iVar2 + 3) = 0;
    bVar1 = *(byte *)(iVar2 + 4);
    uVar5 = (uint)bVar1;
    do {
      uVar6 = (uint)*(byte *)(iVar2 + 3);
      if (*(char *)(local_20 + uVar6) != local_48[uVar6 + uVar5 * 5]) break;
      uVar7 = uVar6 + 1;
      uVar6 = uVar7 & 0xff;
      *(char *)(iVar2 + 3) = (char)uVar7;
    } while (uVar6 < 5);
    iVar3 = DAT_000046ec;
    if (uVar6 == 5) {
      *(byte *)(iVar2 + 2) = bVar1;
      *local_1c = *(undefined2 *)(iVar3 + uVar5 * 2);
      *local_18 = *(undefined2 *)(DAT_000046ec + 0xe + uVar5 * 2);
      puVar4 = DAT_000046f4;
      if ((((bVar1 == 0) || (puVar4 = DAT_000046e8, bVar1 == 1)) ||
          (puVar4 = DAT_000046f8, bVar1 == 2)) || (puVar4 = DAT_000046fc, bVar1 == 3)) {
LAB_000046da:
        *puVar4 = 1;
        return;
      }
      if (bVar1 != 4) {
        puVar4 = DAT_00004700;
        if (bVar1 == 5) goto LAB_000046da;
        if (bVar1 != 6) goto LAB_0000466c;
      }
      *DAT_000046f0 = 1;
      return;
    }
    *(char *)(iVar2 + 4) = (char)(uVar5 + 1);
    if (6 < (uVar5 + 1 & 0xff)) {
LAB_0000466c:
      if (*(char *)(iVar2 + 2) == -1) {
        *(undefined1 *)(iVar2 + 2) = 0;
        *DAT_000046e8 = 1;
        *local_1c = *(undefined2 *)(DAT_000046ec + 2);
        *local_18 = *(undefined2 *)(DAT_000046ec + 0x10);
      }
      return;
    }
  } while( true );
}

/* 0x4704 FUN_00004704 */
uint FUN_00004704(uint param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if (*(uint *)(uVar1 * 4 + DAT_00004748 + 4) < param_1) {
      uVar1 = FUN_000045de((int)*(short *)(DAT_00004748 + -0x54 + uVar1 * 2),
                           *(undefined4 *)(DAT_00004748 + uVar1 * 4),
                           (int)*(short *)(uVar1 * 2 + DAT_00004748 + -0x54 + 2),
                           *(undefined4 *)(uVar1 * 4 + DAT_00004748 + 4),param_1);
      if (DAT_0000474c < uVar1) {
        uVar1 = DAT_0000474c;
      }
      return uVar1;
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x29);
  return DAT_00004750;
}

/* 0x4754 SVC_Handler */
void SVC_Handler(void)

{
  return;
}

/* 0x4758 SysTick_Handler */
void SysTick_Handler(void)

{
  short *psVar1;
  char *pcVar2;
  undefined1 *puVar3;
  undefined1 uVar4;
  int iVar5;
  uint uVar6;
  ushort uVar7;
  
  FUN_00001dfc();
  *DAT_000048b0 = *DAT_000048b0 + 1;
  FUN_00007fec();
  psVar1 = DAT_000048bc;
  iVar5 = (*DAT_000048b4 + (int)*DAT_000048b8) - (int)*DAT_000048bc;
  *DAT_000048b4 = iVar5;
  *psVar1 = (short)(iVar5 >> 5);
  psVar1 = DAT_000048c8;
  iVar5 = (*DAT_000048c0 + (int)*DAT_000048c4) - (int)*DAT_000048c8;
  *DAT_000048c0 = iVar5;
  *psVar1 = (short)(iVar5 >> 5);
  psVar1 = DAT_000048d4;
  iVar5 = (*DAT_000048cc + (int)*DAT_000048d0) - (int)*DAT_000048d4;
  *DAT_000048cc = iVar5;
  *psVar1 = (short)(iVar5 >> 5);
  pcVar2 = DAT_000048e0;
  if (*DAT_000048d8 < DAT_000048dc) {
    *DAT_000048d8 = *DAT_000048d8 + 1;
    if (*pcVar2 == '\x01') goto LAB_000047e2;
    if (DAT_000048e4[1] == 0 && (uint)(0x63f < *DAT_000048e4) <= DAT_000048e4[1]) goto LAB_000047e2;
  }
  else {
    *DAT_000048e0 = '\x01';
LAB_000047e2:
    puVar3 = DAT_000048f0;
    iVar5 = (int)*(short *)(DAT_000048e8 + 0xc);
    if (iVar5 < DAT_000048ec) {
      if (iVar5 < 0x1a0) {
        *DAT_000048f0 = 0;
        goto LAB_00004814;
      }
      uVar4 = FUN_00000114((iVar5 + -0x19f) * 100,0x78);
    }
    else {
      uVar4 = 100;
    }
    *puVar3 = uVar4;
  }
LAB_00004814:
  if (*DAT_000048f4 == '\0') {
    *DAT_000048f8 = 0;
  }
  else if (0x640 < *DAT_000048f8) {
    *DAT_000048f4 = '\0';
  }
  FUN_00005160();
  FUN_0000594c();
  if (*DAT_000048fc == '\0') {
    *DAT_00004900 = 0;
  }
  else if (0x640 < *DAT_00004900) {
    *DAT_000048fc = '\0';
  }
  FUN_00005e9c();
  FUN_00007978();
  uVar6 = *DAT_00004904;
  if (uVar6 < DAT_00004908) {
    uVar6 = uVar6 + 1;
    *DAT_00004904 = uVar6;
  }
  if (999 < uVar6) {
    if ((*DAT_0000490c == '\x01') && (*DAT_00004914 == '\x01')) {
      uVar7 = *DAT_00004910 & 0xffdf;
    }
    else {
      uVar7 = *DAT_00004910 | 0x20;
    }
    *DAT_00004910 = uVar7;
  }
  iVar5 = DAT_0000491c;
  if (uVar6 < DAT_00004908 - 10) {
    if (*DAT_00004918 != '\0') {
      uVar6 = *(uint *)(DAT_0000491c + 4) | 1;
      goto LAB_000048a4;
    }
  }
  else {
    *DAT_00004918 = '\0';
  }
  uVar6 = *(uint *)(iVar5 + 4) & 0xfffffffe;
LAB_000048a4:
  *(uint *)(iVar5 + 4) = uVar6;
  return;
}

/* 0x4920 FUN_00004920 */
void FUN_00004920(void)

{
  short sVar1;
  short *psVar2;
  undefined1 *puVar3;
  int iVar4;
  int iVar5;
  short sVar6;
  int extraout_r2;
  undefined4 in_r3;
  int extraout_r3;
  int iVar7;
  
  iVar7 = DAT_000049e8;
  iVar4 = *(uint *)(DAT_000049e8 + 0x68) + 1;
  iVar5 = *(int *)(DAT_000049e8 + 0x6c) + (uint)(0xfffffffe < *(uint *)(DAT_000049e8 + 0x68));
  *(int *)(DAT_000049e8 + 0x6c) = iVar5;
  *(int *)(iVar7 + 0x68) = iVar4;
  if (iVar4 == 0 && iVar5 == 0) {
    *(undefined4 *)(iVar7 + 0x6c) = 0;
    *(undefined4 *)(iVar7 + 0x68) = 1;
  }
  iVar4 = DAT_000049e8;
  *(short *)(DAT_000049e8 + -0x48) = *(short *)(DAT_000049e8 + -0x48) + 1;
  FUN_0000013c(*(undefined4 *)(iVar7 + 0x68),*(undefined4 *)(iVar7 + 0x6c),10,0,in_r3);
  psVar2 = DAT_000049f0;
  if (extraout_r2 == 0 && extraout_r3 == 0) {
    sVar6 = *DAT_000049ec;
    sVar1 = sVar6 - *DAT_000049f0;
    iVar7 = (int)sVar1;
    *DAT_000049f4 = sVar1;
    *psVar2 = sVar6;
    psVar2 = DAT_000049fc;
    if (extraout_r2 == 0 && extraout_r3 == 0) {
      sVar1 = *(short *)(DAT_000049f8 + 8);
      sVar6 = *DAT_000049fc;
      *DAT_00004a00 = sVar1 - sVar6;
      *psVar2 = sVar1;
      if ((*(int *)(DAT_000049f8 + -0xc) == 0) || (*DAT_00004a04 != '\0')) {
        *(undefined2 *)(iVar4 + -0x4a) = 0;
        goto LAB_000049d4;
      }
      if ((iVar7 <= *DAT_00004a08 * 2) &&
         ((iVar5 = *DAT_00004a08 * -3, iVar5 - iVar7 == 0 || iVar5 < iVar7 &&
          (8 < (short)(sVar1 - sVar6))))) {
        sVar6 = *(short *)(iVar4 + -0x4a) + 1;
        *(short *)(iVar4 + -0x4a) = sVar6;
        *(undefined2 *)(iVar4 + -0x48) = 0;
        if (sVar6 == 1) {
          *DAT_00004a14 = sVar1;
          return;
        }
      }
    }
    puVar3 = DAT_00004a0c;
    if (3 < *(ushort *)(iVar4 + -0x4a)) {
      *(undefined2 *)(iVar4 + -0x4a) = 0;
      *puVar3 = 1;
    }
  }
LAB_000049d4:
  if (DAT_00004a10 < *(ushort *)(iVar4 + -0x48)) {
    *(short *)(iVar4 + -0x48) = (short)DAT_00004a10;
    *(undefined2 *)(iVar4 + -0x4a) = 0;
  }
  return;
}

/* 0x4A18 FUN_00004a18 */
void FUN_00004a18(void)

{
  int iVar1;
  
  FUN_00000d54();
  iVar1 = DAT_00004a40;
  FUN_00009d1c(DAT_00004a40,0,DAT_00004a3c);
  *(undefined4 *)(iVar1 + 0x28) = 1;
  *(uint *)(DAT_00004a44 + 0x18) = *(uint *)(DAT_00004a44 + 0x18) | 4;
  return;
}

/* 0x4A48 FUN_00004a48 */
undefined4 FUN_00004a48(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_00004a74;
  if (DAT_00004a70 < param_1 - 1U) {
    return 1;
  }
  *(uint *)(DAT_00004a74 + 0x14) = param_1 - 1U;
  FUN_00008304(0xffffffff);
  *(undefined4 *)(iVar1 + 0x18) = 0;
  *(undefined4 *)(iVar1 + 0x10) = 7;
  return 0;
}

/* 0x4A78 FUN_00004a78 */
void FUN_00004a78(void)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  undefined4 local_38;
  undefined1 local_34;
  undefined2 local_32;
  undefined2 local_30;
  undefined4 local_2c;
  undefined1 local_23;
  undefined4 local_1c;
  undefined1 local_18;
  undefined4 local_14;
  
  iVar1 = DAT_00004b1c;
  *(uint *)(DAT_00004b1c + 0x3c) = *(uint *)(DAT_00004b1c + 0x3c) | 0x80000;
  *(uint *)(iVar1 + 0x3c) = *(uint *)(iVar1 + 0x3c) | 0x40000;
  *(uint *)(iVar1 + 0x3c) = *(uint *)(iVar1 + 0x3c) | 0x20000;
  *(uint *)(iVar1 + 0x3c) = *(uint *)(iVar1 + 0x3c) | 0x10000;
  iVar2 = DAT_00004b1c;
  puVar3 = (uint *)(DAT_00004b1c + 0x40);
  *puVar3 = *puVar3 | 0x80000;
  *puVar3 = *puVar3 | 0x40000;
  *(uint *)(iVar2 + 0x44) = *(uint *)(iVar2 + 0x44) | 0x4000;
  *puVar3 = *puVar3 | 0x20000;
  *(uint *)(iVar2 + 0x44) = *(uint *)(iVar2 + 0x44) | iVar1 >> 0x13;
  *(uint *)(iVar2 + 0x44) = *(uint *)(iVar2 + 0x44) | iVar1 >> 0x15;
  *(uint *)(iVar1 + 0x3c) = *(uint *)(iVar1 + 0x3c) | (iVar1 >> 0x15) << 6;
  *(uint *)(iVar1 + 0x3c) = *(uint *)(iVar1 + 0x3c) | 1;
  FUN_0000021a(&local_38,0x28);
  local_18 = 0;
  local_14 = DAT_00004b20;
  local_1c = 0x100000;
  local_38 = 7;
  local_34 = 2;
  local_32 = 0;
  local_30 = 0;
  local_2c = 2;
  local_23 = 1;
  FUN_00008fa4(&local_38);
  FUN_00008d74(&local_38);
  FUN_000089f4(&local_38);
  return;
}

/* 0x4B24 FUN_00004b24 */
/* Contrat observé
 * Demande le redémarrage du cœur après synchronisation, puis attend la réinitialisation.
 */

/* 0x4B64 FUN_00004b64 */
void FUN_00004b64(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = DAT_00004b88;
  iVar1 = DAT_00004b84;
  *(uint *)(DAT_00004b84 + 0x28) = *(uint *)(DAT_00004b84 + 0x28) & DAT_00004b88;
  uVar3 = DAT_00004b8c;
  *(uint *)(iVar1 + 0x28) = *(uint *)(iVar1 + 0x28) & DAT_00004b8c;
  *(uint *)(iVar1 + 0x2c) = *(uint *)(iVar1 + 0x2c) & uVar2;
  *(uint *)(iVar1 + 0x2c) = *(uint *)(iVar1 + 0x2c) & uVar3;
  return;
}

/* 0x4B90 FUN_00004b90 */
undefined4 FUN_00004b90(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 local_c;
  
  uVar4 = (param_1 & 0x3fff) >> 6;
  uVar2 = (param_1 & 0xffff) >> 6 & 0x300;
  iVar3 = uVar4 * 2;
  iVar5 = (0xff - uVar4) * 2;
  if (uVar2 == 0) {
    local_c = CONCAT22(-*(short *)(DAT_00004bfc + iVar3),-*(short *)(DAT_00004bfc + iVar5));
  }
  else if (uVar2 == 0x100) {
    local_c = CONCAT22(-*(short *)(DAT_00004bfc + iVar5),*(undefined2 *)(DAT_00004bfc + iVar3));
  }
  else {
    if (uVar2 == 0x200) {
      local_c._2_2_ = *(undefined2 *)(DAT_00004bfc + iVar3);
      sVar1 = *(short *)(DAT_00004bfc + iVar5);
    }
    else {
      if (uVar2 != 0x300) {
        return param_4;
      }
      local_c._2_2_ = *(undefined2 *)(DAT_00004bfc + iVar5);
      sVar1 = -*(short *)(DAT_00004bfc + iVar3);
    }
    local_c = CONCAT22(local_c._2_2_,sVar1);
  }
  return local_c;
}

/* 0x4C00 IRQ_29 */
/* Contrat observé
 * Acquitte les événements de la première voie série et remet un octet au parseur RX.
 */

/* 0x4DD8 IRQ_30 */
/* Contrat observé
 * Acquitte les événements de la seconde voie série et remet un octet au parseur RX.
 */

/* 0x5160 FUN_00005160 */
/* Contrat observé
 * Traite la file RX de la première voie, puis met à jour les états applicatifs.
 */

/* 0x5940 FUN_00005940 */
void FUN_00005940(undefined4 param_1)

{
  *(undefined4 *)(DAT_00005948 + 4) = param_1;
  return;
}

/* 0x594C FUN_0000594c */
/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x0000597e) */
/* WARNING: Removing unreachable block (ram,0x0000597e) */

void FUN_0000594c(void)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = (uint)*(byte *)(DAT_00005d30 + 0xc);
                    /* WARNING: Could not recover jumptable at 0x0000597e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (DAT_00005982 <= uVar2) {
    uVar2 = (uint)DAT_00005982;
  }
  iVar1 = (uint)*(byte *)(uVar2 + 0x5983) * 2;
  (*(code *)(iVar1 + 0x5983))
            (*DAT_00005d38,DAT_00005d38[1],*DAT_00005d38 - *(int *)(DAT_00005d30 + 0x38),iVar1,
             (uint)*DAT_00005d34 * 0x96,*DAT_00005d34 + 1 & 0xff);
  return;
}

/* 0x5D80 FUN_00005d80 */
void FUN_00005d80(void)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  undefined4 in_r3;
  uint uVar8;
  
  iVar3 = DAT_00005e28;
  pbVar2 = DAT_00005e1c;
  uVar4 = (uint)*DAT_00005e1c;
  if (uVar4 != *DAT_00005e20) {
    uVar8 = *DAT_00005e24;
    uVar6 = DAT_00005e24[1];
    if ((uint)(uVar8 - *(uint *)(DAT_00005e28 + 0x28) < 0x1b1) <=
        -((uVar6 - *(int *)(DAT_00005e28 + 0x2c)) - (uint)(uVar8 < *(uint *)(DAT_00005e28 + 0x28))))
    {
      bVar1 = *(byte *)(DAT_00005e2c + uVar4 * 0x96);
      *(byte *)(DAT_00005e28 + 10) = bVar1;
      uVar7 = (uint)*(byte *)(iVar3 + 0xb);
      if (uVar7 < bVar1 + 1) {
        uVar6 = *(uint *)(iVar3 + 0x30);
        iVar5 = *(int *)(iVar3 + 0x34);
        if ((uint)-iVar5 < (uint)(uVar6 < 9)) {
          *(uint *)(iVar3 + 0x30) = uVar6 + 1;
          *(uint *)(iVar3 + 0x34) = iVar5 + (uint)(0xfffffffe < uVar6);
          return;
        }
        if (-1 < *(int *)(DAT_00005e30 + 0x28) << 0x11) {
          FUN_00005940(*(undefined1 *)(uVar4 * 0x96 + DAT_00005e2c + uVar7),uVar6,uVar7,
                       -(uint)(uVar6 >= 9) - iVar5,in_r3);
          *(char *)(iVar3 + 0xb) = *(char *)(iVar3 + 0xb) + '\x01';
          *(undefined4 *)(iVar3 + 0x30) = 0;
          *(undefined4 *)(iVar3 + 0x34) = 0;
          return;
        }
      }
      else {
        *(undefined1 *)(iVar3 + 0xb) = 1;
        *(undefined4 *)(iVar3 + 0x30) = 0xb;
        *(uint *)(iVar3 + 0x28) = uVar8;
        *(undefined4 *)(iVar3 + 0x34) = 0;
        *(uint *)(iVar3 + 0x2c) = uVar6;
        *pbVar2 = (byte)(uVar4 + 1);
        if (2 < (uVar4 + 1 & 0xff)) {
          *pbVar2 = 0;
        }
      }
    }
  }
  return;
}

/* 0x5E34 FUN_00005e34 */
void FUN_00005e34(void)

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
  
  uVar1 = DAT_00005e94;
  local_98 = 2;
  local_97 = 0;
  local_96 = 0;
  local_95 = 0;
  local_94 = 0;
  local_93 = 0;
  local_92 = 2;
  FUN_00008780(DAT_00005e94,0x40,&local_98);
  FUN_00008780(uVar1,0x80,&local_98);
  iVar2 = DAT_00005e98;
  local_90[1] = 0x4b00;
  local_90[0] = DAT_00005e98;
  local_90[2] = 0;
  local_84 = 0;
  FUN_00009908(local_90);
  FUN_00008348(0x1d,5);
  FUN_000082ec(0x1d);
  *(uint *)(iVar2 + 0x2c) = *(uint *)(iVar2 + 0x2c) | iVar2 >> 0x14;
  return;
}

/* 0x5E9C FUN_00005e9c */
/* Contrat observé
 * Traite la seconde file RX et distribue les trames validées. La passe Ghidra ciblée a levé le délai du premier passage. Les effets observés sont décrits dans le rapport et le pseudo-C annoté.
 */
