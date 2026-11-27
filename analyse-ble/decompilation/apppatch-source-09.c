/* Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015
 * AppPatch | 0x0081B7C8 à 0x0081E3E4
 * Relevé de décompilation C en ordre d'adresse.
 * Les références externes et les types reconstruits demandent
 * les images et les observations de l'analyse pour interprétation.
 * Voir README.md, index-routines.tsv et ../pseudo-source-ble.c.
 */

#include <stdbool.h>
#include <stdint.h>

/* Entree 0x0081B7C8 | offset 0x0D7C8 | 244 octets identifies
 * FUN_0081b7c8
 * Contexte de lecture : Lecture des propriétés générales et de batterie.
 */
void FUN_0081b7c8(int argument_1)
{
  int *piVar1;
  int iVar2;
  char *pcVar3;
  uint32_t uVar4;
  uint32_t in_fpscr;
  uint32_t uVar5;

  piVar1 = DAT_0081bbac;
  iVar2 = *DAT_0081bbac;
  switch(*(uint16_t *)(argument_1 + 2)) {
  default:
    *(uint32_t *)(argument_1 + 4) = 0xfffff05f;
    return;
  case 1:
    uVar5 = FUN_0082fea8(**(uint8_t **)(iVar2 + 4));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar4 = (uint32_t)**(uint8_t **)(*piVar1 + 4);
    pcVar3 = "[I] : get driveMode value %d";
    break;
  case 2:
    uVar5 = FUN_0082fea8(*(uint8_t *)(*(int *)(iVar2 + 4) + 1));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar4 = (uint32_t)*(uint8_t *)(*(int *)(*piVar1 + 4) + 1);
    pcVar3 = "[I] : get electricity value %d";
    break;
  case 3:
    uVar5 = FUN_0082fee0(*(uint16_t *)(*(int *)(iVar2 + 4) + 0x3a));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar4 = (uint32_t)*(uint16_t *)(*(int *)(*piVar1 + 4) + 0x3a);
    pcVar3 = "[I] : get batSoc value %d";
    break;
  case 4:
    uVar5 = VectorSignedToFloat(*(uint32_t *)(*(int *)(iVar2 + 4) + 0x3c),
                                (uint8_t)(in_fpscr >> 0x16) & 3);
    uVar5 = FUN_0082fdbc(uVar5);
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar4 = *(uint32_t *)(*(int *)(*piVar1 + 4) + 0x3c);
    pcVar3 = "[I] : get batVoltage value %f";
    break;
  case 5:
    uVar5 = VectorSignedToFloat(*(uint32_t *)(*(int *)(iVar2 + 4) + 0x40),
                                (uint8_t)(in_fpscr >> 0x16) & 3);
    uVar5 = FUN_0082fdbc(uVar5);
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar4 = *(uint32_t *)(*(int *)(*piVar1 + 4) + 0x40);
    pcVar3 = "[I] : get batCurrent value %f";
    break;
  case 6:
    uVar5 = VectorSignedToFloat(*(uint32_t *)(*(int *)(iVar2 + 4) + 0x44),
                                (uint8_t)(in_fpscr >> 0x16) & 3);
    uVar5 = FUN_0082fdbc(uVar5);
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar4 = *(uint32_t *)(*(int *)(*piVar1 + 4) + 0x44);
    pcVar3 = "[I] : get batPower value %f";
    break;
  case 7:
    uVar5 = VectorSignedToFloat(*(uint32_t *)(*(int *)(iVar2 + 4) + 4),
                                (uint8_t)(in_fpscr >> 0x16) & 3);
    uVar5 = FUN_0082fdbc(uVar5);
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar4 = *(uint32_t *)(*(int *)(*piVar1 + 4) + 4);
    pcVar3 = "[I] : get remainMileage value %f";
    break;
  case 8:
    uVar5 = FUN_0082fea8(*(uint8_t *)(*(int *)(iVar2 + 4) + 8));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar4 = (uint32_t)*(uint8_t *)(*(int *)(*piVar1 + 4) + 8);
    pcVar3 = "[I] : get fault value %d";
    break;
  case 9:
    uVar5 = VectorSignedToFloat(*(uint32_t *)(*(int *)(iVar2 + 4) + 0xc),
                                (uint8_t)(in_fpscr >> 0x16) & 3);
    uVar5 = FUN_0082fdbc(uVar5);
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar4 = *(uint32_t *)(*(int *)(*piVar1 + 4) + 0xc);
    pcVar3 = "[I] : get currentMileage value %f";
  }
  FUN_0081e0b4(pcVar3,uVar4);
  return;
}

/* Entree 0x0081B8C8 | offset 0x0D8C8 | 420 octets identifies
 * FUN_0081b8c8
 * Repere : Lecture de propriétés
 * Contexte de lecture : Lecture des propriétés de conduite et d'affichage.
 */
void FUN_0081b8c8(int argument_1)
{
  uint8_t bVar1;
  int *piVar2;
  int iVar3;
  char *pcVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  uint32_t in_fpscr;

  piVar2 = DAT_0081bbac;
  iVar3 = *DAT_0081bbac;
  switch(*(uint16_t *)(argument_1 + 2)) {
  default:
    *(uint32_t *)(argument_1 + 4) = 0xfffff05f;
    return;
  case 1:
    uVar5 = VectorSignedToFloat(*(uint32_t *)(*(int *)(iVar3 + 4) + 0x10),
                                (uint8_t)(in_fpscr >> 0x16) & 3);
    uVar5 = FUN_0082fdbc(uVar5);
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar6 = *(uint32_t *)(*(int *)(*piVar2 + 4) + 0x10);
    pcVar4 = "[I] : get speed value %f";
    break;
  case 2:
    uVar5 = FUN_0082fc54(*(uint8_t *)(*(int *)(iVar3 + 4) + 0x14));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar6 = (uint32_t)*(uint8_t *)(*(int *)(*piVar2 + 4) + 0x14);
    pcVar4 = "[I] : get isBodyLock value %d";
    break;
  case 3:
    *(uint8_t *)(DAT_0081bd08 + 2) = 1;
    uVar5 = FUN_0082fc54(*(uint8_t *)(*(int *)(iVar3 + 4) + 0x15));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar6 = (uint32_t)*(uint8_t *)(*(int *)(*piVar2 + 4) + 0x15);
    pcVar4 = "[I] : get isCruise value %d";
    break;
  case 4:
    uVar5 = FUN_0082fc54(*(uint8_t *)(*(int *)(iVar3 + 4) + 0x16));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar6 = (uint32_t)*(uint8_t *)(*(int *)(*piVar2 + 4) + 0x16);
    pcVar4 = "[I] : get isTailLight value %d";
    break;
  case 5:
    uVar5 = FUN_0082fea8(*(uint8_t *)(*(int *)(iVar3 + 4) + 0x20));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    bVar1 = *(uint8_t *)(*(int *)(*piVar2 + 4) + 0x20);
    goto LAB_0081ba4a;
  case 6:
    uVar5 = VectorSignedToFloat(*(uint32_t *)(*(int *)(iVar3 + 4) + 0x24),
                                (uint8_t)(in_fpscr >> 0x16) & 3);
    uVar5 = FUN_0082fdbc(uVar5);
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar6 = *(uint32_t *)(*(int *)(*piVar2 + 4) + 0x24);
    pcVar4 = "[I] : get sumMileage value %f";
    break;
  case 7:
    uVar5 = FUN_0082fea8(*(uint8_t *)(*(int *)(iVar3 + 4) + 0x28));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar6 = (uint32_t)*(uint8_t *)(*(int *)(*piVar2 + 4) + 0x28);
    pcVar4 = "[I] : get driveState value %d";
    break;
  case 8:
    uVar5 = VectorSignedToFloat(*(uint32_t *)(*(int *)(iVar3 + 4) + 0x2c),
                                (uint8_t)(in_fpscr >> 0x16) & 3);
    uVar5 = FUN_0082fdbc(uVar5);
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar6 = *(uint32_t *)(*(int *)(*piVar2 + 4) + 0x2c);
    pcVar4 = "[I] : get driveTime value %f";
    break;
  case 9:
    uVar5 = VectorSignedToFloat(*(uint32_t *)(*(int *)(iVar3 + 4) + 0x30),
                                (uint8_t)(in_fpscr >> 0x16) & 3);
    uVar5 = FUN_0082fdbc(uVar5);
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar6 = *(uint32_t *)(*(int *)(*piVar2 + 4) + 0x30);
    pcVar4 = "[I] : get maxSpeed value %f";
    break;
  case 10:
    uVar5 = FUN_0082fc54(*(uint8_t *)(*(int *)(iVar3 + 4) + 0x17));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar6 = (uint32_t)*(uint8_t *)(*(int *)(*piVar2 + 4) + 0x17);
    pcVar4 = "[I] : get Asr value %f";
    break;
  case 0xb:
    uVar5 = FUN_0082fc54(*(uint8_t *)(*(int *)(iVar3 + 4) + 0x18));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar6 = (uint32_t)*(uint8_t *)(*(int *)(*piVar2 + 4) + 0x18);
    pcVar4 = "[I] : get mile value %f";
    break;
  case 0xc:
    uVar5 = FUN_0082fc54(*(uint8_t *)(*(int *)(iVar3 + 4) + 0x19));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar6 = (uint32_t)*(uint8_t *)(*(int *)(*piVar2 + 4) + 0x19);
    goto LAB_0081ba12;
  case 0xd:
    uVar5 = FUN_0082fc54(*(uint8_t *)(*(int *)(iVar3 + 4) + 0x1a));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar6 = (uint32_t)*(uint8_t *)(*(int *)(*piVar2 + 4) + 0x1a);
    goto LAB_0081ba12;
  case 0xe:
    uVar5 = FUN_0082fc54(*(uint8_t *)(*(int *)(iVar3 + 4) + 0x1d));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar6 = (uint32_t)*(uint8_t *)(*(int *)(*piVar2 + 4) + 0x1d);
    goto LAB_0081ba12;
  case 0xf:
    uVar5 = FUN_0082fc54(*(uint8_t *)(*(int *)(iVar3 + 4) + 0x1e));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar6 = (uint32_t)*(uint8_t *)(*(int *)(*piVar2 + 4) + 0x1e);
    goto LAB_0081ba12;
  case 0x10:
    uVar5 = FUN_0082fea8(*(uint8_t *)(*(int *)(iVar3 + 4) + 0x1f));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    bVar1 = *(uint8_t *)(*(int *)(*piVar2 + 4) + 0x1f);
LAB_0081ba4a:
    uVar6 = (uint32_t)bVar1;
    pcVar4 = "[I] : get energyRecovery value %d";
    break;
  case 0x11:
    uVar5 = FUN_0082fc54(*(uint8_t *)(*(int *)(iVar3 + 4) + 0x1b));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar6 = (uint32_t)*(uint8_t *)(*(int *)(*piVar2 + 4) + 0x1b);
    goto LAB_0081ba12;
  case 0x12:
    uVar5 = FUN_0082fc54(*(uint8_t *)(*(int *)(iVar3 + 4) + 0x1c));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    uVar6 = (uint32_t)*(uint8_t *)(*(int *)(*piVar2 + 4) + 0x1c);
LAB_0081ba12:
    pcVar4 = "[I] : get lux value %f";
  }
  FUN_0081e0b4(pcVar4,uVar6);
  return;
}

/* Entree 0x0081BA80 | offset 0x0DA80 | 68 octets identifies
 * FUN_0081ba80
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081ba80(int argument_1,uint32_t argument_2,int argument_3)
{
  uint8_t bVar1;
  uint32_t uVar2;
  uint8_t local_38 [36];

  for (uVar2 = 0; uVar2 < argument_2; uVar2 = uVar2 + 1 & 0xff) {
    bVar1 = *(uint8_t *)(argument_1 + uVar2);
    local_38[uVar2 * 2] = bVar1 >> 4;
    local_38[uVar2 * 2 + 1] = bVar1 & 0xf;
  }
  for (uVar2 = 0; uVar2 < argument_2 << 1; uVar2 = uVar2 + 1 & 0xff) {
    FUN_00828bd4(argument_3 + uVar2,&DAT_0081be30,local_38[uVar2]);
  }
  return;
}

/* Entree 0x0081BAC4 | offset 0x0DAC4 | 394 octets identifies
 * FUN_0081bac4
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081bac4(int argument_1)
{
  int iVar1;
  char cVar2;
  int *piVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  char *pcVar6;
  int iVar7;
  char *pcVar8;
  int iVar9;
  char local_34 [32];
  uint8_t local_14;

  func_0x0005a060(local_34,0x24);
  piVar3 = DAT_0081bbac;
  iVar7 = *DAT_0081bbac;
  switch(*(uint16_t *)(argument_1 + 2)) {
  default:
    *(uint32_t *)(argument_1 + 4) = 0xfffff05f;
    return;
  case 1:
    uVar5 = FUN_0082fea8(*(uint8_t *)(*(int *)(iVar7 + 4) + 0x34));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    pcVar8 = (char *)(uint32_t)*(uint8_t *)(*(int *)(*piVar3 + 4) + 0x34);
    pcVar6 = "[I] : get batState value %d";
    break;
  case 2:
    uVar5 = FUN_0082fda8((int)*(char *)(*(int *)(iVar7 + 4) + 0x38));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    cVar2 = *(char *)(*(int *)(*piVar3 + 4) + 0x38);
    goto LAB_0081bb30;
  case 3:
    uVar5 = FUN_0082fda8((int)*(char *)(*(int *)(iVar7 + 4) + 0x39));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    cVar2 = *(char *)(*(int *)(*piVar3 + 4) + 0x39);
LAB_0081bb30:
    pcVar8 = (char *)(int)cVar2;
    pcVar6 = "[I] : get batTemp value %d";
    break;
  case 4:
    uVar5 = FUN_0082fc54(*(uint8_t *)(*(int *)(iVar7 + 4) + 0x48));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    pcVar8 = (char *)(uint32_t)*(uint8_t *)(*(int *)(*piVar3 + 4) + 0x48);
    pcVar6 = "[I] : get lockMove value %d";
    break;
  case 5:
    uVar5 = FUN_0082fea8(*(uint8_t *)(*(int *)(iVar7 + 4) + 0x49));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    pcVar8 = (char *)(uint32_t)*(uint8_t *)(*(int *)(*piVar3 + 4) + 0x49);
    pcVar6 = "[I] : get mileageUint value %d";
    break;
  case 6:
    FUN_0081ba80(*(int *)(iVar7 + 4) + 0x4a,0x10,local_34);
    local_14 = 0;
    uVar5 = FUN_0082fe38(local_34);
    *(uint32_t *)(argument_1 + 8) = uVar5;
    pcVar8 = local_34;
    pcVar6 = "[I] : get getOOBCode value %s";
    break;
  case 7:
    iVar7 = *(int *)(iVar7 + 4);
    FUN_00828bd4(local_34,"%d%03d%03d",*(uint16_t *)(iVar7 + 0x5a),*(uint16_t *)(iVar7 + 0x5c),
                 *(uint16_t *)(iVar7 + 0x5e));
    FUN_0081e0b4("[I] : get tyreKeepDate value %s",local_34);
    uVar5 = FUN_0082fe38(local_34);
    *(uint32_t *)(argument_1 + 8) = uVar5;
    FUN_0081e176(local_34,6);
    return;
  case 8:
    uVar4 = 0;
    do {
      iVar9 = uVar4 + 0x60;
      local_34[uVar4 * 2] = (*(uint8_t *)(*(int *)(iVar7 + 4) + iVar9) >> 4) + 0x30;
      iVar1 = uVar4 * 2;
      uVar4 = uVar4 + 1 & 0xff;
      local_34[iVar1 + 1] = (*(uint8_t *)(*(int *)(iVar7 + 4) + iVar9) & 0xf) + 0x30;
    } while (uVar4 < 4);
    uVar5 = FUN_0082fe38(local_34);
    *(uint32_t *)(argument_1 + 8) = uVar5;
    FUN_0081e176(local_34,0x21);
    pcVar8 = local_34;
    pcVar6 = "[I] : APP get curCompTime value:%s\n";
    break;
  case 10:
    uVar5 = FUN_0082fea8(*(uint8_t *)(*(int *)(iVar7 + 4) + 0x35));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    pcVar8 = (char *)(uint32_t)*(uint8_t *)(*(int *)(*piVar3 + 4) + 0x35);
    pcVar6 = "[I] : get chargeState value %d";
    break;
  case 0xb:
    uVar5 = FUN_0082fea8(*(uint8_t *)(*(int *)(iVar7 + 4) + 0x36));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    pcVar8 = (char *)(uint32_t)*(uint8_t *)(*(int *)(*piVar3 + 4) + 0x36);
    pcVar6 = "[I] : get chargeTimes value %d";
    break;
  case 0xc:
    uVar5 = FUN_0082fea8(*(uint8_t *)(*(int *)(iVar7 + 4) + 0x37));
    *(uint32_t *)(argument_1 + 8) = uVar5;
    pcVar8 = (char *)(uint32_t)*(uint8_t *)(*(int *)(*piVar3 + 4) + 0x37);
    pcVar6 = "[I] : get batSOH value %d";
  }
  FUN_0081e0b4(pcVar6,pcVar8);
  return;
}

/* Entree 0x0081BF86 | offset 0x0DF86 | 244 octets identifies
 * FUN_0081bf86
 * Contexte de lecture : Consultation et représentation des versions et données du BMS.
 */
void FUN_0081bf86(int argument_1)
{
  int *piVar1;
  uint8_t *puVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  uint32_t uVar6;
  uint8_t auStack_38 [36];

  func_0x0005a060(auStack_38,0x24);
  iVar5 = DAT_0081c3b0;
  puVar2 = DAT_0081c358;
  piVar1 = DAT_0081c354;
  iVar3 = *DAT_0081c354;
  switch(*(uint16_t *)(argument_1 + 2)) {
  default:
    *(uint32_t *)(argument_1 + 4) = 0xfffff05f;
    return;
  case 1:
    *(uint8_t *)(*(int *)(iVar3 + 4) + 0xba) = 0;
    uVar6 = FUN_0082fe38(*(int *)(iVar3 + 4) + 0xb4);
    *(uint32_t *)(argument_1 + 8) = uVar6;
    pcVar4 = "[I] : batProConStorage %s";
    iVar5 = *(int *)(*piVar1 + 4) + 0xb4;
    break;
  case 2:
    *(uint8_t *)(DAT_0081c378 + 2) = 1;
    *(uint8_t *)(*(int *)(iVar3 + 4) + 0xcd) = 0;
    uVar6 = FUN_0082fe38(*(int *)(iVar3 + 4) + 0xbb);
    *(uint32_t *)(argument_1 + 8) = uVar6;
    FUN_0081e176(*(int *)(*piVar1 + 4) + 0xbb,0x13);
    pcVar4 = "[I] : batSerNumberList %s";
    iVar5 = *(int *)(*piVar1 + 4) + 0xbb;
    break;
  case 3:
    *(uint8_t *)(*(int *)(iVar3 + 4) + 0xd2) = 0;
    uVar6 = FUN_0082fe38(*(int *)(iVar3 + 4) + 0xce);
    *(uint32_t *)(argument_1 + 8) = uVar6;
    FUN_0081e176(*(int *)(*piVar1 + 4) + 0xce,8);
    pcVar4 = "[I] : bmsFirmVerList %s";
    iVar5 = *(int *)(*piVar1 + 4) + 0xce;
    break;
  case 4:
    *(uint8_t *)(*(int *)(iVar3 + 4) + 0xea) = 0;
    FUN_0081e0b4("[I] : batSerNumberList %s",*(int *)(iVar3 + 4) + 0xd6);
    uVar6 = FUN_0082fe38(*(int *)(*piVar1 + 4) + 0xd6);
    *(uint32_t *)(argument_1 + 8) = uVar6;
    uVar6 = 0x14;
    iVar5 = *(int *)(*piVar1 + 4) + 0xd6;
    goto LAB_0081c054;
  case 5:
    uVar6 = FUN_0082fe38();
    *(uint32_t *)(argument_1 + 8) = uVar6;
    uVar6 = 0xf;
LAB_0081c054:
    FUN_0081e176(iVar5,uVar6);
    return;
  case 7:
    uVar6 = 10;
    iVar5 = DAT_0081c3b0 + 0xe8;
    goto LAB_0081c06c;
  case 8:
    uVar6 = 8;
    iVar5 = DAT_0081c3b0 + 0xf2;
LAB_0081c06c:
    FUN_0081ba80(iVar5,uVar6,auStack_38);
    uVar6 = FUN_0082fe38(auStack_38);
    *(uint32_t *)(argument_1 + 8) = uVar6;
    *puVar2 = 1;
    return;
  }
  FUN_0081e0b4(pcVar4,iVar5);
  return;
}

/* Entree 0x0081C084 | offset 0x0E084 | 460 octets identifies
 * FUN_0081c084
 * Contexte de lecture : Construction de la liste des enregistrements de conduite.
 */
void FUN_0081c084(int argument_1)
{
  int *piVar1;
  int iVar2;
  uint32_t uVar3;
  char *pcVar4;
  uint32_t uVar5;
  uint8_t auStack_48 [36];

  func_0x0005a060(auStack_48,0x24);
  piVar1 = DAT_0081c354;
  switch(*(uint16_t *)(argument_1 + 2)) {
  default:
    *(uint32_t *)(argument_1 + 4) = 0xfffff05f;
    return;
  case 1:
    uVar5 = 0;
    do {
      iVar2 = *(int *)(*piVar1 + 4);
      FUN_00828bd4(auStack_48 + uVar5 * 0x10,"%04d%04d%04d%04d",
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 100),
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0x66),
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0x68),
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0x6a));
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 2);
    uVar3 = FUN_0082fe38(auStack_48);
    *(uint32_t *)(argument_1 + 8) = uVar3;
    pcVar4 = "[I] : APP get driveRecordList1 value:%s\n";
    break;
  case 2:
    uVar5 = 0;
    do {
      iVar2 = *(int *)(*piVar1 + 4);
      FUN_00828bd4(auStack_48 + uVar5 * 0x10,"%04d%04d%04d%04d",
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0x74),
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0x76),
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0x78),
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0x7a));
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 2);
    uVar3 = FUN_0082fe38(auStack_48);
    *(uint32_t *)(argument_1 + 8) = uVar3;
    pcVar4 = "[I] : APP get driveRecordList2 value:%s\n";
    break;
  case 3:
    uVar5 = 0;
    do {
      iVar2 = *(int *)(*piVar1 + 4);
      FUN_00828bd4(auStack_48 + uVar5 * 0x10,"%04d%04d%04d%04d",
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0x84),
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0x86),
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0x88),
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0x8a));
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 2);
    uVar3 = FUN_0082fe38(auStack_48);
    *(uint32_t *)(argument_1 + 8) = uVar3;
    pcVar4 = "[I] : APP get driveRecordList3 value:%s\n";
    break;
  case 4:
    uVar5 = 0;
    do {
      iVar2 = *(int *)(*piVar1 + 4);
      FUN_00828bd4(auStack_48 + uVar5 * 0x10,"%04d%04d%04d%04d",
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0x94),
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0x96),
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0x98),
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0x9a));
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 2);
    uVar3 = FUN_0082fe38(auStack_48);
    *(uint32_t *)(argument_1 + 8) = uVar3;
    pcVar4 = "[I] : APP get driveRecordList4 value:%s\n";
    break;
  case 5:
    uVar5 = 0;
    do {
      iVar2 = *(int *)(*piVar1 + 4);
      FUN_00828bd4(auStack_48 + uVar5 * 0x10,"%04d%04d%04d%04d",
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0xa4),
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0xa6),
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0xa8),
                   *(uint16_t *)(iVar2 + uVar5 * 8 + 0xaa));
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 2);
    uVar3 = FUN_0082fe38(auStack_48);
    *(uint32_t *)(argument_1 + 8) = uVar3;
    pcVar4 = "[I] : APP get driveRecordList5 value:%s\n";
  }
  FUN_0081e0b4(pcVar4,auStack_48);
  return;
}

/* Entree 0x0081C256 | offset 0x0E256 | 84 octets identifies
 * FUN_0081c256
 * Contexte de lecture : Distribution d'une demande de propriété.
 */
void FUN_0081c256(uint16_t *argument_1)
{
  int iVar1;

  FUN_0081e0b4("[I] : [on_property_get] siid %d, piid %d\n",*argument_1,argument_1[1]);
  switch(*argument_1) {
  default:
    *(uint32_t *)(argument_1 + 2) = DAT_0081c4d0;
    break;
  case 1:
    FUN_0081b7c8(argument_1);
    break;
  case 2:
    FUN_0081b8c8(argument_1);
    break;
  case 3:
    FUN_0081bac4(argument_1);
    break;
  case 4:
    FUN_0081bf86(argument_1);
    break;
  case 6:
    FUN_0081c084(argument_1);
  }
  iVar1 = DAT_0081c378;
  if (*(char *)(DAT_0081c378 + 4) == '\0') {
    *(uint8_t *)(DAT_0081c378 + 4) = 1;
    *(uint8_t *)(iVar1 + 3) = 1;
  }
  return;
}

/* Entree 0x0081C4D4 | offset 0x0E4D4 | 36 octets identifies
 * FUN_0081c4d4
 * Distribution de service Mi.
 * Journalise l'identifiant de service et d'action avant le rappel associé.
 */

/* Entree 0x0081C570 | offset 0x0E570 | 328 octets identifies
 * FUN_0081c570
 * Balayage et publicité.
 * Coordonne une transition radio avec les états de demande et d'achèvement.
 */

/* Entree 0x0081C6B8 | offset 0x0E6B8 | 44 octets identifies
 * FUN_0081c6b8
 * Balayage et publicité.
 * Traite les transitions radio en cours avant d'accepter une nouvelle demande.
 */

/* Entree 0x0081C6CA | offset 0x0E6CA | 30 octets identifies
 * FUN_0081c6ca
 * Balayage et publicité.
 * Fait progresser la transition radio et remonte l'issue.
 */

/* Entree 0x0081C6E8 | offset 0x0E6E8 | 86 octets identifies
 * FUN_0081c6e8
 * Balayage et publicité.
 * Distribue les événements de balayage et rappelle la progression des demandes.
 */

/* Entree 0x0081C73E | offset 0x0E73E | 84 octets identifies
 * FUN_0081c73e
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_0081c73e(uint32_t argument_1)
{
  int iVar1;

  iVar1 = func_0x0004c036(0x200,argument_1);
  if (iVar1 != 7) {
    if (iVar1 < 8) {
      switch(iVar1) {
      case 0:
        return 0;
      case 1:
        return 0xb;
      case 2:
        return 7;
      case 3:
        return 6;
      case 4:
        return 0xd;
      }
    }
    else if (iVar1 < 0xb) {
      if (iVar1 == 8) {
        return 0xc;
      }
      if (iVar1 == 9) {
        return 8;
      }
      if (iVar1 == 10) {
        return 2;
      }
    }
  }
  return 0x11;
}

/* Entree 0x0081C750 | offset 0x0E750 | 60 octets identifies
 * FUN_0081c750
 * Contexte de lecture : Création d'une demande de balayage radio.
 */
uint64_t FUN_0081c750(uint32_t argument_1,uint32_t argument_2,uint16_t argument_3)
{
  int iVar1;
  uint32_t uVar2;

  uVar2 = 0;
  iVar1 = func_0x00025d60(0,0x4c,DAT_0081cb4c,0x160);
  if (iVar1 == 0) {
    FUN_0081e0b4("[E] RTK_GAP: scan start failed: out of memory!");
    uVar2 = 4;
  }
  else {
    *(uint8_t *)(iVar1 + 4) = 0;
    *(uint8_t *)(iVar1 + 6) = 1;
    *(char *)(iVar1 + 7) = (char)argument_1;
    *(uint32_t *)(iVar1 + 8) = argument_2;
    *(uint16_t *)(iVar1 + 0xc) = argument_3;
    FUN_0081c6b8();
  }
  return CONCAT44(argument_1,uVar2);
}

/* Entree 0x0081C7BA | offset 0x0E7BA | 56 octets identifies
 * FUN_0081c7ba
 * Contexte de lecture : Préparation d'une demande de démarrage publicitaire.
 */
uint32_t FUN_0081c7ba(uint32_t *argument_1)
{
  int iVar1;
  uint32_t uVar2;

  uVar2 = 0;
  iVar1 = func_0x00025d60(0,0x4c,DAT_0081cb4c + 0x29,0x1bb);
  if (iVar1 == 0) {
    FUN_0081e0b4("[E] RTK_GAP: adv start failed: out of memory!");
    uVar2 = 4;
  }
  else {
    *(uint8_t *)(iVar1 + 4) = 1;
    *(uint8_t *)(iVar1 + 6) = 1;
    *(uint32_t *)(iVar1 + 8) = *argument_1;
    *(uint16_t *)(iVar1 + 0xc) = *(uint16_t *)(argument_1 + 1);
    FUN_0081c6b8();
  }
  return uVar2;
}

/* Entree 0x0081C7F2 | offset 0x0E7F2 | 106 octets identifies
 * FUN_0081c7f2
 * Contexte de lecture : Copie des données pour la requête publicitaire.
 */
uint32_t FUN_0081c7f2(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  int iVar1;
  uint32_t uVar2;

  uVar2 = 0;
  iVar1 = func_0x00025d60(0,0x4c,DAT_0081cb4c + 0x3d,0x1e4);
  if (iVar1 == 0) {
    FUN_0081e0b4("[E] RTK_GAP: adv data set failed: out of memory!");
    uVar2 = 4;
  }
  else {
    if (0x1f < argument_2) {
      argument_2 = 0x1f;
    }
    *(uint8_t *)(iVar1 + 4) = 2;
    func_0x00059e9a(iVar1 + 6,argument_1,argument_2);
    *(char *)(iVar1 + 0x27) = (char)argument_2;
    if (0x1f < argument_4) {
      argument_4 = 0x1f;
    }
    func_0x00059e9a(iVar1 + 0x28,argument_3,argument_4);
    *(char *)(iVar1 + 0x49) = (char)argument_4;
    FUN_0081c6b8(iVar1);
  }
  return uVar2;
}

/* Entree 0x0081C85C | offset 0x0E85C | 48 octets identifies
 * FUN_0081c85c
 * Contexte de lecture : Préparation d'une demande d'arrêt publicitaire.
 */
uint32_t FUN_0081c85c(void)
{
  int iVar1;
  uint32_t uVar2;

  uVar2 = 0;
  iVar1 = func_0x00025d60(0,0x4c,DAT_0081cb4c + 0x54,0x201);
  if (iVar1 == 0) {
    FUN_0081e0b4("[E] RTK_GAP: adv stop failed: out of memory!");
    uVar2 = 4;
  }
  else {
    *(uint8_t *)(iVar1 + 4) = 1;
    *(uint8_t *)(iVar1 + 6) = 0;
    FUN_0081c6b8();
  }
  return uVar2;
}

/* Entree 0x0081CC48 | offset 0x0EC48 | 14 octets identifies
 * FUN_0081cc48
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_0081cc48(uint8_t argument_1)
{
  int iVar1;

  iVar1 = func_0x0004dc24(argument_1);
  if (iVar1 != 7) {
    if (iVar1 < 8) {
      switch(iVar1) {
      case 0:
        return 0;
      case 1:
        return 0xb;
      case 2:
        return 7;
      case 3:
        return 6;
      case 4:
        return 0xd;
      }
    }
    else if (iVar1 < 0xb) {
      if (iVar1 == 8) {
        return 0xc;
      }
      if (iVar1 == 9) {
        return 8;
      }
      if (iVar1 == 10) {
        return 2;
      }
    }
  }
  return 0x11;
}

/* Entree 0x0081CC56 | offset 0x0EC56 | 44 octets identifies
 * FUN_0081cc56
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
int64_t FUN_0081cc56(uint8_t argument_1,uint32_t argument_2,uint32_t argument_3)
{
  int iVar1;
  uint32_t uVar2;

  uVar2 = argument_3 >> 0x10;
  iVar1 = func_0x0004dc8a(argument_1,argument_2 & 0xffff,argument_2 >> 0x10,argument_3 & 0xffff,uVar2,
                          (argument_2 & 0xffff) * 2 - 2 & 0xffff,(argument_2 >> 0x10) * 2 - 2 & 0xffff);
  if (iVar1 != 7) {
    if (iVar1 < 8) {
      switch(iVar1) {
      case 0:
        return (uint64_t)uVar2 << 0x20;
      case 1:
        return CONCAT44(uVar2,0xb);
      case 2:
        return CONCAT44(uVar2,7);
      case 3:
        return CONCAT44(uVar2,6);
      case 4:
        return CONCAT44(uVar2,0xd);
      }
    }
    else if (iVar1 < 0xb) {
      if (iVar1 == 8) {
        return CONCAT44(uVar2,0xc);
      }
      if (iVar1 == 9) {
        return CONCAT44(uVar2,8);
      }
      if (iVar1 == 10) {
        return CONCAT44(uVar2,2);
      }
    }
  }
  return CONCAT44(uVar2,0x11);
}

/* Entree 0x0081CC82 | offset 0x0EC82 | 138 octets identifies
 * FUN_0081cc82
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081cc82(uint16_t *argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  uint8_t bVar1;
  uint8_t uVar2;
  uint8_t local_18;
  undefined3 uStack_17;
  uint8_t local_14;
  undefined3 uStack_13;
  uint16_t local_10;
  uint16_t uStack_e;
  uint16_t local_c;
  uint16_t uStack_a;

  uStack_17 = (undefined3)((uint32_t)argument_1 >> 8);
  local_18 = 7;
  _local_10 = CONCAT22((short)((uint32_t)argument_3 >> 0x10),*argument_1);
  _local_c = CONCAT22((short)((uint32_t)argument_4 >> 0x10),argument_1[1]);
  uVar2 = 0;
  if (*(char *)(argument_1 + 2) != '\0') {
    if (*(char *)(argument_1 + 2) == '\x01') {
      uVar2 = 2;
    }
    else {
      uVar2 = 3;
    }
  }
  _local_14 = CONCAT31((int3)((uint32_t)argument_2 >> 8),uVar2);
  bVar1 = *(uint8_t *)((int)argument_1 + 5);
  if ((bVar1 & 1) != 0) {
    local_18 = 6;
  }
  if ((int)((uint32_t)bVar1 << 0x1e) < 0) {
    local_18 = local_18 & 0xfd;
  }
  if ((int)((uint32_t)bVar1 << 0x1d) < 0) {
    local_18 = local_18 & 0xfb;
  }
  func_0x00051e90(0x263,1,&local_14);
  func_0x00051e90(0x266,1,&local_18);
  func_0x00051e90(0x268,2,&local_10);
  func_0x00051e90(0x269,2,&local_c);
  func_0x000520c6();
  return;
}

/* Entree 0x0081CD0C | offset 0x0ED0C | 3118 octets identifies
 * FUN_0081cd0c
 * Repere : Remontée de propriétés
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : publier_vitesse_si_necessaire.
 */

/* Entree 0x0081DCC6 | offset 0x0FCC6 | 10 octets identifies
 * FUN_0081dcc6
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 0 retours.
 */

/* Entree 0x0081DCD0 | offset 0x0FCD0 | 4 octets identifies
 * thunk_FUN_0082bea8
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t thunk_FUN_0082bea8(uint32_t argument_1,int argument_2)
{
  uint32_t uVar1;

  uVar1 = FUN_0082bee4();
  if (argument_2 != 0) {
    FUN_0082bec4(argument_1,argument_2);
  }
  return uVar1;
}

/* Entree 0x0081DE78 | offset 0x0FE78 | 42 octets identifies
 * FUN_0081de78
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_0081de78(uint32_t argument_1)
{
  uint8_t bVar1;
  uint8_t *pbVar2;
  uint32_t uVar3;

  func_0x00026850();
  pbVar2 = DAT_0081e094;
  bVar1 = *DAT_0081e094;
  if (bVar1 == 4) {
    uVar3 = 0xc;
  }
  else {
    *(uint32_t *)(DAT_0081e094 + (uint32_t)bVar1 * 4 + 4) = argument_1;
    *pbVar2 = bVar1 + 1;
    uVar3 = 0;
  }
  func_0x0002686a(0);
  return uVar3;
}

/* Entree 0x0081DEA2 | offset 0x0FEA2 | 44 octets identifies
 * FUN_0081dea2
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_0081dea2(uint32_t argument_1)
{
  uint8_t bVar1;
  int iVar2;
  uint32_t uVar3;

  func_0x00026850();
  iVar2 = DAT_0081e094;
  bVar1 = *(uint8_t *)(DAT_0081e094 + 1);
  if (bVar1 == 4) {
    uVar3 = 0xc;
  }
  else {
    *(uint32_t *)(DAT_0081e094 + 0x24 + (uint32_t)bVar1 * 4) = argument_1;
    *(uint8_t *)(iVar2 + 1) = bVar1 + 1;
    uVar3 = 0;
  }
  func_0x0002686a(0);
  return uVar3;
}

/* Entree 0x0081DECE | offset 0x0FECE | 44 octets identifies
 * FUN_0081dece
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_0081dece(uint32_t argument_1)
{
  uint8_t bVar1;
  int iVar2;
  uint32_t uVar3;

  func_0x00026850();
  iVar2 = DAT_0081e094;
  bVar1 = *(uint8_t *)(DAT_0081e094 + 2);
  if (bVar1 == 4) {
    uVar3 = 0xc;
  }
  else {
    *(uint32_t *)(DAT_0081e094 + 0x14 + (uint32_t)bVar1 * 4) = argument_1;
    *(uint8_t *)(iVar2 + 2) = bVar1 + 1;
    uVar3 = 0;
  }
  func_0x0002686a(0);
  return uVar3;
}

/* Entree 0x0081DEFA | offset 0x0FEFA | 44 octets identifies
 * FUN_0081defa
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_0081defa(uint32_t argument_1)
{
  uint8_t bVar1;
  int iVar2;
  uint32_t uVar3;

  func_0x00026850();
  iVar2 = DAT_0081e094;
  bVar1 = *(uint8_t *)(DAT_0081e094 + 3);
  if (bVar1 == 4) {
    uVar3 = 0xc;
  }
  else {
    *(uint32_t *)(DAT_0081e094 + 0x34 + (uint32_t)bVar1 * 4) = argument_1;
    *(uint8_t *)(iVar2 + 3) = bVar1 + 1;
    uVar3 = 0;
  }
  func_0x0002686a(0);
  return uVar3;
}

/* Entree 0x0081DF26 | offset 0x0FF26 | 36 octets identifies
 * FUN_0081df26
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081df26(uint32_t argument_1,uint32_t argument_2)
{
  code *pcVar1;
  int iVar2;
  int iVar3;

  iVar2 = 0;
  iVar3 = DAT_0081e094 + 4;
  do {
    pcVar1 = *(code **)(iVar3 + iVar2 * 4);
    if (pcVar1 != (code *)0x0) {
      (*pcVar1)(argument_1,argument_2);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  return;
}

/* Entree 0x0081DF4A | offset 0x0FF4A | 34 octets identifies
 * FUN_0081df4a
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081df4a(uint32_t argument_1,uint32_t argument_2)
{
  code *pcVar1;
  int iVar2;
  int iVar3;

  iVar2 = 0;
  iVar3 = DAT_0081e094 + 0x14;
  do {
    pcVar1 = *(code **)(iVar3 + iVar2 * 4);
    if (pcVar1 != (code *)0x0) {
      (*pcVar1)(argument_1,argument_2);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  return;
}

/* Entree 0x0081DF6C | offset 0x0FF6C | 34 octets identifies
 * FUN_0081df6c
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081df6c(uint32_t argument_1,uint32_t argument_2)
{
  code *pcVar1;
  int iVar2;
  int iVar3;

  iVar2 = 0;
  iVar3 = DAT_0081e094 + 0x24;
  do {
    pcVar1 = *(code **)(iVar3 + iVar2 * 4);
    if (pcVar1 != (code *)0x0) {
      (*pcVar1)(argument_1,argument_2);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  return;
}

/* Entree 0x0081DF8E | offset 0x0FF8E | 34 octets identifies
 * FUN_0081df8e
 * Distribution d'événement GATT.
 * Prépare la famille de l'événement puis appelle le rappel enregistré lorsqu'il existe.
 */

/* Entree 0x0081E098 | offset 0x10098 | 28 octets identifies
 * FUN_0081e098
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081e098(uint8_t argument_1,uint32_t argument_2)
{
  uint8_t *puVar1;
  uint32_t uVar2;

  uVar2 = DAT_0081e264;
  puVar1 = DAT_0081e260;
  *DAT_0081e260 = argument_1;
  *(uint32_t *)(puVar1 + 4) = argument_2;
  func_0x00025ef4(DAT_0081e260 + 8,0x14,8,uVar2,0x25);
  return;
}

/* Entree 0x0081E0B4 | offset 0x100B4 | 34 octets identifies
 * FUN_0081e0b4
 * Journalisation.
 * Transmet le format et ses arguments au gestionnaire de traces.
 */

/* Entree 0x0081E0F8 | offset 0x100F8 | 64 octets identifies
 * FUN_0081e0f8
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_0081e0f8(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  int iVar1;
  uint32_t local_14;
  uint32_t local_10;

  local_14 = argument_3;
  local_10 = argument_4;
  if (argument_1 == *DAT_0081e260) {
    iVar1 = func_0x00026044(*(uint32_t *)(DAT_0081e260 + 8),&local_14,0,DAT_0081e264 + 0x25,0x38);
    if (iVar1 == 0) {
      FUN_0081e0b4(DAT_0081e29c);
      return;
    }
    if ((short)local_14 == 0) {
      appel_protege_abstrait();
      return;
    }
  }
  else {
    FUN_0081e0b4(DAT_0081e298,argument_1,(uint32_t)*DAT_0081e260,argument_4,argument_2);
  }
  return;
}

/* Entree 0x0081E138 | offset 0x10138 | 62 octets identifies
 * FUN_0081e138
 * Contexte de lecture : Dépôt d'un événement commun dans une file.
 */
uint32_t FUN_0081e138(uint32_t argument_1)
{
  int iVar1;
  int iVar2;
  char *pcVar3;

  iVar2 = DAT_0081e260;
  iVar1 = func_0x00025fe4(*(uint32_t *)(DAT_0081e260 + 8),argument_1,0,DAT_0081e264 + 0x40,0x50);
  if (iVar1 == 0) {
    pcVar3 = "[E] RTK_COMMON: failed to send msg to mible api msg queue";
  }
  else {
    iVar2 = func_0x00025fe4(*(uint32_t *)(iVar2 + 4),iVar2,0,DAT_0081e264 + 0x40,0x56);
    if (iVar2 != 0) {
      return 1;
    }
    pcVar3 = "[E] RTK_COMMON: failed to send msg to mible api event queue";
  }
  FUN_0081e0b4(pcVar3);
  return 0;
}

/* Entree 0x0081E176 | offset 0x10176 | 30 octets identifies
 * FUN_0081e176
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t FUN_0081e176(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  uint32_t uVar1;

  uVar1 = func_0x00007f0a(DAT_0081e318,argument_2,argument_1,argument_4,argument_4);
  func_0x00007a5e(_DAT_0081e320,DAT_0081e31c,2,argument_2,uVar1);
  return 0;
}

/* Entree 0x0081E194 | offset 0x10194 | 14 octets identifies
 * FUN_0081e194
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_0081e194(void)
{
  FUN_0080e874(3,0xd1);
  return 0;
}

/* Entree 0x0081E1DC | offset 0x101DC | 62 octets identifies
 * FUN_0081e1dc
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
bool FUN_0081e1dc(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  int iVar1;
  int iVar2;
  uint32_t local_14;
  uint32_t uStack_10;
  uint32_t local_c;

  iVar1 = DAT_0081e260;
  local_14 = argument_1;
  uStack_10 = argument_2;
  local_c = argument_4;
  iVar2 = func_0x00025fe4(*(uint32_t *)(DAT_0081e260 + 0x10),&local_14,0,DAT_0081e264 + 0x59,0xcd)
  ;
  if (iVar2 != 0) {
    local_c = CONCAT31(local_c._1_3_,*(uint8_t *)(iVar1 + 1));
    func_0x00025fe4(*(uint32_t *)(iVar1 + 0xc),&local_c,0,DAT_0081e264 + 0x59,0xd0);
  }
  return iVar2 == 0;
}

/* Entree 0x0081E21A | offset 0x1021A | 40 octets identifies
 * FUN_0081e21a
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081e21a(uint32_t argument_1,uint32_t argument_2,code *argument_3,uint32_t argument_4)
{
  int iVar1;
  code *local_c;
  uint32_t uStack_8;

  local_c = argument_3;
  uStack_8 = argument_4;
  iVar1 = func_0x00026044(*(uint32_t *)(DAT_0081e260 + 0x10),&local_c,0,DAT_0081e264 + 0x69,0xdd);
  if ((iVar1 != 0) && (local_c != (code *)0x0)) {
    (*local_c)(uStack_8);
  }
  return;
}

/* Entree 0x0081E242 | offset 0x10242 | 30 octets identifies
 * FUN_0081e242
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
void FUN_0081e242(uint8_t argument_1,uint32_t argument_2)
{
  int iVar1;
  int iVar2;

  iVar2 = DAT_0081e264;
  iVar1 = DAT_0081e260;
  *(uint8_t *)(DAT_0081e260 + 1) = argument_1;
  *(uint32_t *)(iVar1 + 0xc) = argument_2;
  func_0x00025ef4(DAT_0081e260 + 0x10,10,8,iVar2 + 0x7a,0xe7);
  return;
}

/* Entree 0x0081E348 | offset 0x10348 | 156 octets identifies
 * FUN_0081e348
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
uint32_t FUN_0081e348(int argument_1)
{
  if (((((((argument_1 != 0x2800) && (argument_1 != 0x2801)) && (argument_1 != 0x2802)) &&
        ((argument_1 != 0x2803 && (argument_1 != 0x2900)))) &&
       ((argument_1 != 0x2901 && ((argument_1 != 0x2902 && (argument_1 != 0x2903)))))) && (argument_1 != 0x2904)
      ) && (((((argument_1 != 0x2905 && (argument_1 != 0x2906)) && (argument_1 != 0x2907)) &&
             (((argument_1 != 0x2908 && (argument_1 != 0x2909)) &&
              ((argument_1 != 0x290a && ((argument_1 != 0x290b && (argument_1 != 0x290c)))))))) &&
            ((argument_1 != 0x290d && (argument_1 != 0x290e)))))) {
    return 0;
  }
  return 1;
}

/* Entree 0x0081E3E4 | offset 0x103E4 | 56 octets identifies
 * FUN_0081e3e4
 * Contexte de lecture : Services applicatifs, propriétés et interface radio.
 */
int FUN_0081e3e4(uint32_t argument_1)
{
  uint32_t uVar1;
  int iVar2;
  uint32_t uVar3;

  uVar1 = 0;
  do {
    if (*(char *)(DAT_0081e7e4 + uVar1 * 0xc) != '\0') {
      iVar2 = DAT_0081e7e4 + uVar1 * 0xc;
      uVar3 = (uint32_t)*(uint16_t *)(iVar2 + 2);
      if ((uVar3 <= argument_1) && (argument_1 < *(uint16_t *)(iVar2 + 6) + uVar3)) {
        return DAT_0081e7e4 + uVar1 * 0xc;
      }
    }
    uVar1 = uVar1 + 1 & 0xff;
    if (3 < uVar1) {
      return 0;
    }
  } while( true );
}
