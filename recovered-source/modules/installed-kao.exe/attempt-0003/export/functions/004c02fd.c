/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004c02fd FUN_004c02fd
 * Signature and identifiers may be inferred. Body: 004c02fd-004c0429
 * Decompiler message: 
 */

undefined4 FUN_004c02fd(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  code *pcVar6;
  
  iVar2 = param_1;
  if (param_1 == 2) {
    puVar3 = &DAT_00647e20;
    pcVar6 = DAT_00647e20;
  }
  else if (((param_1 == 4) || (param_1 == 8)) || (param_1 == 0xb)) {
    iVar4 = FUN_004c042a(param_1);
    pcVar6 = *(code **)(iVar4 + 8);
    puVar3 = (undefined4 *)(iVar4 + 8);
  }
  else if (param_1 == 0xf) {
    puVar3 = &DAT_00647e2c;
    pcVar6 = DAT_00647e2c;
  }
  else if (param_1 == 0x15) {
    puVar3 = &DAT_00647e24;
    pcVar6 = DAT_00647e24;
  }
  else {
    if (param_1 != 0x16) {
      return 0xffffffff;
    }
    puVar3 = &DAT_00647e28;
    pcVar6 = DAT_00647e28;
  }
  iVar1 = DAT_00647cc0;
  iVar4 = DAT_004e3224;
  if (pcVar6 == (code *)0x1) {
    return 0;
  }
  if (pcVar6 == (code *)0x0) {
                    /* WARNING: Subroutine does not return */
    __exit(3);
  }
  if (((param_1 == 8) || (param_1 == 0xb)) || (iVar5 = param_1, param_1 == 4)) {
    DAT_00647cc0 = 0;
    iVar5 = iVar1;
    if (param_1 == 8) {
      DAT_004e3224 = 0x8c;
      param_1 = iVar4;
      goto LAB_004c03c1;
    }
LAB_004c03ed:
    *puVar3 = 0;
    if (iVar2 != 8) {
      (*pcVar6)(iVar2);
      if ((iVar2 != 0xb) && (iVar2 != 4)) {
        return 0;
      }
      goto LAB_004c0410;
    }
  }
  else {
LAB_004c03c1:
    if (iVar2 != 8) goto LAB_004c03ed;
    if (DAT_004e3218 < DAT_004e321c + DAT_004e3218) {
      iVar4 = (DAT_004e321c + DAT_004e3218) - DAT_004e3218;
      puVar3 = (undefined4 *)(DAT_004e3218 * 0xc + 0x4e31a8);
      do {
        *puVar3 = 0;
        puVar3 = puVar3 + 3;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
  }
  (*pcVar6)(8,DAT_004e3224);
LAB_004c0410:
  if (iVar2 == 8) {
    DAT_004e3224 = param_1;
  }
  DAT_00647cc0 = iVar5;
  return 0;
}

