/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00444cc4 FUN_00444cc4
 * Signature and identifiers may be inferred. Body: 00444cc4-00444ce4
 * Decompiler message: 
 */

void FUN_00444cc4(int param_1,int *param_2,undefined4 param_3)

{
  *(int **)(param_1 + 0x248) = param_2;
  if (param_2 != (int *)0x0) {
    FUN_004143b4((int)param_2,param_1,param_3);
    FUN_0043c874(param_2,0);
  }
  return;
}

