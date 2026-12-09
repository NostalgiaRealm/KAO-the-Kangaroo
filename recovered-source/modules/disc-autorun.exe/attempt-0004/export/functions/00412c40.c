/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00412c40 FUN_00412c40
 * Signature and identifiers may be inferred. Body: 00412c40-00412c7e
 * Decompiler message: 
 */

void FUN_00412c40(int param_1,undefined4 param_2,uint param_3)

{
  uint uVar1;
  uint extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 local_14 [4];
  
  uVar1 = FUN_00413c2c(param_1,param_2,param_3);
  if ((char)uVar1 == '\x05') {
    FUN_00412488(param_1,local_14,10);
  }
  else {
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + -1;
    FUN_00412e4c(param_1,extraout_EDX,extraout_ECX);
  }
  return;
}

