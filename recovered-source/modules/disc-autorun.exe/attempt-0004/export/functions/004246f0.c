/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004246f0 gap_routine_004246f0
 * Signature and identifiers may be inferred. Body: 004246f0-0042471d
 * Decompiler message: 
 */

void gap_routine_004246f0(int *param_1,int param_2)

{
  bool bVar1;
  
  if (param_2 != param_1[0x7c]) {
    param_1[0x7c] = param_2;
    bVar1 = FUN_00432690((int)param_1);
    if (bVar1) {
      (**(code **)(*param_1 + 0xb4))(param_1,param_2);
    }
  }
  return;
}

