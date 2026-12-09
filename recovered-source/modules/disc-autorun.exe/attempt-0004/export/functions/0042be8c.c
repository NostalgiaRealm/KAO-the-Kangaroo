/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042be8c FUN_0042be8c
 * Signature and identifiers may be inferred. Body: 0042be8c-0042beb9
 * Decompiler message: 
 */

void FUN_0042be8c(int *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  for (; param_1 != (int *)0x0; param_1 = (int *)param_1[9]) {
    uVar1 = FUN_00402fbc(param_1,(int)&PTR_reviewed_launcher_00432eb8_00440564);
    if ((char)uVar1 != '\0') {
      FUN_00445d28((int)param_1,param_2);
    }
  }
  return;
}

