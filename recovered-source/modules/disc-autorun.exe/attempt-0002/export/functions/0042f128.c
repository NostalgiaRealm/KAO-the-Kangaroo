/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042f128 FUN_0042f128
 * Signature and identifiers may be inferred. Body: 0042f128-0042f16f
 * Decompiler message: 
 */

void FUN_0042f128(int param_1,int *param_2)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00402fbc(param_2,(int)&LAB_00428794);
  if ((char)uVar1 == '\0') {
    FUN_0042ad90((int *)(param_1 + 0x134),(int)param_2);
  }
  else {
    FUN_0042ad90((int *)(param_1 + 0x16c),(int)param_2);
    FUN_0042ad90((int *)(param_1 + 0x180),(int)param_2);
  }
  param_2[9] = 0;
  return;
}

