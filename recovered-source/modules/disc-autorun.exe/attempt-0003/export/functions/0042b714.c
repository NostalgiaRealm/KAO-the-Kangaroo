/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042b714 FUN_0042b714
 * Signature and identifiers may be inferred. Body: 0042b714-0042b732
 * Decompiler message: 
 */

void FUN_0042b714(int param_1,char param_2)

{
  if (param_2 != *(char *)(param_1 + 0x51)) {
    *(char *)(param_1 + 0x51) = param_2;
    FUN_0042ba00(param_1);
  }
  return;
}

