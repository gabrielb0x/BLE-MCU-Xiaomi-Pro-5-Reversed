/* Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015
 * AppPatch | 0x00816C08 à 0x00818128
 * Relevé de décompilation C en ordre d'adresse.
 * Les références externes et les types reconstruits demandent
 * les images et les observations de l'analyse pour interprétation.
 * Voir README.md, index-routines.tsv et ../pseudo-source-ble.c.
 */

#include <stdbool.h>
#include <stdint.h>

/* Entree 0x00816C08 | offset 0x08C08 | 86 octets identifies
 * FUN_00816c08
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 */
void FUN_00816c08(void)
{
  int iVar1;
  int iVar2;
  uint8_t bVar3;

  iVar2 = DAT_00816f24;
  iVar1 = DAT_00816f18;
  if (*DAT_00816f28 == '\0') {
    *(uint8_t *)(DAT_00816f24 + 0x10) = 0;
    return;
  }
  if (*(char *)(DAT_00816f24 + 0x10) == '\0') {
    if (*(char *)(DAT_00816f24 + 0xe) == '\0') {
      if ((*(char *)(DAT_00816f24 + 4) == '\0') && (*(short *)(DAT_00816f18 + 0x1a) == 0)) {
        *(uint8_t *)(DAT_00816f24 + 0xe) = 1;
        FUN_00816ba2(10);
        *(uint8_t *)(iVar1 + 8) = 1;
      }
    }
    else if (*(short *)(DAT_00816f18 + 0x1a) == 0) {
      *(uint8_t *)(DAT_00816f24 + 0xe) = 0;
      bVar3 = *(char *)(iVar2 + 0xf) + 1;
      *(uint8_t *)(iVar2 + 0xf) = bVar3;
      if (bVar3 < 3) {
        *(uint8_t *)(iVar2 + 4) = 0x14;
      }
      else {
        *(uint8_t *)(iVar2 + 0xf) = 0;
        *(uint8_t *)(iVar2 + 0x10) = 1;
      }
      *(uint8_t *)(iVar1 + 8) = 0;
      return;
    }
  }
  return;
}

/* Entree 0x00816C5E | offset 0x08C5E | 120 octets identifies
 * FUN_00816c5e
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 */
void FUN_00816c5e(void)
{
  char cVar1;
  int iVar2;
  int iVar3;
  uint8_t bVar4;
  uint8_t uVar5;

  iVar3 = DAT_00816f24;
  iVar2 = DAT_00816f18;
  cVar1 = *(char *)(DAT_00816f18 + 0x2c);
  if (*(char *)(DAT_00816f18 + 0x1d) != '\x01') {
    *(uint8_t *)(DAT_00816f24 + 6) = 0;
    *(uint8_t *)(iVar3 + 5) = 0;
    *(uint8_t *)(iVar3 + 7) = 0;
LAB_00816cd2:
    *(uint8_t *)(iVar2 + 8) = 0;
    return;
  }
  if (((((cVar1 == '\0') || (cVar1 == 'E')) || (cVar1 == 'T')) || ((cVar1 == 'U' || (cVar1 == 'V')))
      ) || (cVar1 == 'W')) {
    *(uint8_t *)(DAT_00816f24 + 6) = 0;
    *(uint8_t *)(iVar3 + 5) = 0;
    *(uint8_t *)(iVar3 + 7) = 0;
  }
  else if (*(char *)(DAT_00816f24 + 0x11) == '\0') {
    if ((*(char *)(DAT_00816f24 + 4) == '\0') && (*(short *)(DAT_00816f18 + 0x1a) == 0)) {
      *(uint8_t *)(DAT_00816f24 + 0x11) = 1;
      FUN_00816ba2(10);
      *(uint8_t *)(iVar2 + 8) = 1;
      return;
    }
  }
  else if (*(short *)(DAT_00816f18 + 0x1a) == 0) {
    *(uint8_t *)(DAT_00816f24 + 0x11) = 0;
    bVar4 = *(char *)(iVar3 + 0x12) + 1;
    *(uint8_t *)(iVar3 + 0x12) = bVar4;
    if (bVar4 < 3) {
      uVar5 = 0x14;
    }
    else {
      *(uint8_t *)(iVar3 + 0x12) = 0;
      uVar5 = 0x32;
    }
    *(uint8_t *)(iVar3 + 4) = uVar5;
    goto LAB_00816cd2;
  }
  return;
}

/* Entree 0x00816CD6 | offset 0x08CD6 | 92 octets identifies
 * FUN_00816cd6
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 */
void FUN_00816cd6(void)
{
  char cVar1;
  int iVar2;
  int iVar3;
  uint8_t uVar4;
  int iVar5;

  iVar2 = DAT_00816f18;
  if (((*(char *)(DAT_00816f18 + 0x1d) == '\x01') && (*(char *)(DAT_00816f2c + 0x22) != '\x01')) &&
     (*(char *)(DAT_00816f2c + 0x24) != '\x01')) {
    iVar5 = FUN_00812bc0();
    iVar3 = DAT_00816f24;
    if (iVar5 == 1) {
      cVar1 = *(char *)(DAT_00816f24 + 8);
      if (cVar1 == '\0') {
        FUN_00816ba2(8);
        uVar4 = 1;
        *(uint8_t *)(iVar3 + 9) = 1;
LAB_00816d2e:
        *(uint8_t *)(iVar3 + 8) = uVar4;
        return;
      }
      if (cVar1 == '\x01') {
        if (*(short *)(iVar2 + 0x1a) != 0) {
          return;
        }
        *(uint8_t *)(DAT_00816f24 + 4) = 0x5c;
        *(uint8_t *)(iVar3 + 9) = 0;
        uVar4 = 2;
        goto LAB_00816d2e;
      }
      if (cVar1 != '\x02') {
        return;
      }
      if (*(char *)(DAT_00816f24 + 4) != '\0') {
        return;
      }
    }
    *(uint8_t *)(DAT_00816f24 + 8) = 0;
  }
  return;
}

/* Entree 0x00816D32 | offset 0x08D32 | 6 octets identifies
 * FUN_00816d32
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 */
uint8_t FUN_00816d32(void)
{
  return *(uint8_t *)(DAT_00816f24 + 9);
}

/* Entree 0x00816D38 | offset 0x08D38 | 136 octets identifies
 * FUN_00816d38
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 */
void FUN_00816d38(void)
{
  char cVar1;
  int iVar2;
  uint8_t *puVar3;
  uint8_t uVar4;

  puVar3 = DAT_00816f24;
  iVar2 = DAT_00816f18;
  if (*(char *)(DAT_00816f18 + 0x1d) != '\x01') {
    return;
  }
  uVar4 = 0;
  if ((*(char *)(DAT_00816f18 + 0x10) != DAT_00816f24[10]) && (*(short *)(DAT_00816f18 + 0x1a) == 0)
     ) {
    FUN_00816ba2(5);
    *(uint8_t *)(iVar2 + 9) = 0;
  }
  if (*(char *)(iVar2 + 0x10) == '\x01') {
    if (*(char *)(DAT_00816f20 + 0xd) == '\x01') {
      if (puVar3[0x13] != '\0') {
        if (*(short *)(iVar2 + 0x1a) != 0) {
          return;
        }
        puVar3[0x13] = 0;
        cVar1 = puVar3[0x14];
        puVar3[0x14] = cVar1 + 1U;
        if ((uint8_t)(cVar1 + 1U) < 3) {
          uVar4 = 0x14;
        }
        else {
          puVar3[0x14] = 0;
          uVar4 = 0x32;
        }
        puVar3[4] = uVar4;
        *(uint8_t *)(iVar2 + 9) = 0;
        *(uint8_t *)(iVar2 + 0x4a) = 0;
        *puVar3 = 2;
        return;
      }
      if (puVar3[4] != '\0') {
        return;
      }
      if (*(short *)(iVar2 + 0x1a) != 0) {
        return;
      }
      uVar4 = 1;
      puVar3[0x13] = 1;
      FUN_00816ba2(10);
      *(uint8_t *)(iVar2 + 9) = 1;
      *(uint8_t *)(iVar2 + 0x4a) = 1;
      goto LAB_00816dac;
    }
    *(uint8_t *)(iVar2 + 9) = 0;
    *(uint8_t *)(iVar2 + 0x4a) = 0;
  }
  puVar3[0x13] = 0;
LAB_00816dac:
  *puVar3 = uVar4;
  return;
}

/* Entree 0x00816DC0 | offset 0x08DC0 | 72 octets identifies
 * FUN_00816dc0
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 */
void FUN_00816dc0(void)
{
  int iVar1;
  uint16_t uVar2;

  iVar1 = DAT_00816f24;
  uVar2 = 300;
  if (*(char *)(DAT_00816f18 + 0x1d) == '\x01') {
    if (*(char *)(DAT_00816f30 + 5) == '\x04') {
      uVar2 = 0x168;
    }
    if (uVar2 < *(uint16_t *)(DAT_00816f20 + 0x12)) {
      if (*(char *)(DAT_00816f24 + 0xb) == '\0') {
        if ((*(char *)(DAT_00816f24 + 4) == '\0') && (*(short *)(DAT_00816f18 + 0x1a) == 0)) {
          *(uint8_t *)(DAT_00816f24 + 0xb) = 1;
          FUN_00816ba2(0x23);
          return;
        }
      }
      else if (*(short *)(DAT_00816f18 + 0x1a) == 0) {
        *(uint8_t *)(DAT_00816f24 + 0xb) = 0;
        *(uint8_t *)(iVar1 + 4) = 0xf;
      }
    }
  }
  return;
}

/* Entree 0x00816E08 | offset 0x08E08 | 276 octets identifies
 * FUN_00816e08
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 */
void FUN_00816e08(void)
{
  int iVar1;
  int iVar2;

  iVar2 = DAT_00816f24;
  iVar1 = DAT_00816f18;
  if (*(char *)(DAT_00816f18 + 0x1d) == '\x01') {
    if ((*(char *)(DAT_00816f18 + 0x17) != *(char *)(DAT_00816f24 + 0x15)) &&
       (*(char *)(DAT_00816f24 + 0x15) = *(char *)(DAT_00816f18 + 0x17),
       *(short *)(iVar1 + 0x1a) == 0)) {
      FUN_00816ba2(5);
    }
    if ((*(char *)(iVar1 + 7) != *(char *)(iVar2 + 0x16)) &&
       (*(char *)(iVar2 + 0x16) = *(char *)(iVar1 + 7), *(short *)(iVar1 + 0x1a) == 0)) {
      FUN_00816ba2(5);
    }
    if ((*(char *)(iVar1 + 0x17) != *(char *)(iVar2 + 0x15)) &&
       (*(char *)(iVar2 + 0x15) = *(char *)(iVar1 + 0x17), *(short *)(iVar1 + 0x1a) == 0)) {
      FUN_00816ba2(5);
    }
    if ((*(char *)(iVar1 + 0x11) != *(char *)(iVar2 + 0x17)) &&
       (*(char *)(iVar2 + 0x17) = *(char *)(iVar1 + 0x11), *(short *)(iVar1 + 0x1a) == 0)) {
      FUN_00816ba2(5);
    }
    if ((*(char *)(iVar1 + 0x2d) != *(char *)(iVar2 + 0x18)) &&
       (*(char *)(iVar2 + 0x18) = *(char *)(iVar1 + 0x2d), *(short *)(iVar1 + 0x1a) == 0)) {
      FUN_00816ba2(5);
    }
    if ((*(char *)(iVar1 + 0x2e) != *(char *)(iVar2 + 0x19)) &&
       (*(char *)(iVar2 + 0x19) = *(char *)(iVar1 + 0x2e), *(short *)(iVar1 + 0x1a) == 0)) {
      FUN_00816ba2(5);
    }
    if ((*(char *)(iVar1 + 0x41) != *(char *)(iVar2 + 0x1a)) &&
       (*(char *)(iVar2 + 0x1a) = *(char *)(iVar1 + 0x41), *(short *)(iVar1 + 0x1a) == 0)) {
      FUN_00816ba2(5);
    }
    if ((*(char *)(iVar1 + 0x43) != *(char *)(iVar2 + 0x1b)) &&
       (*(char *)(iVar2 + 0x1b) = *(char *)(iVar1 + 0x43), *(short *)(iVar1 + 0x1a) == 0)) {
      FUN_00816ba2(5);
    }
    if ((*(char *)(iVar1 + 0x44) != *(char *)(iVar2 + 0x1d)) &&
       (*(char *)(iVar2 + 0x1d) = *(char *)(iVar1 + 0x44), *(short *)(iVar1 + 0x1a) == 0)) {
      FUN_00816ba2(5);
    }
    if ((*(char *)(iVar1 + 0x45) != *(char *)(iVar2 + 0x1e)) &&
       (*(char *)(iVar2 + 0x1e) = *(char *)(iVar1 + 0x45), *(short *)(iVar1 + 0x1a) == 0)) {
      FUN_00816ba2(5);
    }
    if ((*(char *)(iVar1 + 0x49) != *(char *)(iVar2 + 0x1f)) &&
       (*(char *)(iVar2 + 0x1f) = *(char *)(iVar1 + 0x49), *(short *)(iVar1 + 0x1a) == 0)) {
      FUN_00816ba2(5);
    }
  }
  if ((*(char *)(iVar1 + 0x47) != *(char *)(iVar2 + 0x1c)) &&
     (*(char *)(iVar2 + 0x1c) = *(char *)(iVar1 + 0x47), *(short *)(iVar1 + 0x1a) == 0)) {
    FUN_00816ba2(5);
    return;
  }
  return;
}

/* Entree 0x00816FDE | offset 0x08FDE | 134 octets identifies
 * FUN_00816fde
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 */
void FUN_00816fde(void)
{
  int iVar1;

  iVar1 = DAT_008171b0;
  if (*(char *)(DAT_008171bc + 0xc) == '\x01') {
    *(uint8_t *)(DAT_008171b0 + 0xd) = 1;
  }
  else if (*(char *)(DAT_008171b0 + 0xd) != '\x01') {
    *(uint8_t *)(DAT_008171b0 + 0x23) = 0;
    return;
  }
  if (4 < *(uint8_t *)(iVar1 + 0x23)) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00817012. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(&switchD_00817012::switchdataD_00817016 +
            (uint32_t)(&switchD_00817012::switchdataD_00817016)[*(uint8_t *)(iVar1 + 0x23)] * 2))
            (*(uint8_t *)(DAT_008171b0 + 4),*(uint16_t *)(DAT_008171a8 + 0x1a));
  return;
}

/* Entree 0x0081706A | offset 0x0906A | 58 octets identifies
 * FUN_0081706a
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_0081706a(void)
{
  int iVar1;
  uint32_t uVar2;

  appel_protege_abstrait();
  uVar2 = appel_protege_abstrait();
  iVar1 = DAT_008171b0;
  if (((*(char *)(DAT_008171a8 + 0x1d) == '\x01') && (*(uint8_t *)(DAT_008171b0 + 0x24) != uVar2)) &&
     (uVar2 == 1)) {
    *(uint8_t *)(DAT_008171b0 + 0x25) = 1;
    FUN_00816ba2(0x32);
  }
  *(uint8_t *)(iVar1 + 0x25) = 0;
  *(char *)(iVar1 + 0x24) = (char)uVar2;
  return;
}

/* Entree 0x008170A4 | offset 0x090A4 | 44 octets identifies
 * FUN_008170a4
 * Contexte de lecture : État de charge et de décharge.
 */
void FUN_008170a4(void)
{
  int iVar1;
  char cVar2;

  cVar2 = FUN_008141c6();
  iVar1 = DAT_008171b0;
  if (*(char *)(DAT_008171a8 + 0x1d) == '\x01') {
    if (cVar2 != *(char *)(DAT_008171b0 + 0x22)) {
      FUN_00816ba2(5);
      FUN_0081e0b4("[I] : charge and discharge state buz.");
    }
    *(char *)(iVar1 + 0x22) = cVar2;
  }
  return;
}

/* Entree 0x008170D0 | offset 0x090D0 | 36 octets identifies
 * FUN_008170d0
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 */
void FUN_008170d0(void)
{
  int iVar1;
  int iVar2;

  iVar2 = DAT_008171b0;
  iVar1 = DAT_008171a8;
  if (*(char *)(DAT_008171a8 + 0x1d) == '\x01') {
    if (*(char *)(DAT_008171a8 + 0x21) != *(char *)(DAT_008171b0 + 0xc)) {
      FUN_00816ba2(5);
    }
    *(uint8_t *)(iVar2 + 0xc) = *(uint8_t *)(iVar1 + 0x21);
  }
  return;
}

/* Entree 0x008170F4 | offset 0x090F4 | 44 octets identifies
 * FUN_008170f4
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 */
void FUN_008170f4(void)
{
  int iVar1;

  iVar1 = DAT_008171a8;
  if (((*(char *)(DAT_008171a8 + 0x31) == '\x01') && (*(char *)(DAT_008171a8 + 0x30) == '\x01')) &&
     (*(short *)(DAT_008171a8 + 0x1a) == 0)) {
    FUN_00816ba2(0x32);
    *(uint8_t *)(iVar1 + 0x31) = 0;
    *(uint8_t *)(iVar1 + 0x30) = 0;
  }
  return;
}

/* Entree 0x00817120 | offset 0x09120 | 292 octets identifies
 * FUN_00817120
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_00817120(void)
{
  int iVar1;
  uint8_t *puVar2;
  int iVar3;
  uint8_t bVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  int iVar7;

  iVar1 = DAT_008171a8;
  if (*(short *)(DAT_008171a8 + 0x1a) == 0) {
    if (*DAT_008171e8 == '\0') {
      FUN_0081669a();
    }
    else {
      FUN_0080fcda(DAT_008171ec,0);
    }
  }
  else {
    *(short *)(DAT_008171a8 + 0x1a) = *(short *)(DAT_008171a8 + 0x1a) + -1;
  }
  iVar3 = DAT_008171b0;
  if (*(char *)(DAT_008171b0 + 4) != '\0') {
    *(char *)(DAT_008171b0 + 4) = *(char *)(DAT_008171b0 + 4) + -1;
  }
  FUN_00816d38();
  iVar7 = FUN_00812bc0();
  if (iVar7 == 1) {
    FUN_00816cd6();
    *(uint8_t *)(iVar3 + 7) = 0;
    *(uint8_t *)(iVar3 + 5) = 0;
    *(uint8_t *)(iVar3 + 6) = 0;
  }
  else if (*(char *)(iVar1 + 0x10) == '\0') {
    if (*DAT_008171f0 == '\0') {
      FUN_00816c5e();
    }
    else {
      FUN_00816c08();
    }
  }
  FUN_00816e08();
  FUN_00816bcc();
  FUN_00816dc0();
  *(uint8_t *)(iVar3 + 10) = *(uint8_t *)(iVar1 + 0x10);
  FUN_008170f4();
  FUN_008170d0();
  FUN_008170a4();
  FUN_0081706a();
  FUN_00816fde();
  iVar3 = DAT_008171b0;
  puVar2 = DAT_008171ac;
  iVar1 = DAT_008171a8;
  if (*(char *)(DAT_008171a8 + 0x46) == '\x01') {
    if (*(char *)(DAT_008171b0 + 0x20) == '\0') {
      if ((*(char *)(DAT_008171b0 + 4) == '\0') && (*(short *)(DAT_008171a8 + 0x1a) == 0)) {
        *(uint8_t *)(DAT_008171b0 + 0x20) = 1;
        FUN_00816ba2(0x23);
        *puVar2 = 1;
      }
    }
    else if (*(short *)(DAT_008171a8 + 0x1a) == 0) {
      *(uint8_t *)(DAT_008171b0 + 0x20) = 0;
      *(uint8_t *)(iVar3 + 4) = 0xf;
      *puVar2 = 0;
      bVar4 = *(char *)(iVar3 + 0x21) + 1;
      *(uint8_t *)(iVar3 + 0x21) = bVar4;
      if ((2 < bVar4) && (*(uint8_t *)(iVar1 + 0x46) = 0, *(char *)(iVar1 + 0x1d) == '\0')) {
        appel_protege_abstrait();
        return;
      }
    }
  }
  else {
    *(uint8_t *)(DAT_008171b0 + 0x21) = 0;
    *(uint8_t *)(iVar3 + 0x20) = 0;
    *puVar2 = 0;
    if ((*(char *)(iVar1 + 0x10) != '\x01') || (*(char *)(DAT_008171b4 + 0xd) != '\x01')) {
      uVar5 = FUN_0080ed9e(0x20);
      uVar6 = FUN_0080ed9e(4);
      if ((*DAT_008171b8 & (uVar5 | uVar6)) != 0) {
        FUN_00816ba2(5);
        return;
      }
    }
  }
  return;
}

/* Entree 0x008171F4 | offset 0x091F4 | 90 octets identifies
 * FUN_008171f4
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 */
void FUN_008171f4(void)
{
  uint32_t uVar1;
  uint8_t auStack_50 [8];
  uint16_t local_48;
  uint16_t local_46;
  uint32_t local_44;
  uint8_t local_1c [4];
  uint32_t local_18;
  uint8_t local_14;

  FUN_0080ee14(0x10000,DAT_008172a4);
  FUN_0080fcbe(auStack_50);
  uVar1 = DAT_008172a8;
  local_46 = 0;
  local_44 = 39999;
  local_48 = 1;
  FUN_0080fb98(DAT_008172a8,auStack_50);
  local_18 = 4;
  local_1c[0] = 8;
  local_14 = 1;
  func_0x000112c0(local_1c);
  FUN_0080fcf2(uVar1,1);
  FUN_0080fcda(uVar1,1);
  return;
}

/* Entree 0x0081724E | offset 0x0924E | 64 octets identifies
 * FUN_0081724e
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_0081724e(void)
{
  uint32_t uVar1;
  uint8_t *pbVar2;

  uVar1 = DAT_008172a8;
  FUN_0080fcda(DAT_008172a8,0);
  appel_protege_abstrait();
  appel_protege_abstrait();
  pbVar2 = DAT_008172ac;
  if (*DAT_008172ac < 9) {
    *DAT_008172ac = *DAT_008172ac + 1;
  }
  else {
    FUN_00815db0();
    FUN_00817120();
    appel_protege_abstrait();
    *pbVar2 = 0;
  }
  FUN_0080fcda(uVar1,1);
  return;
}

/* Entree 0x00817290 | offset 0x09290 | 8 octets identifies
 * FUN_00817290
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 */
void FUN_00817290(void)
{
  FUN_0080fcda(DAT_008172a8,0);
  return;
}

/* Entree 0x008172B0 | offset 0x092B0 | 16 octets identifies
 * FUN_008172b0
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 0 appels directs, 0 retours.
 */

/* Entree 0x008172C2 | offset 0x092C2 | 2 octets identifies
 * FUN_008172c2
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 */
void FUN_008172c2(void)
{
  return;
}

/* Entree 0x008172C4 | offset 0x092C4 | 32 octets identifies
 * FUN_008172c4
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 2 appels directs, 0 retours.
 */

/* Entree 0x00817300 | offset 0x09300 | 74 octets identifies
 * FUN_00817300
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 */
void FUN_00817300(int argument_1,uint8_t *argument_2,uint32_t argument_3)
{
  int iVar1;
  char cVar2;
  uint8_t *pbVar3;
  bool bVar4;

  for (; 0xf < argument_3; argument_3 = argument_3 - 0x10 & 0xffff) {
    do {
      iVar1 = FUN_0080ebfa(argument_1,0x20);
    } while (iVar1 == 0);
    cVar2 = '\x10';
    pbVar3 = argument_2;
    do {
      argument_2 = pbVar3 + 1;
      *(uint32_t *)(argument_1 + 0x24) = (uint32_t)*pbVar3;
      cVar2 = cVar2 + -1;
      pbVar3 = argument_2;
    } while (cVar2 != '\0');
  }
  do {
    iVar1 = FUN_0080ebfa(argument_1,0x20);
  } while (iVar1 == 0);
  while (bVar4 = argument_3 != 0, argument_3 = argument_3 - 1 & 0xffff, bVar4) {
    *(uint32_t *)(argument_1 + 0x24) = (uint32_t)*argument_2;
    argument_2 = argument_2 + 1;
  }
  return;
}

/* Entree 0x0081734A | offset 0x0934A | 40 octets identifies
 * FUN_0081734a
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_0081734a(int argument_1)
{
  int iVar1;
  uint32_t uVar2;
  int iVar3;

  if (*(short *)(argument_1 + 2) == 1) {
    appel_protege_abstrait();
    FUN_008172b0();
    uVar2 = DAT_00817378;
    iVar1 = DAT_00817374;
    while (iVar3 = FUN_0080ebfa(uVar2,0x20), iVar3 == 0) {
      *(uint8_t *)(iVar1 + 1) = 1;
    }
  }
  return;
}

/* Entree 0x00817372 | offset 0x09372 | 2 octets identifies
 * thunk_FUN_0081734a
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void thunk_FUN_0081734a(int argument_1)
{
  int iVar1;
  uint32_t uVar2;
  int iVar3;

  if (*(short *)(argument_1 + 2) == 1) {
    appel_protege_abstrait();
    FUN_008172b0();
    uVar2 = DAT_00817378;
    iVar1 = DAT_00817374;
    while (iVar3 = FUN_0080ebfa(uVar2,0x20), iVar3 == 0) {
      *(uint8_t *)(iVar1 + 1) = 1;
    }
  }
  return;
}

/* Entree 0x0081737C | offset 0x0937C | 306 octets identifies
 * FUN_0081737c
 * Contexte de lecture : Événements, interface physique et surveillance d'état.
 * Les appels protégés sont ramenés à une interface abstraite.
 */
void FUN_0081737c(uint8_t *argument_1)
{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  uint32_t uVar8;
  int iVar9;
  uint16_t *puVar10;
  uint32_t uVar11;
  uint16_t uVar12;

  iVar9 = DAT_00817658;
  uVar8 = DAT_00817654;
  uVar7 = DAT_00817650;
  uVar6 = DAT_0081764c;
  uVar5 = DAT_00817648;
  uVar4 = DAT_00817644;
  uVar3 = DAT_00817640;
  uVar2 = DAT_0081763c;
  uVar1 = DAT_00817638;
  if (*(char *)(DAT_00817658 + 0x11) == '\x01') {
    *(uint8_t *)(DAT_00817658 + 0x11) = 0;
    appel_protege_abstrait();
  }
  puVar10 = DAT_0081765c;
  uVar11 = (uint32_t)*argument_1;
  if (((((uVar11 == (uVar1 & 0xff)) && ((uint32_t)argument_1[1] == (uVar1 & 0xffff) >> 8)) &&
       ((uint32_t)argument_1[2] == (uVar1 & 0xffffff) >> 0x10)) &&
      (((uint32_t)argument_1[3] == uVar1 >> 0x18 && ((uint32_t)argument_1[4] == (uVar2 & 0xff))))) ||
     (((uVar11 == (uVar3 & 0xff) &&
       (((uint32_t)argument_1[1] == (uVar3 & 0xffff) >> 8 &&
        ((uint32_t)argument_1[2] == (uVar3 & 0xffffff) >> 0x10)))) &&
      (((uint32_t)argument_1[3] == uVar3 >> 0x18 && ((uint32_t)argument_1[4] == (uVar4 & 0xff))))))) {
    argument_1[5] = 1;
    if (*(char *)(iVar9 + 7) == '\x01') {
      *(uint8_t *)(iVar9 + 7) = 0;
      appel_protege_abstrait();
    }
LAB_00817430:
    *puVar10 = 0xcd;
  }
  else {
    if ((((uVar11 == (uVar7 & 0xff)) && ((uint32_t)argument_1[1] == (uVar7 & 0xffff) >> 8)) &&
        ((uint32_t)argument_1[2] == (uVar7 & 0xffffff) >> 0x10)) &&
       (((uint32_t)argument_1[3] == uVar7 >> 0x18 && ((uint32_t)argument_1[4] == (uVar8 & 0xff))))) {
      argument_1[5] = 4;
      uVar12 = 0x145;
    }
    else {
      if ((((uVar11 == (uVar5 & 0xff)) &&
           (((uint32_t)argument_1[1] == (uVar5 & 0xffff) >> 8 &&
            ((uint32_t)argument_1[2] == (uVar5 & 0xffffff) >> 0x10)))) &&
          ((uint32_t)argument_1[3] == uVar5 >> 0x18)) && ((uint32_t)argument_1[4] == (uVar6 & 0xff))) {
        argument_1[5] = 5;
        goto LAB_00817430;
      }
      argument_1[5] = 3;
      uVar12 = 0xff;
    }
    *puVar10 = uVar12;
  }
  return;
}

/* Entree 0x0081751C | offset 0x0951C | 14 octets identifies
 * FUN_0081751c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081752A | offset 0x0952A | 252 octets identifies
 * FUN_0081752a
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817626 | offset 0x09626 | 6 octets identifies
 * FUN_00817626
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817632 | offset 0x09632 | 6 octets identifies
 * FUN_00817632
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817752 | offset 0x09752 | 56 octets identifies
 * FUN_00817752
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008177B8 | offset 0x097B8 | 108 octets identifies
 * FUN_008177b8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817824 | offset 0x09824 | 116 octets identifies
 * FUN_00817824
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817898 | offset 0x09898 | 936 octets identifies
 * FUN_00817898
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817C84 | offset 0x09C84 | 24 octets identifies
 * FUN_00817c84
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817C9C | offset 0x09C9C | 116 octets identifies
 * FUN_00817c9c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817D10 | offset 0x09D10 | 30 octets identifies
 * FUN_00817d10
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817D2E | offset 0x09D2E | 118 octets identifies
 * FUN_00817d2e
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817DA4 | offset 0x09DA4 | 98 octets identifies
 * FUN_00817da4
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817E18 | offset 0x09E18 | 28 octets identifies
 * FUN_00817e18
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817E34 | offset 0x09E34 | 30 octets identifies
 * FUN_00817e34
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817E52 | offset 0x09E52 | 46 octets identifies
 * FUN_00817e52
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817E80 | offset 0x09E80 | 32 octets identifies
 * FUN_00817e80
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817EA0 | offset 0x09EA0 | 32 octets identifies
 * FUN_00817ea0
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817EC0 | offset 0x09EC0 | 32 octets identifies
 * FUN_00817ec0
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817EE0 | offset 0x09EE0 | 32 octets identifies
 * FUN_00817ee0
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817F00 | offset 0x09F00 | 8 octets identifies
 * FUN_00817f00
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817F08 | offset 0x09F08 | 32 octets identifies
 * FUN_00817f08
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817F64 | offset 0x09F64 | 148 octets identifies
 * FUN_00817f64
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00817FBE | offset 0x09FBE | 128 octets identifies
 * FUN_00817fbe
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0081808C | offset 0x0A08C | 8 octets identifies
 * FUN_0081808c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00818094 | offset 0x0A094 | 14 octets identifies
 * FUN_00818094
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008180A2 | offset 0x0A0A2 | 20 octets identifies
 * FUN_008180a2
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008180B8 | offset 0x0A0B8 | 36 octets identifies
 * FUN_008180b8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x008180DC | offset 0x0A0DC | 36 octets identifies
 * FUN_008180dc
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00818100 | offset 0x0A100 | 40 octets identifies
 * FUN_00818100
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x00818128 | offset 0x0A128 | 40 octets identifies
 * FUN_00818128
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */
