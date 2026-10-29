/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401528 thunk_FUN_0043d9d0
 * Signature and identifiers may be inferred. Body: 00401528-0040152c
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043d9d0(int param_1,int param_2)

{
  if (param_2 < 0x100) {
    if (param_2 < -1) {
      param_2 = -1;
    }
  }
  else {
    param_2 = 0xff;
  }
  *(int *)(param_1 * 0x200 + 0x108 + DAT_00635744) = param_2;
  return 1;
}

