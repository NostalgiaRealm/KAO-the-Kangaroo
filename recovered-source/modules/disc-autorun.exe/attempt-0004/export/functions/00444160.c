/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00444160 FUN_00444160
 * Signature and identifiers may be inferred. Body: 00444160-0044418a
 * Decompiler message: 
 */

void FUN_00444160(int *param_1,int param_2)

{
  if ((*(byte *)(param_1 + 0x11) & 8) != 0) {
    param_1[0x94] = param_2;
    *(byte *)(param_1 + 0x22) = *(byte *)(param_1 + 0x22) | 4;
    return;
  }
  FUN_0042bd38(param_1,param_2);
  return;
}

