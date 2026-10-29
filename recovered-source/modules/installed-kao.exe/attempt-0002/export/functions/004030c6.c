/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004030c6 thunk_FUN_0049eae0
 * Signature and identifiers may be inferred. Body: 004030c6-004030ca
 * Decompiler message: 
 */

void thunk_FUN_0049eae0(int param_1,undefined4 *param_2,undefined4 *param_3,int param_4)

{
  if (param_4 != 0) {
    thunk_FUN_00438d00(param_1,param_2,param_3);
  }
  if (DAT_005e3564 == 0) {
    param_1 = param_1 * 0x54;
    *(undefined4 *)(&DAT_005e7d48 + param_1) = *param_2;
    *(undefined4 *)(&DAT_005e7d4c + param_1) = param_2[1];
    *(undefined4 *)(&DAT_005e7d50 + param_1) = param_2[2];
    *(undefined4 *)(&DAT_005e7d54 + param_1) = *param_3;
    *(undefined4 *)(&DAT_005e7d58 + param_1) = param_3[1];
    *(undefined4 *)(&DAT_005e7d5c + param_1) = param_3[2];
  }
  return;
}

