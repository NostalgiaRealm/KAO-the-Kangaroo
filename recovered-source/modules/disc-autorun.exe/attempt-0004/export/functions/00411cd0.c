/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00411cd0 FUN_00411cd0
 * Signature and identifiers may be inferred. Body: 00411cd0-00411d14
 * Decompiler message: 
 */

void FUN_00411cd0(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  
  iVar1 = FUN_0040f8bc(*(int *)(param_4 + -4),param_1);
  if (iVar1 != -1) {
    FUN_0040f750(*(int **)(param_4 + -4),iVar1);
  }
  iVar1 = FUN_0040f8bc(*(int *)(param_4 + -8),param_1);
  if (iVar1 < 0) {
    FUN_0040f704(*(int **)(param_4 + -8),param_1);
  }
  return;
}

