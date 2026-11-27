/* Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015
 * AppPatch | 0x00811464 à 0x0081372E
 * Relevé de décompilation C en ordre d'adresse.
 * Les références externes et les types reconstruits demandent
 * les images et les observations de l'analyse pour interprétation.
 * Voir README.md, index-routines.tsv et ../pseudo-source-ble.c.
 */

#include <stdbool.h>
#include <stdint.h>

/* Entree 0x00811464 | offset 0x03464 | 20 octets identifies
 * FUN_00811464
 * Contexte de lecture : Gestion des tâches et des événements applicatifs.
 */
void FUN_00811464(void)
{
  uint32_t local_8;

  local_8 = DAT_008117c4;
  FUN_00817300(DAT_0081179c,&local_8,4);
  return;
}

/* Entree 0x00811478 | offset 0x03478 | 20 octets identifies
 * FUN_00811478
 * Contexte de lecture : Gestion des tâches et des événements applicatifs.
 */
void FUN_00811478(void)
{
  uint32_t local_8;

  local_8 = DAT_008117c8;
  FUN_00817300(DAT_0081179c,&local_8,4);
  return;
}

/* Entree 0x008114A4 | offset 0x034A4 | 20 octets identifies
 * FUN_008114a4
 * Contexte de lecture : Gestion des tâches et des événements applicatifs.
 */
void FUN_008114a4(void)
{
  uint32_t local_8;

  local_8 = DAT_008117d4;
  FUN_00817300(DAT_0081179c,&local_8,4);
  return;
}

/* Entree 0x008114B8 | offset 0x034B8 | 60 octets identifies
 * FUN_008114b8
 * Contexte de lecture : Gestion des tâches et des événements applicatifs.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_008114b8(uint8_t argument_1)
{
  uint8_t uVar1;
  undefined3 local_10;
  uint8_t uStack_d;
  uint32_t local_c;

  local_c = 0;
  _local_10 = CONCAT13(argument_1,0x11752);
  uVar1 = appel_protege_abstrait();
  local_c._0_2_ = CONCAT11(0xad,uVar1);
  FUN_00817300(DAT_0081179c,&local_10,6);
  return;
}

/* Entree 0x008114FE | offset 0x034FE | 20 octets identifies
 * FUN_008114fe
 * Contexte de lecture : Gestion des tâches et des événements applicatifs.
 */
void FUN_008114fe(void)
{
  int iVar1;

  iVar1 = DAT_008117d8;
  *(uint16_t *)(DAT_008117d8 + -0x56) = 0;
  *(uint8_t *)(iVar1 + -0x54) = 0;
  *(uint32_t *)(iVar1 + -0x53) = 0;
  *(uint32_t *)(iVar1 + -0x4f) = 0;
  return;
}

/* Entree 0x00811512 | offset 0x03512 | 16 octets identifies
 * FUN_00811512
 * Contexte de lecture : Gestion des tâches et des événements applicatifs.
 */
void FUN_00811512(void)
{
  int iVar1;

  iVar1 = DAT_008117d8;
  *(uint32_t *)(DAT_008117d8 + 0x90) = 0;
  *(uint32_t *)(iVar1 + 0x94) = 0;
  *(uint32_t *)(iVar1 + 0x98) = 0;
  return;
}

/* Entree 0x00811522 | offset 0x03522 | 24 octets identifies
 * FUN_00811522
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 0 retours.
 */

/* Entree 0x0081153A | offset 0x0353A | 10 octets identifies
 * FUN_0081153a
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 0 retours.
 */

/* Entree 0x00811544 | offset 0x03544 | 10 octets identifies
 * FUN_00811544
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 0 retours.
 */

/* Entree 0x0081154E | offset 0x0354E | 886 octets identifies
 * FUN_0081154e
 * Contexte de lecture : Gestion des tâches et des événements applicatifs.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_0081154e(void)
{
  short sVar1;
  uint8_t *puVar2;
  uint8_t *puVar3;
  uint8_t *puVar4;
  int iVar5;
  uint8_t bVar6;
  uint32_t local_74;
  uint32_t local_70;
  uint32_t local_6c;
  uint32_t local_68;
  uint32_t local_64;
  uint32_t local_60;
  uint32_t local_5c;
  uint32_t local_58;
  uint32_t local_54;
  uint32_t local_50;
  uint32_t local_4c;
  uint32_t local_48;
  uint32_t local_44;
  uint32_t local_40;
  uint32_t local_3c;
  uint32_t local_38;
  uint32_t local_34;
  uint32_t local_30;
  uint32_t local_2c;
  uint32_t local_28;
  uint32_t local_24;

  local_24 = 0;
  local_2c = 0;
  local_28 = 0;
  local_30 = 0;
  local_34 = 0;
  local_38 = 0;
  local_3c = 0;
  local_40 = 0;
  local_44 = 0;
  local_48 = 0;
  local_4c = 0;
  local_50 = 0;
  local_54 = 0;
  local_58 = 0;
  local_5c = 0;
  local_60 = 0;
  local_64 = 0;
  local_68 = 0;
  local_6c = 0;
  local_70 = 0;
  local_74 = 0;
  appel_protege_abstrait();
  appel_protege_abstrait();
  appel_protege_abstrait();
  appel_protege_abstrait();
  FUN_00819e0e(4,&local_50);
  FUN_00819d10(4,&local_54);
  FUN_00819d66(4,&local_58);
  FUN_00819db8(4,&local_5c);
  appel_protege_abstrait();
  appel_protege_abstrait();
  appel_protege_abstrait();
  appel_protege_abstrait();
  appel_protege_abstrait();
  appel_protege_abstrait();
  appel_protege_abstrait();
  iVar5 = appel_protege_abstrait();
  if (iVar5 != 0) {
    appel_protege_abstrait();
  }
  appel_protege_abstrait();
  iVar5 = appel_protege_abstrait();
  if (iVar5 != 0) {
    appel_protege_abstrait();
  }
  iVar5 = appel_protege_abstrait();
  if (iVar5 != 0) {
    appel_protege_abstrait();
  }
  appel_protege_abstrait();
  puVar2 = DAT_008117d8;
  if ((0x7e1 < ((local_64 & 0xff) << 8 | local_64 >> 8 & 0xff)) && ((char)local_60 == -0x56)) {
    DAT_008117d8[0x36] = (uint8_t)local_64;
    puVar2[0x37] = local_64._1_1_;
    puVar2[0x38] = local_64._2_1_;
    puVar2[0x39] = local_64._3_1_;
    puVar2[0x3a] = (uint8_t)local_68;
    *(uint16_t *)(puVar2 + 0x3c) = (uint16_t)local_6c;
    puVar2[0x3e] = (uint8_t)local_70;
  }
  puVar3 = DAT_008117d8;
  *DAT_008117e0 = puVar2[0x3a];
  *DAT_008117e4 = puVar2[0x3e];
  puVar4 = DAT_008117e8;
  if ((short)local_28 != 1) {
    local_54 = 0;
    local_38 = 0;
    local_3c = CONCAT31(local_3c._1_3_,0x1e);
    local_40 = 0;
    local_30 = 0;
    local_34 = 0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    local_5c = 0;
    local_2c = 0x20002;
    local_28 = CONCAT22(local_28._2_2_,1);
    *(uint16_t *)(puVar3 + -0x4a) = 0;
    *(uint16_t *)(puVar3 + -0x48) = 0;
    *(uint16_t *)(puVar3 + -0x46) = 0;
    *(uint16_t *)(puVar3 + -0x44) = 0;
    *(uint16_t *)(puVar3 + -0x42) = 1;
    local_44 = CONCAT31(local_44._1_3_,1);
    local_4c = 1;
    local_50 = 0;
    local_48 = local_48 & 0xffffff00;
    *DAT_008117ec = 0;
    local_74 = 0;
    puVar2[0x33] = 1;
    puVar2[1] = 2;
    *(uint16_t *)(puVar2 + 0x22) = 1;
    *(uint16_t *)(puVar2 + 0x24) = 0;
    *(uint16_t *)(puVar2 + 0x26) = 0;
    *(uint16_t *)(puVar2 + 0x28) = 0;
    *(uint16_t *)(puVar2 + 0x2a) = 0;
    puVar2[0x17] = 0x1e;
    puVar2[0x11] = 0;
    puVar2[0x41] = 0;
    puVar2[0x43] = 1;
    puVar2[0x47] = 0;
    puVar2[0x44] = 0;
    puVar2[0x45] = 0;
    puVar2[0x49] = 0;
    puVar2[7] = 0;
    puVar2[0x10] = 0;
    puVar2[0x2d] = 1;
    puVar2[0x2e] = 0;
    *puVar4 = 2;
    puVar3[0x8c] = 0;
    appel_protege_abstrait();
    appel_protege_abstrait();
    appel_protege_abstrait();
    appel_protege_abstrait();
    appel_protege_abstrait();
    FUN_00819bdc();
    FUN_00819d32();
    FUN_00819d88();
    FUN_00819dda();
    appel_protege_abstrait();
    appel_protege_abstrait();
    appel_protege_abstrait();
    appel_protege_abstrait();
    appel_protege_abstrait();
    appel_protege_abstrait();
    appel_protege_abstrait();
    appel_protege_abstrait();
    bVar6 = 0;
    do {
      appel_protege_abstrait();
      bVar6 = bVar6 + 1;
    } while (bVar6 < 0xb);
    bVar6 = 0;
    do {
      appel_protege_abstrait();
      bVar6 = bVar6 + 1;
    } while (bVar6 < 10);
  }
  puVar2[0x33] = (char)local_28;
  puVar2[0x2c] = 0;
  puVar2[6] = 0;
  puVar2[10] = 0;
  puVar2[3] = 0;
  puVar2[1] = (char)local_2c;
  sVar1 = *(short *)(puVar3 + -0x42);
  *(short *)(puVar2 + 0x22) = sVar1;
  *(uint16_t *)(puVar2 + 0x24) = *(uint16_t *)(puVar3 + -0x4a);
  *(uint16_t *)(puVar2 + 0x26) = *(uint16_t *)(puVar3 + -0x48);
  *(uint16_t *)(puVar2 + 0x28) = *(uint16_t *)(puVar3 + -0x46);
  *(uint16_t *)(puVar2 + 0x2a) = *(uint16_t *)(puVar3 + -0x44);
  puVar2[0x17] = (uint8_t)local_3c;
  puVar2[0x11] = (uint8_t)local_30;
  puVar2[0x41] = (uint8_t)local_34;
  puVar2[0x43] = (uint8_t)local_4c;
  puVar2[0x47] = (uint8_t)local_50;
  puVar2[0x48] = (uint8_t)local_50;
  puVar2[0x44] = (uint8_t)local_54;
  puVar2[0x45] = (uint8_t)local_58;
  puVar2[0x49] = (uint8_t)local_5c;
  puVar2[7] = (uint8_t)local_38;
  puVar2[0x10] = (uint8_t)local_40;
  puVar2[0x2d] = (uint8_t)local_44;
  puVar2[0x2e] = (uint8_t)local_48;
  puVar2[2] = 0;
  puVar2[0xb] = 0;
  puVar2[0xc] = 0;
  puVar2[0xd] = 0;
  puVar2[0xe] = 0;
  *puVar2 = 3;
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[0xf] = 1;
  puVar2[0x12] = 0;
  puVar2[0x13] = 1;
  puVar2[0x14] = 0;
  puVar2[0x16] = 0;
  puVar2[0x15] = 0;
  *(uint32_t *)(puVar2 + 0x4c) = 0;
  puVar2[0x18] = 0;
  *(uint16_t *)(puVar2 + 0x1a) = 0;
  puVar2[0x1c] = 0;
  puVar2[0x1e] = 0;
  puVar2[0x20] = 0;
  puVar2[0x21] = 0;
  puVar2[0x30] = 0;
  puVar2[0x46] = 0;
  *puVar4 = (char)((uint32_t)local_2c >> 0x10);
  puVar3[0x8c] = (uint8_t)local_74;
  puVar4[2] = 0;
  puVar4[3] = 0;
  if (sVar1 == 1) {
    appel_protege_abstrait();
  }
  return;
}

/* Entree 0x0081191E | offset 0x0391E | 144 octets identifies
 * FUN_0081191e
 * Contexte de lecture : Gestion des tâches et des événements applicatifs.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_0081191e(void)
{
  FUN_0081154e();
  FUN_00811544();
  FUN_0081153a();
  FUN_00811522();
  FUN_00811512();
  FUN_008114fe();
  appel_protege_abstrait();
  return;
}

/* Entree 0x00811940 | offset 0x03940 | 376 octets identifies
 * FUN_00811940
 * Contexte de lecture : Gestion des tâches et des événements applicatifs.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_00811940(void)
{
  char *pcVar1;
  char cVar2;
  uint8_t uVar3;
  int iVar4;
  uint8_t bVar5;
  uint8_t bVar6;
  char cVar7;
  char cVar8;
  char cVar9;
  uint32_t local_28;
  uint32_t local_24;
  uint32_t local_20;

  local_28 = 0;
  local_24 = 0;
  cVar9 = '\0';
  cVar7 = '\0';
  cVar8 = '\0';
  local_20 = 0;
  cVar2 = FUN_00812bc0();
  pcVar1 = DAT_00811dd4;
  iVar4 = appel_protege_abstrait();
  bVar6 = 0;
  if (pcVar1[0x1d] == '\0') {
    bVar5 = 1;
    pcVar1[0xc] = '\0';
  }
  else {
    cVar9 = pcVar1[0x11];
    cVar7 = pcVar1[7];
    cVar8 = pcVar1[0x10];
    bVar5 = pcVar1[1];
    if ((cVar2 == '\x01') && (bVar5 != 0xb)) {
      bVar5 = 1;
    }
    if (*DAT_00811dd8 - 2 < 7) {
                    /* WARNING: Could not recover jumptable at 0x008119a6. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)(&switchD_008119a6::switchdataD_008119aa +
                (uint32_t)*(uint8_t *)(*DAT_00811dd8 + 0x8119a8) * 2))();
      return;
    }
  }
  if (iVar4 == 1) {
    cVar7 = '\0';
  }
  if (((pcVar1[0x49] != '\0') && (bVar6 = pcVar1[0xc], pcVar1[0x10] == '\x01')) &&
     (DAT_00811dd4[0x5d] == '\x01')) {
    bVar6 = pcVar1[0x4a];
  }
  local_28 = CONCAT13(bVar5 & 0xf | *pcVar1 << 4,0x71051);
  local_24 = CONCAT13(pcVar1[0x16],
                      CONCAT12(pcVar1[0x15],
                               CONCAT11(pcVar1[0xf] << 7 | cVar8 << 6 | cVar9 << 5 |
                                        pcVar1[0x12] << 4 | pcVar1[0x13] << 3 | pcVar1[0x14] << 2 |
                                        pcVar1[0x34] << 1 | pcVar1[0x35],
                                        pcVar1[3] << 7 | pcVar1[4] << 6 | pcVar1[5] << 5 |
                                        pcVar1[6] << 4 | cVar7 << 3 | pcVar1[10] << 2 |
                                        pcVar1[0xb] << 1 | pcVar1[0xc])));
  local_20._0_2_ =
       CONCAT11(pcVar1[0x44] << 7 | pcVar1[0x45] << 6 | pcVar1[0x43] << 5 | bVar6 & 0xf,pcVar1[0x17]
               );
  uVar3 = appel_protege_abstrait();
  local_20 = CONCAT13(0xae,CONCAT12(uVar3,(uint16_t)local_20));
  FUN_00817300(DAT_00811ddc,&local_28,0xc);
  return;
}

/* Entree 0x00811AC0 | offset 0x03AC0 | 664 octets identifies
 * FUN_00811ac0
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00812476 | offset 0x04476 | 2042 octets identifies
 * FUN_00812476
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00812636 | offset 0x04636 | 8 octets identifies
 * FUN_00812636
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081263E | offset 0x0463E | 8 octets identifies
 * FUN_0081263e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00812646 | offset 0x04646 | 8 octets identifies
 * FUN_00812646
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081264E | offset 0x0464E | 20 octets identifies
 * FUN_0081264e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00812662 | offset 0x04662 | 26 octets identifies
 * FUN_00812662
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081267C | offset 0x0467C | 28 octets identifies
 * FUN_0081267c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008126EC | offset 0x046EC | 32 octets identifies
 * FUN_008126ec
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00812750 | offset 0x04750 | 186 octets identifies
 * FUN_00812750
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081280A | offset 0x0480A | 106 octets identifies
 * FUN_0081280a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00812874 | offset 0x04874 | 76 octets identifies
 * FUN_00812874
 * Suivi du pneu.
 * Rassemble les indicateurs de suivi puis appelle la couche d'enregistrement.
 */

/* Entree 0x008128C0 | offset 0x048C0 | 200 octets identifies
 * FUN_008128c0
 * Alarme du pneu.
 * Met à jour l'état de l'alarme et transmet les valeurs modifiées à la couche d'enregistrement.
 */

/* Entree 0x00812988 | offset 0x04988 | 142 octets identifies
 * FUN_00812988
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 2 tests, 0 repères de boucle, 3 appels directs, 1 retours.
 */

/* Entree 0x00812A16 | offset 0x04A16 | 284 octets identifies
 * FUN_00812a16
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 13 tests, 0 repères de boucle, 3 appels directs, 4 retours.
 */

/* Entree 0x00812BC0 | offset 0x04BC0 | 8 octets identifies
 * FUN_00812bc0
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 1 retours.
 */

/* Entree 0x00812BC8 | offset 0x04BC8 | 82 octets identifies
 * FUN_00812bc8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00812C1A | offset 0x04C1A | 54 octets identifies
 * FUN_00812c1a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00812CA4 | offset 0x04CA4 | 8 octets identifies
 * FUN_00812ca4
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00812CAC | offset 0x04CAC | 8 octets identifies
 * FUN_00812cac
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00812D24 | offset 0x04D24 | 162 octets identifies
 * FUN_00812d24
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00812DC6 | offset 0x04DC6 | 2 octets identifies
 * thunk_FUN_00812d24
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00812DC8 | offset 0x04DC8 | 932 octets identifies
 * FUN_00812dc8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00813174 | offset 0x05174 | 10 octets identifies
 * FUN_00813174
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081317E | offset 0x0517E | 140 octets identifies
 * FUN_0081317e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00813188 | offset 0x05188 | 18 octets identifies
 * FUN_00813188
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081319A | offset 0x0519A | 140 octets identifies
 * FUN_0081319a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008132A8 | offset 0x052A8 | 48 octets identifies
 * FUN_008132a8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008132D8 | offset 0x052D8 | 112 octets identifies
 * FUN_008132d8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00813350 | offset 0x05350 | 42 octets identifies
 * FUN_00813350
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081337A | offset 0x0537A | 46 octets identifies
 * FUN_0081337a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008133A8 | offset 0x053A8 | 46 octets identifies
 * FUN_008133a8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008133D6 | offset 0x053D6 | 16 octets identifies
 * FUN_008133d6
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008133E6 | offset 0x053E6 | 198 octets identifies
 * FUN_008133e6
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008135AC | offset 0x055AC | 22 octets identifies
 * FUN_008135ac
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008135C8 | offset 0x055C8 | 150 octets identifies
 * FUN_008135c8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081365E | offset 0x0565E | 44 octets identifies
 * FUN_0081365e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081368A | offset 0x0568A | 36 octets identifies
 * FUN_0081368a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008136AE | offset 0x056AE | 24 octets identifies
 * FUN_008136ae
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008136E8 | offset 0x056E8 | 16 octets identifies
 * FUN_008136e8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008136F8 | offset 0x056F8 | 54 octets identifies
 * FUN_008136f8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081372E | offset 0x0572E | 140 octets identifies
 * FUN_0081372e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */
