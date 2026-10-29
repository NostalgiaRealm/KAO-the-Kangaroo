/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045d86c FUN_0045d86c
 * Signature and identifiers may be inferred. Body: 0045d86c-0045d98a
 * Decompiler message: 
 */

void FUN_0045d86c(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_1c;
  int *local_18;
  undefined4 *local_14;
  
  iVar1 = *(int *)((int)param_1 + 0x1ae);
  if ((((*(int *)((int)param_1 + 0x182) != 0) || (*(int *)((int)param_1 + 0x186) != 0x3f)) ||
      (*(int *)((int)param_1 + 0x18a) != 0)) || (*(int *)((int)param_1 + 0x18e) != 0)) {
    *(undefined4 *)(*param_1 + 0x14) = 0x76;
    (**(code **)(*param_1 + 4))(param_1,0xffffffff);
  }
  local_14 = (undefined4 *)(iVar1 + 0x14);
  local_18 = (int *)((int)param_1 + 0x13e);
  for (local_1c = 0; local_1c < *(int *)((int)param_1 + 0x13a); local_1c = local_1c + 1) {
    iVar2 = *(int *)(*local_18 + 0x14);
    iVar3 = *(int *)(*local_18 + 0x18);
    if (((iVar2 < 0) || (3 < iVar2)) || (param_1[iVar2 + 0x2c] == 0)) {
      iVar4 = *param_1;
      *(undefined4 *)(iVar4 + 0x14) = 0x31;
      *(int *)(iVar4 + 0x18) = iVar2;
      (**(code **)*param_1)();
    }
    if (((iVar3 < 0) || (3 < iVar3)) || (param_1[iVar3 + 0x30] == 0)) {
      iVar4 = *param_1;
      *(undefined4 *)(iVar4 + 0x14) = 0x31;
      *(int *)(iVar4 + 0x18) = iVar3;
      (**(code **)*param_1)();
    }
    FUN_0045d98c((int)param_1,(byte *)param_1[iVar2 + 0x2c],(int *)(iVar1 + 0x28 + iVar2 * 4));
    FUN_0045d98c((int)param_1,(byte *)param_1[iVar3 + 0x30],(int *)(iVar1 + 0x38 + iVar3 * 4));
    *local_14 = 0;
    local_14 = local_14 + 1;
    local_18 = local_18 + 1;
  }
  *(undefined4 *)(iVar1 + 0xc) = 0;
  *(undefined4 *)(iVar1 + 8) = 0;
  *(undefined4 *)(iVar1 + 0x10) = 0;
  *(int *)(iVar1 + 0x24) = param_1[0x44];
  return;
}

