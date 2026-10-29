/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042b050 FUN_0042b050
 * Signature and identifiers may be inferred. Body: 0042b050-0042b067
 * Decompiler message: 
 */

void FUN_0042b050(int *param_1,int param_2)

{
  if (param_2 != param_1[0x16]) {
    FUN_0042b01c(param_1);
    param_1[0x16] = param_2;
  }
  return;
}

