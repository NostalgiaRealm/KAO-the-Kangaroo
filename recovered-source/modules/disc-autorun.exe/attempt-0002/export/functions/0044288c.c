/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044288c FUN_0044288c
 * Signature and identifiers may be inferred. Body: 0044288c-004428a2
 * Decompiler message: 
 */

void FUN_0044288c(int param_1,int param_2)

{
  *(int *)(param_1 + 0x10) = param_2;
  if (param_2 < 0) {
    *(undefined4 *)(param_1 + 0x10) = 0;
  }
  FUN_00442da8(*(int *)(param_1 + 4));
  return;
}

