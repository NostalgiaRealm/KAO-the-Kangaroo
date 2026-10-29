/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004255ec reviewed_launcher_004255ec
 * Signature and identifiers may be inferred. Body: 004255ec-0042560e
 * Decompiler message: 
 */

void reviewed_launcher_004255ec(int param_1,char *param_2)

{
  FUN_004311b8(param_1,param_2);
  if ((*param_2 == '\r') && (*(char *)(param_1 + 0x20f) == '\0')) {
    *param_2 = '\0';
  }
  return;
}

