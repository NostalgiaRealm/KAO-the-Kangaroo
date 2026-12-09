/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045ef8c FUN_0045ef8c
 * Signature and identifiers may be inferred. Body: 0045ef8c-0045efac
 * Decompiler message: 
 */

int FUN_0045ef8c(undefined4 param_1,undefined4 param_2,int param_3,uint param_4)

{
  int iVar1;
  
  iVar1 = (int)param_4 >> 1;
  if (iVar1 < 0) {
    iVar1 = iVar1 + (uint)((param_4 & 1) != 0);
  }
  return (param_3 * 0xff + iVar1) / (int)param_4;
}

