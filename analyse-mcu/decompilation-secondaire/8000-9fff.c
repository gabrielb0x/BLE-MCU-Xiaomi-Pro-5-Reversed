/* MCU secondaire SZMC-ES-ZM-0283M, reconstruction Ghidra ARM Thumb.
 * Adresse de code + 0x19880 = offset dans le fichier original.
 * Voir README.md et ../image_secondaire_pseudo.c pour le contexte.
 */

/* 0x8188 FUN_00008188 */
/* Contrat observé
 * Persiste les paramètres modifiés lorsque les sorties du temporisateur sont désactivées.
 */

/* 0x82A4 FUN_000082a4 */
int FUN_000082a4(uint param_1)

{
  int iVar1;
  
  iVar1 = 0x20;
  if (param_1 >> 0x10 != 0) {
    iVar1 = 0x10;
    param_1 = param_1 >> 0x10;
  }
  if (param_1 >> 8 != 0) {
    iVar1 = iVar1 + -8;
    param_1 = param_1 >> 8;
  }
  if (param_1 >> 4 != 0) {
    iVar1 = iVar1 + -4;
    param_1 = param_1 >> 4;
  }
  if (param_1 >> 2 != 0) {
    iVar1 = iVar1 + -2;
    param_1 = param_1 >> 2;
  }
  if (param_1 >> 1 != 0) {
    return iVar1 + -2;
  }
  return iVar1 - param_1;
}

/* 0x82D2 __ARM_common_switch8 */
/* WARNING: This is an inlined function */

void __ARM_common_switch8(void)

{
  uint in_r3;
  uint uVar1;
  int unaff_lr;
  
  uVar1 = (uint)*(byte *)(unaff_lr + -1);
  if (in_r3 < *(byte *)(unaff_lr + -1)) {
    uVar1 = in_r3;
  }
                    /* WARNING: Could not recover jumptable at 0x000082ea. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(unaff_lr + (uint)*(byte *)(unaff_lr + uVar1) * 2))();
  return;
}

/* 0x82EC FUN_000082ec */
void FUN_000082ec(uint param_1)

{
  if (-1 < (int)param_1) {
    *DAT_00008300 = 1 << (param_1 & 0x1f);
  }
  return;
}

/* 0x8304 FUN_00008304 */
void FUN_00008304(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  
  iVar3 = (param_1 & 3) << 3;
  uVar2 = 0xff << iVar3;
  uVar1 = ((param_2 & 3) << 6) << iVar3;
  if (-1 < (int)param_1) {
    puVar4 = (uint *)((param_1 & 0xfffffffc) + DAT_00008340);
    *puVar4 = *puVar4 & ~uVar2 | uVar1;
    return;
  }
  iVar3 = ((param_1 & 0xf) - 8 & 0xfffffffc) + DAT_00008344;
  *(uint *)(iVar3 + 0x1c) = *(uint *)(iVar3 + 0x1c) & ~uVar2 | uVar1;
  return;
}

/* 0x8348 FUN_00008348 */
void FUN_00008348(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  
  iVar3 = (param_1 & 3) << 3;
  uVar2 = 0xff << iVar3;
  uVar1 = ((param_2 & 3) << 6) << iVar3;
  if (-1 < (int)param_1) {
    puVar4 = (uint *)((param_1 & 0xfffffffc) + DAT_00008384);
    *puVar4 = *puVar4 & ~uVar2 | uVar1;
    return;
  }
  iVar3 = ((param_1 & 0xf) - 8 & 0xfffffffc) + DAT_00008388;
  *(uint *)(iVar3 + 0x1c) = *(uint *)(iVar3 + 0x1c) & ~uVar2 | uVar1;
  return;
}

/* 0x838C FUN_0000838c */
undefined4 FUN_0000838c(void)

{
  return *(undefined4 *)(DAT_00008394 + 4);
}

/* 0x8398 FUN_00008398 */
void FUN_00008398(int param_1)

{
  FUN_000000e8(*DAT_000083c0,DAT_000083bc);
  FUN_00004a48();
  if (param_1 != 3) {
    FUN_00008304(0xffffffff,param_1);
  }
  return;
}

/* 0x83E4 FUN_000083e4 */
void FUN_000083e4(undefined4 param_1)

{
  FUN_00000d64(DAT_000083f0,param_1);
  return;
}

/* 0x83F4 FUN_000083f4 */
void FUN_000083f4(int *param_1,int param_2)

{
  if ((((((param_2 != 1) && (param_2 != 2)) && (param_2 != 4)) &&
       ((param_2 != 8 && (param_2 != 0x10)))) &&
      ((param_2 != 0x20 && ((param_2 != 0x40 && (param_2 != 0x80)))))) && (param_2 != 0x8000)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  *(int *)(*param_1 + 0x14) = param_2;
  return;
}

/* 0x8428 FUN_00008428 */
undefined4 FUN_00008428(int *param_1)

{
  char cVar1;
  int iVar2;
  
  iVar2 = *param_1;
  if (iVar2 != DAT_00008594) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (((char)param_1[1] != '\0') && ((char)param_1[1] != '\x01')) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  cVar1 = *(char *)((int)param_1 + 0xb);
  if (((cVar1 != '\0') && (((cVar1 != '\x01' && (cVar1 != '\x02')) && (cVar1 != '\x03')))) &&
     (cVar1 != '\x04')) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  cVar1 = (char)param_1[3];
  if ((((cVar1 != '\0') && (cVar1 != '\x01')) &&
      ((cVar1 != '\x02' && ((cVar1 != '\x03' && (cVar1 != '\x04')))))) && (cVar1 != '\x05')) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  cVar1 = *(char *)((int)param_1 + 10);
  if ((((cVar1 != '\x03') && (cVar1 != '\0')) && (cVar1 != '\x01')) && (cVar1 != '\x02')) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (0xf < *(byte *)((int)param_1 + 6)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (7 < *(byte *)((int)param_1 + 9)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (*(char *)((int)param_1 + 0x39) == '\0') {
    *(undefined1 *)((int)param_1 + 0x3a) = 0;
    *(undefined1 *)(param_1 + 0xe) = 0;
  }
  *(uint *)(iVar2 + 0x18) = *(uint *)(iVar2 + 0x18) | 2;
  FUN_00008738(param_1);
  *(undefined1 *)((int)param_1 + 0x39) = 2;
  *(uint *)(*param_1 + 0x1c) =
       *(uint *)(*param_1 + 0x1c) & 0xffffffdf | (uint)*(byte *)(param_1 + 1) << 5;
  *(uint *)(*param_1 + 0x1c) =
       *(uint *)(*param_1 + 0x1c) & 0xffffffe7 | (uint)*(byte *)((int)param_1 + 10) << 3;
  *(uint *)(*param_1 + 0x20) =
       *(uint *)(*param_1 + 0x20) & 0xfffffff8 | (uint)*(byte *)((int)param_1 + 0xb);
  if ((char)param_1[2] == '\x01') {
    *(undefined1 *)((int)param_1 + 5) = 0;
    *(uint *)(*param_1 + 0x1c) = *(uint *)(*param_1 + 0x1c) | 0x10000;
    *(uint *)(*param_1 + 0x1c) =
         *(uint *)(*param_1 + 0x1c) & 0xfff1ffff | (uint)*(byte *)((int)param_1 + 9) << 0x11;
  }
  else if ((char)param_1[2] == '\x02') {
    *(undefined1 *)((int)param_1 + 5) = 0;
    *(uint *)(*param_1 + 0x1c) = *(uint *)(*param_1 + 0x1c) | 0x100000;
    *(uint *)(*param_1 + 0x1c) =
         *(uint *)(*param_1 + 0x1c) & 0xfff1ffff | (uint)*(byte *)((int)param_1 + 9) << 0x11;
  }
  else {
    *(uint *)(*param_1 + 0x1c) = *(uint *)(*param_1 + 0x1c) & 0xfffeffff;
    *(uint *)(*param_1 + 0x1c) = *(uint *)(*param_1 + 0x1c) & 0xffefffff;
  }
  *(uint *)(*param_1 + 0x40) =
       *(uint *)(*param_1 + 0x40) & 0xfffffff0 | (uint)*(byte *)((int)param_1 + 6);
  *(uint *)(*param_1 + 0x1c) =
       *(uint *)(*param_1 + 0x1c) & 0xffffdfff | (uint)*(byte *)((int)param_1 + 5) << 0xd;
  iVar2 = DAT_00008594;
  *(undefined4 *)(DAT_00008594 + 0x7c) = 0;
  *(uint *)(iVar2 + 0x7c) =
       *(uint *)(iVar2 + 0x7c) & 0xf8ffffff | (uint)*(byte *)(param_1 + 3) << 0x18;
  *(undefined1 *)((int)param_1 + 0x3a) = 0;
  *(undefined1 *)((int)param_1 + 0x39) = 1;
  *(uint *)(*param_1 + 0x18) = *(uint *)(*param_1 + 0x18) | 1;
  return 0;
}

/* 0x8598 FUN_00008598 */
undefined4 FUN_00008598(int *param_1,byte *param_2)

{
  byte bVar1;
  undefined4 uVar2;
  uint uVar3;
  
  uVar2 = 0;
  if (0x12 < *param_2) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (4 < param_2[1]) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (DAT_00008734 < *(uint *)(param_2 + 8)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_2[0xc] < 4) {
    *(uint *)(*param_1 + 0x54) =
         *(uint *)(*param_1 + 0x54) & ~(0x1f << (uint)(byte)(param_2[1] * '\x06' + 2));
    *(uint *)(*param_1 + 0x54) =
         (uint)*param_2 << ((uint)param_2[1] * 6 + 2 & 0xff) | *(uint *)(*param_1 + 0x54);
    *(uint *)(*param_1 + 0x54) = *(uint *)(*param_1 + 0x54) & 0xfffffffc | (uint)param_2[0xc];
    uVar3 = *(uint *)(*param_1 + 0x1c);
    if (param_2[0xd] == 1) {
      uVar3 = uVar3 | 0x2000000;
    }
    else {
      uVar3 = uVar3 & 0xfdffffff;
    }
    *(uint *)(*param_1 + 0x1c) = uVar3;
    if ((char)param_1[2] == '\x02') {
      if (param_2[0xd] == 0) {
        *(uint *)(*param_1 + 0x1c) = *(uint *)(*param_1 + 0x1c) | 0x100000;
      }
      else {
        *(byte *)((int)param_1 + 0x39) = *(byte *)((int)param_1 + 0x39) | 8;
        *(byte *)((int)param_1 + 0x3a) = *(byte *)((int)param_1 + 0x3a) | 1;
        uVar2 = 1;
      }
    }
    bVar1 = *param_2;
    if (bVar1 < 3) {
      *(uint *)(*param_1 + 0x20) =
           *(uint *)(*param_1 + 0x20) & ~(0xff << (uint)(byte)(bVar1 * '\b' + 8));
      *(uint *)(*param_1 + 0x20) =
           *(int *)(param_2 + 4) << ((uint)*param_2 * 8 + 8 & 0xff) | *(uint *)(*param_1 + 0x20);
    }
    else if (bVar1 < 7) {
      *(uint *)(*param_1 + 0x24) =
           *(uint *)(*param_1 + 0x24) & ~(0xff << (uint)(byte)(bVar1 * '\b' - 0x18));
      *(uint *)(*param_1 + 0x24) =
           *(int *)(param_2 + 4) << ((uint)*param_2 * 8 - 0x18 & 0xff) | *(uint *)(*param_1 + 0x24);
    }
    else if (bVar1 < 0xb) {
      *(uint *)(*param_1 + 0x28) =
           *(uint *)(*param_1 + 0x28) & ~(0xff << (uint)(byte)(bVar1 * '\b' - 0x18));
      *(uint *)(*param_1 + 0x28) =
           *(int *)(param_2 + 4) << ((uint)*param_2 * 8 - 0x18 & 0xff) | *(uint *)(*param_1 + 0x28);
    }
    else if (bVar1 < 0xf) {
      *(uint *)(*param_1 + 0x2c) =
           *(uint *)(*param_1 + 0x2c) & ~(0xff << (uint)(byte)(bVar1 * '\b' - 0x18));
      *(uint *)(*param_1 + 0x2c) =
           *(int *)(param_2 + 4) << ((uint)*param_2 * 8 - 0x18 & 0xff) | *(uint *)(*param_1 + 0x2c);
    }
    else {
      *(uint *)(*param_1 + 0x30) =
           *(uint *)(*param_1 + 0x30) & ~(0xff << (uint)(byte)(bVar1 * '\b' - 0x18));
      *(uint *)(*param_1 + 0x30) =
           *(int *)(param_2 + 4) << ((uint)*param_2 * 8 - 0x18 & 0xff) | *(uint *)(*param_1 + 0x30);
    }
    bVar1 = param_2[1];
    if (bVar1 == 1) {
      *(undefined4 *)(*param_1 + 0x58) = *(undefined4 *)(param_2 + 8);
    }
    else if (bVar1 == 2) {
      *(undefined4 *)(*param_1 + 0x5c) = *(undefined4 *)(param_2 + 8);
    }
    else if (bVar1 == 3) {
      *(undefined4 *)(*param_1 + 0x60) = *(undefined4 *)(param_2 + 8);
    }
    else if (bVar1 == 4) {
      *(undefined4 *)(*param_1 + 100) = *(undefined4 *)(param_2 + 8);
    }
    return uVar2;
  }
  disableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}

/* 0x8738 FUN_00008738 */
undefined4 FUN_00008738(int *param_1)

{
  *(undefined4 *)(*param_1 + 0x18) = 0;
  *(undefined4 *)(*param_1 + 0x1c) = 0;
  *(undefined4 *)(*param_1 + 0x7c) = 0;
  *(undefined4 *)(*param_1 + 0x3c) = DAT_0000877c;
  *(undefined4 *)(*param_1 + 0x58) = 0;
  *(undefined4 *)(*param_1 + 0x5c) = 0;
  *(undefined4 *)(*param_1 + 0x60) = 0;
  *(undefined4 *)(*param_1 + 100) = 0;
  *(undefined4 *)(*param_1 + 0x54) = 0;
  *(undefined4 *)(*param_1 + 0x40) = 0;
  *(undefined4 *)(*param_1 + 0x44) = 0;
  *(undefined4 *)(*param_1 + 0x48) = 0;
  *(undefined4 *)(*param_1 + 0x4c) = 0;
  *(undefined1 *)((int)param_1 + 0x39) = 0;
  *(undefined1 *)((int)param_1 + 0x3a) = 0;
  return 0;
}

/* 0x8780 FUN_00008780 */
void FUN_00008780(int param_1,uint param_2,byte *param_3)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  if ((((param_1 != 0x48000000) && (param_1 != DAT_00008918)) && (param_1 != DAT_0000891c)) &&
     (param_1 != DAT_00008920)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (((((param_2 != 1) && (param_2 != 2)) &&
       ((param_2 != 4 && ((param_2 != 8 && (param_2 != 0x10)))))) && (param_2 != 0x20)) &&
     ((((((param_2 != 0x40 && (param_2 != 0x80)) && (param_2 != 0x100)) &&
        ((param_2 != 0x200 && (param_2 != 0x400)))) &&
       ((param_2 != 0x800 && ((param_2 != 0x1000 && (param_2 != 0x2000)))))) &&
      ((param_2 != 0x4000 && (param_2 != 0x8000)))))) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  bVar1 = *param_3;
  if ((((bVar1 != 0) && (bVar1 != 1)) && (bVar1 != 2)) && (bVar1 != 3)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  bVar1 = param_3[1];
  if (((bVar1 != 0) && (bVar1 != 1)) && (bVar1 != 2)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((param_3[2] != 0) && (param_3[2] != 1)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((param_3[3] != 0) && (param_3[3] != 1)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((param_3[4] != 0) && (param_3[4] != 1)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((param_3[5] != 0) && (param_3[5] != 1)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  bVar1 = param_3[6];
  if (((((((bVar1 != 0) && (bVar1 != 1)) && (bVar1 != 2)) && ((bVar1 != 3 && (bVar1 != 4)))) &&
       ((bVar1 != 5 && ((bVar1 != 6 && (bVar1 != 7)))))) && (bVar1 != 8)) && (bVar1 != 9)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  uVar2 = 0;
  do {
    if ((param_2 >> (uVar2 & 0xff) & 1) != 0) {
      if (uVar2 < 8) {
        uVar4 = uVar2 << 2;
      }
      else {
        uVar4 = uVar2 * 4 - 0x20;
      }
      if (uVar2 < 8) {
        uVar3 = *(uint *)(param_1 + 0x28);
      }
      else {
        uVar3 = *(uint *)(param_1 + 0x2c);
      }
      uVar4 = (uint)param_3[6] << (uVar4 & 0xff) | uVar3 & ~(0xf << (uVar4 & 0xff));
      if (uVar2 < 8) {
        *(uint *)(param_1 + 0x28) = uVar4;
      }
      else {
        *(uint *)(param_1 + 0x2c) = uVar4;
      }
      uVar4 = 1 << (uVar2 & 0xff);
      *(uint *)(param_1 + 0x18) =
           (uint)param_3[2] << (uVar2 & 0xff) | *(uint *)(param_1 + 0x18) & ~uVar4;
      *(uint *)(param_1 + 0x1c) =
           (uint)param_3[3] << (uVar2 & 0xff) | *(uint *)(param_1 + 0x1c) & ~uVar4;
      *(uint *)(param_1 + 0x20) =
           (uint)param_3[4] << (uVar2 & 0xff) | *(uint *)(param_1 + 0x20) & ~uVar4;
      *(uint *)(param_1 + 0x24) =
           (uint)param_3[5] << (uVar2 & 0xff) | *(uint *)(param_1 + 0x24) & ~uVar4;
      uVar3 = uVar2 << 1;
      uVar4 = 3 << (uVar3 & 0xff);
      *(uint *)(param_1 + 0x14) =
           (uint)param_3[1] << (uVar3 & 0xff) | *(uint *)(param_1 + 0x14) & ~uVar4;
      *(uint *)(param_1 + 0x10) =
           (uint)*param_3 << (uVar3 & 0xff) | *(uint *)(param_1 + 0x10) & ~uVar4;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x10);
  return;
}

/* 0x8924 FUN_00008924 */
/* Contrat observé
 * Demande l'effacement d'un enregistrement de mémoire non volatile.
 */

/* 0x8966 FUN_00008966 */
/* Contrat observé
 * Demande la programmation d'un mot dans un enregistrement de mémoire non volatile.
 */

/* 0x89B4 FUN_000089b4 */
void FUN_000089b4(void)

{
  uint *puVar1;
  
  FUN_00009114();
  FUN_0000918c(1);
  puVar1 = DAT_000089f0;
  while ((int)(~*puVar1 << 0x1a) < 0) {
    *puVar1 = *puVar1 & 0xffffffef;
    FUN_0000918c(1);
    *puVar1 = *puVar1 | 0x10;
    FUN_0000918c(1);
  }
  return;
}

/* 0x89F4 FUN_000089f4 */
undefined4 FUN_000089f4(uint *param_1)

{
  byte bVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  uint uVar5;
  undefined4 uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  bool bVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined4 local_3c;
  undefined4 local_38;
  undefined1 local_34;
  undefined1 local_33;
  undefined4 local_2c;
  undefined4 local_28;
  uint local_1c;
  
  uVar5 = *param_1;
  if ((((uVar5 & 1) == 0) && (-1 < (int)(uVar5 << 0x1e))) && (-1 < (int)(uVar5 << 0x1d))) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  *(undefined4 *)(DAT_00008d0c + 0x10) = 3;
  puVar2 = DAT_00008d20;
  bVar11 = false;
  local_3c = DAT_00008d10;
  local_38 = 0;
  local_34 = 1;
  local_33 = 1;
  local_1c = (uint)(byte)param_1[8];
  uVar5 = DAT_00008d14;
  if (((local_1c != 0) && (uVar5 = DAT_00008d18, local_1c != 1)) &&
     (uVar5 = DAT_00008d14, local_1c == 2)) {
    uVar5 = DAT_00008d1c;
  }
  uVar6 = FUN_000000e8(uVar5,((DAT_00008d20[1] & 0xfffff) >> 0x10) + 1);
  uVar12 = FUN_00000774((puVar2[2] & 0xfff) >> 4);
  uVar13 = FUN_00000774((puVar2[2] & 0x7fffffff) >> 0xc);
  uVar13 = FUN_000006fc((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0xffffffed);
  uVar12 = FUN_000003d8((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),(int)uVar12,
                        (int)((ulonglong)uVar12 >> 0x20));
  uVar13 = FUN_0000074c(1 << (puVar2[2] & 3) + 3);
  local_2c = (undefined4)((ulonglong)uVar13 >> 0x20);
  local_28 = (undefined4)uVar13;
  uVar13 = FUN_00000774(uVar6);
  uVar12 = FUN_0000053c((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),(int)uVar12,
                        (int)((ulonglong)uVar12 >> 0x20));
  FUN_0000060c((int)uVar12,(int)((ulonglong)uVar12 >> 0x20),local_28,local_2c);
  uVar5 = FUN_000007c4();
  puVar3 = DAT_00008d24;
  if ((*param_1 & 1) != 0) {
    bVar1 = (byte)param_1[1];
    if ((bVar1 == 0) || (bVar1 == 1)) {
LAB_00008b40:
      uVar7 = DAT_00008d28 * ((puVar2[3] & 0xffff) >> 8);
      bVar11 = DAT_00008d1c <= uVar7;
      if (bVar11) {
        *DAT_00008d24 = uVar7 >> 1;
        FUN_000090b4(&local_3c);
        puVar2[1] = (puVar2[1] & 0xfffff0ff) + 0x800;
        FUN_00009154(1);
      }
      if ((byte)param_1[1] == 1) {
        iVar8 = ~*puVar2 << 0x1a;
      }
      else if ((byte)param_1[1] == 0) {
        iVar8 = ~*puVar2 << 0x1e;
      }
      else {
        iVar8 = ~*puVar2 << 0xe;
      }
      if (iVar8 < 0) {
        return 1;
      }
    }
    else {
      if (bVar1 != 2) {
        if (bVar1 != 3) {
          disableIRQinterrupts();
          do {
                    /* WARNING: Do nothing block with infinite loop */
          } while( true );
        }
        goto LAB_00008b40;
      }
      if ((int)(~*puVar2 << 10) < 0) {
        return 1;
      }
      if (local_1c == 1) {
        iVar8 = ~*puVar2 << 0x1a;
      }
      else if (local_1c == 0) {
        iVar8 = ~*puVar2 << 0x1e;
      }
      else {
        iVar8 = ~*puVar2 << 0xe;
      }
      if (iVar8 < 0) {
        return 1;
      }
      if ((DAT_00008d1c <= uVar5) &&
         (((puVar2[1] & 0xfff) >> 8 == 0 ||
          (((int)(*param_1 << 0x1e) < 0 && (*(short *)((int)param_1 + 6) == 0)))))) {
        *DAT_00008d24 = uVar5 >> 1;
        bVar11 = true;
        FUN_000090b4(&local_3c);
        puVar2[1] = (puVar2[1] & 0xfffff0ff) + 0x800;
        puVar2[1] = puVar2[1] & 0xfffffff8 | (uint)(byte)param_1[1];
        FUN_00009154(1);
      }
    }
    puVar2[1] = puVar2[1] & 0xfffffff8 | (uint)(byte)param_1[1];
  }
  if ((int)((uint)(byte)*param_1 << 0x1e) < 0) {
    uVar7 = (uint)*(ushort *)((int)param_1 + 6);
    if (((((uVar7 != 0) && (uVar7 != 0x800)) && (uVar7 != 0x900)) &&
        ((uVar7 != 0xa00 && (uVar7 != 0xb00)))) &&
       (((uVar7 != 0xc00 && ((uVar7 != 0xd00 && (uVar7 != 0xe00)))) && (uVar7 != 0xf00)))) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    uVar7 = puVar2[1] & 0xfffff0ff | uVar7;
  }
  else {
    if (!bVar11) goto LAB_00008c16;
    uVar7 = puVar2[1] & 0xfffff0ff;
  }
  puVar2[1] = uVar7;
LAB_00008c16:
  if ((int)((uint)(byte)*param_1 << 0x1d) < 0) {
    uVar7 = (uint)(ushort)param_1[2];
    if ((((uVar7 != 0) && (uVar7 != 0x4000)) && (uVar7 != 0x5000)) &&
       ((uVar7 != 0x6000 && (uVar7 != 0x7000)))) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    puVar2[1] = puVar2[1] & 0xffff8fff | uVar7;
  }
  puVar4 = DAT_00008d2c;
  uVar9 = puVar2[1];
  uVar7 = DAT_00008d14;
  if ((((uVar9 & 7) == 0) || (uVar10 = uVar9 & 7, uVar7 = DAT_00008d18, uVar10 == 1)) ||
     ((uVar7 = uVar5, uVar10 == 2 || (uVar7 = DAT_00008d1c, uVar10 == 3)))) {
    *DAT_00008d2c = uVar7;
  }
  uVar5 = *puVar4;
  uVar7 = (uVar9 & 0x7fff) >> 8;
  *DAT_00008d30 = uVar5;
  if ((int)(uVar7 << 0x1c) < 0) {
    *puVar3 = uVar5 >> (uVar7 & 7) + 1;
  }
  else {
    *puVar3 = uVar5;
  }
  uVar7 = (uVar9 & 0x7fff) >> 0xc;
  if ((int)(uVar7 << 0x1d) < 0) {
    *DAT_00008d34 = *puVar3 >> (uVar7 & 3) + 1;
  }
  else {
    *DAT_00008d34 = *puVar3;
  }
  iVar8 = FUN_000000e8(uVar5,DAT_00008d28);
  puVar2[3] = iVar8 << 8 | puVar2[3] & 0xffff00ff;
  uVar5 = *puVar3;
  if (DAT_00008d38 < uVar5) {
    uVar5 = *(uint *)(DAT_00008d0c + 0x10) | 3;
  }
  else if (DAT_00008d3c < uVar5) {
    uVar5 = (*(uint *)(DAT_00008d0c + 0x10) & 0xfffffffc) + 2;
  }
  else if (DAT_00008d40 < uVar5) {
    uVar5 = (*(uint *)(DAT_00008d0c + 0x10) & 0xfffffffc) + 1;
  }
  else {
    uVar5 = *(uint *)(DAT_00008d0c + 0x10) & 0xfffffffc;
  }
  *(uint *)(DAT_00008d0c + 0x10) = uVar5;
  FUN_00008398(3);
  return 0;
}

/* 0x8D44 FUN_00008d44 */
void FUN_00008d44(uint param_1,int param_2)

{
  if (param_2 == 1) {
    param_1 = *DAT_00008d58 | param_1;
  }
  else {
    param_1 = *DAT_00008d58 & ~param_1;
  }
  *DAT_00008d58 = param_1;
  return;
}

/* 0x8D5C FUN_00008d5c */
void FUN_00008d5c(uint param_1,int param_2)

{
  if (param_2 == 1) {
    param_1 = *(uint *)(DAT_00008d70 + 0x20) | param_1;
  }
  else {
    param_1 = *(uint *)(DAT_00008d70 + 0x20) & ~param_1;
  }
  *(uint *)(DAT_00008d70 + 0x20) = param_1;
  return;
}

/* 0x8D74 FUN_00008d74 */
undefined4 FUN_00008d74(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  
  puVar2 = DAT_00008fa0;
  if (param_1 == 0) {
    return 1;
  }
  uVar6 = DAT_00008fa0[1] & 7;
  uVar7 = (DAT_00008fa0[1] & 0x3fffff) >> 0x14;
  cVar1 = *(char *)(param_1 + 0x15);
  if ((cVar1 != '\0') && (cVar1 != '\x01')) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((uVar6 == 0) || ((uVar6 == 2 && (uVar7 == 0)))) {
    if (((int)(*DAT_00008fa0 << 0x1e) < 0) && (cVar1 == '\0')) {
      return 1;
    }
  }
  else {
    FUN_00008d44(1,cVar1 != '\0',param_3,param_4,param_4);
  }
  if ((*(byte *)(param_1 + 0xc) & 1) != 0) {
    cVar1 = *(char *)(param_1 + 0x14);
    if (((cVar1 != '\0') && (cVar1 != '\x10')) && (cVar1 != 'P')) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    if ((uVar6 == 1) || ((uVar6 == 2 && (uVar7 == 1)))) {
      if (((int)(*puVar2 << 0x1a) < 0) && (cVar1 == '\0')) {
        return 1;
      }
    }
    else {
      if (cVar1 == '\x10') {
        uVar3 = *puVar2 | 0x10;
      }
      else if (cVar1 == 'P') {
        *puVar2 = *puVar2 | 0x10;
        uVar3 = *puVar2 | 0x40;
      }
      else {
        *puVar2 = *puVar2 & 0xffffffef;
        uVar3 = *puVar2 & 0xffffffbf;
      }
      *puVar2 = uVar3;
      if (*(char *)(param_1 + 0x14) == '\0') {
        FUN_00008d44(0x10,0);
        iVar4 = FUN_0000838c();
        while (-1 < (int)(~*puVar2 << 0x1a)) {
          iVar5 = FUN_0000838c();
          if (10 < (uint)(iVar5 - iVar4)) {
            return 3;
          }
        }
      }
      else {
        FUN_00008d44(0x10,1);
        iVar4 = FUN_0000838c();
        while ((int)(~*puVar2 << 0x1a) < 0) {
          iVar5 = FUN_0000838c();
          if (10 < (uint)(iVar5 - iVar4)) {
            return 3;
          }
        }
      }
    }
    FUN_000089b4();
  }
  if ((int)((uint)*(byte *)(param_1 + 0xc) << 0x1e) < 0) {
    if (*(int *)(param_1 + 0x1c) == 0) {
      FUN_00008d44(0x100000,0);
      iVar4 = FUN_0000838c();
      while (-1 < (int)(~*puVar2 << 10)) {
        iVar5 = FUN_0000838c();
        if (2 < (uint)(iVar5 - iVar4)) {
          return 3;
        }
      }
    }
    else {
      if (*(int *)(param_1 + 0x1c) != 0x100000) {
        disableIRQinterrupts();
        do {
                    /* WARNING: Do nothing block with infinite loop */
        } while( true );
      }
      FUN_00008d44(0x100000,1);
    }
  }
  if ((int)((uint)*(byte *)(param_1 + 0xc) << 0x1d) < 0) {
    iVar4 = *(int *)(param_1 + 0x10);
    if ((iVar4 != 0) && (iVar4 != 0x10000)) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    if ((uVar6 != 3) && ((uVar6 != 2 || (uVar7 != 2)))) {
      if (iVar4 == 0) {
        FUN_00008d44(0x10000,0);
        iVar4 = FUN_0000838c();
        do {
          if ((int)(~*puVar2 << 0xf) < 0) goto LAB_00008f36;
          iVar5 = FUN_0000838c();
        } while ((uint)(iVar5 - iVar4) < 0xb);
      }
      else {
        FUN_00008d44(0x10000,1);
        iVar4 = FUN_0000838c();
        do {
          if (-1 < (int)(~*puVar2 << 0xf)) {
            FUN_0000838c();
            goto LAB_00008f36;
          }
          iVar5 = FUN_0000838c();
        } while ((uint)(iVar5 - iVar4) < 0xb);
      }
      return 3;
    }
    if (((int)(*puVar2 << 0xe) < 0) && (iVar4 == 0)) {
      return 1;
    }
  }
LAB_00008f36:
  puVar2 = DAT_00008fa0;
  if (*(short *)(param_1 + 0x16) == 0) {
    DAT_00008fa0[0x18] = DAT_00008fa0[0x18] & 0xfffffbff;
    FUN_00008d5c(0x100,0);
    do {
    } while ((int)(puVar2[0x18] << 0x17) < 0);
  }
  else {
    if (*(short *)(param_1 + 0x16) == 0x500) {
      DAT_00008fa0[0x18] = DAT_00008fa0[0x18] | 0x400;
    }
    FUN_00008d5c(0x100,1);
    do {
    } while (-1 < (int)(puVar2[0x18] << 0x17));
  }
  if (*(char *)(param_1 + 0x18) == '\0') {
    FUN_00008d5c(1,0);
    do {
    } while ((puVar2[0x18] & 1) != 0);
  }
  else {
    FUN_00008d5c(1);
    do {
    } while ((puVar2[0x18] & 1) == 0);
  }
  return 0;
}

/* 0x8FA4 FUN_00008fa4 */
void FUN_00008fa4(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  
  puVar2 = DAT_00009094;
  *DAT_00009094 = *DAT_00009094 & 0xffefffff;
  do {
  } while (-1 < (int)(~*puVar2 << 10));
  uVar7 = (uint)*(byte *)(param_1 + 0x20) << 0x14;
  puVar2[1] = puVar2[1] & 0xffcfffff | uVar7;
  uVar5 = DAT_00009098;
  bVar1 = *(byte *)(param_1 + 0x20);
  if ((bVar1 == 0) || ((uVar3 = DAT_00009098, bVar1 != 1 && (uVar3 = DAT_0000909c, bVar1 != 2)))) {
    uVar3 = (int)DAT_00009098 >> 1;
  }
  iVar4 = FUN_000000e8(uVar3,DAT_000090a0,uVar7,param_4,param_4);
  puVar2[1] = iVar4 * 0x10000 - 0x10000U | puVar2[1] & 0xfff0ffff;
  uVar7 = *(uint *)(param_1 + 0x24);
  if (uVar7 - DAT_000090a0 <= DAT_000090a4) {
    if (uVar7 < DAT_000090a8) {
      if (uVar7 < DAT_000090ac) {
        if (uVar7 < uVar5) {
          uVar5 = puVar2[2] | 3;
        }
        else {
          uVar5 = (puVar2[2] & 0xfffffffc) + 2;
        }
      }
      else {
        uVar5 = (puVar2[2] & 0xfffffffc) + 1;
      }
    }
    else {
      uVar5 = puVar2[2] & 0xfffffffc;
    }
    puVar2[2] = uVar5;
    iVar4 = DAT_000090a0;
    uVar5 = *(int *)(param_1 + 0x24) << (puVar2[2] & 3) + 3;
    iVar6 = FUN_000000e8(uVar5,DAT_000090a0);
    puVar2[2] = iVar6 << 4 | puVar2[2] & 0xfffff00f;
    uVar5 = FUN_0000019c(uVar5 << 0x13,uVar5 >> 0xd,iVar4,0);
    puVar2[2] = (uVar5 & 0x7ffff) << 0xc | puVar2[2] & DAT_000090b0;
    *puVar2 = *puVar2 | 0x100000;
    do {
    } while ((int)(~*puVar2 << 10) < 0);
  }
  return;
}

/* 0x90B4 FUN_000090b4 */
void FUN_000090b4(undefined4 *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  
  uVar5 = *DAT_00009100;
  if (*(char *)(param_1 + 2) == '\0') {
    uVar5 = uVar5 >> 3;
  }
  uVar3 = FUN_000000e8(uVar5,1000);
  uVar4 = DAT_00009108;
  puVar1 = DAT_00009104;
  *DAT_00009104 = uVar3;
  uVar4 = FUN_000000e8(uVar5,uVar4);
  puVar1[1] = uVar4;
  uVar4 = FUN_000000e8(uVar5,DAT_0000910c);
  puVar1[2] = uVar4;
  iVar2 = DAT_00009110;
  *(undefined4 *)(DAT_00009110 + 0x14) = *param_1;
  *(undefined4 *)(iVar2 + 0x18) = param_1[1];
  *(uint *)(iVar2 + 0x10) = (uint)*(byte *)(param_1 + 2) << 2;
  *(uint *)(iVar2 + 0x10) = *(uint *)(iVar2 + 0x10) | (uint)*(byte *)((int)param_1 + 9);
  return;
}

/* 0x9114 FUN_00009114 */
void FUN_00009114(void)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  
  puVar1 = DAT_00009148;
  *DAT_00009148 = 4000;
  puVar1[1] = 400;
  puVar1[2] = 0x28;
  uVar3 = DAT_00009150;
  iVar2 = DAT_0000914c;
  *(uint *)(DAT_0000914c + 0x14) = *(uint *)(DAT_0000914c + 0x14) | DAT_00009150;
  *(uint *)(iVar2 + 0x18) = *(uint *)(iVar2 + 0x18) & ~uVar3;
  *(uint *)(iVar2 + 0x10) = *(uint *)(iVar2 + 0x10) | 4;
  *(uint *)(iVar2 + 0x10) = *(uint *)(iVar2 + 0x10) | 1;
  return;
}

/* 0x9154 FUN_00009154 */
void FUN_00009154(int param_1,uint param_2)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  
  uVar2 = DAT_00009188;
  iVar1 = DAT_00009184;
  iVar4 = *(int *)(DAT_00009180 + 8);
  while (uVar3 = param_2 - 1, param_2 != 0) {
    *(undefined4 *)(iVar1 + 0x18) = uVar2;
    do {
      param_2 = uVar3 & 0xffff;
    } while (0x1000000U - iVar4 * param_1 < (*(uint *)(iVar1 + 0x18) & 0xffffff));
  }
  return;
}

/* 0x918C FUN_0000918c */
void FUN_0000918c(int param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  uVar2 = DAT_000091c4;
  iVar1 = DAT_000091c0;
  iVar4 = *DAT_000091bc;
  while (uVar3 = param_2 - 1, param_2 != 0) {
    *(uint *)(iVar1 + 0x18) = *(uint *)(iVar1 + 0x18) | uVar2;
    do {
      param_2 = uVar3 & 0xffff;
    } while (0x1000000U - iVar4 * param_1 < (*(uint *)(iVar1 + 0x18) & 0xffffff));
  }
  return;
}

/* 0x91C8 FUN_000091c8 */
undefined4 FUN_000091c8(int *param_1)

{
  char cVar1;
  int iVar2;
  
  if (param_1 == (int *)0x0) {
    return 1;
  }
  iVar2 = *param_1;
  if ((((((iVar2 != DAT_0000925c) && (iVar2 != DAT_00009260)) && (iVar2 != DAT_00009264)) &&
       ((iVar2 != DAT_00009268 && (iVar2 != DAT_0000926c)))) &&
      ((iVar2 != DAT_00009270 && ((iVar2 != DAT_00009274 && (iVar2 != DAT_00009278)))))) &&
     ((iVar2 != DAT_0000927c && (iVar2 != 0x40000000)))) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  cVar1 = (char)param_1[2];
  if ((((cVar1 != '\0') && (cVar1 != '\x01')) && (cVar1 != '\x02')) &&
     ((cVar1 != '\x03' && (cVar1 != '\x04')))) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  cVar1 = (char)param_1[4];
  if ((cVar1 != '\0') && ((cVar1 != '\x01' && (cVar1 != '\x02')))) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (*(char *)((int)param_1 + 0x1a) == '\0') {
    *(undefined1 *)((int)param_1 + 0x19) = 0;
  }
  *(undefined1 *)((int)param_1 + 0x1a) = 2;
  FUN_000092fc(iVar2,param_1 + 1);
  *(undefined1 *)((int)param_1 + 0x1a) = 1;
  return 0;
}

/* 0x9280 FUN_00009280 */
void FUN_00009280(undefined4 *param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)*param_1;
  if ((((((puVar1 != DAT_000092d8) && (puVar1 != DAT_000092dc)) && (puVar1 != DAT_000092e0)) &&
       ((puVar1 != DAT_000092e4 && (puVar1 != DAT_000092e8)))) &&
      ((puVar1 != DAT_000092ec && ((puVar1 != DAT_000092f0 && (puVar1 != DAT_000092f4)))))) &&
     ((puVar1 != DAT_000092f8 && (puVar1 != (uint *)&UNK_40000000)))) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  *(undefined1 *)((int)param_1 + 0x1a) = 2;
  *puVar1 = *puVar1 & 0xfffffffe;
  *(undefined1 *)((int)param_1 + 0x1a) = 0;
  *(undefined1 *)((int)param_1 + 0x19) = 0;
  return;
}

/* 0x92FC FUN_000092fc */
void FUN_000092fc(uint *param_1,uint *param_2)

{
  char cVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  uint *puVar5;
  uint uVar6;
  
  uVar6 = (uint)(byte)param_2[1];
  if ((((uVar6 != 0) && (uVar6 != 1)) && (uVar6 != 2)) && ((uVar6 != 3 && (uVar6 != 4)))) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  cVar1 = (char)param_2[3];
  if ((cVar1 != '\0') && ((cVar1 != '\x01' && (cVar1 != '\x02')))) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((uVar6 == 0) || (uVar6 == 1)) {
    *param_1 = *param_1 & 0xffffff9f;
    *param_1 = *param_1 & 0xffffffef | (uint)(byte)param_2[1] << 4;
  }
  else {
    *param_1 = *param_1 & 0xffffff9f | uVar6 * 0x20 - 0x20;
  }
  puVar5 = DAT_000093dc;
  puVar4 = DAT_000093d8;
  puVar3 = DAT_000093d4;
  puVar2 = DAT_000093d0;
  if (((((param_1 == DAT_000093d0) || (param_1 == DAT_000093d4)) || (param_1 == DAT_000093d8)) ||
      ((param_1 == DAT_000093dc || (param_1 == DAT_000093e0)))) ||
     (((param_1 == DAT_000093e4 || ((param_1 == DAT_000093e8 || (param_1 == DAT_000093ec)))) ||
      (param_1 == (uint *)((int)DAT_000093d4 * 0x10000))))) {
    *param_1 = *param_1 & 0xfffffcff | (uint)(byte)param_2[3] << 8;
  }
  param_1[0xf] = param_2[2];
  param_1[0xe] = *param_2;
  if ((((param_1 == puVar2) || (param_1 == puVar3)) || (param_1 == puVar4)) ||
     ((param_1 == puVar5 || (param_1 == DAT_000093e0)))) {
    param_1[0x10] = param_1[0x10] & 0xffffff00 | param_2[4];
  }
  param_1[9] = param_1[9] | 1;
  return;
}

/* 0x93F0 FUN_000093f0 */
void FUN_000093f0(int *param_1,byte *param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  iVar1 = *param_1;
  if ((((iVar1 != DAT_00009498) && (iVar1 != DAT_0000949c)) && (iVar1 != DAT_000094a0)) &&
     ((iVar1 != DAT_000094a4 && (iVar1 != DAT_000094a8)))) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  uVar2 = (uint)param_2[2];
  if (((uVar2 != 0) && ((uVar2 != 1 && (uVar2 != 2)))) && (uVar2 != 3)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (0xff < *(uint *)(param_2 + 4)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  uVar3 = (uint)param_2[9];
  if ((uVar3 != 0) && (uVar3 != 1)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  *(uint *)(iVar1 + 0x54) =
       (((*(uint *)(iVar1 + 0x54) & 0xfffff000 | (uint)*param_2 << 0xb | (uint)param_2[1] << 10 |
          uVar2 << 8 | *(uint *)(param_2 + 4)) & 0xffffefff | (uint)param_2[8] << 0xc) & 0xffffdfff
       | uVar3 << 0xd) & 0xffffbfff | (uint)param_2[10] << 0xe;
  *(undefined1 *)((int)param_1 + 0x1a) = 1;
  return;
}

/* 0x94AC FUN_000094ac */
void FUN_000094ac(int param_1,byte *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  *(uint *)(param_1 + 0x30) = *(uint *)(param_1 + 0x30) & 0xfffffffe;
  *(uint *)(param_1 + 0x28) = *(uint *)(param_1 + 0x28) & 0xffffff8f;
  *(uint *)(param_1 + 0x28) = *(uint *)(param_1 + 0x28) & 0xfffffffc;
  *(uint *)(param_1 + 0x28) = *(uint *)(param_1 + 0x28) & 0xffffff8f | (uint)*param_2 << 4;
  *(uint *)(param_1 + 0x30) = *(uint *)(param_1 + 0x30) & 0xfffffffd | (uint)param_2[8] << 1;
  iVar3 = DAT_00009580;
  iVar2 = DAT_0000957c;
  iVar1 = DAT_00009578;
  if ((((param_1 == DAT_00009578) || (param_1 == DAT_0000957c)) || (param_1 == DAT_00009580)) ||
     ((param_1 == DAT_00009584 || (param_1 == DAT_00009588)))) {
    uVar4 = (uint)param_2[9];
    if ((uVar4 != 0) && (uVar4 != 1)) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    *(uint *)(param_1 + 0x30) = *(uint *)(param_1 + 0x30) & 0xfffffff7 | uVar4 << 3;
    *(uint *)(param_1 + 0x30) = *(uint *)(param_1 + 0x30) & 0xfffffffb;
  }
  if (((param_1 == iVar1) || (param_1 == iVar2)) ||
     ((param_1 == iVar3 || ((param_1 == DAT_00009584 || (param_1 == DAT_00009588)))))) {
    if ((param_2[0xc] != 0) && (param_2[0xc] != 1)) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    uVar4 = (uint)param_2[0xb];
    if ((uVar4 != 0) && (uVar4 != 1)) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xfffffeff | uVar4 << 8;
    *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xfffffdff | (uint)param_2[0xc] << 9;
  }
  *(undefined4 *)(param_1 + 0x44) = *(undefined4 *)(param_2 + 4);
  return;
}

/* 0x958C FUN_0000958c */
void FUN_0000958c(int param_1,byte *param_2)

{
  uint uVar1;
  
  *(uint *)(param_1 + 0x30) = *(uint *)(param_1 + 0x30) & 0xffffffef;
  *(uint *)(param_1 + 0x28) = *(uint *)(param_1 + 0x28) & 0xffff8fff;
  *(uint *)(param_1 + 0x28) = *(uint *)(param_1 + 0x28) & 0xfffffcff;
  *(uint *)(param_1 + 0x28) = *(uint *)(param_1 + 0x28) & 0xffff8fff | (uint)*param_2 << 0xc;
  *(uint *)(param_1 + 0x30) = *(uint *)(param_1 + 0x30) & 0xffffffdf | (uint)param_2[8] << 5;
  if (param_1 == DAT_00009648) {
    uVar1 = (uint)param_2[9];
    if ((uVar1 != 0) && (uVar1 != 1)) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    *(uint *)(param_1 + 0x30) = *(uint *)(param_1 + 0x30) & 0xffffff7f | uVar1 << 7;
    *(uint *)(param_1 + 0x30) = *(uint *)(param_1 + 0x30) & 0xffffffbf;
  }
  else if ((((param_1 != DAT_0000964c) && (param_1 != DAT_00009650)) && (param_1 != DAT_00009654))
          && (param_1 != DAT_00009658)) goto LAB_0000963e;
  if ((param_2[0xc] != 0) && (param_2[0xc] != 1)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  uVar1 = (uint)param_2[0xb];
  if ((uVar1 != 0) && (uVar1 != 1)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xfffffbff | uVar1 << 10;
  *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xfffff7ff | (uint)param_2[0xc] << 0xb;
LAB_0000963e:
  *(undefined4 *)(param_1 + 0x48) = *(undefined4 *)(param_2 + 4);
  return;
}

/* 0x965C FUN_0000965c */
void FUN_0000965c(int param_1,byte *param_2)

{
  uint uVar1;
  
  *(uint *)(param_1 + 0x30) = *(uint *)(param_1 + 0x30) & 0xfffffeff;
  *(uint *)(param_1 + 0x2c) = *(uint *)(param_1 + 0x2c) & 0xffffff8f;
  *(uint *)(param_1 + 0x2c) = *(uint *)(param_1 + 0x2c) & 0xfffffffc;
  *(uint *)(param_1 + 0x2c) = *(uint *)(param_1 + 0x2c) & 0xffffff8f | (uint)*param_2 << 4;
  *(uint *)(param_1 + 0x30) = *(uint *)(param_1 + 0x30) & 0xfffffdff | (uint)param_2[8] << 9;
  if (param_1 == DAT_00009718) {
    uVar1 = (uint)param_2[9];
    if ((uVar1 != 0) && (uVar1 != 1)) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    *(uint *)(param_1 + 0x30) = *(uint *)(param_1 + 0x30) & 0xfffff7ff | uVar1 << 0xb;
    *(uint *)(param_1 + 0x30) = *(uint *)(param_1 + 0x30) & 0xfffffbff;
  }
  else if ((((param_1 != DAT_0000971c) && (param_1 != DAT_00009720)) && (param_1 != DAT_00009724))
          && (param_1 != DAT_00009728)) goto LAB_00009710;
  if ((param_2[0xc] != 0) && (param_2[0xc] != 1)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  uVar1 = (uint)param_2[0xb];
  if ((uVar1 != 0) && (uVar1 != 1)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xffffefff | uVar1 << 0xc;
  *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xffffdfff | (uint)param_2[0xc] << 0xd;
LAB_00009710:
  *(undefined4 *)(param_1 + 0x4c) = *(undefined4 *)(param_2 + 4);
  return;
}

/* 0x972C FUN_0000972c */
void FUN_0000972c(int param_1,byte *param_2)

{
  uint uVar1;
  
  *(uint *)(param_1 + 0x30) = *(uint *)(param_1 + 0x30) & 0xffffefff;
  *(uint *)(param_1 + 0x2c) = *(uint *)(param_1 + 0x2c) & 0xffff8fff;
  *(uint *)(param_1 + 0x2c) = *(uint *)(param_1 + 0x2c) & 0xfffffcff;
  *(uint *)(param_1 + 0x2c) = *(uint *)(param_1 + 0x2c) & 0xffff8fff | (uint)*param_2 << 0xc;
  *(uint *)(param_1 + 0x30) = *(uint *)(param_1 + 0x30) & 0xffffdfff | (uint)param_2[8] << 0xd;
  if ((((param_1 == DAT_000097ac) || (param_1 == DAT_000097b0)) || (param_1 == DAT_000097b4)) ||
     ((param_1 == DAT_000097b8 || (param_1 == DAT_000097bc)))) {
    uVar1 = (uint)param_2[0xb];
    if ((uVar1 != 0) && (uVar1 != 1)) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xffffbfff | uVar1 << 0xe;
  }
  *(undefined4 *)(param_1 + 0x50) = *(undefined4 *)(param_2 + 4);
  return;
}

/* 0x97C0 FUN_000097c0 */
undefined4 FUN_000097c0(int *param_1,char *param_2,int param_3)

{
  char cVar1;
  int iVar2;
  
  iVar2 = *param_1;
  if ((((((iVar2 != DAT_000098e8) ||
         ((((param_3 != 0 && (param_3 != 1)) && (param_3 != 2)) && (param_3 != 4)))) &&
        ((iVar2 != DAT_000098ec || ((param_3 != 0 && (param_3 != 1)))))) &&
       (((iVar2 != DAT_000098f0 || ((param_3 != 0 && (param_3 != 1)))) &&
        (((iVar2 != DAT_000098f4 || ((param_3 != 0 && (param_3 != 1)))) &&
         (((iVar2 != DAT_000098f8 || ((param_3 != 0 && (param_3 != 1)))) &&
          ((iVar2 != DAT_000098fc ||
           ((((param_3 != 0 && (param_3 != 1)) && (param_3 != 2)) && (param_3 != 4)))))))))))) &&
      ((iVar2 != DAT_00009900 ||
       (((param_3 != 0 && (param_3 != 1)) && ((param_3 != 2 && (param_3 != 4)))))))) &&
     (((iVar2 != DAT_00009904 ||
       (((param_3 != 0 && (param_3 != 1)) && ((param_3 != 2 && (param_3 != 4)))))) &&
      ((iVar2 != 0x40000000 ||
       ((((param_3 != 0 && (param_3 != 1)) && (param_3 != 2)) && (param_3 != 4)))))))) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  cVar1 = *param_2;
  if (((((cVar1 != '\0') && (cVar1 != '\x01')) &&
       ((cVar1 != '\x02' && ((cVar1 != '\x03' && (cVar1 != '\x05')))))) && (cVar1 != '\x04')) &&
     ((cVar1 != '\x06' && (cVar1 != '\a')))) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((param_2[8] != '\0') && (param_2[8] != '\x01')) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (*(char *)((int)param_1 + 0x19) != '\x01') {
    *(undefined1 *)((int)param_1 + 0x19) = 1;
    *(undefined1 *)((int)param_1 + 0x1a) = 2;
    if (param_3 == 0) {
      FUN_000094ac();
    }
    else if (param_3 == 1) {
      FUN_0000958c();
    }
    else if (param_3 == 2) {
      FUN_0000965c();
    }
    else if (param_3 == 4) {
      FUN_0000972c();
    }
    *(undefined1 *)((int)param_1 + 0x1a) = 1;
    *(undefined1 *)((int)param_1 + 0x19) = 0;
    return 0;
  }
  return 2;
}

/* 0x9908 FUN_00009908 */
void FUN_00009908(int *param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar2 = *param_1;
  if ((((iVar2 != DAT_00009a7c) && (iVar2 != DAT_00009a80)) && (iVar2 != DAT_00009a84)) &&
     (iVar2 != DAT_00009a88)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((param_1[1] == 0) || (DAT_00009a8c <= (uint)param_1[1])) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  cVar1 = (char)param_1[2];
  if (((cVar1 != '\x03') && (cVar1 != '\x02')) && ((cVar1 != '\x01' && (cVar1 != '\0')))) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((*(char *)((int)param_1 + 9) != '\0') && (*(char *)((int)param_1 + 9) != '\x01')) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  cVar1 = *(char *)((int)param_1 + 10);
  if (((cVar1 != '\0') && (cVar1 != '\x01')) && (cVar1 != '\x03')) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  cVar1 = *(char *)((int)param_1 + 0xb);
  if ((((cVar1 != '\0') && (cVar1 != '\x01')) &&
      ((cVar1 != '\x02' && ((cVar1 != '\x04' && (cVar1 != '\x05')))))) && (cVar1 != '\x03')) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (((char)param_1[3] != '\0') && ((char)param_1[3] != '\x01')) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  FUN_00009a94(param_1);
  *(uint *)(*param_1 + 0xc) = *(uint *)(*param_1 + 0xc) & 0xffffbfff;
  *(uint *)(*param_1 + 0xc) = *(uint *)(*param_1 + 0xc) & 0xffff7fff;
  *(uint *)(*param_1 + 0xc) = *(uint *)(*param_1 + 0xc) & 0xfffffffc | (uint)*(byte *)(param_1 + 2);
  *(uint *)(*param_1 + 0xc) =
       *(uint *)(*param_1 + 0xc) & 0xfffffffb | (uint)*(byte *)((int)param_1 + 9) << 2;
  iVar2 = *param_1;
  if (*(char *)((int)param_1 + 10) == '\0') {
    uVar4 = *(uint *)(iVar2 + 0xc) & 0xfffffff7;
  }
  else {
    *(uint *)(iVar2 + 0xc) = *(uint *)(iVar2 + 0xc) | 8;
    iVar2 = *param_1;
    uVar4 = *(uint *)(iVar2 + 0xc) | (uint)(*(byte *)((int)param_1 + 10) >> 1) << 4;
  }
  *(uint *)(iVar2 + 0xc) = uVar4;
  *(uint *)(*param_1 + 0x10) =
       *(uint *)(*param_1 + 0x10) & 0xfffffffb | (uint)*(byte *)(param_1 + 3) << 2;
  uVar3 = FUN_000000e8(((uint)param_1[1] >> 1) + *DAT_00009a90);
  *(undefined4 *)(*param_1 + 8) = uVar3;
  cVar1 = *(char *)((int)param_1 + 0xb);
  if (cVar1 == '\x01') {
    *(uint *)(*param_1 + 0x1c) = *(uint *)(*param_1 + 0x1c) | 1;
    goto LAB_00009a62;
  }
  if (cVar1 == '\x02') {
    iVar2 = *param_1;
    uVar4 = *(uint *)(iVar2 + 0x10) | 8;
  }
  else {
    if (cVar1 == '\x03') {
      *(uint *)(*param_1 + 0x14) = *(uint *)(*param_1 + 0x14) | 1;
      goto LAB_00009a62;
    }
    if (cVar1 != '\x04') {
      if (cVar1 == '\x05') {
        *(uint *)(*param_1 + 0x18) = *(uint *)(*param_1 + 0x18) | 1;
      }
      goto LAB_00009a62;
    }
    iVar2 = *param_1;
    uVar4 = *(uint *)(iVar2 + 0x10) | 0x10;
  }
  *(uint *)(iVar2 + 0x10) = uVar4;
LAB_00009a62:
  *(uint *)(*param_1 + 0xc) = *(uint *)(*param_1 + 0xc) | 0x4000;
  *(uint *)(*param_1 + 0xc) = *(uint *)(*param_1 + 0xc) | 0x8000;
  *(undefined1 *)((int)param_1 + 0x71) = 1;
  *(undefined1 *)((int)param_1 + 0x72) = 0;
  return;
}

/* 0x9A94 FUN_00009a94 */
void FUN_00009a94(int *param_1)

{
  int iVar1;
  
  iVar1 = *param_1;
  if ((((iVar1 != DAT_00009ae0) && (iVar1 != DAT_00009ae4)) && (iVar1 != DAT_00009ae8)) &&
     (iVar1 != DAT_00009aec)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  *(undefined4 *)(iVar1 + 8) = 0;
  *(undefined4 *)(*param_1 + 0xc) = 0;
  *(undefined4 *)(*param_1 + 0x10) = 0;
  *(undefined4 *)(*param_1 + 0x14) = 0;
  *(undefined4 *)(*param_1 + 0x18) = 0;
  *(undefined4 *)(*param_1 + 0x1c) = 0;
  *(undefined4 *)(*param_1 + 0x20) = 0;
  *(undefined4 *)(*param_1 + 0x30) = DAT_00009af0;
  *(undefined1 *)((int)param_1 + 0x72) = 0;
  *(undefined1 *)((int)param_1 + 0x71) = 0;
  *(undefined1 *)(param_1 + 0x1c) = 0;
  return;
}

/* 0x9AF4 FUN_00009af4 */
undefined2 FUN_00009af4(undefined2 param_1)

{
  short sVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  
  iVar3 = DAT_00009bfc;
  uVar5 = *(uint *)(DAT_00009bfc + 0x40);
  uVar4 = (uint)(*(int *)(DAT_00009bfc + 0x38) + *(int *)(DAT_00009bfc + 0x3c)) >> 1;
  sVar1 = *(short *)(DAT_00009bfc + 0xe);
  if (*(short *)(DAT_00009bfc + 0xc) == 0) {
    sVar2 = *(short *)(DAT_00009bfc + 8);
    if (sVar2 != 0) {
      if (sVar2 == 1) {
        if (sVar1 == 1) {
LAB_00009ba8:
          *(undefined2 *)(DAT_00009bfc + 0x30) = 1;
          goto LAB_00009bd4;
        }
        if (sVar1 == 3) {
LAB_00009ba0:
          *(uint *)(DAT_00009bfc + 0x38) = uVar4;
          if (uVar4 < uVar5) goto LAB_00009b70;
LAB_00009b74:
          param_1 = 2;
          goto LAB_00009b82;
        }
        if (sVar1 == 5) {
LAB_00009b98:
          *(uint *)(DAT_00009bfc + 0x38) = uVar4;
          if (uVar5 <= uVar4) goto LAB_00009b7c;
          goto LAB_00009b78;
        }
        if (sVar1 == 7) goto LAB_00009b80;
      }
      else if (sVar2 == 2) {
        if (sVar1 == 2) goto LAB_00009bd2;
        if (sVar1 == 3) goto LAB_00009bca;
        if (sVar1 == 6) goto LAB_00009bc2;
        if (sVar1 == 7) goto LAB_00009b7c;
      }
      else {
        if (sVar2 != 4) goto LAB_00009bd4;
        if (sVar1 == 4) goto LAB_00009b78;
        if (sVar1 == 5) goto LAB_00009bf2;
        if (sVar1 == 6) goto LAB_00009bea;
        if (sVar1 == 7) goto LAB_00009b70;
      }
LAB_00009bac:
      *(short *)(DAT_00009bfc + 0x30) = sVar1;
      goto LAB_00009bd4;
    }
  }
  else {
    sVar2 = *(short *)(DAT_00009bfc + 10);
    if (sVar2 == 3) {
      if (sVar1 == 0) {
LAB_00009b78:
        param_1 = 4;
      }
      else if (sVar1 == 1) {
LAB_00009bf2:
        *(uint *)(DAT_00009bfc + 0x38) = uVar4;
        if (uVar4 < uVar5) {
LAB_00009b7c:
          param_1 = 5;
        }
        else {
LAB_00009b5a:
          param_1 = 1;
        }
      }
      else {
        if (sVar1 != 2) {
          if (sVar1 == 3) goto LAB_00009b70;
          goto LAB_00009bac;
        }
LAB_00009bea:
        *(uint *)(DAT_00009bfc + 0x38) = uVar4;
        if (uVar4 < uVar5) goto LAB_00009b74;
LAB_00009b80:
        param_1 = 6;
      }
    }
    else if (sVar2 == 5) {
      if (sVar1 == 0) {
LAB_00009bd2:
        *(undefined2 *)(DAT_00009bfc + 0x30) = 2;
        goto LAB_00009bd4;
      }
      if (sVar1 != 1) {
        if (sVar1 == 4) {
LAB_00009bc2:
          *(uint *)(DAT_00009bfc + 0x38) = uVar4;
          if (uVar4 < uVar5) goto LAB_00009b80;
          goto LAB_00009b78;
        }
        if (sVar1 == 5) goto LAB_00009b7c;
        goto LAB_00009bac;
      }
LAB_00009bca:
      *(uint *)(DAT_00009bfc + 0x38) = uVar4;
      if (uVar4 < uVar5) goto LAB_00009b5a;
LAB_00009b70:
      param_1 = 3;
    }
    else {
      if (sVar2 == 6) {
        if (sVar1 == 0) goto LAB_00009ba8;
        if (sVar1 == 2) goto LAB_00009ba0;
        if (sVar1 == 4) goto LAB_00009b98;
        if (sVar1 == 6) goto LAB_00009b80;
        goto LAB_00009bac;
      }
      if (sVar2 != 7) goto LAB_00009bd4;
    }
  }
LAB_00009b82:
  *(undefined2 *)(iVar3 + 0x30) = param_1;
LAB_00009bd4:
  return *(undefined2 *)(iVar3 + 0x30);
}

/* 0x9C00 Runtime_Entry */
/* Contrat observé
 * Initialise les périphériques puis traite l'expiration et le redémarrage différé. Voir boucle_image_secondaire dans le C annoté.
 */

/* 0x9CC4 FUN_00009cc4 */
void FUN_00009cc4(uint param_1,uint param_2,int param_3)

{
  int iVar1;
  
  if ((param_3 != 0) && (param_3 != 1)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (3 < param_2) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  iVar1 = 1 << (param_1 & 0x1f);
  if (param_3 == 1) {
    FUN_00008304(param_1);
    if (-1 < (int)param_1) {
      DAT_00009d14[-0x20] = iVar1;
      *DAT_00009d18 = iVar1;
      return;
    }
  }
  else if (-1 < (int)param_1) {
    *DAT_00009d14 = iVar1;
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
  }
  return;
}

/* 0x9D1C FUN_00009d1c */
void FUN_00009d1c(int param_1,int param_2,int param_3)

{
  param_1 = param_2 * 0x10 + param_1;
  while (*(int *)(param_1 + 0x108) != param_3) {
    *(int *)(param_1 + 0x108) = param_3;
  }
  return;
}

/* 0x9D30 FUN_00009d30 */
/* Contrat observé
 * Vérifie l'état du contrôleur de mémoire non volatile au moment de la transition.
 */

/* 0x9D54 FUN_00009d54 */
/* Contrat observé
 * Transmet la demande d'effacement au contrôleur de mémoire non volatile.
 */

/* 0x9D8C FUN_00009d8c */
/* Contrat observé
 * Transmet la demande de programmation au contrôleur de mémoire non volatile.
 */

/* 0x9DF0 FUN_00009df0 */
/* Contrat observé
 * Configure la longueur d'un transfert du contrôleur de mémoire non volatile.
 */

/* 0x9E08 FUN_00009e08 */
/* Contrat observé
 * Prépare le contrôleur de mémoire non volatile pour l'opération demandée.
 */
