/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00454ee0 gap_routine_00454ee0
 * Signature and identifiers may be inferred. Body: 00454ee0-00454efd
 * Decompiler message: 
 */

void gap_routine_00454ee0(int param_1,char param_2)

{
  if (param_2 != *(char *)(param_1 + 0x20c)) {
    *(char *)(param_1 + 0x20c) = param_2;
    if (param_2 != '\0') {
      *(char *)(param_1 + 0x200) = param_2;
    }
    FUN_0042f944(param_1);
  }
  return;
}

