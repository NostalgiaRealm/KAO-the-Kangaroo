/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00470454 FUN_00470454
 * Signature and identifiers may be inferred. Body: 00470454-004704e1
 * Decompiler message: 
 */

void FUN_00470454(undefined4 param_1,int *param_2,undefined *param_3)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  undefined4 uVar4;
  int *piVar5;
  undefined4 extraout_ECX;
  
  piVar1 = FUN_004594a0((int *)&LAB_0045923c,'\x01',param_3);
  piVar2 = FUN_004118c4((int *)&PTR_reviewed_launcher_004113d0_0040e804,'\x01',DAT_0047d4d8,"JPG",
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

