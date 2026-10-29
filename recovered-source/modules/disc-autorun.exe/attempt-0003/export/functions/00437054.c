/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00437054 reviewed_launcher_00437054
 * Signature and identifiers may be inferred. Body: 00437054-0043707c
 * Decompiler message: 
 */

void reviewed_launcher_00437054(int param_1,int *param_2)

{
  undefined4 uVar1;
  
  if ((*(byte *)(param_1 + 0x20) & 1) == 0) {
    uVar1 = FUN_00402fbc(param_2,(int)&PTR_FUN_00436cdc);
    if ((char)uVar1 != '\0') {
      FUN_0043702c(param_1,(int)param_2);
    }
  }
  return;
}

