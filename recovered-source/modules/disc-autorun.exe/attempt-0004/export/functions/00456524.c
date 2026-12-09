/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00456524 reviewed_launcher_00456524
 * Signature and identifiers may be inferred. Body: 00456524-0045654f
 * Decompiler message: 
 */

void reviewed_launcher_00456524(int param_1,int param_2)

{
  int iVar1;
  undefined4 extraout_ECX;
  
  *(undefined4 *)(param_2 + 0xc) = 0;
  iVar1 = FUN_00455f20(param_1,*(int *)(param_2 + 8));
  if (iVar1 != 0) {
    *(int *)(param_1 + 0x24c) = iVar1;
    FUN_0042b8d4(*(int **)(param_2 + 8),0,extraout_ECX);
  }
  return;
}

