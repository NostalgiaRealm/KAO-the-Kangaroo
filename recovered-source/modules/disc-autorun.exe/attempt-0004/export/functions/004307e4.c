/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004307e4 FUN_004307e4
 * Signature and identifiers may be inferred. Body: 004307e4-00430814
 * Decompiler message: 
 */

void FUN_004307e4(int *param_1,undefined4 param_2)

{
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  FUN_0043269c((int)param_1);
  (**(code **)(*param_1 + -0x10))(param_1,param_2);
  FUN_0042ee8c(param_1);
  if ((*(byte *)(param_1 + 8) & 1) == 0) {
    FUN_00403020(param_1,extraout_EDX,extraout_ECX);
  }
  return;
}

