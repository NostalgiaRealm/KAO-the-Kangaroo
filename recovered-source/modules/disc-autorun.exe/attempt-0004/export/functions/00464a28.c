/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00464a28 FUN_00464a28
 * Signature and identifiers may be inferred. Body: 00464a28-00464d67
 * Decompiler message: 
 */

undefined4 FUN_00464a28(int *param_1)

{
  byte bVar1;
  byte bVar2;
  undefined4 *puVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint *puVar8;
  byte *pbVar9;
  byte *pbVar10;
  int iStack_28;
  undefined4 *puStack_14;
  
  puVar3 = (undefined4 *)param_1[5];
  iVar4 = puVar3[1];
  pbVar9 = (byte *)*puVar3;
  if (*(int *)(*(int *)((int)param_1 + 0x1aa) + 0x54) == 0) {
    *(undefined4 *)(*param_1 + 0x14) = 0x3d;
    (**(code **)*param_1)();
  }
  if (iVar4 == 0) {
    iVar4 = (*(code *)puVar3[3])(param_1);
    if (iVar4 == 0) {
      return 0;
    }
    iVar4 = puVar3[1];
    pbVar9 = (byte *)*puVar3;
  }
  iVar4 = iVar4 + -1;
  bVar1 = *pbVar9;
  pbVar9 = pbVar9 + 1;
  if (iVar4 == 0) {
    iVar4 = (*(code *)puVar3[3])(param_1);
    if (iVar4 == 0) {
      return 0;
    }
    iVar4 = puVar3[1];
    pbVar9 = (byte *)*puVar3;
  }
  iVar4 = iVar4 + -1;
  bVar2 = *pbVar9;
  pbVar9 = pbVar9 + 1;
  if (iVar4 == 0) {
    iVar4 = (*(code *)puVar3[3])(param_1);
    if (iVar4 == 0) {
      return 0;
    }
    iVar4 = puVar3[1];
    pbVar9 = (byte *)*puVar3;
  }
  iVar4 = iVar4 + -1;
  uVar5 = (uint)*pbVar9;
  pbVar9 = pbVar9 + 1;
  if ((((uint)bVar1 * 0x100 + (uint)bVar2 != uVar5 * 2 + 6) || (uVar5 == 0)) || (4 < uVar5)) {
    *(undefined4 *)(*param_1 + 0x14) = 9;
    (**(code **)*param_1)();
  }
  iVar7 = *param_1;
  *(undefined4 *)(iVar7 + 0x14) = 0x66;
  *(uint *)(iVar7 + 0x18) = uVar5;
  (**(code **)(*param_1 + 4))(param_1,1);
  *(uint *)((int)param_1 + 0x13a) = uVar5;
  iStack_28 = 0;
  puStack_14 = (undefined4 *)((int)param_1 + 0x13e);
  if (uVar5 != 0) {
    do {
      if (iVar4 == 0) {
        iVar4 = (*(code *)puVar3[3])(param_1);
        if (iVar4 == 0) {
          return 0;
        }
        iVar4 = puVar3[1];
        pbVar9 = (byte *)*puVar3;
      }
      iVar4 = iVar4 + -1;
      uVar6 = (uint)*pbVar9;
      pbVar9 = pbVar9 + 1;
      if (iVar4 == 0) {
        iVar4 = (*(code *)puVar3[3])(param_1);
        if (iVar4 == 0) {
          return 0;
        }
        iVar4 = puVar3[1];
        pbVar9 = (byte *)*puVar3;
      }
      iVar4 = iVar4 + -1;
      bVar1 = *pbVar9;
      pbVar9 = pbVar9 + 1;
      puVar8 = (uint *)param_1[0x35];
      for (iVar7 = 0; iVar7 < param_1[8]; iVar7 = iVar7 + 1) {
        if (uVar6 == *puVar8) goto LAB_00464be4;
        puVar8 = puVar8 + 0x15;
      }
      iVar7 = *param_1;
      *(undefined4 *)(iVar7 + 0x14) = 5;
      *(uint *)(iVar7 + 0x18) = uVar6;
      (**(code **)*param_1)();
LAB_00464be4:
      *puStack_14 = puVar8;
      puVar8[5] = (int)(uint)bVar1 >> 4;
      puVar8[6] = bVar1 & 0xf;
      iVar7 = *param_1;
      *(uint *)(iVar7 + 0x18) = uVar6;
      *(uint *)(iVar7 + 0x1c) = puVar8[5];
      *(uint *)(iVar7 + 0x20) = puVar8[6];
      *(undefined4 *)(*param_1 + 0x14) = 0x67;
      (**(code **)(*param_1 + 4))(param_1,1);
      iStack_28 = iStack_28 + 1;
      puStack_14 = puStack_14 + 1;
    } while (iStack_28 < (int)uVar5);
  }
  if (iVar4 == 0) {
    iVar4 = (*(code *)puVar3[3])(param_1);
    if (iVar4 == 0) {
      return 0;
    }
    iVar4 = puVar3[1];
    pbVar9 = (byte *)*puVar3;
  }
  iVar4 = iVar4 + -1;
  pbVar10 = pbVar9 + 1;
  *(uint *)((int)param_1 + 0x182) = (uint)*pbVar9;
  if (iVar4 == 0) {
    iVar4 = (*(code *)puVar3[3])(param_1);
    if (iVar4 == 0) {
      return 0;
    }
    iVar4 = puVar3[1];
    pbVar10 = (byte *)*puVar3;
  }
  iVar4 = iVar4 + -1;
  pbVar9 = pbVar10 + 1;
  *(uint *)((int)param_1 + 0x186) = (uint)*pbVar10;
  if (iVar4 == 0) {
    iVar4 = (*(code *)puVar3[3])(param_1);
    if (iVar4 == 0) {
      return 0;
    }
    iVar4 = puVar3[1];
    pbVar9 = (byte *)*puVar3;
  }
  bVar1 = *pbVar9;
  *(int *)((int)param_1 + 0x18a) = (int)(uint)bVar1 >> 4;
  *(uint *)((int)param_1 + 0x18e) = bVar1 & 0xf;
  iVar7 = *param_1;
  *(undefined4 *)(iVar7 + 0x18) = *(undefined4 *)((int)param_1 + 0x182);
  *(undefined4 *)(iVar7 + 0x1c) = *(undefined4 *)((int)param_1 + 0x186);
  *(undefined4 *)(iVar7 + 0x20) = *(undefined4 *)((int)param_1 + 0x18a);
  *(undefined4 *)(iVar7 + 0x24) = *(undefined4 *)((int)param_1 + 0x18e);
  *(undefined4 *)(*param_1 + 0x14) = 0x68;
  (**(code **)(*param_1 + 4))(param_1,1);
  *(undefined4 *)(*(int *)((int)param_1 + 0x1aa) + 0x58) = 0;
  param_1[0x23] = param_1[0x23] + 1;
  *puVar3 = pbVar9 + 1;
  puVar3[1] = iVar4 + -1;
  return 1;
}

