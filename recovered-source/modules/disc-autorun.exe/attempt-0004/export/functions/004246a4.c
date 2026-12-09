/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004246a4 FUN_004246a4
 * Signature and identifiers may be inferred. Body: 004246a4-004246c4
 * Decompiler message: 
 */

void FUN_004246a4(int *param_1,char param_2)

{
  if (param_2 != (char)param_1[0x7d]) {
    *(char *)(param_1 + 0x7d) = param_2;
    FUN_00424c9c(param_1);
    FUN_0042f944((int)param_1);
  }
  return;
}

