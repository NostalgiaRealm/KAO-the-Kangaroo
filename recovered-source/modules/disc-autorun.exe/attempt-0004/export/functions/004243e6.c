/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004243e6 gap_routine_004243e6
 * Signature and identifiers may be inferred. Body: 004243e6-004243fb
 * Decompiler message: 
 */

void gap_routine_004243e6(int *param_1,char param_2)

{
  if (param_2 != (char)param_1[0x4b]) {
    *(char *)(param_1 + 0x4b) = param_2;
    (**(code **)(*param_1 + 0x74))();
  }
  return;
}

