/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042ee6c FUN_0042ee6c
 * Signature and identifiers may be inferred. Body: 0042ee6c-0042ee88
 * Decompiler message: 
 */

void FUN_0042ee6c(int *param_1)

{
  *(short *)(param_1 + 0x48) = (short)param_1[0x48] + -1;
  if (((short)param_1[0x48] == 0) && ((*(byte *)(param_1 + 0x11) & 0x10) != 0)) {
    FUN_0042ee8c(param_1);
  }
  return;
}

