/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004595d8 reviewed_launcher_004595d8
 * Signature and identifiers may be inferred. Body: 004595d8-0045960d
 * Decompiler message: 
 */

void reviewed_launcher_004595d8(int *param_1,int *param_2)

{
  undefined4 uVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  uVar1 = FUN_00402fbc(param_2,(int)&PTR_FUN_00416038);
  if ((char)uVar1 != '\0') {
    piVar2 = FUN_00459ef0(param_1,extraout_EDX,extraout_ECX);
    (**(code **)(*param_2 + 8))(param_2,piVar2);
    return;
  }
  FUN_0040ff54(param_1,param_2);
  return;
}

