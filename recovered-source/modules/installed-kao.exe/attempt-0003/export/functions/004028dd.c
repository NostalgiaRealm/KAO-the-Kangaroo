/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004028dd thunk_FUN_004a4cf0
 * Signature and identifiers may be inferred. Body: 004028dd-004028e1
 * Decompiler message: 
 */

void thunk_FUN_004a4cf0(int param_1)

{
  uint uVar1;
  
  if (DAT_00628bd0 != 0) {
    DAT_00628bc8 = param_1;
    return;
  }
  uVar1 = CallDLL();
  DAT_00628bcc = (uVar1 >> 3) - param_1;
  return;
}

