/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004511d0 reviewed_launcher_004511d0
 * Signature and identifiers may be inferred. Body: 004511d0-004511e3
 * Decompiler message: 
 */

void reviewed_launcher_004511d0(int *param_1,char param_2)

{
  if (param_2 != (char)param_1[0x85]) {
    *(char *)(param_1 + 0x85) = param_2;
    FUN_0042c798(param_1);
  }
  return;
}

