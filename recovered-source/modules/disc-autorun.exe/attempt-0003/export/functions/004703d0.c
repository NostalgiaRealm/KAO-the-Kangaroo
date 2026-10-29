/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004703d0 FUN_004703d0
 * Signature and identifiers may be inferred. Body: 004703d0-00470453
 * Decompiler message: 
 */

void FUN_004703d0(int *param_1,int *param_2,undefined *param_3)

{
  int *piVar1;
  int *piVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 extraout_ECX;
  
  piVar1 = FUN_0044c77c((int *)&PTR_FUN_0044b734,'\x01',param_1);
  FUN_00419fcc((int *)piVar1[0x4a],param_3);
  if (*param_2 == 0) {
    piVar2 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',extraout_ECX);
    *param_2 = (int)piVar2;
  }
  uVar3 = FUN_0041a438(piVar1[0x4a]);
  (**(code **)(*(int *)*param_2 + 0x40))((int *)*param_2,uVar3);
  uVar3 = FUN_0041a450(piVar1[0x4a]);
  (**(code **)(*(int *)*param_2 + 0x34))((int *)*param_2,uVar3);
  piVar2 = *(int **)(piVar1[0x4a] + 4);
  piVar4 = (int *)FUN_0041c4a0((int *)*param_2);
  FUN_00417970(piVar4,0,0,piVar2);
  FUN_00402e44(piVar1);
  return;
}

