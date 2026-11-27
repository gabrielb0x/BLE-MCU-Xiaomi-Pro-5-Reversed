/* Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015
 * AppPatch | 0x00819B30 à 0x0081B5E8
 * Relevé de décompilation C en ordre d'adresse.
 * Les références externes et les types reconstruits demandent
 * les images et les observations de l'analyse pour interprétation.
 * Voir README.md, index-routines.tsv et ../pseudo-source-ble.c.
 */

#include <stdbool.h>
#include <stdint.h>

/* Entree 0x00819B30 | offset 0x0BB30 | 52 octets identifies
 * FUN_00819b30
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00819B64 | offset 0x0BB64 | 34 octets identifies
 * FUN_00819b64
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00819B86 | offset 0x0BB86 | 52 octets identifies
 * FUN_00819b86
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00819BBA | offset 0x0BBBA | 34 octets identifies
 * FUN_00819bba
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00819BDC | offset 0x0BBDC | 52 octets identifies
 * FUN_00819bdc
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
bool FUN_00819bdc(void)
{
  int iVar1;
  uint32_t local_10;

  local_10 = (uint32_t)(*(char *)(DAT_00819c10 + 0x44) != '\0');
  iVar1 = func_0x0000b918(&local_10,0xa9c,4);
  if (iVar1 != 0) {
    FUN_0081e0b4(DAT_00819d08);
  }
  return iVar1 != 0;
}

/* Entree 0x00819D10 | offset 0x0BD10 | 34 octets identifies
 * FUN_00819d10
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
bool FUN_00819d10(uint32_t argument_1,uint32_t argument_2)
{
  int iVar1;

  iVar1 = func_0x0000b906(argument_2,0xa9c,4);
  if (iVar1 != 0) {
    FUN_0081e0b4(DAT_00819e30);
  }
  return iVar1 != 0;
}

/* Entree 0x00819D32 | offset 0x0BD32 | 52 octets identifies
 * FUN_00819d32
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
bool FUN_00819d32(void)
{
  int iVar1;
  uint32_t local_10;

  local_10 = (uint32_t)(*(char *)(DAT_00819e34 + 0x45) != '\0');
  iVar1 = func_0x0000b918(&local_10,0xaa0,4);
  if (iVar1 != 0) {
    FUN_0081e0b4(DAT_00819e38);
  }
  return iVar1 != 0;
}

/* Entree 0x00819D66 | offset 0x0BD66 | 34 octets identifies
 * FUN_00819d66
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
bool FUN_00819d66(uint32_t argument_1,uint32_t argument_2)
{
  int iVar1;

  iVar1 = func_0x0000b906(argument_2,0xaa0,4);
  if (iVar1 != 0) {
    FUN_0081e0b4(DAT_00819e30);
  }
  return iVar1 != 0;
}

/* Entree 0x00819D88 | offset 0x0BD88 | 48 octets identifies
 * FUN_00819d88
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
bool FUN_00819d88(void)
{
  int iVar1;
  uint32_t local_10;

  local_10 = (uint32_t)*(uint8_t *)(DAT_00819e34 + 0x49);
  iVar1 = func_0x0000b918(&local_10,0xaa4,4);
  if (iVar1 != 0) {
    FUN_0081e0b4(DAT_00819e38);
  }
  return iVar1 != 0;
}

/* Entree 0x00819DB8 | offset 0x0BDB8 | 34 octets identifies
 * FUN_00819db8
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
bool FUN_00819db8(uint32_t argument_1,uint32_t argument_2)
{
  int iVar1;

  iVar1 = func_0x0000b906(argument_2,0xaa4,4);
  if (iVar1 != 0) {
    FUN_0081e0b4(DAT_00819e30);
  }
  return iVar1 != 0;
}

/* Entree 0x00819DDA | offset 0x0BDDA | 52 octets identifies
 * FUN_00819dda
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
bool FUN_00819dda(void)
{
  int iVar1;
  uint32_t local_10;

  local_10 = (uint32_t)(*(char *)(DAT_00819e34 + 0x47) != '\0');
  iVar1 = func_0x0000b918(&local_10,0xaa8,4);
  if (iVar1 != 0) {
    FUN_0081e0b4(DAT_00819e38);
  }
  return iVar1 != 0;
}

/* Entree 0x00819E0E | offset 0x0BE0E | 34 octets identifies
 * FUN_00819e0e
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
bool FUN_00819e0e(uint32_t argument_1,uint32_t argument_2)
{
  int iVar1;

  iVar1 = func_0x0000b906(argument_2,0xaa8,4);
  if (iVar1 != 0) {
    FUN_0081e0b4(DAT_00819e30);
  }
  return iVar1 != 0;
}

/* Entree 0x00819E3C | offset 0x0BE3C | 20 octets identifies
 * FUN_00819e3c
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_00819e3c(void)
{
  int iVar1;
  int iVar2;

  iVar1 = DAT_0081a090;
  iVar2 = 0;
  do {
    *(uint8_t *)(iVar1 + iVar2 * 8) = 0x28;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 10);
  return 0;
}

/* Entree 0x00819E50 | offset 0x0BE50 | 72 octets identifies
 * FUN_00819e50
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_00819e50(uint32_t argument_1,uint32_t argument_2)
{
  int iVar1;
  uint32_t *puVar2;
  uint32_t unaff_r4;

  if (argument_1 < 0x28) {
    iVar1 = 0;
    if (argument_2 == 0) {
      do {
        if ((uint32_t)*(uint8_t *)(DAT_0081a090 + iVar1 * 8) == (argument_1 & 0xff)) {
          *(uint8_t *)(DAT_0081a090 + iVar1 * 8) = 0x28;
          return 0;
        }
        iVar1 = iVar1 + 1;
      } while (iVar1 < 10);
      return 0;
    }
    iVar1 = 0;
    do {
      if (*(char *)(DAT_0081a090 + iVar1 * 8) == '(') {
        puVar2 = (uint32_t *)(DAT_0081a090 + iVar1 * 8);
        *puVar2 = unaff_r4 & 0xffffff00 | argument_1 & 0xff;
        puVar2[1] = argument_2;
        return 0;
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 < 10);
  }
  return 0;
}

/* Entree 0x00819E98 | offset 0x0BE98 | 18 octets identifies
 * FUN_00819e98
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_00819e98(void)
{
  FUN_0081e0b4("[I] : SysTask_BOOT_Enter,NewSysState:%d ,CurSysState:%d \n",DAT_0081a094[1],
               *DAT_0081a094);
  return 0;
}

/* Entree 0x00819EAA | offset 0x0BEAA | 18 octets identifies
 * FUN_00819eaa
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_00819eaa(void)
{
  FUN_0081e0b4("[I] : SysTask_BOOT_Exit,NewSysState:%d ,CurSysState:%d \n",DAT_0081a094[1],
               *DAT_0081a094);
  return 0;
}

/* Entree 0x00819F18 | offset 0x0BF18 | 18 octets identifies
 * FUN_00819f18
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_00819f18(void)
{
  FUN_0081e0b4("[I] : SysTask_RT_WakeUp,NewSysState:%d ,CurSysState:%d \n",DAT_0081a094[1],
               *DAT_0081a094);
  return 0;
}

/* Entree 0x00819F2A | offset 0x0BF2A | 18 octets identifies
 * FUN_00819f2a
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_00819f2a(void)
{
  FUN_0081e0b4("[I] : SysTask_RT_UI,NewSysState:%d ,CurSysState:%d \n",DAT_0081a094[1],*DAT_0081a094
              );
  return 0;
}

/* Entree 0x00819F3C | offset 0x0BF3C | 18 octets identifies
 * FUN_00819f3c
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_00819f3c(void)
{
  FUN_0081e0b4("[I] : SysTask_RT_FWUpdate,NewSysState:%d ,CurSysState:%d \n",DAT_0081a094[1],
               *DAT_0081a094);
  return 0;
}

/* Entree 0x00819F74 | offset 0x0BF74 | 36 octets identifies
 * FUN_00819f74
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_00819f74(void)
{
  int iVar1;
  int iVar2;
  int iVar3;

  iVar1 = 0;
  iVar3 = DAT_0081a094 + 0x1c;
  do {
    iVar2 = iVar3 + iVar1 * 0x1c;
    *(uint32_t *)(iVar2 + 0x18) = 0;
    *(uint32_t *)(iVar2 + 0x14) = 0;
    *(uint32_t *)(iVar2 + 0xc) = 0;
    *(uint32_t *)(iVar2 + 8) = 0;
    iVar1 = iVar1 + 1;
  } while (iVar1 < 5);
  return;
}

/* Entree 0x00819F9E | offset 0x0BF9E | 120 octets identifies
 * FUN_00819f9e
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_00819f9e(void)
{
  int iVar1;
  uint8_t *pbVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  uint32_t *puVar7;

  pbVar2 = DAT_0081a094;
  uVar3 = 0xfffffffb;
  uVar5 = 0;
  if (*DAT_0081a094 < 5) {
    uVar6 = *(uint32_t *)(DAT_0081a094 + (uint32_t)*DAT_0081a094 * 4 + 8);
    puVar7 = (uint32_t *)(DAT_0081a090 + -4);
    do {
      if (((((1 << (uVar5 & 0xff) & uVar6) != 0) && (*(int *)(pbVar2 + uVar5 * 0x1c + 0x1c) != 0))
          && (iVar1 = uVar5 * 0x1c, *(int *)(pbVar2 + iVar1 + 0x2c) == 1)) &&
         (*(int *)(pbVar2 + iVar1 + 0x34) == 0)) {
        uVar4 = *puVar7;
        if (*(uint32_t *)(pbVar2 + iVar1 + 0x28) < uVar4) {
          uVar4 = uVar4 - *(int *)(pbVar2 + iVar1 + 0x28);
        }
        else {
          uVar4 = *(int *)(pbVar2 + iVar1 + 0x28) - uVar4;
        }
        if (*(uint32_t *)(pbVar2 + iVar1 + 0x24) < uVar4) {
          uVar3 = (**(code **)(pbVar2 + uVar5 * 0x1c + 0x1c))(DAT_0081a094);
        }
      }
      uVar5 = uVar5 + 1;
    } while ((int)uVar5 < 5);
  }
  return uVar3;
}

/* Entree 0x0081A016 | offset 0x0C016 | 120 octets identifies
 * FUN_0081a016
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081a016(void)
{
  uint8_t *puVar1;

  FUN_00819f74();
  FUN_00819e3c();
  FUN_0081e0b4(&DAT_0081a330);
  puVar1 = DAT_0081a094;
  *DAT_0081a094 = 0;
  puVar1[1] = 0;
  (*(code *)**(uint32_t **)(puVar1 + 4))(0);
  puVar1[1] = 1;
  FUN_0081e0b4("[I] : CurSysState1:%d,NewSysState1:%d",*puVar1,puVar1[1]);
  FUN_00819e50(0x22,DAT_0081a378);
  FUN_00819e50(0x23,DAT_0081a37c);
  FUN_00819e50(0x24,DAT_0081a380);
  FUN_00819e50(0x1f,DAT_0081a384);
  FUN_00819e50(0x20,DAT_0081a388);
  FUN_00819e50(0x21,DAT_0081a38c);
  FUN_00819e50(0x25,DAT_0081a390);
  *(uint32_t *)(puVar1 + 0x38) = DAT_0081a394;
  *(uint32_t *)(puVar1 + 0x44) = 600;
  return;
}

/* Entree 0x0081A3F2 | offset 0x0C3F2 | 88 octets identifies
 * FUN_0081a3f2
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint64_t FUN_0081a3f2(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t local_18;
  uint8_t local_14;
  uint8_t local_13;
  uint16_t uStack_12;
  uint32_t uStack_10;
  uint32_t uStack_c;

  local_14 = (uint8_t)argument_2;
  local_13 = (uint8_t)((uint32_t)argument_2 >> 8);
  uStack_12 = (uint16_t)((uint32_t)argument_2 >> 0x10);
  local_18 = argument_1;
  uStack_10 = argument_3;
  uStack_c = argument_4;
  FUN_0080ed5a(&local_18);
  uVar1 = FUN_0080ed9e(0x1a);
  uVar2 = FUN_0080ed9e(0x1b);
  local_18 = FUN_0080ed9e(0x26);
  local_18 = uVar1 | uVar2 | local_18;
  local_14 = 1;
  local_13 = 0;
  FUN_0080ed9e(0x1a);
  FUN_0081a926();
  FUN_0080ed9e(0x1b);
  FUN_0081a926();
  uVar1 = FUN_0080ed9e(0x26);
  *DAT_0081a7a0 = *DAT_0081a7a0 | uVar1;
  FUN_0080ec9c(&local_18);
  return CONCAT26(uStack_12,CONCAT15(local_13,CONCAT14(local_14,local_18)));
}

/* Entree 0x0081A44A | offset 0x0C44A | 92 octets identifies
 * FUN_0081a44a
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081a44a(uint32_t argument_1)
{
  uint32_t *puVar1;
  uint32_t uVar2;
  uint8_t bVar3;

  puVar1 = DAT_0081a7a0;
  bVar3 = 0;
  do {
    FUN_0080ed9e(0x1a);
    FUN_0081a926();
    if ((argument_1 & 1) == 0) {
      FUN_0080ed9e(0x1b);
      FUN_0081a926();
    }
    else {
      uVar2 = FUN_0080ed9e(0x1b);
      *puVar1 = *puVar1 | uVar2;
    }
    uVar2 = FUN_0080ed9e(0x1a);
    *puVar1 = *puVar1 | uVar2;
    bVar3 = bVar3 + 1;
    argument_1 = argument_1 >> 1;
  } while (bVar3 < 8);
  FUN_0080ed9e(0x1a);
  FUN_0081a926();
  FUN_0080ed9e(0x1b);
  FUN_0081a926();
  return;
}

/* Entree 0x0081A4A6 | offset 0x0C4A6 | 48 octets identifies
 * FUN_0081a4a6
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081a4a6(uint32_t argument_1)
{
  uint32_t extraout_r1;
  uint32_t uVar1;
  uint32_t uVar2;

  func_0x000113dc(0x26,0,1,0,1,1);
  uVar1 = 1;
  uVar2 = 0;
  func_0x000113dc(0x26,0,1,0);
  FUN_0081a44a(argument_1,extraout_r1,uVar1,uVar2);
  return;
}

/* Entree 0x0081A514 | offset 0x0C514 | 62 octets identifies
 * FUN_0081a514
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081a514(void)
{
  uint8_t bVar1;

  bVar1 = 0;
  FUN_0081a4a6(0x40);
  FUN_0081a4a6(0xc0);
  do {
    FUN_0081a44a(0);
    FUN_0081a44a(0);
    bVar1 = bVar1 + 1;
  } while (bVar1 < 7);
  FUN_0081a4a6(0x8f);
  func_0x000113dc(0x26,0,1,0,1,1);
  return;
}

/* Entree 0x0081A552 | offset 0x0C552 | 118 octets identifies
 * FUN_0081a552
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081a552(void)
{
  FUN_0081a4a6(0x40);
  FUN_0081a4a6(0xc0);
  FUN_0081a44a(0x80);
  FUN_0081a4a6(0xc2);
  FUN_0081a44a(0xff);
  FUN_0081a4a6(0xc4);
  FUN_0081a44a(0x80);
  FUN_0081a4a6(0xc6);
  FUN_0081a44a(0xff);
  FUN_0081a4a6(200);
  FUN_0081a44a(0xff);
  FUN_0081a4a6(0xca);
  FUN_0081a44a(0xfd);
  FUN_0081a4a6(0xcc);
  FUN_0081a44a(0xf);
  FUN_0081a4a6(0x8f);
  func_0x000113dc(0x26,0,1,0,1,1);
  return;
}

/* Entree 0x0081A5C8 | offset 0x0C5C8 | 98 octets identifies
 * FUN_0081a5c8
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081a5c8(void)
{
  FUN_0081a514();
  FUN_0081a4a6(0x40);
  FUN_0081a4a6(0xc0);
  FUN_0081a44a(0x80);
  FUN_0081a4a6(0xc2);
  FUN_0081a44a(0x7f);
  FUN_0081a4a6(0xc4);
  FUN_0081a44a(0x80);
  FUN_0081a4a6(0xc6);
  FUN_0081a44a(0x7f);
  FUN_0081a4a6(200);
  FUN_0081a44a(0x10);
  FUN_0081a4a6(0xca);
  FUN_0081a44a(0xbd);
  FUN_0081a4a6(0xcc);
  FUN_0081a44a(3);
  return;
}

/* Entree 0x0081A62A | offset 0x0C62A | 62 octets identifies
 * FUN_0081a62a
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081a62a(void)
{
  FUN_0081a514();
  FUN_0081a4a6(0x40);
  FUN_0081a4a6(0xc0);
  FUN_0081a44a(0x7f);
  FUN_0081a4a6(0xc4);
  FUN_0081a44a(0x7f);
  FUN_0081a4a6(200);
  FUN_0081a44a(0xe0);
  FUN_0081a4a6(0xca);
  FUN_0081a44a(2);
  return;
}

/* Entree 0x0081A668 | offset 0x0C668 | 74 octets identifies
 * FUN_0081a668
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081a668(void)
{
  FUN_0081a514();
  FUN_0081a4a6(0x40);
  FUN_0081a4a6(0xc2);
  FUN_0081a44a(0x80);
  FUN_0081a4a6(0xc6);
  FUN_0081a44a(0x80);
  FUN_0081a4a6(200);
  FUN_0081a44a(0xf);
  FUN_0081a4a6(0xca);
  FUN_0081a44a(0x40);
  FUN_0081a4a6(0xcc);
  FUN_0081a44a(0xc);
  return;
}

/* Entree 0x0081A858 | offset 0x0C858 | 200 octets identifies
 * FUN_0081a858
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_0081a858(uint32_t argument_1)
{
  uint16_t uVar1;
  int iVar2;
  uint32_t uVar3;
  uint32_t uVar4;

  iVar2 = DAT_0081a930;
  uVar3 = 0;
  uVar4 = 0;
  switch(argument_1) {
  case 0:
    uVar1 = *(uint16_t *)(DAT_0081a930 + 2);
    if (uVar1 < 0x96) {
      *(uint16_t *)(DAT_0081a930 + 2) = uVar1 + 1;
      if ((uint16_t)(uVar1 + 1) < 0x3c) goto LAB_0081a884;
    }
    else {
      *(uint16_t *)(DAT_0081a930 + 2) = 0;
LAB_0081a884:
      uVar3 = 1;
    }
    *(uint16_t *)(iVar2 + 4) = 0;
    break;
  case 1:
    uVar1 = *(uint16_t *)(DAT_0081a930 + 4);
    if (uVar1 < 0x96) {
      *(uint16_t *)(DAT_0081a930 + 4) = uVar1 + 1;
      if ((uint16_t)(uVar1 + 1) < 0x3c) goto LAB_0081a89e;
      if ((uint16_t)(uVar1 + 1) < 0x97) {
        uVar3 = 1;
      }
    }
    else {
      *(uint16_t *)(DAT_0081a930 + 4) = 0;
LAB_0081a89e:
      uVar3 = 5;
    }
    *(uint16_t *)(iVar2 + 2) = 0;
    break;
  case 2:
    uVar1 = *(uint16_t *)(DAT_0081a930 + 6);
    if (uVar1 < 0x96) {
      *(uint16_t *)(DAT_0081a930 + 6) = uVar1 + 1;
      if ((uint16_t)(uVar1 + 1) < 0x3c) goto LAB_0081a8c4;
      if ((uint16_t)(uVar1 + 1) < 0x97) {
        uVar3 = 5;
      }
    }
    else {
      *(uint16_t *)(DAT_0081a930 + 6) = 0;
LAB_0081a8c4:
      uVar3 = 0xd;
    }
    *(uint16_t *)(iVar2 + 2) = 0;
    *(uint16_t *)(iVar2 + 4) = 0;
    goto LAB_0081a8ac;
  case 3:
    uVar1 = *(uint16_t *)(DAT_0081a930 + 8);
    if (uVar1 < 0x96) {
      *(uint16_t *)(DAT_0081a930 + 8) = uVar1 + 1;
      if ((uint16_t)(uVar1 + 1) < 0x3c) goto LAB_0081a8e8;
      if ((uint16_t)(uVar1 + 1) < 0x97) {
        uVar3 = 0xd;
      }
    }
    else {
      *(uint16_t *)(DAT_0081a930 + 8) = 0;
LAB_0081a8e8:
      uVar3 = 0x1d;
    }
    *(uint16_t *)(iVar2 + 2) = 0;
    *(uint16_t *)(iVar2 + 4) = 0;
    *(uint16_t *)(iVar2 + 6) = 0;
    goto LAB_0081a8f8;
  case 4:
    uVar1 = *(uint16_t *)(DAT_0081a930 + 10);
    if (uVar1 < 0x96) {
      *(uint16_t *)(DAT_0081a930 + 10) = uVar1 + 1;
      if (0x3b < (uint16_t)(uVar1 + 1)) {
        if (0x96 < (uint16_t)(uVar1 + 1)) goto LAB_0081a918;
        goto switchD_0081a866_caseD_5;
      }
    }
    else {
      *(uint16_t *)(DAT_0081a930 + 10) = 0;
    }
    uVar3 = 0x1d;
    goto LAB_0081a918;
  case 5:
switchD_0081a866_caseD_5:
    uVar3 = 0x3d;
LAB_0081a918:
    *(uint16_t *)(iVar2 + 2) = 0;
    *(uint16_t *)(iVar2 + 4) = 0;
    *(uint16_t *)(iVar2 + 6) = 0;
    *(uint16_t *)(iVar2 + 8) = 0;
    return uVar3;
  default:
    goto switchD_0081a866_default;
  }
  *(uint16_t *)(iVar2 + 6) = 0;
LAB_0081a8ac:
  *(uint16_t *)(iVar2 + 8) = 0;
LAB_0081a8f8:
  *(uint16_t *)(iVar2 + 10) = 0;
  uVar4 = uVar3;
switchD_0081a866_default:
  return uVar4;
}

/* Entree 0x0081A926 | offset 0x0C926 | 10 octets identifies
 * FUN_0081a926
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081a926(uint32_t argument_1)
{
  *DAT_0081a934 = *DAT_0081a934 & ~argument_1;
  return;
}

/* Entree 0x0081A938 | offset 0x0C938 | 508 octets identifies
 * FUN_0081a938
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_0081a938(int argument_1)
{
  uint8_t uVar1;
  int *piVar2;
  uint32_t *puVar3;
  int iVar4;
  int iVar5;
  uint32_t uVar6;

  puVar3 = DAT_0081ad34;
  piVar2 = DAT_0081ad30;
  iVar5 = *DAT_0081ad30;
  switch(*(uint16_t *)(argument_1 + 2)) {
  case 2:
    if ((*(uint8_t **)(argument_1 + 8))[8] != '\x01') {
      *(int *)(argument_1 + 4) = DAT_0081ad2c;
    }
    uVar1 = **(uint8_t **)(argument_1 + 8);
    *(uint8_t *)(*(int *)(iVar5 + 4) + 0x14) = uVar1;
    *(uint8_t *)(*(int *)(iVar5 + 0x10) + 1) = uVar1;
    FUN_0081e0b4("[I] : APP Set BodyLock value:%d\n",*(uint8_t *)(*(int *)(*piVar2 + 4) + 0x14));
    uVar6 = *puVar3 | 2;
    break;
  case 3:
    if ((*(uint8_t **)(argument_1 + 8))[8] != '\x01') {
      *(int *)(argument_1 + 4) = DAT_0081ad2c;
    }
    uVar1 = **(uint8_t **)(argument_1 + 8);
    *(uint8_t *)(*(int *)(iVar5 + 4) + 0x15) = uVar1;
    *(uint8_t *)(*(int *)(iVar5 + 0x10) + 2) = uVar1;
    FUN_0081e0b4("[I] : APP Set Cruise value:%d\n",*(uint8_t *)(*(int *)(*piVar2 + 4) + 0x15));
    uVar6 = *puVar3 | 4;
    break;
  case 4:
    if ((*(uint8_t **)(argument_1 + 8))[8] != '\x01') {
      *(int *)(argument_1 + 4) = DAT_0081ad2c;
    }
    iVar4 = DAT_0081ad7c;
    uVar1 = **(uint8_t **)(argument_1 + 8);
    *(uint8_t *)(*(int *)(iVar5 + 4) + 0x16) = uVar1;
    *(uint8_t *)(iVar4 + 0x22) = uVar1;
    FUN_0081e0b4("[I] : APP Set TailLight value:%d\n",*(uint8_t *)(*(int *)(iVar5 + 4) + 0x16));
    *(uint8_t *)(DAT_0081ada4 + 7) = *(uint8_t *)(iVar4 + 0x22);
    appel_protege_abstrait();
    goto LAB_0081a9e0;
  case 5:
    if ((*(uint8_t **)(argument_1 + 8))[8] != -0x80) {
      *(int *)(argument_1 + 4) = DAT_0081ad2c;
    }
    uVar1 = **(uint8_t **)(argument_1 + 8);
    *(uint8_t *)(*(int *)(iVar5 + 4) + 0x20) = uVar1;
    *(uint8_t *)(*(int *)(iVar5 + 0x10) + 3) = uVar1;
    FUN_0081e0b4("[I] : APP Set energyRecovery value:%d\n");
    uVar6 = *puVar3 | 0x10;
    break;
  default:
    *(int *)(argument_1 + 4) = DAT_0081ad2c + 3;
    return;
  case 10:
    if ((*(uint8_t **)(argument_1 + 8))[8] != '\x01') {
      *(int *)(argument_1 + 4) = DAT_0081ad2c;
    }
    uVar1 = **(uint8_t **)(argument_1 + 8);
    *(uint8_t *)(*(int *)(iVar5 + 4) + 0x17) = uVar1;
    *(uint8_t *)(*(int *)(iVar5 + 0x10) + 4) = uVar1;
    FUN_0081e0b4("[I] : APP Set ASR value:%d\n",*(uint8_t *)(*(int *)(iVar5 + 4) + 0x17));
    uVar6 = *puVar3 | 0x40;
    break;
  case 0xb:
    if ((*(uint8_t **)(argument_1 + 8))[8] != '\x01') {
      *(int *)(argument_1 + 4) = DAT_0081ad2c;
    }
    uVar1 = **(uint8_t **)(argument_1 + 8);
    *(uint8_t *)(*(int *)(iVar5 + 4) + 0x18) = uVar1;
    *(uint8_t *)(*(int *)(iVar5 + 0x10) + 5) = uVar1;
    FUN_0081e0b4("[I] : APP Set MILE value:%d\n",*(uint8_t *)(*(int *)(iVar5 + 4) + 0x18));
    uVar6 = *puVar3 | 0x80;
    break;
  case 0xc:
    if ((*(uint8_t **)(argument_1 + 8))[8] != '\x01') {
      *(int *)(argument_1 + 4) = DAT_0081ad2c;
    }
    uVar1 = **(uint8_t **)(argument_1 + 8);
    *(uint8_t *)(*(int *)(iVar5 + 4) + 0x19) = uVar1;
    *(uint8_t *)(*(int *)(iVar5 + 0x10) + 6) = uVar1;
    FUN_0081e0b4("[I] : APP Set LUX value:%d\n",*(uint8_t *)(*(int *)(iVar5 + 4) + 0x19));
    uVar6 = *puVar3 | 0x100;
    break;
  case 0xd:
    if ((*(uint8_t **)(argument_1 + 8))[8] != '\x01') {
      *(int *)(argument_1 + 4) = DAT_0081ad2c;
    }
    uVar1 = **(uint8_t **)(argument_1 + 8);
    *(uint8_t *)(*(int *)(iVar5 + 4) + 0x1a) = uVar1;
    *(uint8_t *)(*(int *)(iVar5 + 0x10) + 7) = uVar1;
    FUN_0081e0b4("[I] : APP Set LUX value:%d\n",*(uint8_t *)(*(int *)(iVar5 + 4) + 0x1a));
    uVar6 = *puVar3 | 0x200;
    break;
  case 0xe:
    if ((*(uint8_t **)(argument_1 + 8))[8] != '\x01') {
      *(int *)(argument_1 + 4) = DAT_0081ad2c;
    }
    uVar1 = **(uint8_t **)(argument_1 + 8);
    *(uint8_t *)(*(int *)(iVar5 + 4) + 0x1d) = uVar1;
    *(uint8_t *)(*(int *)(iVar5 + 0x10) + 8) = uVar1;
    FUN_0081e0b4("[I] : APP Set LUX value:%d\n",*(uint8_t *)(*(int *)(iVar5 + 4) + 0x1d));
    uVar6 = *puVar3 | 0x400;
    break;
  case 0xf:
    if ((*(uint8_t **)(argument_1 + 8))[8] != '\x01') {
      *(int *)(argument_1 + 4) = DAT_0081ad2c;
    }
    uVar1 = **(uint8_t **)(argument_1 + 8);
    *(uint8_t *)(*(int *)(iVar5 + 4) + 0x1e) = uVar1;
    *(uint8_t *)(*(int *)(iVar5 + 0x10) + 9) = uVar1;
    FUN_0081e0b4("[I] : APP Set Parking value:%d\n",*(uint8_t *)(*(int *)(iVar5 + 4) + 0x1e));
    uVar6 = *puVar3 | 0x800;
    break;
  case 0x10:
    if ((*(uint8_t **)(argument_1 + 8))[8] != -0x80) {
      *(int *)(argument_1 + 4) = DAT_0081ad2c;
    }
    uVar1 = **(uint8_t **)(argument_1 + 8);
    *(uint8_t *)(*(int *)(iVar5 + 4) + 0x1f) = uVar1;
    *(uint8_t *)(*(int *)(iVar5 + 0x10) + 10) = uVar1;
    FUN_0081e0b4("[I] : APP Set lightMode value:%d\n",*(uint8_t *)(*(int *)(iVar5 + 4) + 0x1f));
    uVar6 = *puVar3 | 0x1000;
    break;
  case 0x11:
    if ((*(uint8_t **)(argument_1 + 8))[8] != '\x01') {
      *(int *)(argument_1 + 4) = DAT_0081ad2c;
    }
    uVar1 = **(uint8_t **)(argument_1 + 8);
    *(uint8_t *)(*(int *)(iVar5 + 4) + 0x1b) = uVar1;
    *(uint8_t *)(*(int *)(iVar5 + 0x10) + 0xb) = uVar1;
    FUN_0081e0b4("[I] : APP Set LUX value:%d\n",*(uint8_t *)(*(int *)(iVar5 + 4) + 0x1b));
    uVar6 = *puVar3 | 0x2000;
  }
  *puVar3 = uVar6;
LAB_0081a9e0:
  *(uint32_t *)(argument_1 + 4) = 0;
  return;
}

/* Entree 0x0081AB44 | offset 0x0CB44 | 308 octets identifies
 * FUN_0081ab44
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_0081ab44(int argument_1)
{
  uint8_t uVar1;
  short sVar2;
  uint32_t *puVar3;
  int iVar4;
  uint32_t uVar5;
  char *pcVar6;
  int iVar7;
  uint32_t uVar8;

  puVar3 = DAT_0081ad34;
  sVar2 = *(short *)(argument_1 + 2);
  iVar4 = *DAT_0081ad30;
  if (sVar2 == 5) {
    if ((*(uint8_t **)(argument_1 + 8))[8] != -0x80) {
      *(int *)(argument_1 + 4) = DAT_0081ad2c;
    }
    iVar7 = DAT_0081ad7c;
    uVar1 = **(uint8_t **)(argument_1 + 8);
    *(uint8_t *)(*(int *)(iVar4 + 4) + 0x49) = uVar1;
    *(uint8_t *)(iVar7 + 0x47) = uVar1;
    FUN_0081e0b4("[I] : APP Set mileageUint value:%d\n",*(uint8_t *)(*(int *)(iVar4 + 4) + 0x49))
    ;
    iVar4 = DAT_0081ada4;
    uVar1 = *(uint8_t *)(iVar7 + 0x47);
    *(uint8_t *)(DAT_0081ada4 + 0x2e) = uVar1;
    *(uint8_t *)(iVar4 + 0x2d) = uVar1;
    appel_protege_abstrait();
    appel_protege_abstrait();
  }
  else {
    if (sVar2 == 7) {
      if (*(char *)(*(uint32_t **)(argument_1 + 8) + 2) != '\x03') {
        *(int *)(argument_1 + 4) = DAT_0081ad2c;
      }
      *(uint16_t *)(*(int *)(iVar4 + 4) + 0x5a) = *(uint8_t *)**(uint32_t **)(argument_1 + 8) - 0x30;
      iVar7 = **(int **)(argument_1 + 8);
      uVar8 = *(uint8_t *)(iVar7 + 3) - 0x30;
      uVar5 = (uint32_t)*(uint8_t *)(iVar7 + 2) * 0x10 + 0xd00 | (uint32_t)*(uint8_t *)(iVar7 + 1) << 8 | uVar8;
      *(uint16_t *)(*(int *)(iVar4 + 4) + 0x5c) =
           ((uint16_t)uVar8 & 0xf) +
           (uint16_t)((uVar5 << 0x14) >> 0x1c) * 100 + (uint16_t)((uVar5 << 0x18) >> 0x1c) * 10;
      *(uint32_t *)(*(int *)(iVar4 + 0x10) + 0x10) = *(uint32_t *)(*(int *)(iVar4 + 4) + 0x5a);
      FUN_00816ba2(5);
      uVar5 = *puVar3 | 0x20;
    }
    else {
      if (sVar2 != 8) {
        *(int *)(argument_1 + 4) = DAT_0081ad2c + 3;
        return;
      }
      if (*(char *)(*(uint32_t **)(argument_1 + 8) + 2) != '\x03') {
        *(int *)(argument_1 + 4) = DAT_0081ad2c;
      }
      pcVar6 = (char *)**(uint32_t **)(argument_1 + 8);
      *(uint8_t *)(*(int *)(iVar4 + 4) + 0x60) = pcVar6[1] - 0x30U | *pcVar6 << 4;
      *(uint8_t *)(*(int *)(iVar4 + 4) + 0x61) =
           *(char *)(**(int **)(argument_1 + 8) + 3) - 0x30U |
           *(char *)(**(int **)(argument_1 + 8) + 2) << 4;
      *(uint8_t *)(*(int *)(iVar4 + 4) + 0x62) =
           *(char *)(**(int **)(argument_1 + 8) + 5) - 0x30U |
           *(char *)(**(int **)(argument_1 + 8) + 4) << 4;
      *(uint8_t *)(*(int *)(iVar4 + 4) + 99) =
           *(char *)(**(int **)(argument_1 + 8) + 7) - 0x30U |
           *(char *)(**(int **)(argument_1 + 8) + 6) << 4;
      *(uint32_t *)(*(int *)(iVar4 + 0x10) + 0xc) = *(uint32_t *)(*(int *)(iVar4 + 4) + 0x60);
      uVar5 = *puVar3 | 8;
    }
    *puVar3 = uVar5;
  }
  *(uint32_t *)(argument_1 + 4) = 0;
  return;
}

/* Entree 0x0081AC78 | offset 0x0CC78 | 144 octets identifies
 * FUN_0081ac78
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_0081ac78(int argument_1)
{
  short sVar1;

  sVar1 = *(short *)(argument_1 + 2);
  if (sVar1 == 6) {
    if ((*(uint8_t **)(argument_1 + 8))[8] != '\x01') {
      *(int *)(argument_1 + 4) = DAT_0081ad2c;
    }
    FUN_0081e0b4("[I] : APP Set data resrt value:%d\n",**(uint8_t **)(argument_1 + 8));
    if (**(char **)(argument_1 + 8) != '\0') {
      FUN_00816ba2(5);
      appel_protege_abstrait();
    }
  }
  else if (sVar1 == 9) {
    if ((*(uint8_t **)(argument_1 + 8))[8] != '\x01') {
      *(int *)(argument_1 + 4) = DAT_0081ad2c;
    }
    FUN_0081e0b4("[I] : APP Set data resrt value:%d\n",**(uint8_t **)(argument_1 + 8));
    if (**(char **)(argument_1 + 8) != '\0') {
      FUN_00816ba2(5);
      *DAT_0081aeb4 = 3;
    }
  }
  else {
    if (sVar1 != 10) {
      *(int *)(argument_1 + 4) = DAT_0081ad2c + 3;
      return;
    }
    if ((*(uint8_t **)(argument_1 + 8))[8] != '\x01') {
      *(int *)(argument_1 + 4) = DAT_0081ad2c;
    }
    FUN_0081e0b4("[I] : APP find car value:%d\n",**(uint8_t **)(argument_1 + 8));
    if (**(char **)(argument_1 + 8) != '\0') {
      *(uint8_t *)(DAT_0081ada4 + 0x46) = 1;
      appel_protege_abstrait();
    }
  }
  *(uint32_t *)(argument_1 + 4) = 0;
  return;
}

/* Entree 0x0081AD08 | offset 0x0CD08 | 704 octets identifies
 * FUN_0081ad08
 * Repere : Écriture de propriétés
 * Contexte de lecture : Mise à jour du masque des remontées de propriétés.
 */
void FUN_0081ad08(int argument_1)
{
  int *piVar1;
  int iVar2;
  char *pcVar3;
  uint32_t uVar4;

  uVar4 = (uint32_t)**(uint8_t **)(argument_1 + 8);
  if ((*(uint8_t **)(argument_1 + 8))[8] != 1) {
    *(uint32_t *)(argument_1 + 4) = DAT_0081ad2c;
  }
  piVar1 = DAT_0081ad30;
  iVar2 = *DAT_0081ad30;
  switch(*(uint16_t *)(argument_1 + 2)) {
  case 0:
    **(uint32_t **)(iVar2 + 0xc) = uVar4;
    pcVar3 = "[I] : app set all com : %d\n";
    break;
  case 1:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xfffffffe | uVar4;
    pcVar3 = "[I] : app set driveMode com : %d\n";
    break;
  case 2:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xfffffffd | uVar4 << 1;
    pcVar3 = "[I] : app set electricity com : %d\n";
    break;
  case 3:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xfeffffff | uVar4 << 0x18;
    pcVar3 = "[I] : app set batSoc com : %d\n";
    break;
  case 4:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xfdffffff | uVar4 << 0x19;
    pcVar3 = "[I] : app set batVoltage com : %d\n";
    break;
  case 5:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xfbffffff | uVar4 << 0x1a;
    pcVar3 = "[I] : app set batCurrent com : %d\n";
    break;
  case 6:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xf7ffffff | uVar4 << 0x1b;
    pcVar3 = "[I] : app set batPower com : %d\n";
    break;
  case 7:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xfffffffb | uVar4 << 2;
    pcVar3 = "[I] : app set remainMileage com : %d\n";
    break;
  case 8:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xfffffff7 | uVar4 << 3;
    pcVar3 = "[I] : app set fault com : %d\n";
    break;
  case 9:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xffffffef | uVar4 << 4;
    pcVar3 = "[I] : app set currentMileage com : %d\n";
    break;
  case 10:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xffffffdf | uVar4 << 5;
    pcVar3 = "[I] : app set speed com : %d\n";
    break;
  case 0xb:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xffffffbf | uVar4 << 6;
    pcVar3 = "[I] : app set isBodyLock com : %d\n";
    break;
  case 0xc:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xffffff7f | uVar4 << 7;
    pcVar3 = "[I] : app set isCruise com : %d\n";
    break;
  case 0xd:
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xfffffeff | (uVar4 & 1) << 8;
    FUN_0081e0b4("[I] : app set isTailLight com : %d\n",uVar4 & 1);
    *(uint32_t *)(argument_1 + 4) = 0;
  case 0xe:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(*piVar1 + 0xc) = **(uint32_t **)(*piVar1 + 0xc) & 0xfffffdff | uVar4 << 9;
    pcVar3 = "[I] : app set energyRecovery com : %d\n";
    break;
  case 0xf:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xfffffbff | uVar4 << 10;
    pcVar3 = "[I] : app set sumMileage com : %d\n";
    break;
  case 0x10:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xfffff7ff | uVar4 << 0xb;
    pcVar3 = "[I] : app set driveState com : %d\n";
    break;
  case 0x11:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xffffefff | uVar4 << 0xc;
    pcVar3 = "[I] : app set driveTime com : %d\n";
    break;
  case 0x12:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xffffdfff | uVar4 << 0xd;
    pcVar3 = "[I] : app set maxSpeed com : %d\n";
    break;
  case 0x13:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xffffbfff | uVar4 << 0xe;
    pcVar3 = "[I] : app set batState com : %d\n";
    break;
  case 0x14:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xffff7fff | uVar4 << 0xf;
    pcVar3 = "[I] : app set batTemp com : %d\n";
    break;
  case 0x15:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xfffeffff | uVar4 << 0x10;
    pcVar3 = "[I] : app set bodyTemp com : %d\n";
    break;
  case 0x16:
    uVar4 = uVar4 & 1;
    **(uint32_t **)(iVar2 + 0xc) = **(uint32_t **)(iVar2 + 0xc) & 0xefffffff | uVar4 << 0x1c;
    pcVar3 = "[I] : app set lockMove com : %d\n";
    break;
  case 0x17:
    uVar4 = uVar4 & 1;
    *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) = *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) & 0xfffffffe | uVar4
    ;
    pcVar3 = "[I] : app set ASR com : %d\n";
    break;
  case 0x18:
    uVar4 = uVar4 & 1;
    *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) =
         *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) & 0xfffffff7 | uVar4 << 3;
    pcVar3 = "[I] : app set chargeState com : %d\n";
    break;
  case 0x19:
    uVar4 = uVar4 & 1;
    *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) =
         *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) & 0xffffffef | uVar4 << 4;
    pcVar3 = "[I] : app set chargeTimes com : %d\n";
    break;
  case 0x1a:
    uVar4 = uVar4 & 1;
    *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) =
         *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) & 0xffffffdf | uVar4 << 5;
    pcVar3 = "[I] : app set batSOH com : %d\n";
    break;
  case 0x1b:
    uVar4 = uVar4 & 1;
    *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) =
         *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) & 0xffffffbf | uVar4 << 6;
    pcVar3 = "[I] : app set switchMile com : %d\n";
    break;
  case 0x1c:
    uVar4 = uVar4 & 1;
    *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) =
         *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) & 0xffffff7f | uVar4 << 7;
    pcVar3 = "[I] : app set openLux com : %d\n";
    break;
  case 0x1d:
    uVar4 = uVar4 & 1;
    *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) =
         *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) & 0xfffffeff | uVar4 << 8;
    pcVar3 = "[I] : app set isTcs com : %d\n";
    break;
  case 0x1e:
    uVar4 = uVar4 & 1;
    *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) =
         *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) & 0xfffffdff | uVar4 << 9;
    pcVar3 = "[I] : app set isDownhill com : %d\n";
    break;
  case 0x1f:
    uVar4 = uVar4 & 1;
    *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) =
         *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) & 0xfffffbff | uVar4 << 10;
    pcVar3 = "[I] : app set isParking com : %d\n";
    break;
  case 0x20:
    uVar4 = uVar4 & 1;
    *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) =
         *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) & 0xfffff7ff | uVar4 << 0xb;
    pcVar3 = "[I] : app set lightMode com : %d\n";
    break;
  case 0x21:
    uVar4 = uVar4 & 1;
    *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) =
         *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) & 0xffffefff | uVar4 << 0xc;
    pcVar3 = "[I] : app set isFindCar com : %d\n";
    break;
  case 0x22:
    uVar4 = uVar4 & 1;
    *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) =
         *(uint32_t *)(*(int *)(iVar2 + 0xc) + 4) & 0xffffdfff | uVar4 << 0xd;
    pcVar3 = "[I] : app set isSysOn com : %d\n";
    break;
  default:
    *(uint32_t *)(argument_1 + 4) = DAT_0081b724;
    return;
  }
  FUN_0081e0b4(pcVar3,uVar4);
  *(uint32_t *)(argument_1 + 4) = 0;
  return;
}

/* Entree 0x0081B574 | offset 0x0D574 | 110 octets identifies
 * FUN_0081b574
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081b574(uint16_t *argument_1)
{
  char *pcVar1;

  FUN_0081e0b4("[I] : [on_property_set] siid %d, piid %d\n",*argument_1,argument_1[1]);
  pcVar1 = DAT_0081b754;
  if (*DAT_0081b754 == '\0') {
    *DAT_0081b754 = '\x01';
    FUN_0081e0b4("[I] : start SPEC_TEST after %d ms\n",600);
    FUN_00820130(*(uint32_t *)(pcVar1 + 4),600,0);
    FUN_0081e0b4("[W] : [miio_timer_start] !!!\n");
  }
  switch(*argument_1) {
  default:
    *(uint32_t *)(argument_1 + 2) = 0;
    break;
  case 1:
    FUN_0081b5e8(argument_1);
    break;
  case 2:
    FUN_0081a938(argument_1);
    break;
  case 3:
    FUN_0081ab44(argument_1);
    break;
  case 4:
    FUN_0081ac78(argument_1);
    break;
  case 5:
    FUN_0081ad08(argument_1);
  }
  *(uint32_t *)(argument_1 + 2) = 0;
  return;
}

/* Entree 0x0081B5E8 | offset 0x0D5E8 | 74 octets identifies
 * FUN_0081b5e8
 * Contexte de lecture : Traitement de la propriété mode de conduite.
 */
void FUN_0081b5e8(int argument_1)
{
  uint8_t uVar1;
  int *piVar2;
  int iVar3;

  if (*(short *)(argument_1 + 2) == 1) {
    if ((*(uint8_t **)(argument_1 + 8))[8] != -0x80) {
      *(int *)(argument_1 + 4) = DAT_0081b724 + -2;
    }
    piVar2 = DAT_0081b79c;
    uVar1 = **(uint8_t **)(argument_1 + 8);
    **(uint8_t **)(*DAT_0081b79c + 4) = uVar1;
    **(uint8_t **)(*piVar2 + 0x10) = uVar1;
    FUN_0081e0b4("[I] : APP Set DriveMode value:%d\n",**(uint8_t **)(*piVar2 + 4));
    *DAT_0081b7c4 = *DAT_0081b7c4 | 1;
    iVar3 = 0;
  }
  else {
    iVar3 = DAT_0081b724 + 1;
  }
  *(int *)(argument_1 + 4) = iVar3;
  return;
}
