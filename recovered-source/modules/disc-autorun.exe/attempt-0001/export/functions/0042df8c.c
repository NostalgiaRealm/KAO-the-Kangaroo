/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042df8c FUN_0042df8c
 * Signature and identifiers may be inferred. Body: 0042df8c-0042dfc1
 * Decompiler message: 
 */

void FUN_0042df8c(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 extraout_ECX;
  
  FUN_00414734((int)param_1);
  iVar1 = FUN_0042b704((int)param_1);
  if (iVar1 != 0) {
    uVar2 = FUN_0042b704((int)param_1);
    FUN_00403020(param_1,uVar2,CONCAT31((int3)((uint)extraout_ECX >> 8),1));
  }
  FUN_0042ba00((int)param_1);
  return;
}

