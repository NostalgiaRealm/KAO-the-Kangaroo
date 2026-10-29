/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042f0dc FUN_0042f0dc
 * Signature and identifiers may be inferred. Body: 0042f0dc-0042f125
 * Decompiler message: 
 */

void FUN_0042f0dc(int param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  
  if (param_2 != (int *)0x0) {
    uVar1 = FUN_00402fbc(param_2,(int)&LAB_00428794);
    if ((char)uVar1 == '\0') {
      FUN_0042ad68((int *)(param_1 + 0x134),(int)param_2,extraout_ECX);
    }
    else {
      FUN_0042ad68((int *)(param_1 + 0x180),(int)param_2,extraout_ECX);
      FUN_0042ad68((int *)(param_1 + 0x16c),(int)param_2,extraout_ECX_00);
    }
    param_2[9] = param_1;
  }
  return;
}

