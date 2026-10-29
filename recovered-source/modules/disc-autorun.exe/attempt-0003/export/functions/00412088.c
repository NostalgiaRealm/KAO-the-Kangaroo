/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00412088 FUN_00412088
 * Signature and identifiers may be inferred. Body: 00412088-004120aa
 * Decompiler message: 
 */

void FUN_00412088(int param_1,undefined4 param_2,uint param_3)

{
  uint uVar1;
  uint extraout_ECX;
  undefined4 extraout_EDX;
  
  uVar1 = FUN_00413c2c(param_1,param_2,param_3);
  if ((char)param_2 != (char)uVar1) {
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + -1;
    FUN_00413d8c(param_1,extraout_EDX,extraout_ECX);
    FUN_0041201c();
  }
  return;
}

