/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043702c FUN_0043702c
 * Signature and identifiers may be inferred. Body: 0043702c-00437053
 * Decompiler message: 
 */

void FUN_0043702c(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x4c);
  if (param_2 != iVar1) {
    if (iVar1 != 0) {
      FUN_00437308(iVar1,param_1);
    }
    if (param_2 != 0) {
      FUN_004372e8(param_2,param_1);
    }
  }
  return;
}

