/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041a7a4 reviewed_launcher_0041a7a4
 * Signature and identifiers may be inferred. Body: 0041a7a4-0041a7f7
 * Decompiler message: 
 */

void reviewed_launcher_0041a7a4(int *param_1,int *param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = FUN_0041ace8(param_1,param_2);
  if ((char)uVar1 == '\0') {
    iVar3 = FUN_0041139c(param_2);
    iVar2 = FUN_00411380(param_2);
    FUN_0041a95c((int)param_1,param_2,iVar3 - iVar2);
  }
  else {
    FUN_0041a88c((int)param_1,param_2);
  }
  iVar3 = (**(code **)(*param_1 + 0x24))();
  *(bool *)((int)param_1 + 0x1a) = iVar3 != 0;
  (**(code **)(*param_1 + 0x10))(param_1,param_1);
  return;
}

