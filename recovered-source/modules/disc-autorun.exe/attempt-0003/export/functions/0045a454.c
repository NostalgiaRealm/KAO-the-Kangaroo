/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045a454 FUN_0045a454
 * Signature and identifiers may be inferred. Body: 0045a454-0045a47e
 * Decompiler message: 
 */

void FUN_0045a454(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 extraout_ECX;
  
  if (*(int **)(param_1 + 0x20) != (int *)0x0) {
    FUN_0041b498(*(int **)(param_1 + 0x20));
    param_3 = extraout_ECX;
  }
  iVar1 = FUN_00402e14((int *)&PTR_reviewed_launcher_0045949c_004591e0,'\x01',param_3);
  *(int *)(param_1 + 0x20) = iVar1;
  FUN_0041b494(iVar1);
  return;
}

