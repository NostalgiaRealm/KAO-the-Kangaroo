/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00467658 FUN_00467658
 * Signature and identifiers may be inferred. Body: 00467658-00467702
 * Decompiler message: 
 */

void FUN_00467658(int *param_1)

{
  FUN_0046720c(param_1,0xee);
  FUN_0046722c(param_1,0xe);
  FUN_004671dc(param_1,0x41);
  FUN_004671dc(param_1,100);
  FUN_004671dc(param_1,0x6f);
  FUN_004671dc(param_1,0x62);
  FUN_004671dc(param_1,0x65);
  FUN_0046722c(param_1,100);
  FUN_0046722c(param_1,0);
  FUN_0046722c(param_1,0);
  if (param_1[0xe] == 3) {
    FUN_004671dc(param_1,1);
    return;
  }
  if (param_1[0xe] != 5) {
    FUN_004671dc(param_1,0);
    return;
  }
  FUN_004671dc(param_1,2);
  return;
}

