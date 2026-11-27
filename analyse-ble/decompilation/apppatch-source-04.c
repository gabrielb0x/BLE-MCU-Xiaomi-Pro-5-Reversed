/* Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015
 * AppPatch | 0x008137BA à 0x008152D2
 * Relevé de décompilation C en ordre d'adresse.
 * Les références externes et les types reconstruits demandent
 * les images et les observations de l'analyse pour interprétation.
 * Voir README.md, index-routines.tsv et ../pseudo-source-ble.c.
 */

#include <stdbool.h>
#include <stdint.h>

/* Entree 0x008137BA | offset 0x057BA | 18 octets identifies
 * FUN_008137ba
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 */
void FUN_008137ba(void)
{
  int iVar1;

  iVar1 = DAT_008139d0;
  *(uint8_t *)(DAT_008139d0 + 9) = 0;
  *(uint8_t *)(iVar1 + 0xb) = 0;
  *(uint8_t *)(iVar1 + 0xd) = 0;
  *(uint8_t *)(iVar1 + 8) = 0;
  *(uint8_t *)(iVar1 + 10) = 0;
  *(uint8_t *)(iVar1 + 0xc) = 0;
  return;
}

/* Entree 0x008137CC | offset 0x057CC | 122 octets identifies
 * FUN_008137cc
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_008137cc(void)
{
  int iVar1;
  uint8_t bVar2;

  iVar1 = DAT_008139d0;
  if (*(char *)(DAT_008139d0 + 8) == '\0') {
    appel_protege_abstrait();
    *(uint8_t *)(iVar1 + 9) = 0;
    *(uint8_t *)(iVar1 + 8) = 1;
    *(uint8_t *)(iVar1 + 10) = 0;
    *(uint8_t *)(iVar1 + 0xb) = 0;
    FUN_0081e0b4("[I] : charge state: save mile info.");
  }
  if ((*(char *)(iVar1 + 8) == '\x01') && (*(char *)(iVar1 + 10) == '\0')) {
    bVar2 = *(char *)(iVar1 + 9) + 1;
    *(uint8_t *)(iVar1 + 9) = bVar2;
    if (bVar2 < 5) {
      return;
    }
    appel_protege_abstrait();
    *(uint8_t *)(iVar1 + 9) = 0;
    *(uint8_t *)(iVar1 + 10) = 1;
    *(uint8_t *)(iVar1 + 0xb) = 0;
    *(uint8_t *)(iVar1 + 0xc) = 0;
    *(uint8_t *)(iVar1 + 0xd) = 0;
    FUN_0081e0b4("[I] : charge state: clear save mile info.");
  }
  if (((*(char *)(iVar1 + 10) == '\x01') && (*(char *)(iVar1 + 0xc) == '\0')) &&
     (bVar2 = *(char *)(iVar1 + 0xb) + 1, *(uint8_t *)(iVar1 + 0xb) = bVar2, 4 < bVar2)) {
    appel_protege_abstrait();
    *(uint8_t *)(iVar1 + 0xb) = 0;
    *(uint8_t *)(iVar1 + 0xc) = 1;
    FUN_0081e0b4("[I] : charge state: read save mile info.");
    return;
  }
  return;
}

/* Entree 0x00813846 | offset 0x05846 | 90 octets identifies
 * FUN_00813846
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 */
void FUN_00813846(int argument_1)
{
  int iVar1;
  int iVar2;
  uint32_t uVar3;

  iVar2 = DAT_00813ad0;
  uVar3 = 0;
  do {
    iVar1 = uVar3 * 8;
    uVar3 = uVar3 + 1 & 0xff;
    *(uint8_t *)(iVar2 + iVar1 + 1) = 0;
  } while (uVar3 < 0x15);
  uVar3 = 0;
  if (argument_1 != 0) {
    if (argument_1 != 1) {
      if (argument_1 == 2) {
        uVar3 = 0xc;
        do {
          iVar1 = uVar3 * 8;
          uVar3 = uVar3 + 1 & 0xff;
          *(uint8_t *)(iVar2 + iVar1 + 1) = 1;
        } while (uVar3 < 0x15);
        return;
      }
      if (argument_1 == 3) {
        uVar3 = 0;
        do {
          iVar1 = uVar3 * 8;
          uVar3 = uVar3 + 1 & 0xff;
          *(uint8_t *)(iVar2 + iVar1 + 1) = 1;
        } while (uVar3 < 0xb);
      }
    }
    return;
  }
  do {
    iVar1 = uVar3 * 8;
    uVar3 = uVar3 + 1 & 0xff;
    *(uint8_t *)(iVar2 + iVar1 + 1) = 1;
  } while (uVar3 < 0x15);
  return;
}

/* Entree 0x008138A0 | offset 0x058A0 | 30 octets identifies
 * FUN_008138a0
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 */
void FUN_008138a0(uint32_t argument_1,uint8_t argument_2,uint8_t argument_3,uint8_t argument_4,
                 uint8_t argument_5)
{
  int iVar1;

  if (argument_1 < 0x15) {
    iVar1 = DAT_00813ad0 + argument_1 * 8;
    *(uint8_t *)(iVar1 + 1) = argument_2;
    *(uint8_t *)(iVar1 + 2) = argument_3;
    *(uint8_t *)(iVar1 + 3) = 0;
    *(uint8_t *)(iVar1 + 4) = argument_4;
    *(uint8_t *)(iVar1 + 5) = argument_5;
    *(uint16_t *)(iVar1 + 6) = 0;
  }
  return;
}

/* Entree 0x00813984 | offset 0x05984 | 270 octets identifies
 * FUN_00813984
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 */
void FUN_00813984(void)
{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint32_t in_fpscr;
  float fVar5;
  uint32_t uVar6;
  float fVar7;
  uint32_t uVar8;

  iVar4 = DAT_00813ad0;
  iVar3 = DAT_008139d8;
  if (*(char *)(DAT_008139d8 + 4) != '\x02') {
    FUN_00813846(0);
    *(uint8_t *)(iVar4 + 0x39) = 0;
    *(uint8_t *)(iVar4 + 0x79) = 0;
    *(uint8_t *)(iVar4 + 0xa1) = 0;
    *(uint8_t *)(iVar4 + 0x81) = 0;
    iVar2 = DAT_008139d0;
    *(uint8_t *)(iVar4 + 0x89) = 0;
    *(uint8_t *)(iVar4 + 0x59) = 0;
    if (*(char *)(iVar2 + 5) != '\0') {
      FUN_008138a0(6,2,0,0xf,0x14);
    }
    *(uint8_t *)(iVar3 + 4) = 2;
  }
  iVar3 = FUN_00812bc0();
  if (iVar3 == 0) {
    *(uint8_t *)(iVar4 + 0x61) = 1;
  }
  else {
    *(uint8_t *)(iVar4 + 0x61) = 0;
  }
  iVar3 = DAT_00813ad0;
  if (*(char *)(DAT_00813ed8 + 5) == '\x04') {
    cVar1 = *(char *)(DAT_00813edc + 0x2e);
  }
  else {
    cVar1 = *(char *)(DAT_00813edc + 0x2d);
  }
  fVar5 = 1.0;
  if (cVar1 == '\0') {
    fVar5 = DAT_00813ad4;
  }
  fVar7 = (float)VectorUnsignedToFloat
                           ((uint32_t)*(uint16_t *)(DAT_008139dc + 0x12),(uint8_t)(in_fpscr >> 0x16) & 3);
  uVar8 = VectorFloatToUnsigned((fVar7 * fVar5) / DAT_00813ad8,3);
  uVar6 = VectorFloatToUnsigned((fVar7 * fVar5) / 10.0,3);
  if (cVar1 != '\0') {
    *(uint8_t *)(DAT_00813ad0 + 0x99) = 0;
    *(uint8_t *)(iVar3 + 0x91) = 1;
  }
  else {
    *(uint8_t *)(DAT_00813ad0 + 0x91) = 0;
    *(uint8_t *)(iVar3 + 0x99) = 1;
  }
  *(uint8_t *)(iVar3 + 0x98) = 0x80;
  *(uint8_t *)(iVar3 + 0x90) = 0x80;
  iVar4 = DAT_008139d8 + 7;
  if ((uVar8 & 0xff) == 0) {
    *(uint8_t *)(iVar3 + 0x70) = 0;
  }
  else {
    *(uint8_t *)(iVar3 + 0x70) = *(uint8_t *)(iVar4 + (uVar8 & 0xff));
  }
  *(uint8_t *)(iVar3 + 0x68) = *(uint8_t *)(iVar4 + (uVar6 & 0xff) % 10);
  return;
}

/* Entree 0x00813B14 | offset 0x05B14 | 52 octets identifies
 * FUN_00813b14
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 */
void FUN_00813b14(void)
{
  int iVar1;
  int iVar2;

  if (*(char *)(DAT_00813ee0 + 1) != '\x04') {
    *(uint8_t *)(DAT_00813ee0 + 1) = 4;
    FUN_00813846(1);
    iVar2 = DAT_00813ee4;
    *(uint8_t *)(DAT_00813ee4 + 9) = 1;
    *(uint8_t *)(iVar2 + 0x71) = 1;
    *(uint8_t *)(iVar2 + 0x69) = 1;
    iVar1 = DAT_00813ee0;
    *(uint8_t *)(iVar2 + 0x70) = *(uint8_t *)(DAT_00813ee0 + 2);
    *(uint8_t *)(iVar2 + 0x68) = *(uint8_t *)(iVar1 + 3);
  }
  return;
}

/* Entree 0x00813B48 | offset 0x05B48 | 202 octets identifies
 * FUN_00813b48
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 */
void FUN_00813b48(void)
{
  uint8_t bVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint32_t uVar5;
  int iVar6;
  char *pcVar7;
  uint32_t uVar8;
  uint32_t extraout_r12;
  uint32_t unaff_lr;

  iVar4 = DAT_00813ee4;
  iVar3 = DAT_00813edc;
  if (*(char *)(DAT_00813ee0 + 1) != '\x05') {
    *(uint8_t *)(DAT_00813ee0 + 1) = 5;
    FUN_00813846(3);
    iVar6 = DAT_00813ee8;
    *(uint8_t *)(DAT_00813ee8 + 0x15) = *(uint8_t *)(iVar3 + 0x2d);
    *(uint8_t *)(iVar6 + 0x16) = *(uint8_t *)(iVar3 + 0x2e);
    *(uint8_t *)(iVar4 + 0x58) = 0x80;
    FUN_008138a0(0xb,2,0,0xf,0x14);
    FUN_008138a0(0x10,2,0,0xf,0x14);
    FUN_008138a0(0x11,2,0,0xf,0x14);
    *(uint8_t *)(iVar4 + 0x91) = 0;
    *(uint8_t *)(iVar4 + 0x99) = 0;
    *(uint8_t *)(iVar4 + 0x39) = 0;
  }
  pcVar7 = DAT_00813eec;
  bVar1 = *(uint8_t *)(iVar3 + 0x2c);
  *(uint8_t *)(iVar4 + 0x98) = 0x80;
  uVar8 = bVar1 & 0xf;
  *(uint8_t *)(iVar4 + 0x90) = 0x80;
  if (*pcVar7 != '\0') {
    *pcVar7 = '\0';
    FUN_008138a0(0xc,2,1,100,0);
    uVar8 = extraout_r12;
  }
  iVar6 = DAT_00813ee0 + 4;
  *(uint8_t *)(iVar4 + 0x80) = *(uint8_t *)(iVar6 + uVar8);
  *(uint8_t *)(iVar4 + 0x88) = *(uint8_t *)(iVar6 + (uint32_t)(bVar1 >> 4));
  if (*(char *)(DAT_00813ed8 + 5) == '\x04') {
    cVar2 = *(char *)(iVar3 + 0x2e);
    pcVar7 = (char *)(DAT_00813ee8 + 0x16);
  }
  else {
    cVar2 = *(char *)(iVar3 + 0x2d);
    pcVar7 = (char *)(DAT_00813ee8 + 0x15);
  }
  if (*pcVar7 != cVar2) {
    *pcVar7 = cVar2;
    if (cVar2 == '\0') {
      *(uint8_t *)(DAT_00813ad0 + 0x91) = 0;
      uVar5 = 0x13;
    }
    else {
      *(uint8_t *)(DAT_00813ad0 + 0x99) = 0;
      uVar5 = 0x12;
    }
    FUN_008138a0(uVar5,2,1,100,0,unaff_lr);
  }
  return;
}

/* Entree 0x00813C18 | offset 0x05C18 | 602 octets identifies
 * FUN_00813c18
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_00813c18(void)
{
  uint8_t bVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint8_t uVar5;
  uint8_t uVar6;
  uint32_t uVar7;
  int iVar8;
  char *pcVar9;
  int extraout_r2;
  uint32_t uVar10;
  uint32_t uVar11;
  uint32_t uVar12;
  uint32_t uVar13;
  uint32_t unaff_lr;

  iVar3 = DAT_00813ee4;
  iVar8 = DAT_00813ee0;
  uVar11 = 0;
  bVar1 = *(uint8_t *)(DAT_00813edc + 0x2c);
  uVar10 = (uint32_t)bVar1;
  uVar5 = 0;
  if (*(char *)(DAT_00813ee0 + 1) != '\b') {
    FUN_00813846(1);
    *(uint8_t *)(iVar8 + 1) = 8;
    iVar8 = DAT_00813edc;
    *(uint8_t *)(iVar3 + 9) = 1;
    iVar4 = DAT_00813ee8;
    *(uint8_t *)(iVar3 + 0x39) = 1;
    *(uint8_t *)(iVar4 + 0x17) = *(uint8_t *)(iVar8 + 0x2d);
    *(uint8_t *)(iVar4 + 0x18) = *(uint8_t *)(iVar8 + 0x2e);
  }
  iVar4 = DAT_00813ef0;
  iVar8 = DAT_00813ee8;
  if (*(char *)(DAT_00813ef0 + 0x24) == '\x01') {
    if (*(char *)(DAT_00813ee8 + 0x19) == '\0') {
      *(uint8_t *)(DAT_00813ee8 + 0x19) = 1;
      FUN_008137cc();
      *(uint8_t *)(iVar8 + 0xe) = 1;
      FUN_00813846(3);
      *(uint8_t *)(iVar3 + 0x11) = 0;
      *(uint8_t *)(iVar3 + 0x49) = 0;
      *(uint8_t *)(iVar3 + 0x51) = 0;
      *(uint8_t *)(iVar3 + 0x41) = 0;
    }
    uVar7 = (uint32_t)*(uint8_t *)(iVar4 + 1);
    if (uVar7 < 100) {
      uVar13 = uVar7 / 10;
      uVar12 = uVar7 % 10;
    }
    else {
      uVar7 = 100;
      uVar5 = *(uint8_t *)(DAT_00813ee0 + -3);
      uVar13 = 0;
      uVar12 = 0;
      uVar11 = 5;
    }
    if (uVar7 - 0x50 < 0x14) {
      uVar11 = 4;
    }
    else if (uVar7 - 0x3c < 0x14) {
      uVar11 = 3;
    }
    else if (uVar7 - 0x28 < 0x14) {
      uVar11 = 2;
    }
    else if (uVar7 - 0x14 < 0x14) {
      uVar11 = 1;
    }
    else if (uVar7 < 0x14) {
      uVar11 = 0;
    }
    uVar6 = FUN_0081a858(uVar11);
    *(uint8_t *)(iVar3 + 0x20) = uVar6;
    iVar8 = DAT_00813ee0 + 4;
    if (uVar10 != 0) {
      if ((((uVar10 != 0x45) && (uVar10 != 0x54)) && (uVar10 != 0x55)) &&
         ((uVar10 != 0x56 && (uVar10 != 0x57)))) {
        *(uint8_t *)(iVar3 + 0x69) = 0;
        *(uint8_t *)(iVar3 + 0x71) = 0;
        *(uint8_t *)(iVar3 + 0x79) = 0;
        *(uint8_t *)(iVar3 + 0xa1) = 0;
        *(uint8_t *)(iVar3 + 0x81) = 1;
        *(uint8_t *)(iVar3 + 0x89) = 1;
        *(uint8_t *)(iVar3 + 0x59) = 1;
        *(uint8_t *)(iVar3 + 0x19) = 1;
        *(uint8_t *)(iVar3 + 0x29) = 1;
        *(uint8_t *)(iVar3 + 0x58) = 0x80;
        *(uint8_t *)(iVar3 + 0x80) = *(uint8_t *)(iVar8 + (uVar10 & 0xf));
        *(uint8_t *)(iVar3 + 0x88) = *(uint8_t *)(iVar8 + (uint32_t)(bVar1 >> 4));
        goto LAB_00813c7e;
      }
      *(uint8_t *)(iVar3 + 0x30) = 0x40;
      *(uint8_t *)(iVar3 + 0x31) = 1;
    }
    *(uint8_t *)(iVar3 + 0x69) = 1;
    *(uint8_t *)(iVar3 + 0x71) = 1;
    *(uint8_t *)(iVar3 + 0x79) = 1;
    *(uint8_t *)(iVar3 + 0xa1) = 1;
    *(uint8_t *)(iVar3 + 0x81) = 0;
    *(uint8_t *)(iVar3 + 0x89) = 0;
    *(uint8_t *)(iVar3 + 0xa0) = 0x80;
    *(uint8_t *)(iVar3 + 0x59) = 0;
    *(uint8_t *)(iVar3 + 0x68) = *(uint8_t *)(iVar8 + uVar12);
    *(uint8_t *)(iVar3 + 0x70) = *(uint8_t *)(iVar8 + uVar13);
    *(uint8_t *)(iVar3 + 0x78) = uVar5;
    *(uint8_t *)(iVar3 + 0x98) = 0x80;
    *(uint8_t *)(iVar3 + 0x90) = 0x80;
  }
  else if (*(char *)(DAT_00813ee8 + 0x19) != '\0') {
    *(uint8_t *)(DAT_00813ee8 + 0x19) = 0;
    FUN_008137ba();
    *(uint8_t *)(extraout_r2 + 0xe) = 0;
    FUN_00813846(1);
    *(uint8_t *)(iVar3 + 9) = 1;
    *(uint8_t *)(iVar3 + 0x39) = 1;
  }
LAB_00813c7e:
  uVar5 = appel_protege_abstrait();
  pcVar9 = DAT_00813ef4;
  *(uint8_t *)(iVar3 + 0x38) = uVar5;
  if (*pcVar9 != '\0') {
    if (*(char *)(iVar3 + 0x39) == '\0') {
      *pcVar9 = '\0';
      *(uint8_t *)(iVar3 + 0x39) = 1;
    }
    else if (*(char *)(iVar3 + 0x39) == '\x01') {
      FUN_008138a0(7,2,2,10,10);
    }
  }
  if (*(char *)(DAT_00813ee8 + 2) != '\0') {
    *(uint8_t *)(DAT_00813ee8 + 2) = 0;
    FUN_008138a0(2,2,1,100,0);
  }
  *(uint8_t *)(iVar3 + 0x98) = 0x80;
  *(uint8_t *)(iVar3 + 0x90) = 0x80;
  if (*(char *)(DAT_00813ed8 + 5) == '\x04') {
    cVar2 = *(char *)(DAT_00813edc + 0x2e);
    pcVar9 = (char *)(DAT_00813ee8 + 0x18);
  }
  else {
    cVar2 = *(char *)(DAT_00813edc + 0x2d);
    pcVar9 = (char *)(DAT_00813ee8 + 0x17);
  }
  if (*pcVar9 != cVar2) {
    *pcVar9 = cVar2;
    if (cVar2 == '\0') {
      *(uint8_t *)(DAT_00813ad0 + 0x91) = 0;
      uVar11 = 0x13;
    }
    else {
      *(uint8_t *)(DAT_00813ad0 + 0x99) = 0;
      uVar11 = 0x12;
    }
    FUN_008138a0(uVar11,2,1,100,0,unaff_lr);
  }
  return;
}

/* Entree 0x00813E3E | offset 0x05E3E | 276 octets identifies
 * FUN_00813e3e
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 */
void FUN_00813e3e(void)
{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint8_t uVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  char *pcVar8;
  uint32_t uVar9;
  uint32_t uVar10;
  uint8_t uVar11;
  uint8_t extraout_r12;
  uint32_t unaff_lr;

  iVar3 = DAT_00813ee4;
  iVar2 = DAT_00813edc;
  uVar10 = 0;
  uVar5 = 0;
  uVar11 = 0x80;
  if (*(char *)(DAT_00813ee0 + 1) != '\a') {
    *(uint8_t *)(DAT_00813ee0 + 1) = 7;
    FUN_00813846(3);
    *(uint8_t *)(iVar3 + 0x39) = 0;
    *(uint8_t *)(iVar3 + 0x69) = 1;
    *(uint8_t *)(iVar3 + 0x71) = 1;
    *(uint8_t *)(iVar3 + 0x79) = 1;
    *(uint8_t *)(iVar3 + 0xa1) = 1;
    iVar4 = DAT_00813ee8;
    *(uint8_t *)(iVar3 + 0xa0) = extraout_r12;
    *(uint8_t *)(iVar4 + 0x1a) = *(uint8_t *)(iVar2 + 0x2d);
    *(uint8_t *)(iVar4 + 0x1b) = *(uint8_t *)(iVar2 + 0x2e);
    uVar11 = extraout_r12;
  }
  iVar4 = DAT_00814290;
  uVar6 = (uint32_t)*(uint8_t *)(DAT_00813ef0 + 1);
  if (uVar6 < 100) {
    uVar7 = uVar6 / 10;
    uVar9 = uVar6 % 10;
  }
  else {
    uVar6 = 100;
    uVar10 = 5;
    uVar5 = *(uint8_t *)(DAT_00813ee0 + -3);
    uVar7 = 0;
    uVar9 = 0;
  }
  if (uVar6 - 0x50 < 0x14) {
    uVar10 = 4;
  }
  else if (uVar6 - 0x3c < 0x14) {
    uVar10 = 3;
  }
  else if (uVar6 - 0x28 < 0x14) {
    uVar10 = 2;
  }
  else if (uVar6 - 0x14 < 0x14) {
    uVar10 = 1;
  }
  else if (uVar6 < 0x14) {
    uVar10 = 0;
  }
  *(uint8_t *)(iVar3 + 0x68) = *(uint8_t *)(DAT_00814290 + uVar9);
  *(uint8_t *)(iVar3 + 0x70) = *(uint8_t *)(iVar4 + uVar7);
  *(uint8_t *)(iVar3 + 0x78) = uVar5;
  *(uint8_t *)(iVar3 + 0x98) = uVar11;
  *(uint8_t *)(iVar3 + 0x90) = uVar11;
  uVar5 = FUN_0081a858(uVar10);
  pcVar8 = DAT_00814294;
  *(uint8_t *)(iVar3 + 0x20) = uVar5;
  if (*pcVar8 != '\0') {
    *pcVar8 = '\0';
    FUN_008138a0(0xc,2,1,100,0);
  }
  if (*(char *)(DAT_00814298 + 5) == '\x04') {
    cVar1 = *(char *)(iVar2 + 0x2e);
    pcVar8 = DAT_0081429c + 1;
  }
  else {
    cVar1 = *(char *)(iVar2 + 0x2d);
    pcVar8 = DAT_0081429c;
  }
  if (*pcVar8 != cVar1) {
    *pcVar8 = cVar1;
    if (cVar1 == '\0') {
      *(uint8_t *)(DAT_00813ad0 + 0x91) = 0;
      uVar10 = 0x13;
    }
    else {
      *(uint8_t *)(DAT_00813ad0 + 0x99) = 0;
      uVar10 = 0x12;
    }
    FUN_008138a0(uVar10,2,1,100,0,unaff_lr);
  }
  return;
}

/* Entree 0x00813F72 | offset 0x05F72 | 110 octets identifies
 * FUN_00813f72
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 */
void FUN_00813f72(void)
{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint32_t uVar5;
  char *pcVar6;
  uint32_t unaff_lr;

  iVar4 = DAT_008142a4;
  iVar3 = DAT_008142a0;
  if (*(char *)(DAT_00814290 + -3) != '\x06') {
    *(uint8_t *)(DAT_00814290 + -3) = 6;
    FUN_00813846(3);
    *(uint8_t *)(iVar3 + 0x39) = 0;
    *(uint8_t *)(iVar3 + 0x71) = 1;
    *(uint8_t *)(iVar3 + 0x70) = *(uint8_t *)(DAT_00814290 + -6);
    iVar2 = DAT_0081429c;
    *(uint8_t *)(DAT_0081429c + 2) = *(uint8_t *)(iVar4 + 0x2d);
    *(uint8_t *)(iVar2 + 3) = *(uint8_t *)(iVar4 + 0x2e);
  }
  *(uint8_t *)(iVar3 + 0x98) = 0x80;
  *(uint8_t *)(iVar3 + 0x90) = 0x80;
  if (*(char *)(DAT_00814298 + 5) == '\x04') {
    cVar1 = *(char *)(iVar4 + 0x2e);
    pcVar6 = (char *)(DAT_0081429c + 3);
  }
  else {
    cVar1 = *(char *)(iVar4 + 0x2d);
    pcVar6 = (char *)(DAT_0081429c + 2);
  }
  if (*pcVar6 != cVar1) {
    *pcVar6 = cVar1;
    if (cVar1 == '\0') {
      *(uint8_t *)(DAT_00813ad0 + 0x91) = 0;
      uVar5 = 0x13;
    }
    else {
      *(uint8_t *)(DAT_00813ad0 + 0x99) = 0;
      uVar5 = 0x12;
    }
    FUN_008138a0(uVar5,2,1,100,0,unaff_lr);
  }
  return;
}

/* Entree 0x00813FE0 | offset 0x05FE0 | 168 octets identifies
 * FUN_00813fe0
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 */
uint32_t FUN_00813fe0(void)
{
  uint16_t uVar1;
  int iVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uint8_t *pbVar5;

  iVar2 = DAT_0081429c;
  uVar3 = 0;
  uVar4 = (uint32_t)*(uint8_t *)(DAT_008142a8 + 1);
  if (uVar4 - 0x51 < 0x14) {
    uVar3 = 4;
  }
  else if (uVar4 - 0x3d < 0x14) {
    uVar3 = 3;
  }
  else if (uVar4 - 0x29 < 0x14) {
    uVar3 = 2;
  }
  else if (uVar4 - 0x15 < 0x14) {
    uVar3 = 1;
  }
  else if ((9 < uVar4 - 0xb) && (uVar4 < 0xb)) {
    uVar3 = 5;
  }
  pbVar5 = (uint8_t *)(DAT_0081429c + -0x1a);
  if (*(char *)(DAT_0081429c + -0x19) == '\0') {
    if (0x18 < *pbVar5) {
      *pbVar5 = 0;
      *(uint8_t *)(iVar2 + -0x19) = 1;
      goto LAB_00814032;
    }
    *pbVar5 = *pbVar5 + 1;
    *(uint8_t *)(iVar2 + -0x19) = 0;
  }
  else if (*(char *)(DAT_0081429c + -0x19) == '\x01') goto LAB_00814032;
  uVar3 = 4;
LAB_00814032:
  switch(uVar3) {
  case 0:
    goto switchD_0081a820_caseD_0;
  case 1:
    return 5;
  case 2:
    return 0xd;
  case 3:
    return 0x1d;
  case 4:
    return 0x3d;
  case 5:
    uVar1 = *DAT_0081a930;
    if (uVar1 < 0x23) {
      *DAT_0081a930 = uVar1 + 1;
      if (0xe < (uint16_t)(uVar1 + 1)) {
        return 0;
      }
    }
    else {
      *DAT_0081a930 = 0;
    }
switchD_0081a820_caseD_0:
    return 2;
  default:
    return 0;
  }
}

/* Entree 0x0081404E | offset 0x0604E | 166 octets identifies
 * FUN_0081404e
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_0081404e(void)
{
  char cVar1;
  int iVar2;
  uint8_t bVar3;
  uint8_t uVar4;
  int iVar5;
  int iVar6;
  uint8_t *puVar7;

  iVar6 = DAT_0081429c;
  cVar1 = *(char *)(DAT_008142a4 + 0x2c);
  puVar7 = (uint8_t *)(DAT_00814290 + -4);
  if (*(char *)(DAT_008142a4 + 0x10) == '\x01') {
    FUN_00816092();
    uVar4 = 8;
  }
  else {
    if (*(char *)(DAT_0081429c + -0x16) != '\0') {
      bVar3 = *(char *)(DAT_0081429c + 4) + 1;
      *(uint8_t *)(DAT_0081429c + 4) = bVar3;
      if (bVar3 < 100) {
        return;
      }
      *(uint8_t *)(iVar6 + 4) = 0;
      *(uint8_t *)(iVar6 + -0x16) = 0;
      return;
    }
    iVar5 = appel_protege_abstrait();
    iVar2 = DAT_008142a0;
    if (iVar5 == 0) {
      if (cVar1 != '\0') {
        if ((((cVar1 != 'E') && (cVar1 != 'T')) && (cVar1 != 'U')) &&
           ((cVar1 != 'V' && (cVar1 != 'W')))) {
          *puVar7 = 5;
          *(uint8_t *)(iVar2 + 0x30) = 0;
          *(uint8_t *)(iVar2 + 0x58) = 0x80;
          return;
        }
        *(uint8_t *)(iVar6 + -0x15) = 1;
        *(uint8_t *)(iVar2 + 0x30) = 0x40;
      }
      if (*(char *)(DAT_008142a8 + 0x24) == '\x01') {
        *puVar7 = 7;
        FUN_008137cc();
        *(uint8_t *)(iVar6 + -0xc) = 1;
        return;
      }
      FUN_008137ba();
      *(uint8_t *)(iVar6 + -0xc) = 0;
      iVar6 = appel_protege_abstrait();
      if (iVar6 == 0) {
        uVar4 = 2;
      }
      else {
        uVar4 = 6;
      }
    }
    else {
      uVar4 = 4;
    }
  }
  *puVar7 = uVar4;
  return;
}

/* Entree 0x008140F4 | offset 0x060F4 | 72 octets identifies
 * FUN_008140f4
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_008140f4(void)
{
  int iVar1;
  uint8_t *puVar2;
  uint8_t uVar3;

  appel_protege_abstrait();
  uVar3 = appel_protege_abstrait();
  iVar1 = DAT_008142a0;
  *(uint8_t *)(DAT_008142a0 + 8) = uVar3;
  uVar3 = appel_protege_abstrait();
  *(uint8_t *)(iVar1 + 0x28) = uVar3;
  uVar3 = appel_protege_abstrait();
  *(uint8_t *)(iVar1 + 0x10) = uVar3;
  uVar3 = appel_protege_abstrait();
  puVar2 = DAT_008142ac;
  *(uint8_t *)(iVar1 + 0x18) = uVar3;
  *(uint8_t *)(iVar1 + 0x60) = *puVar2;
  uVar3 = FUN_00813fe0();
  *(uint8_t *)(iVar1 + 0x20) = uVar3;
  *(uint8_t *)(iVar1 + 0x40) = puVar2[2];
  *(uint8_t *)(iVar1 + 0x48) = puVar2[8];
  *(uint8_t *)(iVar1 + 0x50) = puVar2[7];
  return;
}

/* Entree 0x0081413C | offset 0x0613C | 406 octets identifies
 * FUN_0081413c
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 */
void FUN_0081413c(void)
{
  uint8_t bVar1;
  uint8_t bVar2;
  uint8_t bVar3;
  uint8_t bVar4;
  uint8_t bVar5;
  uint8_t bVar6;
  uint8_t bVar7;
  uint8_t bVar8;
  uint8_t bVar9;
  uint8_t bVar10;
  uint8_t bVar11;
  uint8_t bVar12;
  uint8_t bVar13;
  uint8_t bVar14;
  uint8_t bVar15;
  uint8_t bVar16;
  uint8_t bVar17;
  uint8_t bVar18;
  uint8_t bVar19;
  int iVar20;
  int iVar21;
  uint32_t uVar22;
  uint32_t uVar23;
  uint16_t uVar24;
  uint8_t bVar25;
  uint16_t uVar26;

  FUN_008140f4();
  iVar20 = DAT_0081a7a4;
  if (*(uint8_t *)(DAT_00814290 + -4) < 9) {
                    /* WARNING: Could not recover jumptable at 0x0081414c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)(&switchD_0081414c::switchdataD_00814150 +
              (uint32_t)(&switchD_0081414c::switchdataD_00814150)[*(uint8_t *)(DAT_00814290 + -4)] * 2))();
    return;
  }
  uVar23 = 0;
  do {
    iVar21 = iVar20 + uVar23 * 8;
    if (*(char *)(iVar21 + 1) == '\0') {
      *(uint8_t *)(iVar20 + uVar23 * 8) = 0;
LAB_0081a710:
      *(uint16_t *)(iVar21 + 6) = 0;
    }
    else if (*(char *)(iVar21 + 1) == '\x02') {
      uVar26 = (uint16_t)*(uint8_t *)(iVar21 + 4) + (uint16_t)*(uint8_t *)(iVar21 + 5);
      uVar24 = *(short *)(iVar21 + 6) + 1;
      *(uint16_t *)(iVar21 + 6) = uVar24;
      if ((uVar24 < *(uint8_t *)(iVar21 + 4)) || (uVar26 <= uVar24)) {
        if (uVar26 <= uVar24) {
          *(uint16_t *)(iVar21 + 6) = 0;
          if ((*(uint8_t *)(iVar21 + 2) != 0) &&
             (bVar25 = *(char *)(iVar21 + 3) + 1, *(uint8_t *)(iVar21 + 3) = bVar25,
             *(uint8_t *)(iVar21 + 2) <= bVar25)) {
            *(uint8_t *)(iVar21 + 1) = 0;
            *(uint8_t *)(iVar20 + uVar23 * 8) = 0;
            *(uint8_t *)(iVar21 + 2) = 0;
            *(uint8_t *)(iVar21 + 3) = 0;
            *(uint8_t *)(iVar21 + 4) = 0;
            *(uint8_t *)(iVar21 + 5) = 0;
            goto LAB_0081a710;
          }
        }
      }
      else {
        *(uint8_t *)(iVar20 + uVar23 * 8) = 0;
      }
    }
    uVar23 = uVar23 + 1 & 0xff;
    if (0x14 < uVar23) {
      bVar3 = *(uint8_t *)(iVar20 + 0x88);
      bVar4 = *(uint8_t *)(iVar20 + 0x98);
      bVar5 = *(uint8_t *)(iVar20 + 0x40);
      bVar6 = *(uint8_t *)(iVar20 + 0x70);
      bVar7 = *(uint8_t *)(iVar20 + 0x48);
      bVar8 = *(uint8_t *)(iVar20 + 0x28);
      bVar9 = *(uint8_t *)(iVar20 + 0x80);
      bVar10 = *(uint8_t *)(iVar20 + 0x90);
      bVar25 = *(uint8_t *)(iVar20 + 0x18);
      bVar11 = *(uint8_t *)(iVar20 + 0x68);
      bVar12 = *(uint8_t *)(iVar20 + 0x50);
      bVar1 = *(uint8_t *)(iVar20 + 8);
      bVar13 = *(uint8_t *)(iVar20 + 0x58);
      bVar14 = *(uint8_t *)(iVar20 + 0x30);
      bVar15 = *(uint8_t *)(iVar20 + 0x38);
      bVar2 = *(uint8_t *)(iVar20 + 0x10);
      bVar16 = *(uint8_t *)(iVar20 + 0x60);
      bVar17 = *(uint8_t *)(iVar20 + 0x20);
      bVar18 = *(uint8_t *)(iVar20 + 0x78);
      bVar19 = *(uint8_t *)(iVar20 + 0xa0);
      FUN_0081a4a6(0x40);
      FUN_0081a4a6(0xc0);
      FUN_0081a44a(bVar3 | bVar4);
      FUN_0081a4a6(0xc2);
      FUN_0081a44a(bVar6 | bVar7);
      FUN_0081a4a6(0xc4);
      FUN_0081a44a(bVar9 | bVar10);
      FUN_0081a4a6(0xc6);
      FUN_0081a44a(bVar11 | bVar12);
      FUN_0081a4a6(200);
      FUN_0081a44a(bVar5 | bVar1 | bVar14 | bVar13 | bVar15 | bVar16);
      FUN_0081a4a6(0xca);
      FUN_0081a44a(bVar8 | bVar17 | bVar19);
      FUN_0081a4a6(0xcc);
      FUN_0081a44a(bVar25 | bVar2 | bVar18 | bVar19);
      if (*(char *)(iVar20 + 0x40) == '\0') {
        uVar22 = 0x8f;
      }
      else {
        uVar22 = 0x89;
      }
      FUN_0081a4a6(uVar22);
      func_0x000113dc(0x26,0,1,0,1,1);
      return;
    }
  } while( true );
}

/* Entree 0x00814184 | offset 0x06184 | 324 octets identifies
 * FUN_00814184
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_00814184(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;

  appel_protege_abstrait();
  iVar1 = DAT_0081429c;
  if (*(char *)(DAT_008142a4 + 0x1d) == '\x01') {
    if (*(char *)(DAT_0081429c + -0x17) != '\0') {
      if (*(char *)(DAT_0081429c + -0x17) == '\x01') {
        FUN_0081404e();
        FUN_0081413c();
      }
      goto LAB_008141be;
    }
    FUN_008137ba();
  }
  else {
    FUN_0081a514();
    *(uint16_t *)(iVar1 + 6) = 0;
    *(uint8_t *)(iVar1 + -0x17) = 0;
  }
  *(uint8_t *)(iVar1 + -0xc) = 0;
LAB_008141be:
  iVar2 = DAT_008169b0;
  iVar1 = DAT_008169ac;
  if ((*(char *)(DAT_008169ac + 0x10) == '\x01') || (iVar4 = appel_protege_abstrait(), iVar4 != 0)) {
    *(uint8_t *)(iVar2 + 0x4c) = 0;
    iVar4 = 0;
    *(uint8_t *)(iVar2 + 0x4b) = 0;
  }
  else {
    iVar4 = FUN_0081679c();
  }
  if (*(char *)(iVar1 + 0x1d) == '\0') {
    *(uint8_t *)(iVar2 + 0x4c) = 0;
    iVar4 = 0;
    *(uint8_t *)(iVar2 + 0x4b) = 0;
  }
  iVar3 = DAT_00816afc;
  if ((*(char *)(iVar1 + 0x10) == '\x01') && (*(char *)(DAT_008169ec + 0xd) == '\x01')) {
    iVar4 = 4;
  }
  if (*(char *)(iVar1 + 0x46) == '\x01') {
    iVar4 = 3;
  }
  if (((*(char *)(iVar2 + 0x51) == '\x01') && (iVar4 == 2)) ||
     ((*(char *)(iVar2 + 0x52) == '\x01' && (iVar4 == 1)))) {
    iVar4 = 0;
  }
  switch(iVar4) {
  default:
    *(uint8_t *)(DAT_00816afc + 7) = 0;
    FUN_0081615e();
    return;
  case 1:
    FUN_008166aa();
    break;
  case 2:
    FUN_008166ea();
    break;
  case 3:
    *(uint8_t *)(DAT_00816afc + 7) = 1;
    if (*(char *)(DAT_008169b0 + 4) != '\0') {
      FUN_0080ed9e(4);
      FUN_00816ae6();
      FUN_0080ed9e(0x20);
      FUN_00816ae6();
      return;
    }
    FUN_0080ed9e(0x20);
    FUN_00816af0();
    FUN_0080ed9e(4);
    FUN_00816af0();
    return;
  case 4:
    *(uint8_t *)(DAT_00816afc + 7) = 1;
    if (*(char *)(DAT_008169ac + 9) != '\0') {
      FUN_0080ed9e(4);
      FUN_00816ae6();
      FUN_0080ed9e(0x20);
      FUN_00816ae6();
      return;
    }
    FUN_0080ed9e(0x20);
    FUN_00816af0();
    FUN_0080ed9e(4);
    FUN_00816af0();
    return;
  }
  *(uint8_t *)(iVar3 + 7) = 1;
  return;
}

/* Entree 0x008141C6 | offset 0x061C6 | 8 octets identifies
 * FUN_008141c6
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 */
uint8_t FUN_008141c6(void)
{
  return *(uint8_t *)(DAT_0081429c + -0xc);
}

/* Entree 0x008141CE | offset 0x061CE | 176 octets identifies
 * FUN_008141ce
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 */
void FUN_008141ce(void)
{
  int iVar1;
  int iVar2;

  iVar2 = DAT_008142a4;
  iVar1 = DAT_0081429c;
  if (*(char *)(DAT_008142a4 + 0x10) == '\x01') {
    if (*(char *)(DAT_008142a4 + 0x1d) != '\x01') goto LAB_008141ec;
    *(uint16_t *)(DAT_0081429c + 10) = 0;
  }
  else {
    if (*(char *)(DAT_008142a4 + 0x1d) == '\x01') {
      if ((((*(char *)(DAT_008142a4 + 0x15) == '\0') && (*(char *)(DAT_008142a4 + 0x16) == '\0')) &&
          (*(char *)(DAT_008142a4 + 0x21) == '\0')) &&
         (((*(short *)(DAT_008142b0 + 0x12) == 0 &&
           (*(char *)(DAT_008142a4 + 1) == *(char *)(DAT_0081429c + -0xb))) &&
          ((*(char *)(DAT_008142a4 + 0xc) == *(char *)(DAT_0081429c + -10) &&
           (*DAT_008142b4 == '\0')))))) {
        if (*(uint16_t *)(DAT_0081429c + 8) < 599) {
          *(uint16_t *)(DAT_0081429c + 8) = *(uint16_t *)(DAT_0081429c + 8) + 1;
        }
        else {
          FUN_00816180();
          *(uint8_t *)(iVar2 + 0x1e) = 0;
          *(uint8_t *)(iVar2 + 0xe) = 0;
          *(uint8_t *)(iVar2 + 0x1f) = 0;
          *(uint8_t *)(iVar2 + 0xf) = 0;
          *(uint16_t *)(iVar1 + 8) = 0;
          FUN_00815e8e();
        }
      }
      else {
        *(uint16_t *)(DAT_0081429c + 8) = 0;
      }
      *(uint16_t *)(iVar1 + 10) = 0;
      goto LAB_0081426c;
    }
LAB_008141ec:
    if (*(char *)(DAT_008142a4 + 0x48) != '\0') goto LAB_0081426c;
    if (*(uint16_t *)(DAT_0081429c + 10) < 0xe) {
      *(uint16_t *)(DAT_0081429c + 10) = *(uint16_t *)(DAT_0081429c + 10) + 1;
    }
    else {
      FUN_00816180();
      *(uint8_t *)(iVar2 + 0x1e) = 0;
      *(uint8_t *)(iVar2 + 0xe) = 0;
      *(uint8_t *)(iVar2 + 0x1f) = 0;
      *(uint8_t *)(iVar2 + 0xf) = 0;
      *(uint16_t *)(iVar1 + 10) = 0;
      FUN_00815e8e();
    }
  }
  *(uint16_t *)(iVar1 + 8) = 0;
LAB_0081426c:
  *(uint8_t *)(iVar1 + -0xb) = *(uint8_t *)(iVar2 + 1);
  *(uint8_t *)(iVar1 + -10) = *(uint8_t *)(iVar2 + 0xc);
  *(uint8_t *)(iVar1 + -9) = *(uint8_t *)(iVar2 + 0xe);
  *(uint8_t *)(iVar1 + -8) = *(uint8_t *)(iVar2 + 0x1d);
  return;
}

/* Entree 0x0081427E | offset 0x0627E | 16 octets identifies
 * FUN_0081427e
 * Contexte de lecture : Gestion de données et d'états applicatifs.
 */
bool FUN_0081427e(uint32_t argument_1)
{
  return (*DAT_008142b8 & argument_1) != 0;
}

/* Entree 0x008142BC | offset 0x062BC | 86 octets identifies
 * FUN_008142bc
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814312 | offset 0x06312 | 22 octets identifies
 * FUN_00814312
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814328 | offset 0x06328 | 82 octets identifies
 * FUN_00814328
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081437A | offset 0x0637A | 60 octets identifies
 * FUN_0081437a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008143B6 | offset 0x063B6 | 78 octets identifies
 * FUN_008143b6
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814404 | offset 0x06404 | 54 octets identifies
 * FUN_00814404
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081443A | offset 0x0643A | 36 octets identifies
 * FUN_0081443a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081445E | offset 0x0645E | 16 octets identifies
 * FUN_0081445e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081446E | offset 0x0646E | 106 octets identifies
 * FUN_0081446e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008144D8 | offset 0x064D8 | 104 octets identifies
 * FUN_008144d8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814540 | offset 0x06540 | 100 octets identifies
 * FUN_00814540
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008145A4 | offset 0x065A4 | 128 octets identifies
 * FUN_008145a4
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814624 | offset 0x06624 | 82 octets identifies
 * FUN_00814624
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814676 | offset 0x06676 | 18 octets identifies
 * FUN_00814676
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814688 | offset 0x06688 | 40 octets identifies
 * FUN_00814688
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081484A | offset 0x0684A | 38 octets identifies
 * FUN_0081484a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814870 | offset 0x06870 | 18 octets identifies
 * FUN_00814870
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814882 | offset 0x06882 | 42 octets identifies
 * FUN_00814882
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008148AC | offset 0x068AC | 56 octets identifies
 * FUN_008148ac
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008148E4 | offset 0x068E4 | 56 octets identifies
 * FUN_008148e4
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081491C | offset 0x0691C | 72 octets identifies
 * FUN_0081491c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814964 | offset 0x06964 | 70 octets identifies
 * FUN_00814964
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008149AA | offset 0x069AA | 62 octets identifies
 * FUN_008149aa
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008149E8 | offset 0x069E8 | 72 octets identifies
 * FUN_008149e8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814A30 | offset 0x06A30 | 154 octets identifies
 * FUN_00814a30
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814ACA | offset 0x06ACA | 46 octets identifies
 * FUN_00814aca
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814AF8 | offset 0x06AF8 | 92 octets identifies
 * FUN_00814af8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814B54 | offset 0x06B54 | 32 octets identifies
 * FUN_00814b54
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814B74 | offset 0x06B74 | 38 octets identifies
 * FUN_00814b74
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814B9A | offset 0x06B9A | 210 octets identifies
 * FUN_00814b9a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814E32 | offset 0x06E32 | 274 octets identifies
 * FUN_00814e32
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814F58 | offset 0x06F58 | 40 octets identifies
 * FUN_00814f58
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814F80 | offset 0x06F80 | 12 octets identifies
 * FUN_00814f80
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00814FE8 | offset 0x06FE8 | 640 octets identifies
 * FUN_00814fe8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00815268 | offset 0x07268 | 106 octets identifies
 * FUN_00815268
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008152D2 | offset 0x072D2 | 112 octets identifies
 * FUN_008152d2
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */
