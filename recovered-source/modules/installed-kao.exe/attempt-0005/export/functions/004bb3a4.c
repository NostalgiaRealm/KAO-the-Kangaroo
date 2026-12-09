/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bb3a4 gap_routine_004bb3a4
 * Signature and identifiers may be inferred. Body: 004bb3a4-004bb3bf
 * Decompiler message: 
 */

undefined4 gap_routine_004bb3a4(int param_1)

{
  uint uVar1;
  
  uVar1 = param_1 + 0xfU & 0xfffffff0;
  if (uVar1 < 0x781) {
    DAT_004e2eac = uVar1;
    return 1;
  }
  return 0;
}

