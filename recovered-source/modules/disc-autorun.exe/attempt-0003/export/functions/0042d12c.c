/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042d12c FUN_0042d12c
 * Signature and identifiers may be inferred. Body: 0042d12c-0042d15b
 * Decompiler message: 
 */

undefined4 FUN_0042d12c(int *param_1,int *param_2,int *param_3)

{
  undefined4 uVar1;
  
  uVar1 = (**(code **)(*param_1 + 0x30))(param_1,param_2,param_3);
  if ((char)uVar1 != '\0') {
    FUN_0042d18c(param_1,param_2,param_3);
  }
  return uVar1;
}

