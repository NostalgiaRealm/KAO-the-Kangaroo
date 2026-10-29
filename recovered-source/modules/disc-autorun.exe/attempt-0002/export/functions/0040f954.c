/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040f954 FUN_0040f954
 * Signature and identifiers may be inferred. Body: 0040f954-0040f9ab
 * Decompiler message: 
 */

void FUN_0040f954(int *param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  
  if (param_3 != param_2) {
    if ((param_3 < 0) || (param_1[2] <= param_3)) {
      FUN_0040f7ec(*param_1,(undefined4 *)PTR_PTR_0047ccf8,param_3);
    }
    uVar1 = FUN_0040f860(param_1,param_2);
    *(undefined4 *)(param_1[1] + param_2 * 4) = 0;
    FUN_0040f750(param_1,param_2);
    FUN_0040f8dc(param_1,param_3,0);
    *(undefined4 *)(param_1[1] + param_3 * 4) = uVar1;
  }
  return;
}

