/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004ba280 FUN_004ba280
 * Signature and identifiers may be inferred. Body: 004ba280-004ba2dc
 * Decompiler message: 
 */

undefined4 FUN_004ba280(int param_1)

{
  int iVar1;
  
  DAT_00648118 = CallDLL(param_1 == 0,0x1000,0);
  if (DAT_00648118 != 0) {
    DAT_00648128 = FUN_004ba138();
    if (DAT_00648128 == 3) {
      iVar1 = FUN_004ba457(0x3f8);
    }
    else {
      if (DAT_00648128 != 2) {
        return 1;
      }
      iVar1 = FUN_004bb3c0();
    }
    if (iVar1 != 0) {
      return 1;
    }
    CallDLL(DAT_00648118);
  }
  return 0;
}

