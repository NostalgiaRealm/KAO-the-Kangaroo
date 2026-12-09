/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00456178 reviewed_launcher_00456178
 * Signature and identifiers may be inferred. Body: 00456178-004561ab
 * Decompiler message: 
 */

void reviewed_launcher_00456178(int *param_1,int *param_2)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00402fbc(param_2,(int)&PTR_reviewed_launcher_00432eb8_00451e60);
  if (((char)uVar1 != '\0') && (param_1 == (int *)param_2[0x7d])) {
    FUN_00456124(param_1,param_2);
  }
  FUN_00432064((int)param_1);
  return;
}

