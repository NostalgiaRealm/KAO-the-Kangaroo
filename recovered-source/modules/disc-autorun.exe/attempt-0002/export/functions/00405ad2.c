/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00405ad2 FUN_00405ad2
 * Signature and identifiers may be inferred. Body: 00405ad2-00405aee
 * Decompiler message: 
 */

void FUN_00405ad2(undefined *param_1,byte *param_2,int param_3)

{
  uint uVar1;
  
  uVar1 = (uint)*param_2;
  if (param_3 - uVar1 != 0 && (int)uVar1 <= param_3) {
    FUN_00405a8f(param_1,param_3 - uVar1);
  }
  FUN_00405a24(param_1,param_2 + 1,uVar1);
  return;
}

