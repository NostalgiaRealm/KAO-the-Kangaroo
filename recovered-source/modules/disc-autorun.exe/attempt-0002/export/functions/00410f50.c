/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00410f50 FUN_00410f50
 * Signature and identifiers may be inferred. Body: 00410f50-00410fa5
 * Decompiler message: 
 */

void FUN_00410f50(int *param_1,int param_2,int param_3)

{
  if ((param_2 < 0) || (param_1[4] <= param_2)) {
    FUN_004103dc(param_1,(undefined4 *)PTR_PTR_0047ccf8,param_2);
  }
  if ((param_3 < 0) || (param_1[4] <= param_3)) {
    FUN_004103dc(param_1,(undefined4 *)PTR_PTR_0047ccf8,param_3);
  }
  (**(code **)(*param_1 + 0x74))();
  FUN_00410fa8((int)param_1,param_2,param_3);
  (**(code **)(*param_1 + 0x70))();
  return;
}

