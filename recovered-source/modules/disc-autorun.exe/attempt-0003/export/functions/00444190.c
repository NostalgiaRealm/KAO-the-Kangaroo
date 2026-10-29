/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00444190 FUN_00444190
 * Signature and identifiers may be inferred. Body: 00444190-004441ba
 * Decompiler message: 
 */

void FUN_00444190(int *param_1,int param_2)

{
  if ((*(byte *)(param_1 + 0x11) & 8) != 0) {
    param_1[0x95] = param_2;
    *(byte *)(param_1 + 0x22) = *(byte *)(param_1 + 0x22) | 8;
    return;
  }
  FUN_0042bd7c(param_1,param_2);
  return;
}

