/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401398 thunk_FUN_0049f7a0
 * Signature and identifiers may be inferred. Body: 00401398-0040139c
 * Decompiler message: 
 */

void thunk_FUN_0049f7a0(int param_1,undefined4 param_2,int param_3)

{
  if (param_3 != 0) {
    thunk_FUN_004390e0(param_1,param_2);
  }
  if (DAT_005e3564 == 0) {
    *(undefined4 *)(&DAT_005e7d88 + param_1 * 0x54) = param_2;
  }
  return;
}

