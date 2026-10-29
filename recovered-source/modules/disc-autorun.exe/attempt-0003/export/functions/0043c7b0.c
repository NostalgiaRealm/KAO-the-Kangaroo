/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043c7b0 FUN_0043c7b0
 * Signature and identifiers may be inferred. Body: 0043c7b0-0043c7d7
 * Decompiler message: 
 */

void FUN_0043c7b0(int *param_1,uint *param_2)

{
  undefined1 in_ZF;
  
  FUN_00403e78((uint *)param_1[9],param_2);
  if (!(bool)in_ZF) {
    FUN_00403b3c(param_1 + 9,param_2);
    (**(code **)(*param_1 + 0x38))(param_1,1);
  }
  return;
}

