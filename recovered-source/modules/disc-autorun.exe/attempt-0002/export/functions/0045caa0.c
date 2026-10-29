/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045caa0 FUN_0045caa0
 * Signature and identifiers may be inferred. Body: 0045caa0-0045cd42
 * Decompiler message: 
 */

void FUN_0045caa0(int *param_1)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  bool bVar7;
  int local_20;
  int *local_18;
  undefined4 *puStack_14;
  
  bVar7 = *(int *)((int)param_1 + 0x182) != 0;
  iVar1 = *(int *)((int)param_1 + 0x1ae);
  bVar3 = false;
  if (bVar7) {
    if ((*(int *)((int)param_1 + 0x186) < *(int *)((int)param_1 + 0x182)) ||
       (0x3f < *(int *)((int)param_1 + 0x186))) {
      bVar3 = true;
    }
    if (*(int *)((int)param_1 + 0x13a) != 1) {
      bVar3 = true;
    }
  }
  else if (*(int *)((int)param_1 + 0x186) != 0) {
    bVar3 = true;
  }
  if ((*(int *)((int)param_1 + 0x18a) != 0) &&
     (*(int *)((int)param_1 + 0x18a) + -1 != *(int *)((int)param_1 + 0x18e))) {
    bVar3 = true;
  }
  if (0xd < *(int *)((int)param_1 + 0x18e)) {
    bVar3 = true;
  }
  if (bVar3) {
    iVar2 = *param_1;
    *(undefined4 *)(iVar2 + 0x14) = 0xe;
    *(undefined4 *)(iVar2 + 0x18) = *(undefined4 *)((int)param_1 + 0x182);
    *(undefined4 *)(iVar2 + 0x1c) = *(undefined4 *)((int)param_1 + 0x186);
    *(undefined4 *)(iVar2 + 0x20) = *(undefined4 *)((int)param_1 + 0x18a);
    *(undefined4 *)(iVar2 + 0x24) = *(undefined4 *)((int)param_1 + 0x18e);
    (**(code **)*param_1)();
  }
  local_18 = (int *)((int)param_1 + 0x13e);
  for (local_20 = 0; local_20 < *(int *)((int)param_1 + 0x13a); local_20 = local_20 + 1) {
    iVar2 = *(int *)(*local_18 + 4);
    piVar5 = (int *)(iVar2 * 0x100 + param_1[0x27]);
    if ((bVar7) && (*piVar5 < 0)) {
      iVar6 = *param_1;
      *(undefined4 *)(iVar6 + 0x14) = 0x6f;
      *(int *)(iVar6 + 0x18) = iVar2;
      *(undefined4 *)(iVar6 + 0x1c) = 0;
      (**(code **)(*param_1 + 4))(param_1,0xffffffff);
    }
    iVar6 = *(int *)((int)param_1 + 0x182);
    piVar5 = piVar5 + iVar6;
    for (; iVar6 <= *(int *)((int)param_1 + 0x186); iVar6 = iVar6 + 1) {
      if (*piVar5 < 0) {
        iVar4 = 0;
      }
      else {
        iVar4 = *piVar5;
      }
      if (iVar4 != *(int *)((int)param_1 + 0x18a)) {
        iVar4 = *param_1;
        *(undefined4 *)(iVar4 + 0x14) = 0x6f;
        *(int *)(iVar4 + 0x18) = iVar2;
        *(int *)(iVar4 + 0x1c) = iVar6;
        (**(code **)(*param_1 + 4))(param_1,0xffffffff);
      }
      *piVar5 = *(int *)((int)param_1 + 0x18e);
      piVar5 = piVar5 + 1;
    }
    local_18 = local_18 + 1;
  }
  if (*(int *)((int)param_1 + 0x18a) == 0) {
    if (bVar7) {
      *(code **)(iVar1 + 4) = FUN_0045cffc;
    }
    else {
      *(code **)(iVar1 + 4) = FUN_0045cdb0;
    }
  }
  else if (bVar7) {
    *(code **)(iVar1 + 4) = FUN_0045d3b4;
  }
  else {
    *(code **)(iVar1 + 4) = FUN_0045d29c;
  }
  puStack_14 = (undefined4 *)(iVar1 + 0x18);
  local_20 = 0;
  piVar5 = (int *)((int)param_1 + 0x13e);
  while( true ) {
    if (*(int *)((int)param_1 + 0x13a) <= local_20) break;
    if (bVar7) {
      iVar2 = *(int *)(*piVar5 + 0x18);
      if (((iVar2 < 0) || (3 < iVar2)) || (param_1[iVar2 + 0x30] == 0)) {
        iVar6 = *param_1;
        *(undefined4 *)(iVar6 + 0x14) = 0x31;
        *(int *)(iVar6 + 0x18) = iVar2;
        (**(code **)*param_1)();
      }
      FUN_0045d98c((int)param_1,(byte *)param_1[iVar2 + 0x30],(int *)(iVar1 + 0x2c + iVar2 * 4));
      *(undefined4 *)(iVar1 + 0x3c) = *(undefined4 *)(iVar1 + 0x2c + iVar2 * 4);
    }
    else if (*(int *)((int)param_1 + 0x18a) == 0) {
      iVar2 = *(int *)(*piVar5 + 0x14);
      if (((iVar2 < 0) || (3 < iVar2)) || (param_1[iVar2 + 0x2c] == 0)) {
        iVar6 = *param_1;
        *(undefined4 *)(iVar6 + 0x14) = 0x31;
        *(int *)(iVar6 + 0x18) = iVar2;
        (**(code **)*param_1)();
      }
      FUN_0045d98c((int)param_1,(byte *)param_1[iVar2 + 0x2c],(int *)(iVar1 + 0x2c + iVar2 * 4));
    }
    *puStack_14 = 0;
    local_20 = local_20 + 1;
    puStack_14 = puStack_14 + 1;
    piVar5 = piVar5 + 1;
  }
  *(undefined4 *)(iVar1 + 0xc) = 0;
  *(undefined4 *)(iVar1 + 8) = 0;
  *(undefined4 *)(iVar1 + 0x10) = 0;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(int *)(iVar1 + 0x28) = param_1[0x44];
  return;
}

