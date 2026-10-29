/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041a7f8 FUN_0041a7f8
 * Signature and identifiers may be inferred. Body: 0041a7f8-0041a81e
 * Decompiler message: 
 */

void FUN_0041a7f8(int param_1)

{
  int iVar1;
  undefined4 extraout_ECX;
  
  FUN_0041b498(*(int **)(param_1 + 0x20));
  iVar1 = FUN_00402e14((int *)&PTR_reviewed_launcher_0041a4a4_00415e9c,'\x01',extraout_ECX);
  *(int *)(param_1 + 0x20) = iVar1;
  FUN_0041b494(iVar1);
  return;
}

