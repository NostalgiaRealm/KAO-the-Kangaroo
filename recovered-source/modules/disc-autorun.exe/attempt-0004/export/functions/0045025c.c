/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045025c FUN_0045025c
 * Signature and identifiers may be inferred. Body: 0045025c-00450284
 * Decompiler message: 
 */

uint FUN_0045025c(int *param_1,int *param_2,int param_3)

{
  uint uVar1;
  
  uVar1 = FUN_0045021c(param_1);
  FUN_00438270(param_1,uVar1,param_2,param_3);
  param_1[0x1f] = param_1[0x1f] + 1;
  return uVar1;
}

