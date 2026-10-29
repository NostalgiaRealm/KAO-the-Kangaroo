/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043e344 FUN_0043e344
 * Signature and identifiers may be inferred. Body: 0043e344-0043e37d
 * Decompiler message: 
 */

void FUN_0043e344(int param_1,int param_2)

{
  undefined4 extraout_ECX;
  
  if (*(int *)(param_1 + 0x3c) != 0) {
    FUN_00438bd0(*(int *)(param_1 + 0x3c),*(int *)(param_1 + 0x38));
  }
  *(int *)(param_1 + 0x3c) = param_2;
  if (param_2 != 0) {
    FUN_00438c14(param_2,*(int *)(param_1 + 0x38));
    FUN_004143b4(*(int *)(param_1 + 0x3c),param_1,extraout_ECX);
  }
  FUN_0043dc0c(param_1);
  return;
}

