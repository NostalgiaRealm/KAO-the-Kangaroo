/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004042b4 FUN_004042b4
 * Signature and identifiers may be inferred. Body: 004042b4-004042c1
 * Decompiler message: 
 */

void FUN_004042b4(BSTR param_1,LPCSTR param_2)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_2 != (LPCSTR)0x0) {
    iVar1 = *(int *)(param_2 + -4);
  }
  FUN_0040420c(param_1,param_2,iVar1);
  return;
}

