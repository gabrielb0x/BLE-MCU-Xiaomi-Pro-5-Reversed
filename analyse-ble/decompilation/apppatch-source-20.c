/* Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015
 * AppPatch | 0x00834CB4 à 0x00835716
 * Relevé de décompilation C en ordre d'adresse.
 * Les références externes et les types reconstruits demandent
 * les images et les observations de l'analyse pour interprétation.
 * Voir README.md, index-routines.tsv et ../pseudo-source-ble.c.
 */

#include <stdbool.h>
#include <stdint.h>

/* Entree 0x00834CB4 | offset 0x26CB4 | 176 octets identifies
 * FUN_00834cb4
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
int FUN_00834cb4(uint32_t argument_1,char *argument_2)
{
  char cVar1;
  char *pcVar2;
  uint32_t uVar3;
  int iVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  uint32_t uVar8;

  pcVar2 = DAT_00834d64;
  uVar3 = func_0x0000bf3a();
  if (uVar3 < 4) {
    return 0;
  }
  uVar6 = (uint32_t)(uint8_t)pcVar2[8];
  cVar1 = *pcVar2;
  uVar7 = *(uint32_t *)(pcVar2 + 4);
  argument_1 = argument_1 & 0xfeffffff;
  uVar3 = 0;
  uVar8 = uVar7 + 0x800000;
  if ((argument_1 < 0x800000) || (uVar8 < argument_1)) {
    return -3;
  }
  iVar4 = func_0x0000a53a(argument_2);
  if (iVar4 != 1) {
    return iVar4;
  }
  if (*argument_2 == '\0') {
    return 1;
  }
  if (cVar1 == -1) {
    if (argument_1 != uVar8) goto LAB_00834d5a;
  }
  else {
    if (cVar1 == '\x7f') {
      if ((uVar7 >> 1) + 0x800000 <= argument_1) {
        uVar3 = uVar6 - 1 & 0xff;
      }
      goto LAB_00834d5a;
    }
    if (argument_1 != uVar8) {
      uVar5 = 1 << (uVar6 - 1 & 0xff);
      for (uVar8 = 1; (int)uVar8 < (int)uVar6; uVar8 = uVar8 + 1) {
        if (((uVar7 / uVar5 << (uVar8 - 1 & 0xff)) + 0x800000 <= argument_1) &&
           (argument_1 < (uVar7 / uVar5 << (uVar8 & 0xff)) + 0x800000)) {
          uVar3 = uVar8 & 0xff;
          break;
        }
      }
      goto LAB_00834d5a;
    }
  }
  uVar3 = uVar6;
LAB_00834d5a:
  func_0x0000a58e(uVar3);
  return 1;
}

/* Entree 0x00834D68 | offset 0x26D68 | 44 octets identifies
 * FUN_00834d68
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
void FUN_00834d68(void)
{
  bool bVar1;

  if ((DAT_00200350 & 7) == 0) {
    enableIRQinterrupts();
  }
  else {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setBasePriority((uint32_t)*DAT_00834d94);
    }
  }
  if (*DAT_00834d98 != 0) {
    func_0x000268fa();
  }
  *DAT_00834d9c = 0xff;
  return;
}

/* Entree 0x00834DA0 | offset 0x26DA0 | 34 octets identifies
 * FUN_00834da0
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint8_t * FUN_00834da0(uint32_t argument_1,char *argument_2)
{
  int iVar1;

  if (((argument_2 != (char *)0x0) && (*argument_2 != '\0')) &&
     (iVar1 = func_0x0005ae38(DAT_00834dc4 + 0x834db2), iVar1 != 0)) {
    return (uint8_t *)0x0;
  }
  return &UNK_00834dc2 + DAT_00834dc8;
}

/* Entree 0x00834DCC | offset 0x26DCC | 34 octets identifies
 * FUN_00834dcc
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint8_t * FUN_00834dcc(uint32_t argument_1,char *argument_2)
{
  int iVar1;

  if (((argument_2 != (char *)0x0) && (*argument_2 != '\0')) &&
     (iVar1 = func_0x0005ae38(DAT_00834df0 + 0x834dde), iVar1 != 0)) {
    return (uint8_t *)0x0;
  }
  return &UNK_00834dee + DAT_00834df4;
}

/* Entree 0x00834DF8 | offset 0x26DF8 | 694 octets identifies
 * FUN_00834df8
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 176 tests, 0 repères de boucle, 4 appels directs, 38 retours.
 */

/* Entree 0x008350BC | offset 0x270BC | 572 octets identifies
 * FUN_008350bc
 * Le rôle exact reste à établir dans son contexte d'appel.
 * Repères dans la sortie du décompilateur : 122 tests, 0 repères de boucle, 3 appels directs, 31 retours.
 */

/* Entree 0x00835308 | offset 0x27308 | 212 octets identifies
 * FUN_00835308
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
/* WARNING: Removing unreachable block (ram,0x0083617c) */

uint32_t FUN_00835308(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3)
{
  char cVar1;
  uint32_t extraout_r1;
  uint32_t extraout_r2;
  uint32_t uVar2;
  int iVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  int unaff_r5;
  uint32_t uVar6;
  uint32_t uVar7;
  uint32_t uVar8;
  uint32_t uVar9;
  uint8_t *puVar10;
  uint32_t unaff_lr;
  bool bVar11;
  uint32_t *puVar12;
  uint32_t in_fpscr;
  uint8_t auStack_18 [4];
  uint32_t uStack_14;
  uint32_t *puVar13;

  iVar3 = (argument_2 >> 0x14) - 0x400;
  puVar10 = &stack0xfffffff8;
  bVar11 = SBORROW4(0x1e,iVar3);
  uVar4 = -iVar3 + 0x1e;
  uVar6 = uVar4;
  if (iVar3 < 0x1f) {
    bVar11 = SBORROW4(0x20,uVar4);
    uVar6 = 0x20 - uVar4;
  }
  uVar7 = DAT_008353dc;
  if ((int)uVar6 < 0 == bVar11) {
    argument_3 = argument_2 << 0xb | 0x80000000 | argument_1 >> 0x15;
    uVar6 = argument_3 >> (uVar4 & 0xff);
    if ((argument_3 >> (uVar4 & 0x1f) | argument_3 << 0x20 - (uVar4 & 0x1f)) == uVar6 &&
        (argument_1 & 0x1fffff) == 0) {
      return uVar6;
    }
    argument_3 = argument_3 | argument_1 >> 0x15;
    argument_1 = argument_3 >> (uVar4 & 0xff);
  }
  else if ((int)argument_2 < 0) {
    if ((int)(argument_2 + 0x40000000) < -0x100000) {
      argument_3 = argument_1 | argument_2 << 1;
      argument_1 = 0;
      if (argument_3 == 0) {
        return 0;
      }
    }
    else {
      argument_3 = argument_2 * 2 + (uint32_t)(argument_1 != 0);
      uVar7 = DAT_008353e0;
      if (0xffe00000 < argument_3) {
        uVar7 = DAT_008353e0 | 0x10000;
      }
    }
  }
  else {
    if (argument_1 == 0 && (argument_2 & 0x7fffffff) == 0) {
      return argument_1;
    }
    if ((int)uVar4 < 0x11) {
      if (-iVar3 == -0x3ff) {
        FUN_00835614();
        argument_1 = unaff_r5 << 3;
        uVar4 = unaff_r5 << 0x13;
        uStack_14 = 0x8353d1;
        puVar10 = auStack_18;
        argument_2 = extraout_r1;
        argument_3 = extraout_r2;
      }
      unaff_lr = *(uint32_t *)(puVar10 + 4);
      register0x00000054 = (BADSPACEBASE *)(puVar10 + 8);
      uVar7 = DAT_008353e0;
    }
    else {
      argument_1 = 0;
    }
  }
  if ((uVar7 & 0x70) == 0) {
    argument_3 = argument_2;
  }
  *(uint32_t *)((int)register0x00000054 + -4) = uVar4;
  *(uint32_t *)((int)register0x00000054 + -8) = argument_3;
  puVar12 = (uint32_t *)((int)register0x00000054 + -0xc);
  *puVar12 = argument_2;
  puVar13 = (uint32_t *)((int)register0x00000054 + -0x10);
  *puVar13 = argument_1;
  uVar6 = uVar7 & 0x30000000;
  if ((uVar6 & ~(in_fpscr << 0x12)) != 0) {
    uVar7 = uVar7 | 0x40000000;
  }
  uVar4 = (uVar7 & 0x7fffffff) >> 0x1a & ~(in_fpscr >> 8);
  if ((uVar6 & in_fpscr << 0x12) != 0) {
    uVar4 = uVar4 & 0xffffffef;
  }
  uVar4 = in_fpscr | uVar4;
  uVar8 = uVar7 | in_fpscr & 0x1c00000;
  uVar6 = uVar7 & 0xf;
  bVar11 = uVar6 == 10 || uVar6 == 8;
  if (uVar6 == 10 || uVar6 == 8) {
    bVar11 = (~uVar8 & 0x20000) == 0;
  }
  else {
    uVar8 = uVar8 | (uVar7 & 0x70) << 3;
  }
  if (bVar11) {
    uVar8 = uVar8 | 0xc00000;
  }
  if ((uVar8 & 0x20000000) == 0) {
    if ((uVar8 & 0x10000000) == 0) {
      if ((uVar8 & 0x40000000) == 0) {
        if ((uVar8 & 0x8000000) == 0) {
          uVar7 = *puVar13;
          uVar6 = *puVar12;
          uVar2 = *(uint32_t *)((int)register0x00000054 + -8);
          uVar5 = *(uint32_t *)((int)register0x00000054 + -4);
          if ((in_fpscr & 0x100) == 0) {
            uVar4 = uVar6;
            if ((uVar8 & 0x40) == 0) {
              if ((uVar8 & 0xc000) == 0) {
                uVar7 = DAT_00835d8c;
                uVar4 = DAT_00835d90;
                if ((uVar8 & 0x10) == 0) {
                  uVar7 = DAT_00835d94;
                  uVar4 = uVar6;
                }
              }
              else {
                bVar11 = (uVar8 & 0x8000) != 0;
                if (bVar11) {
                  uVar7 = uVar2;
                  uVar4 = uVar5;
                }
                if (bVar11) {
                  uVar8 = uVar8 ^ (uVar8 & 0x100) >> 1;
                }
                if ((uVar8 & 0x80) == 0) {
                  uVar7 = uVar7 | 0x400000;
                }
                else {
                  uVar4 = uVar4 | 0x80000;
                }
                if (((uVar8 ^ uVar8 >> 3) & 0x10) != 0) {
                  uVar8 = uVar8 & 0xfffffff0 | 8;
                }
              }
            }
            else {
              if ((uVar8 & 0x80) == 0) {
                uVar6 = uVar7;
              }
              if ((uVar8 & 0x10) == 0) {
                uVar7 = DAT_00835d94 | uVar6 & 0x80000000;
              }
              else {
                uVar7 = DAT_00835d8c;
                uVar4 = DAT_00835d90 | uVar6 & 0x80000000;
              }
            }
            uVar6 = uVar8 & 0xf;
            if (uVar6 != 9) {
              if (uVar6 == 10) {
                if ((uVar8 & 0x40) != 0) {
                  uVar7 = 0x80000000;
                }
                return uVar7;
              }
              if (uVar6 != 8) {
                return uVar7;
              }
              if ((uVar8 & 0x40) == 0) {
                if ((uVar8 & 0x10) != 0) {
                  return uVar7 << 0x1d;
                }
                return uVar4 & 0xff000000 | uVar7 >> 0x1d | (uVar4 & 0xffffff) << 3;
              }
              if ((uVar8 & 0x10000) == 0) {
                if ((uVar8 & 0x20) == 0) {
                  if ((uVar8 & 0x10) == 0) {
                    uVar6 = 0x7fffffff;
                    uVar4 = uVar7;
                  }
                  else {
                    uVar6 = 0xffffffff;
                  }
                  if ((uVar4 & 0x80000000) != 0) {
                    uVar6 = ~uVar6;
                  }
                  return uVar6;
                }
                if ((uVar8 & 0x10) != 0) {
                  uVar7 = uVar4;
                }
                uVar6 = 0xffffffff;
                if ((uVar7 & 0x80000000) != 0) {
                  uVar6 = 0;
                }
                return uVar6;
              }
              return 0;
            }
            uVar6 = 8;
            goto LAB_00836152;
          }
        }
        else {
          uVar7 = *puVar13;
          uVar6 = *puVar12;
          uVar2 = *(uint32_t *)((int)register0x00000054 + -8);
          uVar5 = *(uint32_t *)((int)register0x00000054 + -4);
          if ((in_fpscr & 0x200) == 0) {
            if ((uVar8 & 0x40) != 0) {
              return 0x80000001;
            }
            if ((uVar8 & 0x10) == 0) {
              uVar2 = uVar2 ^ uVar7;
            }
            else {
              uVar2 = uVar6 ^ *(uint32_t *)((int)register0x00000054 + -4);
            }
            if ((uVar8 & 0xf) == 10) {
              uVar2 = 0xffffffff;
            }
            uVar4 = 0;
            uVar9 = uVar8;
            goto LAB_00835cd2;
          }
        }
      }
      else {
        uVar7 = *puVar13;
        uVar6 = *puVar12;
        uVar2 = *(uint32_t *)((int)register0x00000054 + -8);
        uVar5 = *(uint32_t *)((int)register0x00000054 + -4);
        if ((in_fpscr & 0x1000) == 0) {
          return uVar7;
        }
      }
    }
    else {
      uVar7 = *puVar13;
      uVar6 = *puVar12;
      uVar2 = *(uint32_t *)((int)register0x00000054 + -8);
      uVar5 = *(uint32_t *)((int)register0x00000054 + -4);
      if ((in_fpscr & 0x400) == 0) {
        uVar9 = uVar8 & 0xefffffff;
        uVar2 = uVar6;
        if ((uVar8 & 0x80) == 0) {
          uVar2 = uVar7;
        }
        uVar2 = uVar2 & 0x80000000;
        if (uVar2 == 0) {
          cVar1 = (char)(in_fpscr >> 0x10);
        }
        else {
          cVar1 = (char)((uVar4 << 9) >> 0x18);
        }
        if (cVar1 < '\0') {
          if ((uVar8 & 0x10) == 0) {
            uVar7 = DAT_00835d88 | uVar2;
          }
          else {
            uVar6 = DAT_00835d84 | uVar2;
            uVar7 = DAT_00835d80;
          }
          uVar5 = uVar4;
          uVar8 = uVar9;
          if ((in_fpscr & 0x1000) == 0) {
            return uVar7;
          }
        }
        else {
LAB_00835cd2:
          uVar2 = uVar2 & 0x80000000;
          if ((uVar9 & 0x10) == 0) {
            uVar7 = DAT_00835d7c | uVar2;
          }
          else {
            uVar6 = DAT_00835d78 | uVar2;
            uVar7 = DAT_00835d74;
          }
          uVar5 = uVar4;
          uVar8 = uVar9;
          if ((uVar4 & 0x1000) == 0) {
            return uVar7;
          }
        }
      }
    }
  }
  else {
    uVar7 = *puVar13;
    uVar6 = *puVar12;
    uVar2 = *(uint32_t *)((int)register0x00000054 + -8);
    uVar5 = *(uint32_t *)((int)register0x00000054 + -4);
    if ((in_fpscr & 0x800) == 0) {
      return uVar7;
    }
  }
  *(uint32_t *)((int)register0x00000054 + -4) = unaff_lr;
  *(uint32_t *)((int)register0x00000054 + -8) = uVar8;
  *(uint32_t *)((int)register0x00000054 + -0xc) = unaff_lr;
  *(uint32_t *)((int)register0x00000054 + -0x10) = uVar8;
  uVar6 = FUN_0082a1e0(uVar7,uVar6,uVar2,uVar5);
  uVar8 = *(uint32_t *)((int)register0x00000054 + -8);
  if ((uVar8 & 0xf) != 9) {
    return uVar6;
  }
LAB_00836152:
  if ((uVar8 & 0x100000) == 0) {
    return (uint32_t)((uVar8 & uVar6 << 0x10) != 0);
  }
  if ((uVar8 & 0x70000) != 0) {
    if ((uVar6 & 8) == 0) {
      return 2 - uVar6;
    }
    return uVar6;
  }
  return uVar6 << 0x1d;
}

/* Entree 0x008353E4 | offset 0x273E4 | 46 octets identifies
 * FUN_008353e4
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint64_t FUN_008353e4(uint32_t argument_1)
{
  uint32_t uVar1;
  uint32_t uVar2;

  uVar2 = argument_1 & 0x80000000;
  if ((int)uVar2 < 0) {
    argument_1 = -argument_1;
  }
  uVar1 = argument_1 << LZCOUNT(argument_1);
  if (uVar1 != 0) {
    return CONCAT44(uVar2 + (0x41d - LZCOUNT(argument_1)) * 0x100000 + (uVar1 >> 0xb),uVar1 << 0x15);
  }
  return 0;
}

/* Entree 0x0083542C | offset 0x2742C | 38 octets identifies
 * FUN_0083542c
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint64_t FUN_0083542c(int argument_1)
{
  uint32_t uVar1;

  uVar1 = argument_1 << LZCOUNT(argument_1);
  if (uVar1 != 0) {
    return CONCAT44((0x41d - LZCOUNT(argument_1)) * 0x100000 + (uVar1 >> 0xb),uVar1 << 0x15);
  }
  return 0;
}

/* Entree 0x00835454 | offset 0x27454 | 416 octets identifies
 * FUN_00835454
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
/* WARNING: Removing unreachable block (ram,0x0083617c) */

uint32_t FUN_00835454(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  bool bVar1;
  int64_t lVar2;
  int64_t lVar3;
  char cVar4;
  int64_t lVar5;
  int64_t lVar6;
  uint32_t uVar7;
  int iVar8;
  uint32_t extraout_r2;
  uint32_t uVar9;
  uint32_t extraout_r3;
  uint32_t uVar10;
  uint32_t unaff_r5;
  uint32_t uVar11;
  uint32_t uVar12;
  uint32_t uVar13;
  uint32_t unaff_r6;
  uint32_t uVar14;
  uint32_t uVar15;
  uint32_t uVar16;
  uint32_t unaff_lr;
  uint32_t uVar17;
  uint32_t uVar18;
  bool bVar19;
  uint32_t in_fpscr;
  uint64_t uVar20;

  uVar17 = DAT_0083560c & argument_2 >> 4;
  bVar19 = uVar17 == 0;
  if (!bVar19) {
    unaff_r5 = DAT_0083560c & argument_4 >> 4;
    bVar19 = unaff_r5 == 0;
  }
  if (!bVar19) {
    bVar19 = uVar17 == DAT_0083560c;
  }
  if (!bVar19) {
    bVar19 = unaff_r5 == DAT_0083560c;
  }
  if (bVar19) {
    uVar9 = DAT_0083560c & argument_4 >> 4;
    if (uVar17 == DAT_0083560c || uVar9 == DAT_0083560c) {
      FUN_00835614();
      return 0;
    }
    bVar1 = (argument_2 & 0x7fffffff) == 0;
    bVar19 = argument_1 == 0 && bVar1;
    uVar17 = 0;
    if (argument_1 != 0 || !bVar1) {
      uVar17 = argument_3 | argument_4 << 1;
      bVar19 = uVar17 == 0;
    }
    if (bVar19) {
      return 0;
    }
    uVar20 = FUN_00835716();
    uVar7 = (uint32_t)((uint64_t)uVar20 >> 0x20);
    argument_1 = (uint32_t)uVar20;
    uVar17 = (uVar17 + uVar9) * 0x10000 | (unaff_r6 ^ unaff_r6 << 1) >> 0x1f;
    argument_3 = extraout_r2;
    uVar9 = extraout_r3;
  }
  else {
    uVar17 = (uVar17 | (argument_2 ^ argument_4) >> 0x1f) + unaff_r5;
    uVar7 = argument_2 & ~(DAT_0083560c << 5) | 0x100000;
    uVar9 = argument_4 & ~(DAT_0083560c << 5) | 0x100000;
  }
  lVar2 = (uint64_t)uVar7 * (uint64_t)argument_3;
  uVar15 = (uint32_t)((uint64_t)lVar2 >> 0x20);
  lVar3 = (uint64_t)argument_1 * (uint64_t)uVar9;
  uVar11 = (uint32_t)((uint64_t)lVar3 >> 0x20);
  uVar18 = uVar17 + 0xfc040000;
  lVar5 = lVar2 + lVar3;
  uVar12 = (uint32_t)((uint64_t)lVar5 >> 0x20);
  uVar10 = (uint32_t)((uint64_t)uVar7 * (uint64_t)uVar9);
  uVar16 = (uint32_t)((uint64_t)argument_1 * (uint64_t)argument_3 >> 0x20);
  lVar6 = lVar5 + CONCAT44(uVar10,uVar16);
  uVar14 = (uint32_t)lVar6;
  uVar13 = (uint32_t)((uint64_t)lVar6 >> 0x20);
  uVar9 = (int)((uint64_t)uVar7 * (uint64_t)uVar9 >> 0x20) +
          (uint32_t)(CARRY4(uVar11,uVar15) ||
                CARRY4(uVar11 + uVar15,(uint32_t)CARRY4((uint32_t)lVar3,(uint32_t)lVar2))) +
          (uint32_t)(CARRY4(uVar12,uVar10) || CARRY4(uVar12 + uVar10,(uint32_t)CARRY4((uint32_t)lVar5,uVar16)));
  if ((int)((uint64_t)argument_1 * (uint64_t)argument_3) != 0) {
    uVar14 = uVar14 | 1;
  }
  if ((uVar9 & 0x200) == 0) {
    uVar11 = uVar14 << 0xc;
    uVar7 = uVar9 * 0x1000 | uVar13 >> 0x14;
    uVar10 = uVar13 << 0xc | uVar14 >> 0x14;
    iVar8 = -4;
  }
  else {
    uVar11 = uVar14 << 0xb;
    uVar7 = uVar9 * 0x800 | uVar13 >> 0x15;
    uVar10 = uVar13 << 0xb | uVar14 >> 0x15;
    iVar8 = -3;
  }
  uVar12 = iVar8 + ((int)uVar18 >> 0x10);
  uVar7 = uVar7 + uVar12 * 0x100000;
  uVar13 = uVar7 ^ uVar17 * -0x80000000;
  uVar14 = uVar10;
  if (uVar11 == 0) {
    if (uVar12 < 0x7fe) {
      return uVar10;
    }
LAB_00835560:
    if (uVar14 == uVar7) {
      uVar7 = 0xc0000000;
    }
    else {
      uVar7 = 0x40000000;
    }
    if (uVar11 == 0) {
      uVar7 = 0;
    }
    if ((int)uVar18 < 0x4000001) {
      uVar13 = uVar13 + 0x60000000;
    }
    if (0x3ffffff < (int)uVar18) {
      uVar13 = uVar13 + 0xa0000000;
    }
    uVar17 = uVar7 | 0x13;
    if (0x3ffffff < (int)uVar18) {
      uVar17 = uVar7 | 0x10000013;
    }
    if (0x4000000 < (int)uVar18) goto LAB_00835bac;
    if ((in_fpscr & 0x1000000) != 0) {
      return 0;
    }
    if ((in_fpscr & 0x800) == 0) {
      if ((int)uVar13 < 0) {
        uVar17 = uVar17 | 0x10000;
      }
      uVar9 = uVar13 & ~((uVar13 >> 0x14) << 0x14);
      uVar7 = 0x601 - (uVar13 >> 0x14 & 0xfffff7ff);
      if ((int)uVar7 < 0) {
        uVar7 = 0xffffff01;
      }
      uVar10 = uVar9 | 0x100000;
      if (uVar7 < 0x36) {
        if (uVar7 == 0x35) {
          uVar7 = 0;
          uVar13 = 0;
          uVar12 = 0x80000000;
          if (uVar14 != 0 || (uVar9 & 0xfffff) != 0) {
            uVar12 = 0x80000001;
          }
        }
        else if (uVar7 < 0x15) {
          uVar12 = uVar14 << (0x20 - uVar7 & 0xff);
          uVar13 = uVar10 >> (uVar7 & 0xff);
          uVar7 = uVar10 << (0x20 - uVar7 & 0xff) | uVar14 >> (uVar7 & 0xff);
        }
        else {
          uVar9 = uVar7 - 0x20;
          if (uVar7 < 0x20 || uVar9 == 0) {
            uVar7 = uVar10 << (-uVar9 & 0xff) | uVar14 >> (uVar7 & 0xff);
            uVar12 = uVar14 << (-uVar9 & 0xff);
            uVar13 = 0;
          }
          else {
            uVar7 = uVar10 >> (uVar9 & 0xff);
            uVar12 = uVar10 << (0x20 - uVar9 & 0xff);
            if (uVar14 != 0) {
              uVar12 = uVar12 | 1;
            }
            uVar13 = 0;
          }
        }
      }
      else {
        uVar12 = 1;
        uVar13 = 0;
        uVar7 = 0;
      }
      uVar10 = uVar17 & 0xfffeffff;
      if ((uVar17 & 0x10000) != 0) {
        uVar13 = uVar13 | 0x80000000;
      }
      if (uVar12 == 0) {
        if ((uVar17 & 0x40000000) == 0) {
          return uVar7;
        }
        uVar10 = uVar17 & 0x7ffeffff;
      }
      else if ((in_fpscr & 0xc00000) == 0) {
        uVar9 = uVar12 & 0x80000000;
        uVar12 = uVar12 << 1;
        if (uVar9 != 0) {
          if (uVar12 == 0) {
            uVar12 = (int)uVar17 >> 0x1e;
            if (-1 < (int)uVar12) {
              if (uVar12 == 0) {
                uVar13 = uVar13 + (0xfffffffe < uVar7);
                uVar7 = uVar7 + 1 & 0xfffffffe;
              }
              goto LAB_00835b24;
            }
          }
LAB_00835b1e:
          bVar19 = 0xfffffffe < uVar7;
          uVar7 = uVar7 + 1;
          uVar13 = uVar13 + bVar19;
        }
      }
      else {
        if ((int)uVar13 < 0) {
          uVar17 = in_fpscr & 0x400000;
        }
        else {
          uVar17 = in_fpscr & 0x800000;
        }
        if (uVar17 == 0) goto LAB_00835b1e;
      }
LAB_00835b24:
      uVar9 = in_fpscr | 8;
      uVar14 = uVar7;
      uVar17 = uVar10 | 0x40000000;
      in_fpscr = uVar9;
      goto LAB_00835bac;
    }
    uVar7 = uVar17 | 0x20000080;
    uVar9 = in_fpscr;
  }
  else {
    if ((in_fpscr & 0xc00000) == 0) {
      bVar1 = (uVar11 & 0x80000000) != 0;
      uVar17 = uVar11;
      if ((uVar11 & 0x7fffffff) != 0) {
        uVar17 = 0;
      }
      bVar19 = CARRY4(uVar10,(uint32_t)bVar1);
      uVar14 = uVar10 + bVar1 & ~(uVar17 >> 0x1f);
    }
    else {
      uVar17 = uVar17 * -0x80000000;
      bVar19 = (int)uVar17 < 0;
      if (!bVar19) {
        uVar17 = in_fpscr & 0x800000;
      }
      if (bVar19) {
        uVar17 = in_fpscr & 0x400000;
      }
      bVar19 = !bVar19 && (bVar19 && (uVar18 & 2) != 0);
      if (uVar17 == 0) {
        bVar19 = 0xfffffffe < uVar10;
        uVar14 = uVar10 + 1;
      }
    }
    uVar13 = uVar13 + bVar19;
    uVar17 = DAT_00835610;
    if ((0x7fc < uVar12) && (uVar7 = uVar10, uVar12 != 0x7fd || (uVar13 & 0x100000) != 0))
    goto LAB_00835560;
LAB_00835bac:
    if ((uVar17 & 0x70) == 0) {
      uVar12 = uVar13;
    }
    uVar7 = uVar17 & 0x30000000;
    if ((uVar7 & ~(in_fpscr << 0x12)) != 0) {
      uVar17 = uVar17 | 0x40000000;
    }
    uVar10 = (uVar17 & 0x7fffffff) >> 0x1a & ~(in_fpscr >> 8);
    if ((uVar7 & in_fpscr << 0x12) != 0) {
      uVar10 = uVar10 & 0xffffffef;
    }
    uVar10 = in_fpscr | uVar10;
    uVar7 = uVar17 | in_fpscr & 0x1c00000;
    uVar11 = uVar17 & 0xf;
    bVar19 = uVar11 == 10 || uVar11 == 8;
    if (uVar11 == 10 || uVar11 == 8) {
      bVar19 = (~uVar7 & 0x20000) == 0;
    }
    else {
      uVar7 = uVar7 | (uVar17 & 0x70) << 3;
    }
    if (bVar19) {
      uVar7 = uVar7 | 0xc00000;
    }
    if ((uVar7 & 0x20000000) == 0) {
      if ((uVar7 & 0x10000000) == 0) {
        if ((uVar7 & 0x40000000) == 0) {
          if ((uVar7 & 0x8000000) == 0) {
            if ((in_fpscr & 0x100) == 0) {
              uVar17 = uVar13;
              if ((uVar7 & 0x40) == 0) {
                if ((uVar7 & 0xc000) == 0) {
                  uVar14 = DAT_00835d8c;
                  uVar17 = DAT_00835d90;
                  if ((uVar7 & 0x10) == 0) {
                    uVar14 = DAT_00835d94;
                    uVar17 = uVar13;
                  }
                }
                else {
                  bVar19 = (uVar7 & 0x8000) != 0;
                  if (bVar19) {
                    uVar14 = uVar12;
                    uVar17 = uVar9;
                  }
                  if (bVar19) {
                    uVar7 = uVar7 ^ (uVar7 & 0x100) >> 1;
                  }
                  if ((uVar7 & 0x80) == 0) {
                    uVar14 = uVar14 | 0x400000;
                  }
                  else {
                    uVar17 = uVar17 | 0x80000;
                  }
                  if (((uVar7 ^ uVar7 >> 3) & 0x10) != 0) {
                    uVar7 = uVar7 & 0xfffffff0 | 8;
                  }
                }
              }
              else {
                if ((uVar7 & 0x80) == 0) {
                  uVar13 = uVar14;
                }
                if ((uVar7 & 0x10) == 0) {
                  uVar14 = DAT_00835d94 | uVar13 & 0x80000000;
                }
                else {
                  uVar14 = DAT_00835d8c;
                  uVar17 = DAT_00835d90 | uVar13 & 0x80000000;
                }
              }
              uVar9 = uVar7 & 0xf;
              if (uVar9 != 9) {
                if (uVar9 == 10) {
                  if ((uVar7 & 0x40) != 0) {
                    uVar14 = 0x80000000;
                  }
                  return uVar14;
                }
                if (uVar9 != 8) {
                  return uVar14;
                }
                if ((uVar7 & 0x40) == 0) {
                  if ((uVar7 & 0x10) != 0) {
                    return uVar14 << 0x1d;
                  }
                  return uVar17 & 0xff000000 | uVar14 >> 0x1d | (uVar17 & 0xffffff) << 3;
                }
                if ((uVar7 & 0x10000) == 0) {
                  if ((uVar7 & 0x20) == 0) {
                    if ((uVar7 & 0x10) == 0) {
                      uVar9 = 0x7fffffff;
                      uVar17 = uVar14;
                    }
                    else {
                      uVar9 = 0xffffffff;
                    }
                    if ((uVar17 & 0x80000000) != 0) {
                      uVar9 = ~uVar9;
                    }
                    return uVar9;
                  }
                  if ((uVar7 & 0x10) != 0) {
                    uVar14 = uVar17;
                  }
                  uVar17 = 0xffffffff;
                  if ((uVar14 & 0x80000000) != 0) {
                    uVar17 = 0;
                  }
                  return uVar17;
                }
                return 0;
              }
              uVar17 = 8;
              goto LAB_00836152;
            }
          }
          else if ((in_fpscr & 0x200) == 0) {
            if ((uVar7 & 0x40) != 0) {
              return 0x80000001;
            }
            if ((uVar7 & 0x10) == 0) {
              uVar12 = uVar12 ^ uVar14;
            }
            else {
              uVar12 = uVar13 ^ uVar9;
            }
            if ((uVar7 & 0xf) == 10) {
              uVar12 = 0xffffffff;
            }
            uVar10 = 0;
            uVar17 = uVar7;
            goto LAB_00835cd2;
          }
        }
        else if ((in_fpscr & 0x1000) == 0) {
          return uVar14;
        }
      }
      else if ((in_fpscr & 0x400) == 0) {
        uVar17 = uVar7 & 0xefffffff;
        uVar12 = uVar13;
        if ((uVar7 & 0x80) == 0) {
          uVar12 = uVar14;
        }
        uVar12 = uVar12 & 0x80000000;
        if (uVar12 == 0) {
          cVar4 = (char)(in_fpscr >> 0x10);
        }
        else {
          cVar4 = (char)((uVar10 << 9) >> 0x18);
        }
        if (cVar4 < '\0') {
          if ((uVar7 & 0x10) == 0) {
            uVar14 = DAT_00835d88 | uVar12;
          }
          else {
            uVar13 = DAT_00835d84 | uVar12;
            uVar14 = DAT_00835d80;
          }
          uVar9 = uVar10;
          uVar7 = uVar17;
          if ((in_fpscr & 0x1000) == 0) {
            return uVar14;
          }
        }
        else {
LAB_00835cd2:
          uVar12 = uVar12 & 0x80000000;
          if ((uVar17 & 0x10) == 0) {
            uVar14 = DAT_00835d7c | uVar12;
          }
          else {
            uVar13 = DAT_00835d78 | uVar12;
            uVar14 = DAT_00835d74;
          }
          uVar9 = uVar10;
          uVar7 = uVar17;
          if ((uVar10 & 0x1000) == 0) {
            return uVar14;
          }
        }
      }
    }
    else if ((in_fpscr & 0x800) == 0) {
      return uVar14;
    }
  }
  uVar17 = FUN_0082a1e0(uVar14,uVar13,uVar12,uVar9,uVar7,unaff_lr,uVar7,unaff_lr);
  if ((uVar7 & 0xf) != 9) {
    return uVar17;
  }
LAB_00836152:
  if ((uVar7 & 0x100000) == 0) {
    return (uint32_t)((uVar7 & uVar17 << 0x10) != 0);
  }
  if ((uVar7 & 0x70000) != 0) {
    if ((uVar17 & 8) == 0) {
      return 2 - uVar17;
    }
    return uVar17;
  }
  return uVar17 << 0x1d;
}

/* Entree 0x00835614 | offset 0x27614 | 758 octets identifies
 * FUN_00835614
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
/* WARNING: Removing unreachable block (ram,0x0083617c) */

uint32_t FUN_00835614(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4,int argument_5,uint32_t argument_6
                 ,uint32_t argument_7)
{
  char cVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t unaff_r5;
  uint32_t uVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  int unaff_lr;
  uint32_t *puVar7;
  bool bVar8;
  bool bVar9;
  uint32_t in_fpscr;
  uint64_t uVar10;

  puVar7 = (uint32_t *)(unaff_lr + 2U & 0xfffffffc);
  uVar4 = *puVar7;
  uVar2 = argument_2 * 2 + (uint32_t)(argument_1 != 0);
  bVar9 = 0xffdfffff < uVar2;
  uVar3 = uVar2 + 0x200000;
  if (uVar2 != 0xffe00000) {
    bVar9 = 0xfffff < uVar3;
  }
  if (bVar9) {
    if (-1 < (int)uVar4) {
      uVar6 = argument_4 * 2 + (uint32_t)(argument_3 != 0);
      bVar9 = 0xffdfffff < uVar6;
      unaff_r5 = uVar6 + 0x200000;
      if (unaff_r5 != 0) {
        bVar9 = 0xfffff < unaff_r5;
      }
      if (!bVar9) goto LAB_0083567a;
    }
    if ((argument_2 * 2 < 0xfff00000) && (((int)uVar4 < 0 || (argument_4 * 2 < 0xfff00000)))) {
      if (uVar2 == 0xffe00000) {
        uVar6 = ((int)argument_2 >> 0x1f) * -3 + 2;
        if (unaff_r5 == 0) {
          uVar6 = uVar6 + (1 - ((int)argument_4 >> 0x1f));
        }
      }
      else {
        uVar6 = argument_4 >> 0x1f;
      }
    }
    else {
      uVar6 = 8;
    }
  }
  else {
LAB_0083567a:
    uVar6 = 9;
  }
  uVar5 = uVar4 >> (uVar6 * 3 & 0xff) & 7;
  uVar4 = uVar5 - 4;
  switch(uVar5) {
  case 4:
    argument_1 = argument_3;
    argument_2 = argument_4;
  case 5:
    bVar9 = CARRY4(argument_2,argument_2) || CARRY4(argument_2 * 2,(uint32_t)(argument_1 != 0));
    uVar2 = argument_2 * 2 + (uint32_t)(argument_1 != 0);
    bVar8 = uVar2 != 0;
    if (bVar8) {
      bVar9 = uVar2 < 0x200001;
    }
    if (bVar9 && (bVar8 && uVar2 != 0x200000)) {
      uVar4 = puVar7[1] & 0xfbffffff;
    }
    if (!bVar9 || (!bVar8 || uVar2 == 0x200000)) {
      return argument_1;
    }
    if ((in_fpscr & 0x1000000) != 0) {
      return 0;
    }
    if ((in_fpscr & 0x800) == 0) {
      return argument_1;
    }
    uVar10 = FUN_00835780(argument_1,argument_2);
    argument_1 = (uint32_t)uVar10;
    argument_2 = ((uint32_t)((uint64_t)uVar10 >> 0x20) | argument_7) + (argument_5 + 0x5ff) * 0x100000;
    uVar4 = uVar4 | 0x20000080;
    break;
  case 6:
    if (uVar2 == 0xffe00000 || 0x1fffff < uVar3) {
      argument_1 = argument_3;
    }
    return argument_1;
  case 7:
    uVar5 = puVar7[1];
    if (uVar6 * 3 == 0x1b) {
      if (uVar2 == 0xffe00000 || 0xfffff < uVar3) {
        uVar5 = uVar5 | 0x8000;
      }
      else {
        uVar5 = uVar5 | 0x4000;
      }
    }
    if ((uVar5 & 0x70) == 0) {
      argument_3 = argument_2;
    }
    if ((uVar5 & 0x30000000 & ~(in_fpscr << 0x12)) != 0) {
      uVar5 = uVar5 | 0x40000000;
    }
    uVar4 = uVar5 | in_fpscr & 0x1c00000;
    uVar2 = uVar5 & 0xf;
    bVar9 = uVar2 == 10 || uVar2 == 8;
    if (uVar2 == 10 || uVar2 == 8) {
      bVar9 = (~uVar4 & 0x20000) == 0;
    }
    else {
      uVar4 = uVar4 | (uVar5 & 0x70) << 3;
    }
    if (bVar9) {
      uVar4 = uVar4 | 0xc00000;
    }
    if ((uVar4 & 0x20000000) == 0) {
      if ((uVar4 & 0x10000000) == 0) {
        if ((uVar4 & 0x40000000) == 0) {
          if ((uVar4 & 0x8000000) == 0) {
            if ((in_fpscr & 0x100) == 0) {
              uVar2 = argument_2;
              if ((uVar4 & 0x40) == 0) {
                if ((uVar4 & 0xc000) == 0) {
                  argument_1 = DAT_00835d8c;
                  uVar2 = DAT_00835d90;
                  if ((uVar4 & 0x10) == 0) {
                    argument_1 = DAT_00835d94;
                    uVar2 = argument_2;
                  }
                }
                else {
                  bVar9 = (uVar4 & 0x8000) != 0;
                  if (bVar9) {
                    argument_1 = argument_3;
                    uVar2 = argument_4;
                  }
                  if (bVar9) {
                    uVar4 = uVar4 ^ (uVar4 & 0x100) >> 1;
                  }
                  if ((uVar4 & 0x80) == 0) {
                    argument_1 = argument_1 | 0x400000;
                  }
                  else {
                    uVar2 = uVar2 | 0x80000;
                  }
                  if (((uVar4 ^ uVar4 >> 3) & 0x10) != 0) {
                    uVar4 = uVar4 & 0xfffffff0 | 8;
                  }
                }
              }
              else {
                if ((uVar4 & 0x80) == 0) {
                  argument_2 = argument_1;
                }
                if ((uVar4 & 0x10) == 0) {
                  argument_1 = DAT_00835d94 | argument_2 & 0x80000000;
                }
                else {
                  argument_1 = DAT_00835d8c;
                  uVar2 = DAT_00835d90 | argument_2 & 0x80000000;
                }
              }
              uVar3 = uVar4 & 0xf;
              if (uVar3 != 9) {
                if (uVar3 == 10) {
                  if ((uVar4 & 0x40) != 0) {
                    argument_1 = 0x80000000;
                  }
                  return argument_1;
                }
                if (uVar3 != 8) {
                  return argument_1;
                }
                if ((uVar4 & 0x40) == 0) {
                  if ((uVar4 & 0x10) != 0) {
                    return argument_1 << 0x1d;
                  }
                  return uVar2 & 0xff000000 | argument_1 >> 0x1d | (uVar2 & 0xffffff) << 3;
                }
                if ((uVar4 & 0x10000) == 0) {
                  if ((uVar4 & 0x20) == 0) {
                    if ((uVar4 & 0x10) == 0) {
                      uVar3 = 0x7fffffff;
                      uVar2 = argument_1;
                    }
                    else {
                      uVar3 = 0xffffffff;
                    }
                    if ((uVar2 & 0x80000000) != 0) {
                      uVar3 = ~uVar3;
                    }
                    return uVar3;
                  }
                  if ((uVar4 & 0x10) != 0) {
                    argument_1 = uVar2;
                  }
                  uVar2 = 0xffffffff;
                  if ((argument_1 & 0x80000000) != 0) {
                    uVar2 = 0;
                  }
                  return uVar2;
                }
                return 0;
              }
              uVar2 = 8;
              goto LAB_00836152;
            }
          }
          else if ((in_fpscr & 0x200) == 0) {
            if ((uVar4 & 0x40) != 0) {
              return 0x80000001;
            }
            if ((uVar4 & 0x10) == 0) {
              argument_4 = argument_3 ^ argument_1;
            }
            else {
              argument_4 = argument_2 ^ argument_4;
            }
            if ((uVar4 & 0xf) == 10) {
              argument_4 = 0xffffffff;
            }
            in_fpscr = 0;
            uVar2 = uVar4;
            goto LAB_00835cd2;
          }
        }
        else if ((in_fpscr & 0x1000) == 0) {
          return argument_1;
        }
      }
      else if ((in_fpscr & 0x400) == 0) {
        uVar2 = uVar4 & 0xefffffff;
        argument_4 = argument_2;
        if ((uVar4 & 0x80) == 0) {
          argument_4 = argument_1;
        }
        argument_4 = argument_4 & 0x80000000;
        if (argument_4 == 0) {
          cVar1 = (char)(in_fpscr >> 0x10);
        }
        else {
          cVar1 = (char)((in_fpscr << 9) >> 0x18);
        }
        if (cVar1 < '\0') {
          if ((uVar4 & 0x10) == 0) {
            argument_1 = DAT_00835d88 | argument_4;
          }
          else {
            argument_2 = DAT_00835d84 | argument_4;
            argument_1 = DAT_00835d80;
          }
          uVar4 = uVar2;
          if ((in_fpscr & 0x1000) == 0) {
            return argument_1;
          }
        }
        else {
LAB_00835cd2:
          if ((uVar2 & 0x10) == 0) {
            argument_1 = DAT_00835d7c | argument_4 & 0x80000000;
          }
          else {
            argument_2 = DAT_00835d78 | argument_4 & 0x80000000;
            argument_1 = DAT_00835d74;
          }
          uVar4 = uVar2;
          if ((in_fpscr & 0x1000) == 0) {
            return argument_1;
          }
        }
      }
    }
    else if ((in_fpscr & 0x800) == 0) {
      return argument_1;
    }
    break;
  default:
                    /* WARNING: Could not recover jumptable at 0x008356a8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar2 = (*(code *)(puVar7 + uVar5 + 2))();
    return uVar2;
  }
  uVar2 = FUN_0082a1e0(argument_1,argument_2);
  if ((uVar4 & 0xf) != 9) {
    return uVar2;
  }
LAB_00836152:
  if ((uVar4 & 0x100000) == 0) {
    return (uint32_t)((uVar4 & uVar2 << 0x10) != 0);
  }
  if ((uVar4 & 0x70000) != 0) {
    if ((uVar2 & 8) == 0) {
      return 2 - uVar2;
    }
    return uVar2;
  }
  return uVar2 << 0x1d;
}

/* Entree 0x00835716 | offset 0x27716 | 106 octets identifies
 * FUN_00835716
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
void FUN_00835716(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  uint32_t uVar6;

  uVar5 = 3;
  do {
    uVar3 = argument_2;
    uVar2 = argument_1;
    uVar1 = uVar5 >> 1;
    uVar5 = (uint32_t)((argument_4 & 0x80000000) != 0) << 0x1f | uVar1;
    argument_2 = argument_4 & 0xfffff;
    if ((argument_4 & 0x7fffffff) >> 0x14 == 0) {
      uVar4 = argument_3;
      if (argument_2 == 0 && argument_3 >> 0x14 == 0) {
        uVar4 = 0;
        argument_2 = argument_3;
      }
      if (argument_2 == 0) {
        argument_2 = uVar4 >> 0xc;
        uVar4 = uVar4 << 0x14;
      }
      uVar6 = LZCOUNT(argument_2) - 0xb;
      argument_3 = uVar4 << (uVar6 & 0xff);
      argument_2 = argument_2 << (uVar6 & 0xff) | uVar4 >> (0x20 - uVar6 & 0xff);
    }
    else {
      argument_2 = argument_2 | 0x100000;
    }
    argument_1 = argument_3;
    argument_3 = uVar2;
    argument_4 = uVar3;
  } while ((uVar1 & 1) != 0);
  return;
}
