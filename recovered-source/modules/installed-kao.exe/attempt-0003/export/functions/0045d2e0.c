/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0045d2e0 thunk_FUN_00406fb0
 * Signature and identifiers may be inferred. Body: 0045d2e0-0045d2e4
 * Decompiler message: 
 */

void thunk_FUN_00406fb0(void)

{
  if (DAT_005ccf78 != 0) {
    (**(code **)(*DAT_0050bdc8 + 0x3c))(DAT_0050bdc8,0xffffd8f0);
    if (DAT_005ccf7c == 2) {
      (**(code **)(*DAT_004e4c94 + 0x3c))(DAT_004e4c94,0xffffd8f0);
    }
    if (DAT_005ccf78 != 0) {
      (**(code **)(*DAT_0050bdc8 + 0x48))(DAT_0050bdc8);
      if (DAT_005ccf7c == 2) {
        (**(code **)(*DAT_004e4c94 + 0x48))(DAT_004e4c94);
      }
      DAT_004e4c9c = 1;
    }
  }
  return;
}

