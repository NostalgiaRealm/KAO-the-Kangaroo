/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004c01b9 FUN_004c01b9
 * Signature and identifiers may be inferred. Body: 004c01b9-004c02c4
 * Decompiler message: 
 */

int FUN_004c01b9(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  code *pcVar6;
  undefined4 uVar7;
  
  if ((param_2 == 4) || (param_2 == 3)) {
LAB_004c0283:
    DAT_00647bbc = 0x16;
    param_2 = -1;
  }
  else {
    if ((param_1 == 2) || (param_1 == 0x15)) {
LAB_004c0239:
      if (DAT_00647e30 == 0) {
        uVar7 = 1;
        pcVar6 = explicit_registered_callback_004c02c5;
        iVar5 = CallDLL(explicit_registered_callback_004c02c5,1);
        if (iVar5 != 1) {
          DAT_00647bc0 = CallDLL(pcVar6,uVar7);
          goto LAB_004c0283;
        }
        DAT_00647e30 = 1;
      }
    }
    else {
      if ((param_1 != 0x16) && (param_1 != 0xf)) {
        if (((param_1 == 8) || ((param_1 == 4 || (param_1 == 0xb)))) &&
           (puVar4 = (undefined4 *)FUN_004c042a(param_1), puVar4 != (undefined4 *)0x0)) {
          iVar5 = puVar4[2];
          do {
            if (puVar4[1] != param_1) {
              return iVar5;
            }
            puVar4[2] = param_2;
            puVar4 = puVar4 + 3;
          } while (puVar4 < &DAT_004e31a0 + DAT_004e3220 * 3);
          return iVar5;
        }
        goto LAB_004c0283;
      }
      if (param_1 == 0x15) goto LAB_004c0239;
    }
    iVar3 = DAT_00647e2c;
    iVar2 = DAT_00647e28;
    iVar1 = DAT_00647e24;
    iVar5 = DAT_00647e20;
    if (param_1 == 2) {
      DAT_00647e20 = param_2;
      param_2 = iVar5;
    }
    else if (param_1 == 0xf) {
      DAT_00647e2c = param_2;
      param_2 = iVar3;
    }
    else if (param_1 == 0x15) {
      DAT_00647e24 = param_2;
      param_2 = iVar1;
    }
    else if (param_1 == 0x16) {
      DAT_00647e28 = param_2;
      param_2 = iVar2;
    }
  }
  return param_2;
}

