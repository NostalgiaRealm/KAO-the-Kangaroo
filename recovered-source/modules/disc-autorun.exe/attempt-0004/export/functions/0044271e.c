/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044271e gap_routine_0044271e
 * Signature and identifiers may be inferred. Body: 0044271e-00442738
 * Decompiler message: 
 */

void gap_routine_0044271e(int param_1,int param_2)

{
  if (param_2 != *(int *)(param_1 + 0x28)) {
    *(int *)(param_1 + 0x28) = param_2;
    *(undefined1 *)(param_1 + 0x2c) = 0;
    *(undefined1 *)(param_1 + 0x44) = 1;
    FUN_00442da8(*(int *)(param_1 + 4));
  }
  return;
}

