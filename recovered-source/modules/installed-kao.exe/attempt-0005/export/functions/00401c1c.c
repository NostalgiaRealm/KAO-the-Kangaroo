/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401c1c thunk_FUN_004aa3b0
 * Signature and identifiers may be inferred. Body: 00401c1c-00401c20
 * Decompiler message: 
 */

void thunk_FUN_004aa3b0(int param_1)

{
  uint uVar1;
  int iVar2;
  
  if (param_1 == 0) {
    (*DAT_005ccda8)(2,7);
  }
  thunk_FUN_004a9820(param_1);
  thunk_FUN_004a9390(param_1);
  thunk_FUN_004a9a80(param_1);
  uVar1 = 0;
  if (DAT_00635750 != 0) {
    iVar2 = 0;
    do {
      if (*(int *)(DAT_00635754 + iVar2 + 0x5c) != 0) {
        FUN_004aa480(DAT_00635754 + iVar2,param_1);
      }
      uVar1 = uVar1 + 1;
      iVar2 = iVar2 + 0x200;
    } while (uVar1 < DAT_00635750);
  }
  (*DAT_005ccda8)(4,1);
  if (param_1 == 0) {
    if (DAT_00632cc0 != 0) {
      thunk_FUN_0044d300();
    }
    if (DAT_00632cb8 != 0) {
      thunk_FUN_004a9eb0();
      thunk_FUN_00409400();
      return;
    }
  }
  return;
}

