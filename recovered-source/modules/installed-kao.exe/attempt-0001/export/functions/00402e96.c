/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402e96 thunk_FUN_004a4cb0
 * Signature and identifiers may be inferred. Body: 00402e96-00402e9a
 * Decompiler message: 
 */

int thunk_FUN_004a4cb0(void)

{
  uint uVar1;
  
  if (DAT_00628bd4 != 0) {
    return DAT_00628bc4;
  }
  if (DAT_00628bd0 != 0) {
    return DAT_00628bc8;
  }
  uVar1 = CallDLL();
  return (uVar1 >> 3) - DAT_00628bcc;
}

