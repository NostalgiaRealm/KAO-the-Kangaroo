/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0045d330 thunk_FUN_00407040
 * Signature and identifiers may be inferred. Body: 0045d330-0045d334
 * Decompiler message: 
 */

void thunk_FUN_00407040(void)

{
  undefined4 uVar1;
  
  if (DAT_005ccf78 != 0) {
    (**(code **)(*DAT_0050bdc8 + 0x30))(DAT_0050bdc8,0,0,1);
    if (DAT_005ccf7c == 2) {
      (**(code **)(*DAT_004e4c94 + 0x30))(DAT_004e4c94,0,0,1);
    }
    uVar1 = __ftol();
    if (DAT_005ccf78 != 0) {
      (**(code **)(*DAT_0050bdc8 + 0x3c))(DAT_0050bdc8,uVar1);
      if (DAT_005ccf7c == 2) {
        (**(code **)(*DAT_004e4c94 + 0x3c))(DAT_004e4c94,uVar1);
      }
    }
    DAT_004e4c9c = 0;
  }
  return;
}

