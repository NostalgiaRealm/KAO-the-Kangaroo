/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043adec FUN_0043adec
 * Signature and identifiers may be inferred. Body: 0043adec-0043ae5a
 * Decompiler message: 
 */

void FUN_0043adec(int param_1)

{
  undefined4 uVar1;
  
  if ((*(int **)(param_1 + 100) != (int *)0x0) &&
     (uVar1 = FUN_00402fbc(*(int **)(param_1 + 100),(int)&PTR_FUN_00439b28), (char)uVar1 != '\0')) {
    FUN_0043d464(param_1,'\0');
    FUN_0043d934(param_1,'\0');
  }
  if (*(int *)(param_1 + 100) != 0) {
    FUN_0043e3ac(*(int *)(param_1 + 100));
  }
  FUN_0043a614(&LAB_0043add0,*(int *)(param_1 + 0x5c),param_1);
  return;
}

