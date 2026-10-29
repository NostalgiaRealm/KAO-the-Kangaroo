/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0043def0 FUN_0043def0
 * Signature and identifiers may be inferred. Body: 0043def0-0043df21
 * Decompiler message: 
 */

undefined4 FUN_0043def0(int param_1,int param_2)

{
  if (param_2 < 0x100) {
    if (param_2 < 0) {
      param_2 = 0;
    }
  }
  else {
    param_2 = 0xff;
  }
  *(int *)(param_1 * 0x200 + 0x108 + DAT_0063573c) = param_2;
  return 1;
}

