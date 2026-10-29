/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043549c FUN_0043549c
 * Signature and identifiers may be inferred. Body: 0043549c-004354cd
 * Decompiler message: 
 */

void FUN_0043549c(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  if ((int *)param_1[3] != (int *)0x0) {
    uVar1 = param_4;
    FUN_0043549c((int *)param_1[3],param_4,param_3,param_4);
    param_3 = uVar1;
  }
  if ((int *)param_1[2] != (int *)0x0) {
    FUN_0043549c((int *)param_1[2],param_4,param_3,param_4);
  }
  FUN_00402e44(param_1);
  return;
}

