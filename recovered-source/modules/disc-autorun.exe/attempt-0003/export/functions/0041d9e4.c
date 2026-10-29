/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041d9e4 reviewed_launcher_0041d9e4
 * Signature and identifiers may be inferred. Body: 0041d9e4-0041da40
 * Decompiler message: 
 */

void reviewed_launcher_0041d9e4(int *param_1,int *param_2)

{
  undefined4 uVar1;
  
  if ((param_2 != (int *)0x0) &&
     (uVar1 = FUN_00402fbc(param_2,(int)&PTR_FUN_00416178), (char)uVar1 == '\0')) {
    FUN_0040fe70(param_1,param_2);
    return;
  }
  if (param_2 == (int *)0x0) {
    FUN_0041dcbc((int)param_1,0,0);
  }
  else {
    FUN_0041b494(param_2[8]);
    FUN_0041b498((int *)param_1[8]);
    param_1[8] = param_2[8];
  }
  (**(code **)(*param_1 + 0x10))(param_1,param_1);
  return;
}

