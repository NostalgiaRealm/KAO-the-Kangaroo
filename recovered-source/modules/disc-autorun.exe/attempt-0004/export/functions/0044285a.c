/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044285a gap_routine_0044285a
 * Signature and identifiers may be inferred. Body: 0044285a-00442870
 * Decompiler message: 
 */

void gap_routine_0044285a(int param_1,char param_2)

{
  if (param_2 != *(char *)(param_1 + 0x34)) {
    *(char *)(param_1 + 0x34) = param_2;
    *(undefined1 *)(param_1 + 0x44) = 1;
    FUN_00442da8(*(int *)(param_1 + 4));
  }
  return;
}

