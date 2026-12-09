/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401799 thunk_FUN_0049f750
 * Signature and identifiers may be inferred. Body: 00401799-0040179d
 * Decompiler message: 
 */

void thunk_FUN_0049f750(int param_1,undefined4 param_2,int param_3)

{
  if (param_3 != 0) {
    thunk_FUN_00439200(param_1,param_2);
  }
  if (DAT_005e3564 == 0) {
    *(undefined4 *)(&DAT_005e7d84 + param_1 * 0x54) = param_2;
  }
  return;
}

