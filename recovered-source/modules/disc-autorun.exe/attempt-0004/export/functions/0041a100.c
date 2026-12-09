/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041a100 reviewed_launcher_0041a100
 * Signature and identifiers may be inferred. Body: 0041a100-0041a15a
 * Decompiler message: 
 */

void reviewed_launcher_0041a100(int *param_1,int *param_2)

{
  undefined4 uVar1;
  
  if (param_2 == (int *)0x0) {
    FUN_00419f1c(param_1,(undefined4 *)0x0);
    return;
  }
  uVar1 = FUN_00402fbc(param_2,(int)&PTR_reviewed_launcher_00419e6c_00415d94);
  if ((char)uVar1 == '\0') {
    uVar1 = FUN_00402fbc(param_2,(int)&PTR_FUN_00415cb0);
    if ((char)uVar1 == '\0') {
      FUN_0040fe70(param_1,param_2);
    }
    else {
      FUN_00419f1c(param_1,param_2);
    }
  }
  else {
    FUN_00419f1c(param_1,(undefined4 *)param_2[1]);
  }
  return;
}

