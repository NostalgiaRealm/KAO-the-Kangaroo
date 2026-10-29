/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00465678 FUN_00465678
 * Signature and identifiers may be inferred. Body: 00465678-004658fb
 * Decompiler message: 
 */

undefined4 FUN_00465678(int *param_1)

{
  byte bVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  ushort uVar7;
  uint uVar8;
  ushort *puVar9;
  byte *pbVar10;
  byte *pbVar11;
  int iStack_24;
  int *piStack_14;
  
  puVar2 = (undefined4 *)param_1[5];
  iVar4 = puVar2[1];
  pbVar10 = (byte *)*puVar2;
  if (iVar4 == 0) {
    iVar4 = (*(code *)puVar2[3])(param_1);
    if (iVar4 == 0) {
      return 0;
    }
    iVar4 = puVar2[1];
    pbVar10 = (byte *)*puVar2;
  }
  iVar4 = iVar4 + -1;
  bVar1 = *pbVar10;
  pbVar10 = pbVar10 + 1;
  if (iVar4 == 0) {
    iVar4 = (*(code *)puVar2[3])(param_1);
    if (iVar4 == 0) {
      return 0;
    }
    iVar4 = puVar2[1];
    pbVar10 = (byte *)*puVar2;
  }
  iVar4 = iVar4 + -1;
  pbVar11 = pbVar10 + 1;
  iVar6 = (uint)bVar1 * 0x100 + (uint)*pbVar10 + -2;
  do {
    iVar3 = iVar6;
    if (iVar3 < 1) {
      *puVar2 = pbVar11;
      puVar2[1] = iVar4;
      return 1;
    }
    if (iVar4 == 0) {
      iVar4 = (*(code *)puVar2[3])(param_1);
      if (iVar4 == 0) {
        return 0;
      }
      iVar4 = puVar2[1];
      pbVar11 = (byte *)*puVar2;
    }
    iVar4 = iVar4 + -1;
    bVar1 = *pbVar11;
    pbVar11 = pbVar11 + 1;
    iVar5 = (int)(uint)bVar1 >> 4;
    uVar8 = bVar1 & 0xf;
    iVar6 = *param_1;
    *(undefined4 *)(iVar6 + 0x14) = 0x50;
    *(uint *)(iVar6 + 0x18) = uVar8;
    *(int *)(iVar6 + 0x1c) = iVar5;
    (**(code **)(*param_1 + 4))(param_1,1);
    if (3 < uVar8) {
      iVar6 = *param_1;
      *(undefined4 *)(iVar6 + 0x14) = 0x1e;
      *(uint *)(iVar6 + 0x18) = uVar8;
      (**(code **)*param_1)();
    }
    if (param_1[uVar8 + 0x28] == 0) {
      iVar6 = FUN_0046620c((int)param_1);
      param_1[uVar8 + 0x28] = iVar6;
    }
    puVar9 = (ushort *)param_1[uVar8 + 0x28];
    iStack_24 = 0;
    piStack_14 = &DAT_0047bf98;
    do {
      if (iVar5 == 0) {
        if (iVar4 == 0) {
          iVar4 = (*(code *)puVar2[3])(param_1);
          if (iVar4 == 0) {
            return 0;
          }
          iVar4 = puVar2[1];
          pbVar11 = (byte *)*puVar2;
        }
        uVar7 = (ushort)*pbVar11;
      }
      else {
        if (iVar4 == 0) {
          iVar4 = (*(code *)puVar2[3])(param_1);
          if (iVar4 == 0) {
            return 0;
          }
          iVar4 = puVar2[1];
          pbVar11 = (byte *)*puVar2;
        }
        iVar4 = iVar4 + -1;
        bVar1 = *pbVar11;
        pbVar11 = pbVar11 + 1;
        if (iVar4 == 0) {
          iVar4 = (*(code *)puVar2[3])(param_1);
          if (iVar4 == 0) {
            return 0;
          }
          iVar4 = puVar2[1];
          pbVar11 = (byte *)*puVar2;
        }
        uVar7 = (ushort)bVar1 * 0x100 + (ushort)*pbVar11;
      }
      iVar4 = iVar4 + -1;
      pbVar11 = pbVar11 + 1;
      puVar9[*piStack_14] = uVar7;
      iStack_24 = iStack_24 + 1;
      piStack_14 = piStack_14 + 1;
    } while (iStack_24 < 0x40);
    if (1 < *(int *)(*param_1 + 0x68)) {
      iStack_24 = 0;
      do {
        iVar6 = *param_1;
        *(uint *)(iVar6 + 0x18) = (uint)*puVar9;
        *(uint *)(iVar6 + 0x1c) = (uint)puVar9[1];
        *(uint *)(iVar6 + 0x20) = (uint)puVar9[2];
        *(uint *)(iVar6 + 0x24) = (uint)puVar9[3];
        *(uint *)(iVar6 + 0x28) = (uint)puVar9[4];
        *(uint *)(iVar6 + 0x2c) = (uint)puVar9[5];
        *(uint *)(iVar6 + 0x30) = (uint)puVar9[6];
        *(uint *)(iVar6 + 0x34) = (uint)puVar9[7];
        *(undefined4 *)(*param_1 + 0x14) = 0x5c;
        (**(code **)(*param_1 + 4))(param_1,2);
        iStack_24 = iStack_24 + 8;
        puVar9 = puVar9 + 8;
      } while (iStack_24 < 0x40);
    }
    iVar6 = iVar3 + -0x41;
    if (iVar5 != 0) {
      iVar6 = iVar3 + -0x81;
    }
  } while( true );
}

