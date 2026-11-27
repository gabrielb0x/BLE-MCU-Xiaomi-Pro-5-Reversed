/* Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015
 * AppPatch | 0x0081E41C à 0x0082075A
 * Relevé de décompilation C en ordre d'adresse.
 * Les références externes et les types reconstruits demandent
 * les images et les observations de l'analyse pour interprétation.
 * Voir README.md, index-routines.tsv et ../pseudo-source-ble.c.
 */

#include <stdbool.h>
#include <stdint.h>

/* Entree 0x0081E41C | offset 0x1041C | 208 octets identifies
 * FUN_0081e41c
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
short FUN_0081e41c(uint16_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4,uint16_t *argument_5,
                  int *argument_6)
{
  uint8_t bVar1;
  short sVar2;
  int iVar3;
  short *psVar4;
  uint32_t uVar5;
  int iVar6;
  uint32_t local_30;
  uint32_t local_2c;
  uint32_t local_28;
  uint32_t local_24;

  uVar5 = 0;
  while ((*(char *)(DAT_0081e7e4 + uVar5 * 0xc) == '\0' ||
         (*(uint16_t *)(DAT_0081e7e4 + uVar5 * 0xc + 4) != argument_2))) {
    uVar5 = uVar5 + 1 & 0xff;
    if (3 < uVar5) {
      return 0x40a;
    }
  }
  if (3 < uVar5) {
    return 0x40a;
  }
  iVar6 = DAT_0081e7e4 + uVar5 * 0xc;
  if (*(uint16_t *)(iVar6 + 6) <= argument_3) {
    return 0x40a;
  }
  if ((int)((uint32_t)*(uint8_t *)(*(int *)(iVar6 + 8) + argument_3 * 0x1c + 0x18) << 0x1d) < 0) {
    local_28 = 0;
    local_24 = 0;
    local_30 = (uint32_t)argument_1;
    local_2c = (uint32_t)(uint16_t)(*(short *)(iVar6 + 2) + (short)argument_3);
    FUN_0081df4a(0x41,&local_30);
  }
  psVar4 = (short *)(DAT_0081e7e4 + -4);
  sVar2 = *psVar4;
  if ((sVar2 == 0) && ((int)((uint32_t)*(uint8_t *)(*(int *)(iVar6 + 8) + argument_3 * 0x1c) << 0x1d) < 0)) {
    iVar3 = argument_3 * 0x1c + 0x12;
    bVar1 = *(uint8_t *)(*(int *)(iVar6 + 8) + iVar3);
    *argument_5 = (uint16_t)bVar1;
    if (argument_4 < bVar1) {
      *argument_5 = (uint16_t)*(uint8_t *)(*(int *)(iVar6 + 8) + iVar3) - (short)argument_4;
      *argument_6 = *(int *)(*(int *)(iVar6 + 8) + argument_3 * 0x1c + 0x14) + argument_4;
    }
    else {
      *argument_5 = 0;
      *argument_6 = 0;
    }
  }
  *psVar4 = 0;
  return sVar2;
}

/* Entree 0x0081E4EC | offset 0x104EC | 230 octets identifies
 * FUN_0081e4ec
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
short FUN_0081e4ec(uint16_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4,uint32_t argument_5,
                  uint32_t argument_6)
{
  short sVar1;
  uint16_t uVar2;
  int iVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  int iVar6;
  int iVar7;
  short *psVar8;
  uint32_t local_38;
  uint32_t local_34;
  uint32_t local_30;
  uint32_t local_2c;

  uVar4 = 0;
  while ((*(char *)(DAT_0081e7e4 + uVar4 * 0xc) == '\0' ||
         (*(uint16_t *)(DAT_0081e7e4 + uVar4 * 0xc + 4) != argument_2))) {
    uVar4 = uVar4 + 1 & 0xff;
    if (3 < uVar4) {
      return 0x40a;
    }
  }
  if (3 < uVar4) {
    return 0x40a;
  }
  iVar6 = DAT_0081e7e4 + uVar4 * 0xc;
  if (*(uint16_t *)(iVar6 + 6) <= argument_3) {
    return 0x40a;
  }
  uVar5 = 0x40;
  if ((int)((uint32_t)*(uint8_t *)(*(int *)(iVar6 + 8) + argument_3 * 0x1c + 0x18) << 0x19) < 0) {
    uVar5 = 0x42;
  }
  local_38 = (uint32_t)argument_1;
  local_30 = argument_6;
  local_34 = (uint32_t)(uint16_t)(*(short *)(iVar6 + 2) + (short)argument_3);
  local_2c = argument_5 & 0xff;
  FUN_0081df4a(uVar5,&local_38);
  psVar8 = (short *)(DAT_0081e7e4 + -4);
  sVar1 = *psVar8;
  if ((sVar1 == 0) &&
     (iVar3 = *(int *)(iVar6 + 8), (int)((uint32_t)*(uint8_t *)(iVar3 + argument_3 * 0x1c) << 0x1d) < 0)) {
    iVar7 = argument_3 * 0x1c + 0x12;
    uVar4 = (uint32_t)(*(uint16_t *)(iVar3 + iVar7) >> 8);
    if (uVar4 < argument_5) {
      argument_5 = uVar4;
    }
    func_0x00059e9a(*(uint32_t *)(iVar3 + argument_3 * 0x1c + 0x14),argument_6,argument_5);
    uVar2 = *(uint16_t *)(*(int *)(iVar6 + 8) + iVar7) & 0xff00;
    *(uint16_t *)(*(int *)(iVar6 + 8) + iVar7) = uVar2;
    *(uint16_t *)(*(int *)(iVar6 + 8) + iVar7) = uVar2 | (uint16_t)argument_5;
  }
  *psVar8 = 0;
  return sVar1;
}

/* Entree 0x0081E656 | offset 0x10656 | 600 octets identifies
 * FUN_0081e656
 * Repere : Construction de services GATT
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : enregistrer_services_application.
 */

/* Entree 0x0081E9E8 | offset 0x109E8 | 274 octets identifies
 * FUN_0081e9e8
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_0081e9e8(uint32_t argument_1,char argument_2,int argument_3,int argument_4,uint32_t argument_5)
{
  uint16_t uVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  char *pcVar5;
  uint32_t uVar6;
  uint32_t uVar7;

  if (argument_4 == 0) {
    FUN_0081e0b4("[E] RTK_GATT: gatt server set failed: invalue address");
    return 5;
  }
  iVar2 = FUN_0081e3e4(argument_2);
  if (iVar2 == 0) {
    return 0xe;
  }
  uVar6 = (uint32_t)(uint8_t)(argument_2 - *(char *)(iVar2 + 2));
  uVar3 = (uint32_t)CONCAT11(*(uint8_t *)(*(int *)(iVar2 + 8) + uVar6 * 0x1c + 3),
                         *(uint8_t *)(*(int *)(iVar2 + 8) + uVar6 * 0x1c + 2));
  iVar4 = FUN_0081e348();
  if (iVar4 == 0) {
    FUN_0081e0b4("[D] RTK_GATT: gatt server set uuid(%d) value",uVar3);
    uVar7 = argument_3 + argument_5;
    uVar3 = (uint32_t)*(uint16_t *)(*(int *)(iVar2 + 8) + uVar6 * 0x1c);
    if (uVar3 == 0) {
      FUN_0081e0b4("[D] RTK_GATT: gatt server set void value");
      uVar3 = (uint32_t)*(uint16_t *)(*(int *)(iVar2 + 8) + uVar6 * 0x1c + 0x12);
      if (uVar3 < uVar7) {
        argument_5 = uVar3 - argument_3;
      }
      iVar2 = *(int *)(*(int *)(iVar2 + 8) + uVar6 * 0x1c + 0x14);
    }
    else {
      if (-1 < (int)(uVar3 << 0x1e)) {
        if ((int)(uVar3 << 0x1d) < 0) {
          FUN_0081e0b4("[D] RTK_GATT: gatt server set appl value");
          iVar4 = uVar6 * 0x1c + 0x12;
          uVar3 = (uint32_t)(*(uint16_t *)(*(int *)(iVar2 + 8) + iVar4) >> 8);
          if (uVar3 < uVar7) {
            argument_5 = uVar3 - argument_3;
          }
          func_0x00059e9a(*(int *)(*(int *)(iVar2 + 8) + uVar6 * 0x1c + 0x14) + argument_3,argument_4,
                          argument_5 & 0xffff);
          uVar1 = *(uint16_t *)(*(int *)(iVar2 + 8) + iVar4) & 0xff00;
          *(uint16_t *)(*(int *)(iVar2 + 8) + iVar4) = uVar1;
          *(uint16_t *)(*(int *)(iVar2 + 8) + iVar4) = uVar1 | (short)argument_3 + (short)argument_5;
          return 0;
        }
        pcVar5 = "[D] RTK_GATT: gatt server set faild: invalid flag(%d)";
        goto LAB_0081eaf2;
      }
      FUN_0081e0b4("[D] RTK_GATT: gatt server set incl value");
      uVar3 = (uint32_t)*(uint16_t *)(*(int *)(iVar2 + 8) + uVar6 * 0x1c + 0x12);
      if (uVar3 < uVar7) {
        argument_5 = uVar3 - argument_3;
      }
      iVar2 = *(int *)(iVar2 + 8) + uVar6 * 0x1c;
      argument_3 = argument_3 + 4;
    }
    func_0x00059e9a(iVar2 + argument_3,argument_4,argument_5 & 0xffff);
    return 0;
  }
  pcVar5 = "[E] RTK_GATT: gatt server set failed: fixed uuid(%d)";
LAB_0081eaf2:
  FUN_0081e0b4(pcVar5,uVar3);
  return 0x10;
}

/* Entree 0x0081EAFA | offset 0x10AFA | 116 octets identifies
 * FUN_0081eafa
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_0081eafa(uint32_t argument_1,char argument_2,int argument_3,uint8_t *argument_4)
{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  uint32_t uVar4;

  if (argument_3 == 0) {
    return 5;
  }
  if (argument_4 == (uint8_t *)0x0) {
    return 8;
  }
  iVar1 = FUN_0081e3e4(argument_2);
  if (iVar1 == 0) {
    return 0xe;
  }
  iVar3 = *(int *)(iVar1 + 8);
  uVar2 = (uint32_t)(uint8_t)(argument_2 - *(char *)(iVar1 + 2));
  uVar4 = (uint32_t)*(uint16_t *)(iVar3 + uVar2 * 0x1c);
  if (uVar4 != 0) {
    if ((int)(uVar4 << 0x1e) < 0) {
      *argument_4 = *(uint8_t *)(iVar3 + uVar2 * 0x1c + 0x12);
      iVar1 = uVar2 * 0x1c + 4 + *(int *)(iVar1 + 8);
      goto LAB_0081eb58;
    }
    if (-1 < (int)(uVar4 << 0x1d)) {
      return 0xe;
    }
  }
  *argument_4 = *(uint8_t *)(iVar3 + uVar2 * 0x1c + 0x12);
  iVar1 = *(int *)(*(int *)(iVar1 + 8) + uVar2 * 0x1c + 0x14);
LAB_0081eb58:
  func_0x00059e9a(argument_3,iVar1);
  return 0;
}

/* Entree 0x0081EB6A | offset 0x10B6A | 112 octets identifies
 * FUN_0081eb6a
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t
FUN_0081eb6a(uint8_t argument_1,uint32_t argument_2,char argument_3,uint32_t argument_4,int argument_5,
            uint32_t argument_6,uint32_t argument_7)
{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  uint32_t uVar4;

  if (argument_5 == 0) {
    uVar3 = 5;
  }
  else {
    iVar1 = FUN_0081e3e4(argument_3);
    if (iVar1 == 0) {
      uVar3 = 0xe;
    }
    else {
      uVar4 = (uint32_t)(uint8_t)(argument_3 - *(char *)(iVar1 + 2));
      iVar2 = FUN_0081e348(CONCAT11(*(uint8_t *)(*(int *)(iVar1 + 8) + uVar4 * 0x1c + 3),
                                    *(uint8_t *)(*(int *)(iVar1 + 8) + uVar4 * 0x1c + 2)));
      if (iVar2 == 0) {
        iVar1 = func_0x0004f7a4(argument_1,*(uint8_t *)(iVar1 + 4),uVar4,argument_5,argument_6,argument_7);
        if (iVar1 == 0) {
          uVar3 = 0x11;
        }
        else {
          uVar3 = 0;
        }
      }
      else {
        uVar3 = 0x10;
      }
    }
  }
  return uVar3;
}

/* Entree 0x0081EBDA | offset 0x10BDA | 14 octets identifies
 * FUN_0081ebda
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_0081ebda(uint32_t argument_1,int argument_2)
{
  if (argument_2 == 0) {
    *DAT_0081ed34 = 0x408;
  }
  return 0;
}

/* Entree 0x0081EBE8 | offset 0x10BE8 | 102 octets identifies
 * FUN_0081ebe8
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_0081ebe8(uint16_t *argument_1,char *argument_2)
{
  int iVar1;

  if (*argument_2 == '\x01') {
    *(uint8_t *)(argument_1 + 1) = 0;
  }
  else {
    *(uint8_t *)(argument_1 + 1) = 1;
  }
  *(uint8_t *)((int)argument_1 + 3) = 0x28;
  *(uint32_t *)(argument_1 + 0xc) = 1;
  if (*(int *)(argument_2 + 4) == 0) {
    *argument_1 = 0x802;
    *(char *)(argument_1 + 2) = argument_2[8];
    *(char *)((int)argument_1 + 5) = (char)((uint16_t)*(uint16_t *)(argument_2 + 8) >> 8);
    argument_1[9] = 2;
    *(uint32_t *)(argument_1 + 10) = 0;
  }
  else {
    *argument_1 = 0x800;
    iVar1 = DAT_0081ed30;
    argument_1[9] = 0x10;
    iVar1 = func_0x00025d60(0,0x10,iVar1 + -0x2d,0xfa);
    *(int *)(argument_1 + 10) = iVar1;
    if (iVar1 == 0) {
      return 4;
    }
    func_0x00059e9a(iVar1,argument_2 + 8,0x10);
  }
  return 0;
}

/* Entree 0x0081EC4E | offset 0x10C4E | 146 octets identifies
 * FUN_0081ec4e
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_0081ec4e(uint16_t *argument_1,int *argument_2)
{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;

  if (*argument_2 == 0) {
    *(char *)(argument_1 + 1) = (char)argument_2[1];
    *(char *)((int)argument_1 + 3) = (char)((uint16_t)(short)argument_2[1] >> 8);
  }
  else {
    *argument_1 = 1;
    func_0x00059e9a(argument_1 + 1,argument_2 + 1,0x10);
  }
  *argument_1 = *argument_1 | 4;
  iVar1 = DAT_0081ed30;
  argument_1[9] = (uint16_t)*(uint8_t *)(argument_2 + 7) << 8;
  uVar2 = func_0x00025d60(0,(char)argument_2[7],iVar1 + -0x19,299);
  *(uint32_t *)(argument_1 + 10) = uVar2;
  func_0x0005a01c(uVar2,(char)argument_2[7]);
  if (*(int *)(argument_1 + 10) != 0) {
    if (argument_2[6] != 0) {
      func_0x00059e9a(*(int *)(argument_1 + 10),argument_2[6],(char)argument_2[7]);
    }
    if (*(char *)((int)argument_2 + 0x21) == '\0') {
      uVar3 = *(uint32_t *)(argument_1 + 0xc) | 1;
    }
    else {
      uVar3 = *(uint32_t *)(argument_1 + 0xc) | 4;
    }
    *(uint32_t *)(argument_1 + 0xc) = uVar3;
    if (*(char *)((int)argument_2 + 0x22) == '\0') {
      uVar3 = *(uint32_t *)(argument_1 + 0xc) | 0x10;
    }
    else {
      uVar3 = *(uint32_t *)(argument_1 + 0xc) | 0x40;
    }
    *(uint32_t *)(argument_1 + 0xc) = uVar3;
    return 0;
  }
  return 4;
}

/* Entree 0x0081ECE0 | offset 0x10CE0 | 100 octets identifies
 * FUN_0081ece0
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : compter_attributs_gatt.
 */

/* Entree 0x0081EECC | offset 0x10ECC | 92 octets identifies
 * FUN_0081eecc
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081eecc(int argument_1,short argument_2)
{
  short sVar1;
  uint32_t uVar2;
  int iVar3;

  for (uVar2 = 0; uVar2 < *(uint8_t *)(argument_1 + 0x18); uVar2 = uVar2 + 1 & 0xff) {
    iVar3 = *(int *)(argument_1 + 0x1c) + uVar2 * 0x30;
    sVar1 = argument_2 + 2;
    *(short *)(iVar3 + 0x1e) = sVar1;
    FUN_0081e0b4("[D] RTK_GATT: character value handle: %d",sVar1);
    if ((int)((uint32_t)*(uint8_t *)(iVar3 + 0x14) << 0x1b) < 0) {
      sVar1 = argument_2 + 3;
    }
    if ((*(uint8_t *)(iVar3 + 0x14) & 1) != 0) {
      sVar1 = sVar1 + 1;
    }
    if (*(int *)(iVar3 + 0x24) != 0) {
      sVar1 = sVar1 + 1;
    }
    if (*(int *)(iVar3 + 0x28) != 0) {
      sVar1 = sVar1 + 1;
    }
    if (*(int *)(iVar3 + 0x2c) != 0) {
      sVar1 = sVar1 + 1;
    }
    argument_2 = sVar1;
  }
  return;
}

/* Entree 0x0081EF7C | offset 0x10F7C | 10 octets identifies
 * FUN_0081ef7c
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_0081ef7c(void)
{
  FUN_00827c3c();
  return 0;
}

/* Entree 0x0081EFC4 | offset 0x10FC4 | 62 octets identifies
 * FUN_0081efc4
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
uint32_t FUN_0081efc4(void)
{
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;

  FUN_0081e0b4("[D] RTK_NVM: mible record init");
  func_0x0000b906(DAT_0081f3b0,2000,0x28);
  iVar1 = DAT_0081f3b0;
  uVar2 = 0;
  do {
    puVar3 = (uint32_t *)(iVar1 + uVar2 * 8);
    if ((*(char *)((int)puVar3 + 5) != '\0') && (*(char *)((int)puVar3 + 5) != '\x01')) {
      *puVar3 = 0;
      puVar3[1] = 0;
    }
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 5);
  appel_protege_abstrait();
  appel_protege_abstrait();
  return 0;
}

/* Entree 0x0081F01C | offset 0x1101C | 66 octets identifies
 * FUN_0081f01c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081F05E | offset 0x1105E | 30 octets identifies
 * FUN_0081f05e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081F07C | offset 0x1107C | 242 octets identifies
 * FUN_0081f07c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081F16E | offset 0x1116E | 106 octets identifies
 * FUN_0081f16e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081F1D8 | offset 0x111D8 | 134 octets identifies
 * FUN_0081f1d8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081F25E | offset 0x1125E | 210 octets identifies
 * FUN_0081f25e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081F330 | offset 0x11330 | 154 octets identifies
 * FUN_0081f330
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081F598 | offset 0x11598 | 26 octets identifies
 * FUN_0081f598
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081F5B2 | offset 0x115B2 | 184 octets identifies
 * FUN_0081f5b2
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081F66A | offset 0x1166A | 282 octets identifies
 * FUN_0081f66a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081FBD2 | offset 0x11BD2 | 4 octets identifies
 * FUN_0081fbd2
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081FBD6 | offset 0x11BD6 | 166 octets identifies
 * FUN_0081fbd6
 * Repere : Finalisation OTA BLE locale
 * Fin de mise à jour BLE.
 * Demande la finalisation des images de la carte radio puis son redémarrage.
 */

/* Entree 0x0081FC7C | offset 0x11C7C | 44 octets identifies
 * FUN_0081fc7c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081FD76 | offset 0x11D76 | 46 octets identifies
 * FUN_0081fd76
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081FDA4 | offset 0x11DA4 | 24 octets identifies
 * FUN_0081fda4
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081FDBC | offset 0x11DBC | 46 octets identifies
 * FUN_0081fdbc
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081FDEA | offset 0x11DEA | 24 octets identifies
 * FUN_0081fdea
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081FE02 | offset 0x11E02 | 22 octets identifies
 * FUN_0081fe02
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081FFFC | offset 0x11FFC | 18 octets identifies
 * FUN_0081fffc
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082000E | offset 0x1200E | 44 octets identifies
 * FUN_0082000e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082003A | offset 0x1203A | 90 octets identifies
 * FUN_0082003a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00820094 | offset 0x12094 | 90 octets identifies
 * FUN_00820094
 * Contexte de lecture : Gestion des temporisateurs et de leurs rappels.
 */
uint32_t FUN_00820094(int *argument_1,uint32_t argument_2,int argument_3)
{
  int iVar1;
  int iVar2;
  uint32_t uVar3;

  iVar1 = DAT_00820270;
  if (argument_1 == (int *)0x0) {
    return 6;
  }
  uVar3 = 10;
  while (*(int *)(DAT_00820270 + uVar3 * 0xc) != 0) {
    uVar3 = uVar3 + 1 & 0xff;
    if (0x13 < uVar3) {
      return 4;
    }
  }
  if (0x13 < uVar3) {
    return 4;
  }
  iVar2 = FUN_00827aee(&DAT_00820278,0xffffff,argument_3 != 0,0,DAT_00820274);
  *argument_1 = iVar2;
  if (iVar2 == 0) {
    return 0xc;
  }
  *(int *)(iVar1 + uVar3 * 0xc) = iVar2;
  *(uint32_t *)(iVar1 + uVar3 * 0xc + 4) = argument_2;
  return 0;
}

/* Entree 0x008200EE | offset 0x120EE | 66 octets identifies
 * FUN_008200ee
 * Contexte de lecture : Libération d'une entrée de temporisateur.
 */
uint32_t FUN_008200ee(int argument_1)
{
  uint32_t uVar1;
  int iVar2;
  int local_8;

  iVar2 = DAT_00820270;
  if (argument_1 == 0) {
    return 6;
  }
  uVar1 = 0;
  do {
    if (*(int *)(DAT_00820270 + uVar1 * 0xc) == argument_1) {
      *(uint32_t *)(DAT_00820270 + uVar1 * 0xc) = 0;
      iVar2 = iVar2 + uVar1 * 0xc;
      *(uint32_t *)(iVar2 + 4) = 0;
      *(uint32_t *)(iVar2 + 8) = 0;
      local_8 = argument_1;
      func_0x00026c86(&local_8);
      return 0;
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x14);
  return 2;
}

/* Entree 0x00820130 | offset 0x12130 | 58 octets identifies
 * FUN_00820130
 * Contexte de lecture : Gestion des temporisateurs et de leurs rappels.
 */
int64_t FUN_00820130(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3)
{
  uint32_t uVar1;
  uint32_t local_18;
  uint32_t uStack_14;
  uint32_t uStack_10;

  if (argument_1 == 0) {
    return 6;
  }
  uVar1 = 0;
  do {
    if (*(uint32_t *)(DAT_00820270 + uVar1 * 0xc) == argument_1) {
      *(uint32_t *)(DAT_00820270 + uVar1 * 0xc + 8) = argument_3;
      local_18 = argument_1;
      uStack_14 = argument_2;
      uStack_10 = argument_3;
      func_0x00026c3e(&local_18);
      return (uint64_t)local_18 << 0x20;
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x14);
  return CONCAT44(argument_1,2);
}

/* Entree 0x0082016A | offset 0x1216A | 48 octets identifies
 * FUN_0082016a
 * Contexte de lecture : Arrêt d'un temporisateur existant.
 */
uint32_t FUN_0082016a(int argument_1)
{
  uint32_t uVar1;
  int local_8;

  if (argument_1 == 0) {
    return 6;
  }
  uVar1 = 0;
  do {
    if (*(int *)(DAT_00820270 + uVar1 * 0xc) == argument_1) {
      local_8 = argument_1;
      func_0x00026c64(&local_8);
      return 0;
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x14);
  return 2;
}

/* Entree 0x0082019A | offset 0x1219A | 50 octets identifies
 * FUN_0082019a
 * Contexte de lecture : Gestion des temporisateurs et de leurs rappels.
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0082019a(void)
{
  int iVar1;
  int iVar2;
  int iVar3;

  iVar1 = DAT_00820270;
  *(int *)(DAT_00820270 + -8) = *(int *)(DAT_00820270 + -8) + 1;
  *(uint32_t *)(iVar1 + -4) = _DAT_40000160;
  iVar2 = func_0x00025eb2(0);
  iVar3 = func_0x00025eb2(1);
  FUN_0081e0b4("[D] RTK_OS: systime: %u, memory free %d\n!",*(uint32_t *)(iVar1 + -8),
               iVar2 + iVar3);
  return;
}

/* Entree 0x008202E4 | offset 0x122E4 | 84 octets identifies
 * FUN_008202e4
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00820338 | offset 0x12338 | 112 octets identifies
 * FUN_00820338
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008203A8 | offset 0x123A8 | 216 octets identifies
 * FUN_008203a8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00820480 | offset 0x12480 | 132 octets identifies
 * FUN_00820480
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008204DE | offset 0x124DE | 94 octets identifies
 * FUN_008204de
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082053C | offset 0x1253C | 2 octets identifies
 * thunk_FUN_00820544
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00820544 | offset 0x12544 | 14 octets identifies
 * FUN_00820544
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082054C | offset 0x1254C | 184 octets identifies
 * FUN_0082054c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00820604 | offset 0x12604 | 32 octets identifies
 * FUN_00820604
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00820624 | offset 0x12624 | 30 octets identifies
 * FUN_00820624
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00820642 | offset 0x12642 | 66 octets identifies
 * FUN_00820642
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00820684 | offset 0x12684 | 64 octets identifies
 * FUN_00820684
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00820738 | offset 0x12738 | 20 octets identifies
 * FUN_00820738
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082074C | offset 0x1274C | 14 octets identifies
 * FUN_0082074c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082075A | offset 0x1275A | 14 octets identifies
 * FUN_0082075a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */
