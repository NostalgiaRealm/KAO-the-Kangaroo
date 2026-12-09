/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004ba3a4 FUN_004ba3a4
 * Signature and identifiers may be inferred. Body: 004ba3a4-004ba456
 * Decompiler message: 
 */

undefined4 FUN_004ba3a4(uint param_1)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = param_1;
  if (DAT_00648128 == 3) {
    if (param_1 < 0x3f9) {
      DAT_00648114 = param_1;
      return 1;
    }
  }
  else if (DAT_00648128 == 2) {
    uVar2 = param_1 + 0xf & 0xfffffff0;
    if (uVar2 < 0x781) {
      DAT_004e2eac = uVar2;
      return 1;
    }
  }
  else if ((DAT_00648128 == 1) && (param_1 != 0)) {
    FUN_004ba10b(&param_1);
    if ((byte)param_1 < 6) {
      uVar2 = uVar2 + 0xf & 0xfffffff0;
      if ((uVar2 < 0x781) && (iVar1 = FUN_004bb3c0(), iVar1 != 0)) {
        DAT_004e2eac = uVar2;
        DAT_00648128 = 2;
        return 1;
      }
    }
    else if ((uVar2 < 0x3f9) && (iVar1 = FUN_004ba457(uVar2), iVar1 != 0)) {
      DAT_00648114 = uVar2;
      DAT_00648128 = 3;
      return 1;
    }
  }
  return 0;
}

