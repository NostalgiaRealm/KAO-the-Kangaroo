/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455ce4 FUN_00455ce4
 * Signature and identifiers may be inferred. Body: 00455ce4-00455d38
 * Decompiler message: 
 */

void FUN_00455ce4(int *param_1,int param_2,WPARAM param_3)

{
  int iVar1;
  
  iVar1 = param_1[0x91];
  (**(code **)(*(int *)param_1[0x84] + 0x44))((int *)param_1[0x84],param_3);
  if (param_2 == iVar1) {
    iVar1 = (**(code **)(*(int *)param_1[0x84] + 0x14))();
    if (iVar1 <= (int)param_3) {
      iVar1 = (**(code **)(*(int *)param_1[0x84] + 0x14))();
      param_3 = iVar1 - 1;
    }
    FUN_00455020(param_1,param_3);
  }
  (**(code **)(*param_1 + 0xc0))();
  return;
}

