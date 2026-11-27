/* Xiaomi Electric Scooter 5 Pro, BLE 2.7.0_0015
 * AppPatch | 0x00835780 à 0x00836054
 * Relevé de décompilation C en ordre d'adresse.
 * Les références externes et les types reconstruits demandent
 * les images et les observations de l'analyse pour interprétation.
 * Voir README.md, index-routines.tsv et ../pseudo-source-ble.c.
 */

#include <stdbool.h>
#include <stdint.h>

/* Entree 0x00835780 | offset 0x27780 | 6 octets identifies
 * FUN_00835780
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
void FUN_00835780(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4)
{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;

  uVar3 = 1;
  while (uVar4 = argument_1, (uVar3 & 1) != 0) {
    uVar3 = (uint32_t)((argument_2 & 0x80000000) != 0) << 0x1f | uVar3 >> 1;
    uVar2 = argument_2 & 0xfffff;
    argument_1 = argument_3;
    if ((argument_2 & 0x7fffffff) >> 0x14 == 0) {
      uVar1 = uVar4;
      if (uVar2 == 0 && uVar4 >> 0x14 == 0) {
        uVar1 = 0;
        uVar2 = uVar4;
      }
      if (uVar2 == 0) {
        uVar2 = uVar1 >> 0xc;
        uVar1 = uVar1 << 0x14;
      }
      uVar4 = LZCOUNT(uVar2) - 0xb;
      argument_2 = argument_4;
      argument_3 = uVar1 << (uVar4 & 0xff);
      argument_4 = uVar2 << (uVar4 & 0xff) | uVar1 >> (0x20 - uVar4 & 0xff);
    }
    else {
      argument_2 = argument_4;
      argument_3 = uVar4;
      argument_4 = uVar2 | 0x100000;
    }
  }
  return;
}

/* Entree 0x00835D98 | offset 0x27D98 | 134 octets identifies
 * FUN_00835d98
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint64_t FUN_00835d98(uint32_t argument_1,int argument_2)
{
  uint32_t uVar1;
  uint32_t uVar2;
  int iVar3;
  uint32_t uVar4;
  uint32_t extraout_r3;

  uVar1 = (uint32_t)((argument_1 & 0x80000000) != 0) * -0x80000000;
  uVar2 = (argument_1 & 0x7fffffff) >> 3;
  uVar4 = argument_1 << 1 ^ argument_1;
  if (uVar4 != 0) {
    argument_1 = argument_1 << 0x1d;
    argument_2 = (uVar1 | uVar2) + 0x38000000;
  }
  if (uVar4 != 0 && (uVar4 & 0x7f000000) != 0) {
    return CONCAT44(argument_2,argument_1);
  }
  if ((uVar2 & 0x8000000) != 0) {
    FUN_00835e12(uVar1 | argument_1 >> 0x1d | uVar2 << 3,argument_2);
    return (uint64_t)((uint32_t)((extraout_r3 & 0xffff) >> 0xf != 0) << 0x1f | 0x7ff00000) << 0x20;
  }
  if ((uVar4 & 0x7fffffff) != 0) {
    uVar4 = uVar4 ^ uVar4 << 2;
    uVar2 = (uVar4 ^ uVar4 << 1) & 7 | uVar2 << 3;
    iVar3 = LZCOUNT(uVar2);
    uVar2 = uVar2 << iVar3;
    return CONCAT44(uVar1 + 0x36b00000 + (0x1d - iVar3) * 0x100000 + (uVar2 >> 0xb),uVar2 << 0x15);
  }
  return CONCAT44(uVar4,uVar4) & 0xffffffff7fffffff;
}

/* Entree 0x00835E12 | offset 0x27E12 | 594 octets identifies
 * FUN_00835e12
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
/* WARNING: Removing unreachable block (ram,0x0083617c) */

uint32_t FUN_00835e12(uint32_t argument_1,uint32_t argument_2,uint32_t argument_3,uint32_t argument_4,uint32_t argument_5,
                 uint32_t argument_6)
{
  char cVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  int unaff_lr;
  uint32_t *puVar8;
  bool bVar9;
  uint32_t in_fpscr;

  puVar8 = (uint32_t *)(unaff_lr + 2U & 0xfffffffc);
  uVar5 = *puVar8;
  bVar9 = 0xfeffffff < argument_1 * 2;
  uVar3 = argument_1 * 2 + 0x1000000;
  if (uVar3 != 0) {
    bVar9 = 0x7fffff < uVar3;
  }
  if (bVar9) {
    if (-1 < (int)uVar5) {
      bVar9 = 0xfeffffff < argument_2 * 2;
      argument_4 = argument_2 * 2 + 0x1000000;
      if (argument_4 != 0) {
        bVar9 = 0x7fffff < argument_4;
      }
      if (!bVar9) goto LAB_00835e74;
    }
    if ((argument_1 << 1 < 0xff800000) && (((int)uVar5 < 0 || (argument_2 << 1 < 0xff800000)))) {
      if (uVar3 == 0) {
        uVar7 = ((int)argument_1 >> 0x1f) * -3 + 2;
        if (argument_4 == 0) {
          uVar7 = uVar7 + (1 - ((int)argument_2 >> 0x1f));
        }
      }
      else {
        uVar7 = argument_2 >> 0x1f;
      }
    }
    else {
      uVar7 = 8;
    }
  }
  else {
LAB_00835e74:
    uVar7 = 9;
  }
  uVar7 = uVar7 * 3;
  uVar5 = uVar5 >> (uVar7 & 0xff) & 7;
  switch(uVar5) {
  case 4:
    argument_1 = argument_2;
  case 5:
    bVar9 = (argument_1 & 0x80000000) != 0;
    uVar3 = argument_1 * 2;
    if (uVar3 != 0) {
      bVar9 = uVar3 < 0x1000001;
    }
    if (!bVar9 || (uVar3 == 0 || argument_1 * -2 == -0x1000000)) {
      return argument_1;
    }
    uVar3 = puVar8[1] & 0xfbffffff;
    if ((in_fpscr & 0x1000000) != 0) {
      return argument_1 & 0x80000000;
    }
    if ((in_fpscr & 0x800) == 0) {
      return argument_1;
    }
    uVar7 = LZCOUNT(argument_1 & 0x7fffffff) - 8;
    argument_2 = (argument_1 & 0x80000000 | 0x60000000) + uVar7 * -0x800000;
    argument_1 = ((argument_1 & 0x7fffffff) << (uVar7 & 0xff)) + argument_2;
    uVar6 = uVar3 | 0x20000000;
    break;
  case 6:
    if (uVar3 == 0 || 0xffffff < uVar3) {
      argument_1 = argument_2;
    }
    return argument_1;
  case 7:
    uVar5 = puVar8[1];
    if (uVar7 == 0x1b) {
      if (uVar3 == 0 || 0x7fffff < uVar3) {
        uVar5 = uVar5 | 0x8000;
      }
      else {
        uVar5 = uVar5 | 0x4000;
      }
    }
    if ((uVar5 & 0x70) == 0) {
      uVar3 = argument_2;
    }
    uVar2 = uVar5 & 0x30000000;
    if ((uVar2 & ~(in_fpscr << 0x12)) != 0) {
      uVar5 = uVar5 | 0x40000000;
    }
    uVar4 = (uVar5 & 0x7fffffff) >> 0x1a & ~(in_fpscr >> 8);
    if ((uVar2 & in_fpscr << 0x12) != 0) {
      uVar4 = uVar4 & 0xffffffef;
    }
    uVar4 = in_fpscr | uVar4;
    uVar6 = uVar5 | in_fpscr & 0x1c00000;
    uVar2 = uVar5 & 0xf;
    bVar9 = uVar2 == 10 || uVar2 == 8;
    if (uVar2 == 10 || uVar2 == 8) {
      bVar9 = (~uVar6 & 0x20000) == 0;
    }
    else {
      uVar6 = uVar6 | (uVar5 & 0x70) << 3;
    }
    if (bVar9) {
      uVar6 = uVar6 | 0xc00000;
    }
    if ((uVar6 & 0x20000000) == 0) {
      if ((uVar6 & 0x10000000) == 0) {
        if ((uVar6 & 0x40000000) == 0) {
          if ((uVar6 & 0x8000000) == 0) {
            if ((in_fpscr & 0x100) == 0) {
              uVar5 = argument_2;
              if ((uVar6 & 0x40) == 0) {
                if ((uVar6 & 0xc000) == 0) {
                  argument_1 = DAT_00835d8c;
                  uVar5 = DAT_00835d90;
                  if ((uVar6 & 0x10) == 0) {
                    argument_1 = DAT_00835d94;
                    uVar5 = argument_2;
                  }
                }
                else {
                  bVar9 = (uVar6 & 0x8000) != 0;
                  if (bVar9) {
                    argument_1 = uVar3;
                    uVar5 = uVar7;
                  }
                  if (bVar9) {
                    uVar6 = uVar6 ^ (uVar6 & 0x100) >> 1;
                  }
                  if ((uVar6 & 0x80) == 0) {
                    argument_1 = argument_1 | 0x400000;
                  }
                  else {
                    uVar5 = uVar5 | 0x80000;
                  }
                  if (((uVar6 ^ uVar6 >> 3) & 0x10) != 0) {
                    uVar6 = uVar6 & 0xfffffff0 | 8;
                  }
                }
              }
              else {
                if ((uVar6 & 0x80) == 0) {
                  argument_2 = argument_1;
                }
                if ((uVar6 & 0x10) == 0) {
                  argument_1 = DAT_00835d94 | argument_2 & 0x80000000;
                }
                else {
                  argument_1 = DAT_00835d8c;
                  uVar5 = DAT_00835d90 | argument_2 & 0x80000000;
                }
              }
              uVar3 = uVar6 & 0xf;
              if (uVar3 != 9) {
                if (uVar3 == 10) {
                  if ((uVar6 & 0x40) != 0) {
                    argument_1 = 0x80000000;
                  }
                  return argument_1;
                }
                if (uVar3 != 8) {
                  return argument_1;
                }
                if ((uVar6 & 0x40) == 0) {
                  if ((uVar6 & 0x10) != 0) {
                    return argument_1 << 0x1d;
                  }
                  return uVar5 & 0xff000000 | argument_1 >> 0x1d | (uVar5 & 0xffffff) << 3;
                }
                if ((uVar6 & 0x10000) == 0) {
                  if ((uVar6 & 0x20) == 0) {
                    if ((uVar6 & 0x10) == 0) {
                      uVar3 = 0x7fffffff;
                      uVar5 = argument_1;
                    }
                    else {
                      uVar3 = 0xffffffff;
                    }
                    if ((uVar5 & 0x80000000) != 0) {
                      uVar3 = ~uVar3;
                    }
                    return uVar3;
                  }
                  if ((uVar6 & 0x10) != 0) {
                    argument_1 = uVar5;
                  }
                  uVar3 = 0xffffffff;
                  if ((argument_1 & 0x80000000) != 0) {
                    uVar3 = 0;
                  }
                  return uVar3;
                }
                return 0;
              }
              uVar3 = 8;
              goto LAB_00836152;
            }
          }
          else if ((in_fpscr & 0x200) == 0) {
            if ((uVar6 & 0x40) != 0) {
              return 0x80000001;
            }
            if ((uVar6 & 0x10) == 0) {
              uVar3 = uVar3 ^ argument_1;
            }
            else {
              uVar3 = argument_2 ^ uVar7;
            }
            if ((uVar6 & 0xf) == 10) {
              uVar3 = 0xffffffff;
            }
            uVar4 = 0;
            uVar5 = uVar6;
            goto LAB_00835cd2;
          }
        }
        else if ((in_fpscr & 0x1000) == 0) {
          return argument_1;
        }
      }
      else if ((in_fpscr & 0x400) == 0) {
        uVar5 = uVar6 & 0xefffffff;
        uVar3 = argument_2;
        if ((uVar6 & 0x80) == 0) {
          uVar3 = argument_1;
        }
        uVar3 = uVar3 & 0x80000000;
        if (uVar3 == 0) {
          cVar1 = (char)(in_fpscr >> 0x10);
        }
        else {
          cVar1 = (char)((uVar4 << 9) >> 0x18);
        }
        if (cVar1 < '\0') {
          if ((uVar6 & 0x10) == 0) {
            argument_1 = DAT_00835d88 | uVar3;
          }
          else {
            argument_2 = DAT_00835d84 | uVar3;
            argument_1 = DAT_00835d80;
          }
          uVar7 = uVar4;
          uVar6 = uVar5;
          if ((in_fpscr & 0x1000) == 0) {
            return argument_1;
          }
        }
        else {
LAB_00835cd2:
          uVar3 = uVar3 & 0x80000000;
          if ((uVar5 & 0x10) == 0) {
            argument_1 = DAT_00835d7c | uVar3;
          }
          else {
            argument_2 = DAT_00835d78 | uVar3;
            argument_1 = DAT_00835d74;
          }
          uVar7 = uVar4;
          uVar6 = uVar5;
          if ((uVar4 & 0x1000) == 0) {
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
                    /* WARNING: Could not recover jumptable at 0x00835ea2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar3 = (*(code *)(puVar8 + uVar5 + 2))();
    return uVar3;
  }
  uVar3 = FUN_0082a1e0(argument_1,argument_2,uVar3,uVar7,uVar6,argument_6);
  if ((uVar6 & 0xf) != 9) {
    return uVar3;
  }
LAB_00836152:
  if ((uVar6 & 0x100000) == 0) {
    return (uint32_t)((uVar6 & uVar3 << 0x10) != 0);
  }
  if ((uVar6 & 0x70000) != 0) {
    if ((uVar3 & 8) == 0) {
      return 2 - uVar3;
    }
    return uVar3;
  }
  return uVar3 << 0x1d;
}

/* Entree 0x00835F04 | offset 0x27F04 | 10 octets identifies
 * FUN_00835f04
 * Contexte de lecture : Auxiliaires de calcul, conversion et formatage.
 */
uint32_t FUN_00835f04(void)
{
  return 0;
}

/* Entree 0x00836054 | offset 0x28054 | 28 octets identifies
 * FUN_00836054
 * Contexte de lecture : Calcul ou mouvement local, sans cible externe identifiée.
 */
void FUN_00836054(void)
{
  return;
}
