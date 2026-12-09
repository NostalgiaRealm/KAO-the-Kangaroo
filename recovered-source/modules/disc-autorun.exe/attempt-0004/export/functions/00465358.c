/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00465358 FUN_00465358
 * Signature and identifiers may be inferred. Body: 00465358-00465674
 * Decompiler message: 
 */

undefined4 FUN_00465358(int *param_1)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  byte *pbVar7;
  byte *pbVar8;
  int iVar9;
  uint uStack_138;
  int iStack_134;
  byte *pbStack_12c;
  byte *pbStack_128;
  byte bStack_123;
  byte bStack_122;
  byte bStack_121;
  byte bStack_120;
  byte bStack_11f;
  byte bStack_11e;
  byte bStack_11d;
  byte bStack_11c;
  byte bStack_11b;
  byte bStack_11a;
  byte bStack_119;
  byte bStack_118;
  byte bStack_117;
  byte bStack_116;
  byte bStack_115;
  byte bStack_114;
  byte abStack_110 [256];
  
  puVar4 = (undefined4 *)param_1[5];
  iVar5 = puVar4[1];
  pbVar7 = (byte *)*puVar4;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar4[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar4[1];
    pbVar7 = (byte *)*puVar4;
  }
  iVar5 = iVar5 + -1;
  bVar2 = *pbVar7;
  pbVar7 = pbVar7 + 1;
  if (iVar5 == 0) {
    iVar5 = (*(code *)puVar4[3])(param_1);
    if (iVar5 == 0) {
      return 0;
    }
    iVar5 = puVar4[1];
    pbVar7 = (byte *)*puVar4;
  }
  iVar5 = iVar5 + -1;
  pbVar8 = pbVar7 + 1;
  iVar1 = (uint)bVar2 * 0x100 + (uint)*pbVar7 + -2;
  do {
    if (iVar1 < 1) {
      *puVar4 = pbVar8;
      puVar4[1] = iVar5;
      return 1;
    }
    if (iVar5 == 0) {
      iVar5 = (*(code *)puVar4[3])(param_1);
      if (iVar5 == 0) {
        return 0;
      }
      iVar5 = puVar4[1];
      pbVar8 = (byte *)*puVar4;
    }
    iVar5 = iVar5 + -1;
    bVar2 = *pbVar8;
    uStack_138 = (uint)bVar2;
    pbVar8 = pbVar8 + 1;
    iVar9 = *param_1;
    *(undefined4 *)(iVar9 + 0x14) = 0x4f;
    *(uint *)(iVar9 + 0x18) = uStack_138;
    (**(code **)(*param_1 + 4))(param_1,1);
    iVar9 = 1;
    iStack_134 = 0;
    pbStack_12c = &bStack_123;
    do {
      if (iVar5 == 0) {
        iVar5 = (*(code *)puVar4[3])(param_1);
        if (iVar5 == 0) {
          return 0;
        }
        iVar5 = puVar4[1];
        pbVar8 = (byte *)*puVar4;
      }
      bVar3 = *pbVar8;
      pbVar8 = pbVar8 + 1;
      *pbStack_12c = bVar3;
      iStack_134 = iStack_134 + (uint)bVar3;
      pbStack_12c = pbStack_12c + 1;
      iVar5 = iVar5 + -1;
      iVar9 = iVar9 + 1;
    } while (iVar9 < 0x11);
    iVar9 = *param_1;
    *(uint *)(iVar9 + 0x18) = (uint)bStack_123;
    *(uint *)(iVar9 + 0x1c) = (uint)bStack_122;
    *(uint *)(iVar9 + 0x20) = (uint)bStack_121;
    *(uint *)(iVar9 + 0x24) = (uint)bStack_120;
    *(uint *)(iVar9 + 0x28) = (uint)bStack_11f;
    *(uint *)(iVar9 + 0x2c) = (uint)bStack_11e;
    *(uint *)(iVar9 + 0x30) = (uint)bStack_11d;
    *(uint *)(iVar9 + 0x34) = (uint)bStack_11c;
    *(undefined4 *)(*param_1 + 0x14) = 0x55;
    (**(code **)(*param_1 + 4))(param_1,2);
    iVar9 = *param_1;
    *(uint *)(iVar9 + 0x18) = (uint)bStack_11b;
    *(uint *)(iVar9 + 0x1c) = (uint)bStack_11a;
    *(uint *)(iVar9 + 0x20) = (uint)bStack_119;
    *(uint *)(iVar9 + 0x24) = (uint)bStack_118;
    *(uint *)(iVar9 + 0x28) = (uint)bStack_117;
    *(uint *)(iVar9 + 0x2c) = (uint)bStack_116;
    *(uint *)(iVar9 + 0x30) = (uint)bStack_115;
    *(uint *)(iVar9 + 0x34) = (uint)bStack_114;
    *(undefined4 *)(*param_1 + 0x14) = 0x55;
    (**(code **)(*param_1 + 4))(param_1,2);
    if ((0x100 < iStack_134) || (iVar1 + -0x11 < iStack_134)) {
      *(undefined4 *)(*param_1 + 0x14) = 0x1c;
      (**(code **)*param_1)();
    }
    iVar9 = 0;
    pbStack_128 = abStack_110;
    if (0 < iStack_134) {
      do {
        if (iVar5 == 0) {
          iVar5 = (*(code *)puVar4[3])(param_1);
          if (iVar5 == 0) {
            return 0;
          }
          iVar5 = puVar4[1];
          pbVar8 = (byte *)*puVar4;
        }
        iVar5 = iVar5 + -1;
        *pbStack_128 = *pbVar8;
        pbVar8 = pbVar8 + 1;
        iVar9 = iVar9 + 1;
        pbStack_128 = pbStack_128 + 1;
      } while (iVar9 < iStack_134);
    }
    iVar1 = (iVar1 + -0x11) - iStack_134;
    if ((bVar2 & 0x10) == 0) {
      iVar9 = uStack_138 + 0x2c;
    }
    else {
      iVar9 = uStack_138 + 0x20;
      uStack_138 = uStack_138 - 0x10;
    }
    if (((int)uStack_138 < 0) || (3 < (int)uStack_138)) {
      iVar6 = *param_1;
      *(undefined4 *)(iVar6 + 0x14) = 0x1d;
      *(uint *)(iVar6 + 0x18) = uStack_138;
      (**(code **)*param_1)();
    }
    if (param_1[iVar9] == 0) {
      iVar6 = FUN_00466224((int)param_1);
      param_1[iVar9] = iVar6;
    }
    FUN_00459304();
    FUN_00459304();
  } while( true );
}

