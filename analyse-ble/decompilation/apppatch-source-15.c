/* Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015
 * AppPatch | 0x0082953E à 0x0082BEC4
 * Relevé de décompilation C en ordre d'adresse.
 * Les références externes et les types reconstruits demandent
 * les images et les observations de l'analyse pour interprétation.
 * Voir README.md, index-routines.tsv et ../pseudo-source-ble.c.
 */

#include <stdbool.h>
#include <stdint.h>

/* Entree 0x0082953E | offset 0x1B53E | 356 octets identifies
 * FUN_0082953e
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint32_t FUN_0082953e(int *argument_1)
{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  int iVar7;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;

  local_18 = *argument_1;
  local_20 = argument_1[1];
  local_1c = argument_1[2];
  local_24 = argument_1[3];
  local_28 = argument_1[4];
  iVar7 = argument_1[5];
  if (iVar7 + 0x40000000U < 0x80000001) {
    uVar1 = FUN_00829500(&local_18,0,0x3c);
    uVar1 = FUN_00829500(&local_20,uVar1,0x3c);
    iVar2 = FUN_00829500(&local_1c,uVar1,0x18);
    iVar2 = FUN_00829500(&local_24,iVar2 + -1,0x5b5);
    iVar3 = FUN_00829500(&local_28,0,0xc);
    uVar4 = iVar3 + iVar2 * 4 + iVar7;
    while (uVar5 = (uint32_t)*(uint8_t *)(DAT_008296a4 + 0x8295ac + local_28), (int)uVar5 <= local_24) {
      local_24 = local_24 - uVar5;
      local_28 = local_28 + 1;
      if (local_28 == 2) {
        if ((uVar4 & 3) != 0) {
          local_24 = local_24 + 1;
        }
      }
      else if (local_28 == 0xc) {
        uVar4 = uVar4 + 1;
        local_28 = 0;
      }
    }
    if (((local_28 == 1) && (local_24 == 0x1c)) && ((uVar4 & 3) != 0)) {
      local_28 = 2;
      local_24 = 0;
    }
    if (uVar4 - 0x46 < 0x8b) {
      iVar7 = local_24;
      for (iVar2 = 0; iVar2 < local_28; iVar2 = iVar2 + 1) {
        iVar7 = iVar7 + (uint32_t)*(uint8_t *)(DAT_008296a4 + 0x8295ac + iVar2);
      }
      if ((1 < local_28) && ((uVar4 & 3) != 0)) {
        iVar7 = iVar7 + -1;
      }
      iVar2 = (uVar4 & 3) * 0x16d +
              ((int)(uVar4 + ((uint32_t)((int)uVar4 >> 0x1f) >> 0x1e)) >> 2) * 0x5b5 + iVar7;
      if ((uVar4 & 3) == 0) {
        iVar2 = iVar2 + -1;
      }
      uVar5 = local_20 + (local_1c + iVar2 * 0x18) * 0x3c + DAT_008296a8;
      uVar6 = local_18 + (uVar5 & 0xffff) * 0x3c;
      uVar5 = ((int)uVar5 >> 0x10) * 0x3c + (uVar6 >> 0x10);
      if (uVar5 >> 0x10 == 0) {
        *argument_1 = local_18;
        argument_1[1] = local_20;
        argument_1[2] = local_1c;
        argument_1[3] = local_24 + 1;
        argument_1[4] = local_28;
        argument_1[5] = uVar4;
        argument_1[6] = (iVar2 + 1) % 7;
        argument_1[7] = iVar7;
        argument_1[8] = -1;
        return uVar6 & 0xffff | uVar5 * 0x10000;
      }
    }
  }
  return 0xffffffff;
}

/* Entree 0x008296AC | offset 0x1B6AC | 4 octets identifies
 * FUN_008296ac
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint32_t FUN_008296ac(void)
{
  return DAT_008296b0;
}

/* Entree 0x008296B4 | offset 0x1B6B4 | 4 octets identifies
 * FUN_008296b4
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint32_t FUN_008296b4(void)
{
  return DAT_008296b8;
}

/* Entree 0x00829770 | offset 0x1B770 | 432 octets identifies
 * FUN_00829770
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
void FUN_00829770(uint32_t *argument_1,char *argument_2,int *argument_3,uint32_t argument_4,uint32_t argument_5)
{
  char cVar1;
  bool bVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  int iVar6;
  uint32_t uVar7;
  int iVar8;
  char extraout_r2;
  char extraout_r2_00;
  uint32_t extraout_r2_01;
  uint32_t extraout_r2_02;
  uint32_t uVar9;
  uint32_t uVar10;
  uint32_t unaff_r11;
  uint64_t uVar11;
  uint64_t uVar12;
  int64_t lVar13;
  uint64_t local_60;
  int local_54;
  uint32_t uStack_50;
  uint32_t uStack_4c;
  int local_48;
  uint32_t uStack_44;
  uint32_t uStack_40;
  uint32_t local_3c;
  int local_38;
  uint32_t *local_34;
  char *pcStack_30;
  int *piStack_2c;
  uint32_t uStack_28;

  local_38 = *argument_3;
  uVar5 = argument_3[1];
  uVar9 = (uVar5 & 0x7fffffff) >> 0x14;
  if (uVar9 == 0) {
    uVar9 = 0xffffffff;
  }
  local_34 = argument_1;
  pcStack_30 = argument_2;
  piStack_2c = argument_3;
  uStack_28 = argument_4;
  uVar3 = FUN_00836054(0);
  uVar12 = CONCAT44(local_60._4_4_,(int)local_60);
  uVar3 = uVar3 & 0xc00000;
  if ((int)uVar5 < 0) {
    uVar3 = uVar3 * 5 >> 1 & 0xc00000;
  }
  uVar3 = uVar3 >> 0x16;
  if (1 < uVar3) {
    uVar3 = 0xffffffff;
  }
  if (local_38 == 0 && (uVar5 & 0x7fffffff) == 0) {
    uVar5 = 0;
    if (argument_5 == 1) {
      uVar9 = ~argument_4;
    }
    else {
      for (; (int)uVar5 < (int)argument_4; uVar5 = uVar5 + 1) {
        argument_2[uVar5] = '0';
      }
      uVar9 = 0;
      uVar5 = argument_4;
    }
    argument_2[uVar5] = '\0';
    local_34[2] = argument_5;
    *local_34 = uVar9;
    local_34[1] = uVar5;
    return;
  }
  uVar9 = (int)((uVar9 - 0x3ff) * 0x4d10) >> 0x10;
LAB_008297d0:
  do {
    if (argument_5 == 0) {
      iVar8 = (uVar9 - argument_4) + 1;
    }
    else {
      iVar8 = -argument_4;
    }
    uVar10 = uVar3;
    if (0 < iVar8) {
      uVar10 = -uVar3;
    }
    iVar6 = iVar8;
    if (iVar8 < 0) {
      iVar6 = -iVar8;
    }
    local_60 = uVar12;
    FUN_0082a6b8(&local_48,iVar6,uVar10);
    local_54 = local_48;
    uStack_50 = uStack_44;
    uStack_4c = uStack_40;
    uVar11 = FUN_00834440(uVar5,local_38);
    local_60._4_4_ = (uint32_t)((uint64_t)uVar11 >> 0x20);
    local_60._0_4_ = (int)uVar11 + -0x201f;
    if (iVar8 < 1) {
      local_54 = local_54 + -0x201f;
      uVar12 = FUN_00834962(&local_60,&local_54,uVar3,0);
      uVar4 = extraout_r2_02;
    }
    else {
      local_54 = local_54 + 0x201f;
      uVar12 = FUN_00834938(&local_60,&local_54,uVar3,0);
      uVar4 = extraout_r2_01;
    }
    local_60._4_4_ = (uint32_t)(uVar12 >> 0x20);
    uVar7 = local_60._4_4_;
    if ((uVar12 & 0xffff) != 0) {
      uVar4 = 0xffffffff;
      uVar7 = 0x7fffffff;
    }
    lVar13 = CONCAT44(uVar7,uVar4);
    uVar10 = argument_4;
    if (argument_5 != 0) {
      local_60._0_4_ = 0;
      for (uVar10 = 0;
          (uVar12 = CONCAT44(local_60._4_4_,(int)local_60), lVar13 != 0 && ((int)uVar10 < 0x11));
          uVar10 = uVar10 + 1) {
        lVar13 = FUN_0082a154();
        argument_2[uVar10] = extraout_r2_00 + '0';
      }
      if (lVar13 != 0) {
        if ((int)local_60 != 0) goto LAB_00829904;
        argument_4 = 0x11;
        argument_5 = 0;
        goto LAB_008297d0;
      }
      uVar5 = uVar10;
      for (iVar8 = 0; uVar5 = uVar5 - 1, iVar8 < (int)uVar5; iVar8 = iVar8 + 1) {
        cVar1 = argument_2[iVar8];
        argument_2[iVar8] = argument_2[uVar5];
        argument_2[uVar5] = cVar1;
      }
      unaff_r11 = uVar10;
      local_3c = (uVar10 - argument_4) - 1;
LAB_00829904:
      argument_2[unaff_r11] = '\0';
      local_34[2] = argument_5;
      *local_34 = local_3c;
      local_34[1] = unaff_r11;
      return;
    }
    while (uVar10 = uVar10 - 1, -1 < (int)uVar10) {
      local_60 = uVar12;
      lVar13 = FUN_0082a154();
      argument_2[uVar10] = extraout_r2 + '0';
      uVar12 = local_60;
    }
    bVar2 = true;
    if (lVar13 == 0) {
      if (*argument_2 == '0') {
        bVar2 = false;
        uVar9 = uVar9 - 1;
      }
    }
    else {
      bVar2 = false;
      uVar9 = uVar9 + 1;
    }
    unaff_r11 = argument_4;
    local_3c = uVar9;
    if (bVar2) goto LAB_00829904;
  } while( true );
}

/* Entree 0x00829E92 | offset 0x1BE92 | 32 octets identifies
 * FUN_00829e92
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
void FUN_00829e92(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  uint8_t auStack_40 [4];
  uint32_t local_3c;
  uint32_t uStack_38;
  int local_34;
  uint32_t uStack_30;
  uint32_t local_2c;

  local_2c = 0;
  local_34 = DAT_00829eb4 + 0x829ea4;
  local_3c = argument_4;
  uStack_38 = argument_2;
  uStack_30 = argument_1;
  FUN_00828f24(auStack_40,argument_3);
  return;
}

/* Entree 0x00829EB8 | offset 0x1BEB8 | 10 octets identifies
 * FUN_00829eb8
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
void FUN_00829eb8(uint8_t argument_1,uint32_t *argument_2)
{
  uint8_t *puVar1;

  puVar1 = (uint8_t *)*argument_2;
  *puVar1 = argument_1;
  *argument_2 = puVar1 + 1;
  return;
}

/* Entree 0x00829F98 | offset 0x1BF98 | 28 octets identifies
 * FUN_00829f98
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint32_t FUN_00829f98(uint32_t argument_1,uint32_t argument_2)
{
  if (argument_1 < 0x3a) {
    argument_1 = argument_1 - 0x30;
  }
  if (0x40 < (argument_1 & 0xffffffdf)) {
    argument_1 = (argument_1 & 0xffffffdf) - 0x37;
  }
  if (argument_2 <= argument_1) {
    argument_1 = 0xffffffff;
  }
  return argument_1;
}

/* Entree 0x00829FB4 | offset 0x1BFB4 | 12 octets identifies
 * FUN_00829fb4
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint8_t FUN_00829fb4(uint32_t *argument_1,int argument_2)
{
  uint8_t uVar1;

  uVar1 = *(uint8_t *)*argument_1;
  *argument_1 = (uint8_t *)*argument_1 + argument_2;
  return uVar1;
}

/* Entree 0x00829FC0 | offset 0x1BFC0 | 902 octets identifies
 * FUN_00829fc0
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
int FUN_00829fc0(uint32_t argument_1,uint32_t argument_2,uint32_t *argument_3)
{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t *puVar4;
  int *piVar5;
  uint32_t uVar6;
  uint32_t *puVar7;
  uint32_t uVar8;
  int iVar9;
  int iVar10;
  bool bVar11;
  uint32_t local_54 [8];
  uint32_t *local_34;
  int local_30;
  uint32_t local_2c;
  uint32_t *puStack_28;

  argument_3[3] = argument_2;
  argument_3[5] = DAT_00829fd8 + 0x829fc8;
  argument_3[8] = DAT_00829fdc + 0x829fce;
  argument_3[4] = 0;
  iVar10 = 0;
  iVar9 = 0;
  local_30 = 1;
  local_34 = argument_3 + 3;
  local_2c = argument_1;
  puStack_28 = argument_3;
LAB_0082a2bc:
  do {
    while( true ) {
      iVar2 = (*(code *)argument_3[5])(local_34,1);
      if (iVar2 == 0) {
        return iVar10;
      }
      if (iVar2 == 0x25) break;
      iVar3 = (*(code *)argument_3[8])();
      if (iVar3 == 0) {
        iVar3 = (*(code *)argument_3[6])(local_2c);
        if (iVar3 != iVar2) {
          (*(code *)argument_3[7])(local_2c);
          goto joined_r0x0082a31c;
        }
LAB_0082a310:
        iVar9 = iVar9 + 1;
      }
      else {
        do {
          (*(code *)argument_3[5])(local_34,1);
          iVar2 = (*(code *)argument_3[8])();
        } while (iVar2 != 0);
        (*(code *)argument_3[5])(local_34,0xffffffff);
        while( true ) {
          (*(code *)argument_3[6])(local_2c);
          iVar2 = (*(code *)argument_3[8])();
          if (iVar2 == 0) break;
          iVar9 = iVar9 + 1;
        }
        (*(code *)argument_3[7])(local_2c);
      }
    }
    iVar3 = 0;
    iVar2 = (*(code *)argument_3[5])(local_34,0);
    if (iVar2 == 0x2a) {
      (*(code *)argument_3[5])(local_34,1);
    }
    iVar1 = DAT_0082a614;
    uVar8 = (uint32_t)(iVar2 == 0x2a);
    while (iVar2 = (*(code *)argument_3[5])(local_34,1), iVar2 - 0x30U < 10) {
      if (iVar1 < iVar3) {
        return iVar10;
      }
      iVar3 = iVar2 + iVar3 * 10 + -0x30;
      if (iVar3 < 0) {
        return iVar10;
      }
      uVar8 = uVar8 | 0x10;
    }
    if (-1 < (int)(uVar8 << 0x1b)) {
      iVar3 = 0x7fffffff;
    }
    if (iVar2 == 0x6c) {
      iVar2 = (*(code *)argument_3[5])(local_34,1);
      if (iVar2 != 0x6c) {
        uVar8 = uVar8 | 4;
        goto LAB_0082a3c8;
      }
LAB_0082a39e:
      uVar8 = uVar8 | 2;
LAB_0082a3c0:
      iVar2 = (*(code *)argument_3[5])(local_34,1);
    }
    else {
      if (iVar2 == 0x4c) {
        uVar8 = uVar8 | 0x20;
        goto LAB_0082a3c0;
      }
      if (iVar2 == 0x68) {
        iVar2 = (*(code *)argument_3[5])(local_34,1);
        if (iVar2 == 0x68) {
          uVar8 = uVar8 | 0x800;
          goto LAB_0082a3c0;
        }
        uVar8 = uVar8 | 8;
      }
      else {
        if (iVar2 == 0x6a) goto LAB_0082a39e;
        if ((iVar2 == 0x74) || (iVar2 == 0x7a)) goto LAB_0082a3c0;
      }
    }
LAB_0082a3c8:
    argument_3[1] = uVar8;
    argument_3[2] = iVar3;
    if (iVar2 == 0x65) goto LAB_0082a44c;
    if (iVar2 < 0x66) {
      if (iVar2 == 0x58) {
LAB_0082a4cc:
        argument_3[1] = uVar8 | 0x40;
        if ((int)(uVar8 << 0x1e) < 0) goto LAB_0082a4da;
LAB_0082a4e8:
        uVar6 = 0x10;
LAB_0082a4ec:
        iVar2 = FUN_008290e8(0xfffffffe,local_2c,uVar6,argument_3);
      }
      else if (iVar2 < 0x59) {
        if (iVar2 != 0x45) {
          if (iVar2 < 0x46) {
            if (iVar2 == 0x25) {
              iVar3 = (*(code *)argument_3[6])(local_2c);
              if (iVar3 != 0x25) {
                (*(code *)argument_3[7])(local_2c);
joined_r0x0082a31c:
                if (iVar3 != -1) {
                  return iVar10;
                }
                if (iVar10 == 0) {
                  return -1;
                }
                return iVar10;
              }
              goto LAB_0082a310;
            }
            if (iVar2 != 0x41) {
              return iVar10;
            }
          }
          else if ((iVar2 != 0x46) && (iVar2 != 0x47)) {
            return iVar10;
          }
        }
LAB_0082a44c:
        iVar2 = -2;
      }
      else {
        if (iVar2 != 0x5b) {
          if (iVar2 == 0x61) goto LAB_0082a44c;
          if (iVar2 != 99) {
            if (iVar2 != 100) {
              return iVar10;
            }
LAB_0082a4ba:
            uVar6 = 10;
            argument_3[1] = uVar8 | 0x40;
            goto joined_r0x0082a46a;
          }
        }
LAB_0082a4f8:
        uVar6 = 0;
        puVar7 = (uint32_t *)0x0;
        if (iVar2 == 99) {
          if (-1 < (int)(uVar8 << 0x1b)) {
            argument_3[2] = 1;
          }
          uVar6 = 1;
        }
        else if (iVar2 == 0x5b) {
          iVar2 = (*(code *)argument_3[5])(local_34,1,(code *)argument_3[5],0);
          bVar11 = iVar2 == 0x5e;
          if (bVar11) {
            iVar2 = (*(code *)argument_3[5])(local_34,1);
          }
          if (argument_3[4] == 0) {
            iVar3 = 0;
            do {
              local_54[iVar3] = 0;
              iVar3 = iVar3 + 1;
            } while (iVar3 < 8);
          }
          do {
            if (iVar2 == 0) {
              return iVar10;
            }
            if (argument_3[4] == 0) {
              local_54[(int)(iVar2 + ((uint32_t)(iVar2 >> 0x1f) >> 0x1b)) >> 5] =
                   local_54[(int)(iVar2 + ((uint32_t)(iVar2 >> 0x1f) >> 0x1b)) >> 5] |
                   1 << (iVar2 % 0x20 & 0xffU);
            }
            iVar2 = (*(code *)argument_3[5])(local_34,1);
          } while (iVar2 != 0x5d);
          if (bVar11) {
            iVar2 = 0;
            do {
              local_54[iVar2] = ~local_54[iVar2];
              iVar2 = iVar2 + 1;
            } while (iVar2 < 8);
          }
          puVar7 = local_54;
        }
        if (argument_3[4] == 0) {
          iVar2 = -2;
          if (-1 < (int)((uint32_t)*(uint8_t *)(argument_3 + 1) * 0x20000000)) {
            iVar2 = FUN_00829234(0xfffffffe,local_2c,argument_3,puVar7,uVar6);
          }
        }
        else {
          iVar2 = -2;
        }
      }
LAB_0082a5e8:
      if (iVar2 < 0) {
        if (iVar2 != -1) {
          return iVar10;
        }
        if (local_30 != 0) {
          return -1;
        }
        return iVar10;
      }
      if ((uVar8 & 1) == 0) {
        iVar10 = iVar10 + 1;
      }
      iVar9 = iVar9 + iVar2;
      local_30 = 0;
      goto LAB_0082a2bc;
    }
    if (iVar2 == 0x6f) {
      uVar6 = 8;
      argument_3[1] = uVar8 | 0x40;
joined_r0x0082a46a:
      if (-1 < (int)(uVar8 << 0x1e)) goto LAB_0082a4ec;
LAB_0082a4da:
      iVar2 = -2;
      goto LAB_0082a5e8;
    }
    if (0x6f < iVar2) {
      if (iVar2 != 0x70) {
        if (iVar2 == 0x73) goto LAB_0082a4f8;
        if (iVar2 == 0x75) goto LAB_0082a4ba;
        if (iVar2 != 0x78) {
          return iVar10;
        }
        goto LAB_0082a4cc;
      }
      argument_3[1] = uVar8 & 0xfffff7f1;
      goto LAB_0082a4e8;
    }
    if ((iVar2 == 0x66) || (iVar2 == 0x67)) goto LAB_0082a44c;
    if (iVar2 == 0x69) {
      uVar6 = 0;
      argument_3[1] = uVar8 | 0x40;
      goto joined_r0x0082a46a;
    }
    if (iVar2 != 0x6e) {
      return iVar10;
    }
    if ((uVar8 & 1) == 0) {
      puVar4 = (uint32_t *)*argument_3;
      *argument_3 = puVar4 + 1;
      piVar5 = (int *)*puVar4;
      if ((int)(uVar8 << 0x14) < 0) {
        *(char *)piVar5 = (char)iVar9;
      }
      else if ((int)(uVar8 << 0x1c) < 0) {
        *(short *)piVar5 = (short)iVar9;
      }
      else if ((int)(uVar8 << 0x1e) < 0) {
        *piVar5 = iVar9;
        piVar5[1] = iVar9 >> 0x1f;
      }
      else {
        *piVar5 = iVar9;
      }
    }
  } while( true );
}

/* Entree 0x0082A020 | offset 0x1C020 | 112 octets identifies
 * FUN_0082a020
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
int FUN_0082a020(uint8_t *argument_1,uint32_t *argument_2,uint32_t argument_3)
{
  int *piVar1;
  int iVar2;
  uint32_t *puVar3;
  uint8_t *pbVar4;
  uint8_t *pbVar6;
  uint32_t uVar7;
  int iVar8;
  bool bVar9;
  uint8_t *pbVar5;

  iVar8 = 0;
  pbVar4 = argument_1;
  do {
    pbVar5 = pbVar4;
    pbVar4 = pbVar5 + 1;
    uVar7 = (uint32_t)*pbVar5;
    if (uVar7 == 0) break;
    piVar1 = (int *)FUN_00828b78();
  } while ((*(uint8_t *)(*piVar1 + uVar7) & 1) != 0);
  pbVar6 = pbVar4;
  if ((uVar7 != 0x2b) && (pbVar6 = pbVar5, uVar7 == 0x2d)) {
    iVar8 = 0x400;
    pbVar6 = pbVar4;
  }
  iVar2 = FUN_0082a618(pbVar6,argument_2,argument_3);
  if ((argument_2 != (uint32_t *)0x0) && ((uint8_t *)*argument_2 == pbVar6)) {
    *argument_2 = argument_1;
  }
  if (iVar8 << 0x15 < 0) {
    iVar8 = -iVar2;
    bVar9 = iVar2 != 0;
    iVar2 = iVar8;
    if (bVar9 && -1 < iVar8) {
      puVar3 = (uint32_t *)FUN_008296b4();
      *puVar3 = 2;
      iVar2 = -0x80000000;
    }
  }
  else if (iVar2 < 0) {
    puVar3 = (uint32_t *)FUN_008296b4();
    *puVar3 = 2;
    iVar2 = 0x7fffffff;
  }
  return iVar2;
}

/* Entree 0x0082A090 | offset 0x1C090 | 64 octets identifies
 * FUN_0082a090
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint32_t FUN_0082a090(uint8_t *argument_1,uint32_t argument_2,uint32_t argument_3)
{
  int *piVar1;
  uint32_t uVar2;
  int iVar3;

  piVar1 = (int *)FUN_00828b78();
  iVar3 = *piVar1;
  if (*(char *)(iVar3 + 0x101) == '\x01') {
                    /* WARNING: Could not recover jumptable at 0x0082a0c8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar2 = (*(code *)(iVar3 + 0x107 + *(int *)(iVar3 + 0x107)))(argument_1,argument_2,argument_3);
    return uVar2;
  }
  if ((argument_2 < 0x100) && (*(char *)(iVar3 + argument_2) != '\0')) {
    *argument_1 = (char)argument_2;
    return 1;
  }
  return 0xffffffff;
}

/* Entree 0x0082A0D0 | offset 0x1C0D0 | 220 octets identifies
 * FUN_0082a0d0
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 18 tests, 4 repères de boucle, 0 appels directs, 3 retours.
 */

/* Entree 0x0082A154 | offset 0x1C154 | 138 octets identifies
 * FUN_0082a154
 * Contexte de lecture : Manipulation de champs d'une valeur à deux mots.
 */
uint64_t FUN_0082a154(uint32_t argument_1,uint32_t argument_2)
{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;

  uVar3 = argument_1 >> 2 | argument_2 << 0x1e;
  uVar1 = argument_1 - uVar3;
  uVar2 = (argument_2 - (argument_2 >> 2)) - (uint32_t)(argument_1 < uVar3);
  uVar4 = uVar1 >> 4 | uVar2 * 0x10000000;
  uVar3 = uVar1 + uVar4;
  uVar2 = uVar2 + (uVar2 >> 4) + (uint32_t)CARRY4(uVar1,uVar4);
  uVar4 = uVar3 >> 8 | uVar2 * 0x1000000;
  uVar1 = uVar3 + uVar4;
  uVar2 = uVar2 + (uVar2 >> 8) + (uint32_t)CARRY4(uVar3,uVar4);
  uVar4 = uVar1 >> 0x10 | uVar2 * 0x10000;
  uVar3 = uVar1 + uVar4;
  uVar2 = uVar2 + (uVar2 >> 0x10) + (uint32_t)CARRY4(uVar1,uVar4);
  uVar4 = uVar2 + CARRY4(uVar3,uVar2);
  uVar1 = uVar3 + uVar2 >> 3 | uVar4 * 0x20000000;
  uVar3 = uVar4 >> 3;
  if (-1 < (int)(((argument_2 - (argument_1 < 10)) -
                 (((uVar3 << 2 | (uVar4 & 7) >> 1) + uVar3 + CARRY4(uVar1,uVar1 * 4)) * 2 +
                 (uint32_t)CARRY4(uVar1 * 5,uVar1 * 5))) - (uint32_t)(argument_1 - 10 < uVar1 * 10))) {
    return CONCAT44(uVar3 + (0xfffffffe < uVar1),uVar1 + 1);
  }
  return CONCAT44(uVar3,uVar1);
}

/* Entree 0x0082A1E0 | offset 0x1C1E0 | 44 octets identifies
 * FUN_0082a1e0
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
/* WARNING: Removing unreachable block (ram,0x0082a1f6) */

uint64_t
FUN_0082a1e0(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4,
            uint32_t argument_5)
{
  uint8_t local_20 [8];
  uint32_t uStack_18;
  uint32_t uStack_14;
  uint32_t uStack_10;
  uint32_t uStack_c;

  uStack_18 = argument_1;
  uStack_14 = argument_2;
  uStack_10 = argument_3;
  uStack_c = argument_4;
  FUN_0082a816(DAT_0082a20c & argument_5,local_20,&uStack_18,&uStack_10,argument_5);
  return 0;
}

/* Entree 0x0082A210 | offset 0x1C210 | 18 octets identifies
 * FUN_0082a210
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint8_t FUN_0082a210(int argument_1)
{
  int *piVar1;

  piVar1 = (int *)FUN_00828b78();
  return *(uint8_t *)(*piVar1 + argument_1) & 1;
}

/* Entree 0x0082A224 | offset 0x1C224 | 112 octets identifies
 * FUN_0082a224
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
void FUN_0082a224(uint32_t *argument_1,uint32_t argument_2,int argument_3,int argument_4)
{
  uint32_t uVar1;
  uint8_t *puVar2;
  int iVar3;
  bool bVar4;

  iVar3 = 3;
  uVar1 = *argument_1 & 0x800;
  if (argument_3 < 7) {
    if (uVar1 == 0) {
      puVar2 = &UNK_0082a2a0;
    }
    else {
      puVar2 = &UNK_0082a29c;
    }
  }
  else if (uVar1 == 0) {
    puVar2 = &UNK_0082a298;
  }
  else {
    puVar2 = &DAT_0082a294;
  }
  *argument_1 = *argument_1 & 0xffffffef;
  uVar1 = argument_1[6];
  argument_1[6] = uVar1 - 3;
  if (argument_4 != 0) {
    argument_1[6] = uVar1 - 4;
  }
  FUN_00828c00(argument_1);
  if (argument_4 == 0) {
    uVar1 = argument_1[8];
  }
  else {
    (*(code *)argument_1[1])(argument_4,argument_1[2]);
    uVar1 = argument_1[8] + 1;
    argument_1[8] = uVar1;
  }
  argument_1[8] = uVar1 + 3;
  while (bVar4 = iVar3 != 0, iVar3 = iVar3 + -1, bVar4) {
    (*(code *)argument_1[1])(*puVar2,argument_1[2]);
    puVar2 = puVar2 + 1;
  }
  FUN_00828c2c(argument_1);
  return;
}

/* Entree 0x0082A618 | offset 0x1C618 | 158 octets identifies
 * FUN_0082a618
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
uint32_t FUN_0082a618(char *argument_1,uint32_t *argument_2,int argument_3)
{
  bool bVar1;
  bool bVar2;
  char cVar3;
  uint32_t uVar4;
  int iVar5;
  uint32_t *puVar6;
  char *pcVar7;
  char *pcVar8;
  uint32_t uVar9;
  uint32_t uVar10;

  bVar1 = false;
  pcVar7 = argument_1 + 1;
  bVar2 = false;
  cVar3 = *argument_1;
  if (cVar3 == '0') {
    pcVar8 = argument_1 + 2;
    cVar3 = *pcVar7;
    bVar1 = true;
    pcVar7 = pcVar8;
    if ((cVar3 == 'x') || (cVar3 == 'X')) {
      if ((argument_3 == 0) || (argument_3 == 0x10)) {
        bVar1 = false;
        cVar3 = *pcVar8;
        argument_3 = 0x10;
        pcVar7 = argument_1 + 3;
      }
    }
    else if (argument_3 == 0) {
      argument_3 = 8;
    }
  }
  else if (argument_3 == 0) {
    argument_3 = 10;
  }
  uVar9 = 0;
  uVar10 = 0;
  while (iVar5 = FUN_00829f98(cVar3,argument_3), -1 < iVar5) {
    uVar4 = argument_3 * uVar10 + iVar5;
    bVar1 = true;
    uVar10 = uVar4 & 0xffff;
    uVar9 = argument_3 * uVar9 + (uVar4 >> 0x10);
    if (0xffff < uVar9) {
      bVar2 = true;
    }
    cVar3 = *pcVar7;
    pcVar7 = pcVar7 + 1;
  }
  if (argument_2 != (uint32_t *)0x0) {
    if (bVar1) {
      argument_1 = pcVar7 + -1;
    }
    *argument_2 = argument_1;
  }
  if (bVar2) {
    puVar6 = (uint32_t *)FUN_008296b4();
    *puVar6 = 2;
    uVar10 = 0xffffffff;
  }
  else {
    uVar10 = uVar10 | uVar9 << 0x10;
  }
  return uVar10;
}

/* Entree 0x0082A6B8 | offset 0x1C6B8 | 224 octets identifies
 * FUN_0082a6b8
 * Contexte de lecture : Utilitaires et opérations sur les données.
 */
void FUN_0082a6b8(uint64_t *argument_1,int argument_2,int argument_3)
{
  uint32_t *puVar1;
  uint32_t extraout_r2;
  uint32_t extraout_r2_00;
  uint32_t extraout_r2_01;
  uint32_t extraout_r2_02;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  int iVar5;
  int iVar6;
  bool bVar7;
  uint64_t uVar8;
  uint64_t uVar9;
  uint64_t local_48;
  uint32_t uStack_40;
  uint64_t local_3c;
  uint32_t uStack_34;
  uint32_t local_30;
  uint32_t uStack_2c;
  int local_28;

  uVar9 = *(uint64_t *)(DAT_0082a798 + 0x82a6c8);
  uStack_40 = *(uint32_t *)(DAT_0082a798 + 0x82a6d0);
  local_3c._0_4_ = *(uint32_t *)(DAT_0082a798 + 0x82a6d4);
  local_3c._4_4_ = *(uint32_t *)(DAT_0082a798 + 0x82a6d8);
  uStack_34 = *(uint32_t *)(DAT_0082a798 + 0x82a6dc);
  uVar4 = (argument_2 + 0x1b9b) / 0x37 - 0x80;
  uVar3 = (argument_2 + 0x1b9b) % 0x37 - 0x1b;
  bVar7 = -1 < (int)uVar3;
  if (!bVar7) {
    uVar3 = -uVar3;
  }
  iVar5 = 0;
  iVar6 = DAT_0082a798 + 0x82a64c;
  for (; uVar8 = CONCAT44(local_3c._4_4_,(uint32_t)local_3c), uVar3 != 0; uVar3 = (int)uVar3 >> 1)
  {
    if ((uVar3 & 1) != 0) {
      local_48 = uVar9;
      uVar9 = FUN_00834962(&local_48,iVar6 + iVar5 * 0xc,argument_3,1);
      uStack_40 = extraout_r2;
    }
    iVar5 = iVar5 + 1;
  }
  iVar6 = DAT_0082a798 + 0x82a688;
  iVar5 = 0;
  for (; local_48 = uVar9, local_3c = uVar8, uVar4 != 0; uVar4 = (int)uVar4 >> 1) {
    if ((uVar4 & 1) != 0) {
      puVar1 = (uint32_t *)(iVar6 + iVar5 * 0x10);
      local_30 = *puVar1;
      uStack_2c = puVar1[1];
      local_28 = puVar1[2];
      if (puVar1[3] + argument_3 == 0) {
        local_28 = local_28 + argument_3;
      }
      uVar8 = FUN_00834962(&local_3c,&local_30,argument_3,1);
      uStack_34 = extraout_r2_00;
      uVar9 = local_48;
    }
    iVar5 = iVar5 + 1;
  }
  if (bVar7) {
    uVar9 = FUN_00834962(&local_3c,&local_48,argument_3,1);
    uVar2 = extraout_r2_02;
  }
  else {
    uVar9 = FUN_00834938();
    uVar2 = extraout_r2_01;
  }
  *argument_1 = uVar9;
  *(uint32_t *)(argument_1 + 1) = uVar2;
  return;
}

/* Entree 0x0082A816 | offset 0x1C816 | 32 octets identifies
 * FUN_0082a816
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 2 repères de boucle, 1 appels directs, 1 retours.
 */

/* Entree 0x0082A830 | offset 0x1C830 | 62 octets identifies
 * FUN_0082a830
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 6 tests, 0 repères de boucle, 1 appels directs, 2 retours.
 */

/* Entree 0x0082A8EA | offset 0x1C8EA | 50 octets identifies
 * FUN_0082a8ea
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 2 repères de boucle, 2 appels directs, 1 retours.
 */

/* Entree 0x0082A91C | offset 0x1C91C | 14 octets identifies
 * FUN_0082a91c
 * Contexte de lecture : Calcul ou mouvement local, sans cible externe identifiée.
 */
uint64_t FUN_0082a91c(void)
{
  uint8_t local_8 [4];

  software_bkpt(0xab);
  return CONCAT44(local_8,3);
}

/* Entree 0x0082A92A | offset 0x1C92A | 84 octets identifies
 * FUN_0082a92a
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 3 appels directs, 1 retours.
 */

/* Entree 0x0082A97E | offset 0x1C97E | 414 octets identifies
 * FUN_0082a97e
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 1 repères de boucle, 22 appels directs, 1 retours.
 */

/* Entree 0x0082AB1C | offset 0x1CB1C | 188 octets identifies
 * FUN_0082ab1c
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 14 appels directs, 1 retours.
 */

/* Entree 0x0082ABD8 | offset 0x1CBD8 | 266 octets identifies
 * FUN_0082abd8
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 0 tests, 0 repères de boucle, 20 appels directs, 1 retours.
 */

/* Entree 0x0082ACE4 | offset 0x1CCE4 | 34 octets identifies
 * FUN_0082ace4
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082AD08 | offset 0x1CD08 | 90 octets identifies
 * FUN_0082ad08
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082AD64 | offset 0x1CD64 | 890 octets identifies
 * FUN_0082ad64
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082B16C | offset 0x1D16C | 66 octets identifies
 * FUN_0082b16c
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : regler_intervalle_publicite.
 */

/* Entree 0x0082B1B4 | offset 0x1D1B4 | 98 octets identifies
 * FUN_0082b1b4
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : configurer_nom_radio.
 */

/* Entree 0x0082B224 | offset 0x1D224 | 30 octets identifies
 * FUN_0082b224
 * Le flux compris est restitué dans ../pseudo-source-ble.c.
 * Fonction de lecture : regler_intervalle_publicite.
 */

/* Entree 0x0082B24C | offset 0x1D24C | 16 octets identifies
 * FUN_0082b24c
 * Contexte de lecture : Configuration de la publicité radio.
 */
void FUN_0082b24c(void)
{
  uint32_t extraout_r1;
  uint32_t extraout_r2;
  uint32_t in_r3;

  FUN_0081c85c();
  FUN_0082b1b4(0,extraout_r1,extraout_r2,in_r3);
  return;
}

/* Entree 0x0082B25C | offset 0x1D25C | 62 octets identifies
 * FUN_0082b25c
 * Contexte de lecture : Configuration de la publicité radio.
 */
void FUN_0082b25c(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  uint8_t auStack_38 [36];

  FUN_00833d72(auStack_38,argument_3,argument_4);
  FUN_00833d52(argument_1,argument_1,auStack_38,argument_4);
  FUN_00833d52(auStack_38,auStack_38,argument_3,argument_4);
  FUN_00833d52(argument_2,argument_2,auStack_38,argument_4);
  return;
}

/* Entree 0x0082B29C | offset 0x1D29C | 308 octets identifies
 * FUN_0082b29c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082B404 | offset 0x1D404 | 50 octets identifies
 * FUN_0082b404
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082B438 | offset 0x1D438 | 30 octets identifies
 * FUN_0082b438
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082B458 | offset 0x1D458 | 10 octets identifies
 * FUN_0082b458
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082B468 | offset 0x1D468 | 100 octets identifies
 * FUN_0082b468
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082B4D8 | offset 0x1D4D8 | 62 octets identifies
 * FUN_0082b4d8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082B52C | offset 0x1D52C | 20 octets identifies
 * FUN_0082b52c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082B540 | offset 0x1D540 | 136 octets identifies
 * FUN_0082b540
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082B5C8 | offset 0x1D5C8 | 80 octets identifies
 * FUN_0082b5c8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082B618 | offset 0x1D618 | 56 octets identifies
 * FUN_0082b618
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082B654 | offset 0x1D654 | 54 octets identifies
 * FUN_0082b654
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082B68C | offset 0x1D68C | 330 octets identifies
 * FUN_0082b68c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082B7D8 | offset 0x1D7D8 | 56 octets identifies
 * FUN_0082b7d8
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082B810 | offset 0x1D810 | 26 octets identifies
 * FUN_0082b810
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082B82C | offset 0x1D82C | 12 octets identifies
 * FUN_0082b82c
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082B838 | offset 0x1D838 | 364 octets identifies
 * FUN_0082b838
 * État de liaison GAP.
 * Stocke l'identifiant de connexion et lance les rappels. La déconnexion distribue aussi la fin du dialogue DFU.
 */

/* Entree 0x0082B9D4 | offset 0x1D9D4 | 538 octets identifies
 * FUN_0082b9d4
 * Interface décrite au niveau du rôle. Voir l'architecture BLE pour
 * la chaîne de confiance, le transport et les effets persistants.
 */

/* Entree 0x0082BC10 | offset 0x1DC10 | 622 octets identifies
 * FUN_0082bc10
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 20 tests, 8 repères de boucle, 27 appels directs, 3 retours.
 */

/* Entree 0x0082BEA8 | offset 0x1DEA8 | 26 octets identifies
 * FUN_0082bea8
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 1 tests, 0 repères de boucle, 2 appels directs, 1 retours.
 */

/* Entree 0x0082BEC4 | offset 0x1DEC4 | 32 octets identifies
 * FUN_0082bec4
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 2 tests, 2 repères de boucle, 1 appels directs, 2 retours.
 */
