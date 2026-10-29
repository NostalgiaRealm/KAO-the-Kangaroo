/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043cb84 FUN_0043cb84
 * Signature and identifiers may be inferred. Body: 0043cb84-0043cbf0
 * Decompiler message: 
 */

void FUN_0043cb84(int *param_1,int param_2)

{
  int iVar1;
  
  if ((-1 < param_2) && (param_1[0x14] != 0)) {
    iVar1 = FUN_0043c948((int)param_1);
    if (param_2 < iVar1) goto LAB_0043cbaa;
  }
  FUN_0043a190((undefined4 *)PTR_PTR_0047cb90);
LAB_0043cbaa:
  iVar1 = FUN_0040f860((undefined4 *)param_1[0x14],param_2);
  FUN_0040f750((int *)param_1[0x14],param_2);
  *(undefined4 *)(iVar1 + 0x58) = 0;
  *(undefined4 *)(iVar1 + 0x78) = 0;
  *(undefined4 *)(iVar1 + 0x7c) = 0;
  if (param_1[10] != 0) {
    FUN_0043af14(param_1);
  }
  iVar1 = FUN_0043c948((int)param_1);
  (**(code **)(*param_1 + 0x38))(param_1,iVar1 == 0);
  return;
}

