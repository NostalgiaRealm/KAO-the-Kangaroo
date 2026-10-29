/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00448278 FUN_00448278
 * Signature and identifiers may be inferred. Body: 00448278-004482af
 * Decompiler message: 
 */

void FUN_00448278(int param_1,int *param_2)

{
  undefined4 uVar1;
  
  FUN_0040f704(*(int **)(param_1 + 0x44),(int)param_2);
  uVar1 = FUN_00402fbc(param_2,(int)&PTR_reviewed_launcher_00432eb8_00440848);
  if ((char)uVar1 != '\0') {
    FUN_0040f704(*(int **)(param_1 + 0x40),(int)param_2);
    FUN_0044ac48(DAT_0047d7d0);
  }
  return;
}

