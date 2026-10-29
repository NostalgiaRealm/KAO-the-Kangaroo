/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00444ce8 FUN_00444ce8
 * Signature and identifiers may be inferred. Body: 00444ce8-00444d0e
 * Decompiler message: 
 */

void FUN_00444ce8(int *param_1,int param_2,undefined4 param_3)

{
  if (param_2 != param_1[0x90]) {
    param_1[0x90] = param_2;
    if (param_2 != 0) {
      FUN_004143b4(param_2,(int)param_1,param_3);
    }
    FUN_00444c48(param_1);
  }
  return;
}

