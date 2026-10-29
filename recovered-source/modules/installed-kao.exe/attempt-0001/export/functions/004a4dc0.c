/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004a4dc0 FUN_004a4dc0
 * Signature and identifiers may be inferred. Body: 004a4dc0-004a4de9
 * Decompiler message: 
 */

void FUN_004a4dc0(void)

{
  uint uVar1;
  
  if (DAT_00628bd0 != 0) {
    uVar1 = CallDLL();
    DAT_00628bd0 = 0;
    DAT_00628bcc = (uVar1 >> 3) - DAT_00628bc8;
  }
  return;
}

