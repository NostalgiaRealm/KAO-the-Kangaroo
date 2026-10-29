/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004704e8 reviewed_launcher_004704e8
 * Signature and identifiers may be inferred. Body: 004704e8-00470575
 * Decompiler message: 
 */

void reviewed_launcher_004704e8(undefined4 param_1,int *param_2,undefined *param_3)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  undefined4 uVar4;
  int *piVar5;
  undefined4 extraout_ECX;
  
  piVar1 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',param_3);
  piVar2 = FUN_004118c4((int *)&PTR_reviewed_launcher_004113d0_0040e804,'\x01',DAT_0047d4d8,"BMP",
                        param_3);
  (**(code **)(*piVar1 + 0x50))(piVar1,piVar2);
  if (*param_2 == 0) {
    piVar3 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',extraout_ECX);
    *param_2 = (int)piVar3;
  }
  uVar4 = (**(code **)(*piVar1 + 0x2c))();
  (**(code **)(*(int *)*param_2 + 0x40))((int *)*param_2,uVar4);
  uVar4 = (**(code **)(*piVar1 + 0x20))();
  (**(code **)(*(int *)*param_2 + 0x34))((int *)*param_2,uVar4);
  piVar3 = piVar1;
  piVar5 = (int *)FUN_0041c4a0((int *)*param_2);
  FUN_00417970(piVar5,0,0,piVar3);
  FUN_00402e44(piVar1);
  FUN_00402e44(piVar2);
  return;
}

