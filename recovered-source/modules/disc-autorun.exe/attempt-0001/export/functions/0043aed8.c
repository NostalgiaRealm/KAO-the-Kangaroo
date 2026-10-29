/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043aed8 FUN_0043aed8
 * Signature and identifiers may be inferred. Body: 0043aed8-0043af13
 * Decompiler message: 
 */

void FUN_0043aed8(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 extraout_ECX;
  
  FUN_00414734((int)param_1);
  iVar1 = FUN_0043c930((int)param_1);
  if (iVar1 != 0) {
    uVar2 = FUN_0043c930((int)param_1);
    FUN_00403020(param_1,uVar2,CONCAT31((int3)((uint)extraout_ECX >> 8),1));
  }
  if ((char)param_1[0x1a] != '\0') {
    FUN_0043af14(param_1);
  }
  return;
}

