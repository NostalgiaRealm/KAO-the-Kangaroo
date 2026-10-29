/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b7ba5 FUN_004b7ba5
 * Signature and identifiers may be inferred. Body: 004b7ba5-004b7bdb
 * Decompiler message: 
 */

uint FUN_004b7ba5(uint param_1)

{
  uint uVar1;
  
  if (DAT_004e0afc < 2) {
    uVar1 = (byte)PTR_DAT_004e08f0[param_1 * 2] & 4;
  }
  else {
    uVar1 = FUN_004b6f3b(param_1,4);
  }
  if (uVar1 == 0) {
    param_1 = (param_1 & 0xffffffdf) - 7;
  }
  return param_1;
}

