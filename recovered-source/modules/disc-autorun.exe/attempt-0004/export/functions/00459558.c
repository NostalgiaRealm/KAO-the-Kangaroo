/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00459558 reviewed_launcher_00459558
 * Signature and identifiers may be inferred. Body: 00459558-004595d6
 * Decompiler message: 
 */

void reviewed_launcher_00459558(int *param_1,int *param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  uVar2 = FUN_00402fbc(param_2,(int)&LAB_0045923c);
  if ((char)uVar2 == '\0') {
    uVar2 = FUN_00402fbc(param_2,(int)&PTR_FUN_00416038);
    if ((char)uVar2 == '\0') {
      FUN_0040fe70(param_1,param_2);
    }
    else {
      FUN_0045a454((int)param_1,extraout_EDX,extraout_ECX);
      FUN_0045a438((int)param_1);
      (**(code **)(*(int *)param_1[9] + 8))((int *)param_1[9],param_2);
    }
  }
  else {
    FUN_0041b498((int *)param_1[8]);
    iVar1 = param_2[8];
    param_1[8] = iVar1;
    FUN_0041b494(iVar1);
    if (param_2[9] != 0) {
      FUN_0045a438((int)param_1);
      (**(code **)(*(int *)param_1[9] + 8))((int *)param_1[9],param_2[9]);
    }
  }
  return;
}

