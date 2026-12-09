/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00456b80 gap_routine_00456b80
 * Signature and identifiers may be inferred. Body: 00456b80-00456b93
 * Decompiler message: 
 */

void gap_routine_00456b80(int param_1,char param_2)

{
  if (param_2 != *(char *)(param_1 + 0x1f1)) {
    *(char *)(param_1 + 0x1f1) = param_2;
    FUN_0042f944(param_1);
  }
  return;
}

