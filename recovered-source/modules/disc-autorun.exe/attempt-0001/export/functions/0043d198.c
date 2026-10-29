/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043d198 FUN_0043d198
 * Signature and identifiers may be inferred. Body: 0043d198-0043d1c8
 * Decompiler message: 
 */

void FUN_0043d198(int *param_1,int param_2,char param_3)

{
  int iVar1;
  undefined4 extraout_ECX;
  
  FUN_00414600((int)param_1,param_2,param_3);
  if (param_3 == '\x01') {
    iVar1 = FUN_0043c930((int)param_1);
    if (param_2 == iVar1) {
      FUN_0043cd7c(param_1,0,extraout_ECX);
    }
  }
  return;
}

