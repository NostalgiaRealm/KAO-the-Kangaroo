/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00429b5c FUN_00429b5c
 * Signature and identifiers may be inferred. Body: 00429b5c-00429b84
 * Decompiler message: 
 */

void FUN_00429b5c(int param_1,int *param_2)

{
  undefined4 uVar1;
  
  FUN_00429980(param_1,(int)param_2);
  uVar1 = FUN_00402fbc(param_2,(int)&PTR_FUN_004276f4);
  if ((char)uVar1 != '\0') {
    *(int *)(param_1 + 0x38) = param_2[0xe];
  }
  return;
}

