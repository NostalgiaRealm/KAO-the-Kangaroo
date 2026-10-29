/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00411584 FUN_00411584
 * Signature and identifiers may be inferred. Body: 00411584-004115a1
 * Decompiler message: 
 */

void FUN_00411584(int *param_1,undefined4 param_2)

{
  BOOL BVar1;
  
  (**(code **)(*param_1 + 0xc))(param_1,param_2,0);
  BVar1 = SetEndOfFile((HANDLE)param_1[1]);
  FUN_0040c1b8(BVar1);
  return;
}

