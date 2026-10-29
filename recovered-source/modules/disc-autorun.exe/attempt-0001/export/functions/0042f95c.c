/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042f95c FUN_0042f95c
 * Signature and identifiers may be inferred. Body: 0042f95c-0042f996
 * Decompiler message: 
 */

void FUN_0042f95c(int *param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  
  cVar1 = FUN_00403020(param_1,param_2,param_3);
  FUN_0042f8fc(param_1);
  FUN_0042fa94(param_1);
  if ((cVar1 != '\0') && (param_1[0x53] != 0)) {
    SetFocus((HWND)param_1[0x53]);
  }
  return;
}

