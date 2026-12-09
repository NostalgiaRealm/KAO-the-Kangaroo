/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004a4e30 reviewed_ilt_target_004a4e30
 * Signature and identifiers may be inferred. Body: 004a4e30-004a4ecc
 * Decompiler message: 
 */

void reviewed_ilt_target_004a4e30(int param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_00628bc4;
  if (param_1 == 0) {
    DAT_00628bd4 = 0;
    if (DAT_00628bd0 != 0) {
      DAT_00628bc8 = DAT_00628bc4;
      return;
    }
    uVar2 = CallDLL();
    DAT_00628bcc = (uVar2 >> 3) - iVar1;
    return;
  }
  if (DAT_00628bd4 != 0) {
    DAT_00628bd4 = 1;
    return;
  }
  if (DAT_00628bd0 != 0) {
    DAT_00628bd4 = 1;
    DAT_00628bc4 = DAT_00628bc8;
    return;
  }
  uVar2 = CallDLL();
  DAT_00628bd4 = 1;
  DAT_00628bc4 = (uVar2 >> 3) - DAT_00628bcc;
  return;
}

