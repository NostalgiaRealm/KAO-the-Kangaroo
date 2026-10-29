/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00450590 FUN_00450590
 * Signature and identifiers may be inferred. Body: 00450590-004505b5
 * Decompiler message: 
 */

void FUN_00450590(int param_1,char param_2)

{
  if ((param_2 != *(char *)(param_1 + 0x20)) && (param_2 != '\0')) {
    FUN_004504a0(param_1);
    *(char *)(param_1 + 0x20) = param_2;
    FUN_004504e8(param_1,*(int **)(param_1 + 4));
  }
  return;
}

