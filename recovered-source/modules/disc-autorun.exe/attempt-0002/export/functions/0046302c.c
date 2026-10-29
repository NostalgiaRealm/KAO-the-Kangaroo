/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046302c FUN_0046302c
 * Signature and identifiers may be inferred. Body: 0046302c-00463243
 * Decompiler message: 
 */

void FUN_0046302c(int *param_1)

{
  int iVar1;
  bool bVar2;
  bool bVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  int iVar9;
  undefined4 uVar10;
  int iStack_28;
  undefined4 *puStack_14;
  
  puVar4 = (undefined4 *)(**(code **)param_1[1])(param_1,1,0xa0);
  *(undefined4 **)((int)param_1 + 0x1b6) = puVar4;
  *puVar4 = &LAB_00462b48;
  puVar4[1] = FUN_00462b60;
  puVar4[2] = 0;
  if (*(int *)((int)param_1 + 0x122) != 0) {
    *(undefined4 *)(*param_1 + 0x14) = 0x17;
    (**(code **)*param_1)();
  }
  if ((param_1[0x12] == 0) || (*(int *)((int)param_1 + 0x12e) < 2)) {
    bVar2 = false;
  }
  else {
    bVar2 = true;
  }
  iStack_28 = 0;
  iVar9 = param_1[0x35];
  puStack_14 = puVar4 + 0x23;
  piVar8 = puVar4 + 0x19;
  for (; iStack_28 < param_1[8]; iStack_28 = iStack_28 + 1) {
    iVar5 = (*(int *)(iVar9 + 8) * *(int *)(iVar9 + 0x24)) / *(int *)((int)param_1 + 0x12e);
    iVar6 = (*(int *)(iVar9 + 0xc) * *(int *)(iVar9 + 0x24)) / *(int *)((int)param_1 + 0x12e);
    iVar7 = *(int *)((int)param_1 + 0x126);
    iVar1 = *(int *)((int)param_1 + 0x12a);
    *piVar8 = iVar6;
    bVar3 = true;
    if (*(int *)(iVar9 + 0x30) == 0) {
      piVar8[-0xc] = (int)FUN_00462c6c;
      bVar3 = false;
    }
    else if ((iVar5 == iVar7) && (iVar6 == iVar1)) {
      piVar8[-0xc] = (int)FUN_00462c60;
      bVar3 = false;
    }
    else if ((iVar5 * 2 == iVar7) && (iVar6 == iVar1)) {
      if ((bVar2) && (2 < *(uint *)(iVar9 + 0x28))) {
        piVar8[-0xc] = (int)FUN_00462e24;
      }
      else {
        piVar8[-0xc] = (int)FUN_00462d38;
      }
    }
    else if ((iVar5 * 2 == iVar7) && (iVar6 * 2 == iVar1)) {
      if ((bVar2) && (2 < *(uint *)(iVar9 + 0x28))) {
        piVar8[-0xc] = (int)FUN_00462ed8;
        puVar4[2] = 1;
      }
      else {
        piVar8[-0xc] = (int)FUN_00462d94;
      }
    }
    else if ((iVar7 % iVar5 == 0) && (iVar1 % iVar6 == 0)) {
      piVar8[-0xc] = (int)FUN_00462c7c;
      *(char *)puStack_14 = (char)(iVar7 / iVar5);
      *(char *)((int)puStack_14 + 10) = (char)(iVar1 / iVar6);
    }
    else {
      *(undefined4 *)(*param_1 + 0x14) = 0x25;
      (**(code **)*param_1)();
    }
    if (bVar3) {
      uVar10 = *(undefined4 *)((int)param_1 + 0x12a);
      iVar7 = FUN_0046614c(param_1[0x1b],*(int *)((int)param_1 + 0x126));
      iVar7 = (**(code **)(param_1[1] + 8))(param_1,1,iVar7,uVar10);
      piVar8[-0x16] = iVar7;
    }
    piVar8 = piVar8 + 1;
    puStack_14 = (undefined4 *)((int)puStack_14 + 1);
    iVar9 = iVar9 + 0x54;
  }
  return;
}

