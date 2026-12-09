/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402f40 thunk_FUN_0044e140
 * Signature and identifiers may be inferred. Body: 00402f40-00402f44
 * Decompiler message: 
 */

void thunk_FUN_0044e140(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  char *pcVar5;
  undefined4 uStack_164;
  undefined4 uStack_160;
  byte abStack_134 [32];
  char acStack_114 [276];
  
  pcVar5 = acStack_114;
  for (iVar3 = 0x45; iVar3 != 0; iVar3 = iVar3 + -1) {
    pcVar5[0] = '\0';
    pcVar5[1] = '\0';
    pcVar5[2] = '\0';
    pcVar5[3] = '\0';
    pcVar5 = pcVar5 + 4;
  }
  if ((DAT_0055a7dc != (int *)0x0) && (DAT_0063551c != 0)) {
    do {
      iVar3 = (**(code **)(*DAT_0055a7dc + 0x24))(DAT_0055a7dc,0x100,acStack_114);
      if (iVar3 != -0x7ff8ffe2) break;
      iVar3 = (**(code **)(*DAT_0055a7dc + 0x1c))(DAT_0055a7dc);
      if (iVar3 < 0) {
        uVar2 = thunk_FUN_0044ecc0(iVar3);
        pcVar5 = s_bActive__i___DInput_keyboard_upd_004d3768;
        goto LAB_0044e1c0;
      }
    } while (iVar3 == -0x7ff8ffe2);
    if (iVar3 < 0) {
      uVar2 = thunk_FUN_0044ecc0(iVar3);
      pcVar5 = s_bActive__i___DInput_keyboard_upd_004d37e4;
LAB_0044e1c0:
      thunk_FUN_0042ec60(pcVar5,DAT_0063551c,iVar3,uVar2);
      thunk_FUN_0042ec60(s_DInput_keyboard_update_failed__004d37bc);
    }
  }
  thunk_FUN_0044e5a0(acStack_114);
  if ((DAT_0055a7e4 != (int *)0x0) &&
     (iVar3 = (**(code **)(*DAT_0055a7e4 + 100))(DAT_0055a7e4), iVar3 == 0)) {
    iVar3 = (**(code **)(*DAT_0055a7e4 + 0x24))(DAT_0055a7e4,0x50,&uStack_164);
    if (iVar3 == 0) {
      DAT_0055a7c8 = uStack_164;
      DAT_0055a7cc = uStack_160;
      iVar3 = 0;
      do {
        if ((abStack_134[iVar3] & 0x80) != 0) {
          acStack_114[iVar3 + 0x104] = '\x01';
        }
        iVar3 = iVar3 + 1;
      } while (iVar3 < 0x10);
    }
    else if (iVar3 == -0x7ff8ffe2) {
      if (DAT_0063551c == 0) {
        if (DAT_0055a7e4 != (int *)0x0) {
          (**(code **)(*DAT_0055a7e4 + 0x20))(DAT_0055a7e4);
        }
        if (DAT_0055a7dc != (int *)0x0) {
          (**(code **)(*DAT_0055a7dc + 0x20))(DAT_0055a7dc);
        }
        if (DAT_0055a7e0 != (int *)0x0) {
          (**(code **)(*DAT_0055a7e0 + 0x20))(DAT_0055a7e0);
        }
      }
      else {
        if (DAT_0055a7e4 != (int *)0x0) {
          (**(code **)(*DAT_0055a7e4 + 0x1c))(DAT_0055a7e4);
        }
        if (DAT_0055a7dc != (int *)0x0) {
          (**(code **)(*DAT_0055a7dc + 0x1c))(DAT_0055a7dc);
        }
        if (DAT_0055a7e0 != (int *)0x0) {
          (**(code **)(*DAT_0055a7e0 + 0x1c))(DAT_0055a7e0);
        }
      }
    }
  }
  iVar3 = 0;
  do {
    if ((*(char *)((int)&DAT_0055a6b4 + iVar3) == '\0') &&
       (iVar1 = iVar3, acStack_114[iVar3] != '\0')) break;
    iVar3 = iVar3 + 1;
    iVar1 = DAT_0055a6b0;
  } while (iVar3 < 0x114);
  DAT_0055a6b0 = iVar1;
  pcVar5 = acStack_114;
  puVar4 = &DAT_0055a6b4;
  for (iVar3 = 0x45; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = *(undefined4 *)pcVar5;
    pcVar5 = pcVar5 + 4;
    puVar4 = puVar4 + 1;
  }
  return;
}

