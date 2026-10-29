/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00437260 FUN_00437260
 * Signature and identifiers may be inferred. Body: 00437260-00437292
 * Decompiler message: 
 */

void FUN_00437260(int param_1,int param_2)

{
  undefined4 extraout_ECX;
  
  if (*(int *)(param_1 + 0x2c) != 0) {
    FUN_00438bd0(*(int *)(param_1 + 0x2c),*(int *)(param_1 + 0x28));
  }
  *(int *)(param_1 + 0x2c) = param_2;
  if (param_2 != 0) {
    FUN_00438c14(param_2,*(int *)(param_1 + 0x28));
    FUN_004143b4(*(int *)(param_1 + 0x2c),param_1,extraout_ECX);
  }
  return;
}

