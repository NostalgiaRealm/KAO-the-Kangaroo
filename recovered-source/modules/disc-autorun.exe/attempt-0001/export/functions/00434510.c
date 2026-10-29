/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00434510 FUN_00434510
 * Signature and identifiers may be inferred. Body: 00434510-00434523
 * Decompiler message: 
 */

void FUN_00434510(int param_1)

{
  *(int *)(param_1 + 0x6c) = *(int *)(param_1 + 0x6c) + -1;
  if (*(int *)(param_1 + 0x6c) < 1) {
    *(undefined4 *)(param_1 + 0x6c) = 0;
    FUN_00435cf0(param_1);
  }
  return;
}

