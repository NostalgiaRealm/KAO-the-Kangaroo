/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401eba thunk_FUN_004a4d50
 * Signature and identifiers may be inferred. Body: 00401eba-00401ebe
 * Decompiler message: 
 */

void thunk_FUN_004a4d50(void)

{
  uint uVar1;
  
  if (DAT_00628bd0 == 0) {
    if (DAT_00628bd4 != 0) {
      DAT_00628bd0 = 1;
      DAT_00628bc8 = DAT_00628bc4;
      return;
    }
    uVar1 = CallDLL();
    DAT_00628bd0 = 1;
    DAT_00628bc8 = (uVar1 >> 3) - DAT_00628bcc;
  }
  return;
}

