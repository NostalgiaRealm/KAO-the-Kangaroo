/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045898c FUN_0045898c
 * Signature and identifiers may be inferred. Body: 0045898c-0045899f
 * Decompiler message: 
 */

void FUN_0045898c(int param_1,char param_2)

{
  if (param_2 != *(char *)(param_1 + 0x218)) {
    *(char *)(param_1 + 0x218) = param_2;
    FUN_0042f944(param_1);
  }
  return;
}

