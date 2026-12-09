/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045bc9c FUN_0045bc9c
 * Signature and identifiers may be inferred. Body: 0045bc9c-0045bd30
 * Decompiler message: 
 */

void FUN_0045bc9c(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int local_18;
  int *local_14;
  
  local_14 = (int *)((int)param_1 + 0x13e);
  for (local_18 = 0; local_18 < *(int *)((int)param_1 + 0x13a); local_18 = local_18 + 1) {
    iVar1 = *local_14;
    if (*(int *)(iVar1 + 0x4c) == 0) {
      iVar2 = *(int *)(iVar1 + 0x10);
      if (((iVar2 < 0) || (3 < iVar2)) || (param_1[iVar2 + 0x28] == 0)) {
        iVar3 = *param_1;
        *(undefined4 *)(iVar3 + 0x14) = 0x33;
        *(int *)(iVar3 + 0x18) = iVar2;
        (**(code **)*param_1)();
      }
      uVar4 = (**(code **)param_1[1])(param_1,1,0x84);
      FUN_00459304();
      *(undefined4 *)(iVar1 + 0x4c) = uVar4;
    }
    local_14 = local_14 + 1;
  }
  return;
}

