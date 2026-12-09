/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043e774 FUN_0043e774
 * Signature and identifiers may be inferred. Body: 0043e774-0043e79d
 * Decompiler message: 
 */

void FUN_0043e774(int *param_1,int *param_2)

{
  int iVar1;
  
  if (*(char *)((int)param_1 + 0x35) != '\0') {
    iVar1 = FUN_00402fd4(param_2,(int)&PTR_FUN_00428278);
    FUN_0043e728(param_1,*(char *)(iVar1 + 0x4f));
    *(undefined1 *)((int)param_1 + 0x35) = 1;
  }
  return;
}

