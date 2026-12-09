/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044d9e8 FUN_0044d9e8
 * Signature and identifiers may be inferred. Body: 0044d9e8-0044da26
 * Decompiler message: 
 */

void FUN_0044d9e8(int *param_1,int param_2)

{
  int *piVar1;
  
  while (*(int *)(param_1[0x7e] + 8) < param_2) {
    FUN_0044d50c((int *)&PTR_reviewed_launcher_00432eb8_0044d404,'\x01',param_1);
  }
  while (param_2 < (int)((undefined4 *)param_1[0x7e])[2]) {
    piVar1 = (int *)FUN_0040f948((undefined4 *)param_1[0x7e]);
    FUN_00402e44(piVar1);
  }
  return;
}

