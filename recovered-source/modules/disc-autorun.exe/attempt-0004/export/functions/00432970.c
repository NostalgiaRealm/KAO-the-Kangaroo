/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00432970 FUN_00432970
 * Signature and identifiers may be inferred. Body: 00432970-004329af
 * Decompiler message: 
 */

void FUN_00432970(undefined4 param_1,int *param_2,int param_3)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00402fbc(param_2,(int)&LAB_00428794);
  if ((char)uVar1 != '\0') {
    FUN_0043207c((int)param_2,param_3);
    return;
  }
  uVar1 = FUN_00402fbc(param_2,(int)&PTR_FUN_00428278);
  if ((char)uVar1 != '\0') {
    FUN_0042c510(param_2,param_3);
  }
  return;
}

