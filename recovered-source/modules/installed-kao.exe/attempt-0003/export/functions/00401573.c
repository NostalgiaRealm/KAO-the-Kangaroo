/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401573 thunk_FUN_0049ebf0
 * Signature and identifiers may be inferred. Body: 00401573-00401577
 * Decompiler message: 
 */

void thunk_FUN_0049ebf0(int param_1,int param_2,int param_3)

{
  if (param_3 != 0) {
    thunk_FUN_00438bf0(param_1,param_2);
  }
  if (DAT_005e3564 == 0) {
    *(uint *)(&DAT_005e7d68 + param_1 * 0x54) = *(uint *)(&DAT_005e7d68 + param_1 * 0x54) | 8;
    if (param_2 != 0) {
      *(undefined4 *)(&DAT_005e7d7c + param_1 * 0x54) = 0;
    }
  }
  return;
}

