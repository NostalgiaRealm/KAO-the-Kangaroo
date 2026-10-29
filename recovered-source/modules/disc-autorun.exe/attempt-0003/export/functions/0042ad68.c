/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042ad68 FUN_0042ad68
 * Signature and identifiers may be inferred. Body: 0042ad68-0042ad8c
 * Decompiler message: 
 */

void FUN_0042ad68(int *param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  
  if (*param_1 == 0) {
    iVar1 = FUN_00402e14((int *)&PTR_reviewed_launcher_0040f888_0040e1e8,'\x01',param_3);
    *param_1 = iVar1;
  }
  FUN_0040f704((int *)*param_1,param_2);
  return;
}

