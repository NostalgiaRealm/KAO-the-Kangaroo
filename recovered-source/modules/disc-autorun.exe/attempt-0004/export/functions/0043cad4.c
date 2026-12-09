/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043cad4 FUN_0043cad4
 * Signature and identifiers may be inferred. Body: 0043cad4-0043cb80
 * Decompiler message: 
 */

void FUN_0043cad4(int *param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int extraout_ECX;
  
  iVar1 = param_3;
  if (*(int *)(param_3 + 0x58) != 0) {
    FUN_0043a190((undefined4 *)PTR_PTR_0047cdd4);
    iVar1 = extraout_ECX;
  }
  if (param_1[0x14] == 0) {
    iVar1 = FUN_00402e14((int *)&PTR_reviewed_launcher_0040f888_0040e1e8,'\x01',iVar1);
    param_1[0x14] = iVar1;
  }
  iVar1 = param_2 + -1;
  if ((-1 < iVar1) && (iVar1 < *(int *)(param_1[0x14] + 8))) {
    iVar2 = FUN_0040f860((undefined4 *)param_1[0x14],iVar1);
    if (*(byte *)(param_3 + 0x33) < *(byte *)(iVar2 + 0x33)) {
      iVar1 = FUN_0040f860((undefined4 *)param_1[0x14],iVar1);
      FUN_0043c8ec(param_3,*(byte *)(iVar1 + 0x33));
    }
  }
  FUN_0043af98((int)param_1,param_2,*(byte *)(param_3 + 0x33));
  FUN_0040f8dc((int *)param_1[0x14],param_2,param_3);
  *(int **)(param_3 + 0x58) = param_1;
  *(int **)(param_3 + 0x7c) = param_1;
  *(code **)(param_3 + 0x78) = FUN_0043ccfc;
  if (param_1[10] != 0) {
    FUN_0043af14(param_1);
  }
  iVar1 = FUN_0043c948((int)param_1);
  (**(code **)(*param_1 + 0x38))(param_1,iVar1 == 1);
  return;
}

