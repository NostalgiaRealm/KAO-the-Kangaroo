/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00437230 FUN_00437230
 * Signature and identifiers may be inferred. Body: 00437230-0043725e
 * Decompiler message: 
 */

void FUN_00437230(int param_1,int *param_2,int param_3)

{
  int iVar1;
  
  iVar1 = FUN_0040f8bc(*(int *)(param_1 + 0x24),(int)param_2);
  if (-1 < iVar1) {
    iVar1 = FUN_00402fd4(param_2,(int)&PTR_FUN_00436bb8);
    FUN_00436fb8(iVar1,param_3);
  }
  return;
}

