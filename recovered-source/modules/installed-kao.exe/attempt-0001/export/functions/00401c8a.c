/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401c8a thunk_FUN_0046f5b0
 * Signature and identifiers may be inferred. Body: 00401c8a-00401c8e
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort * thunk_FUN_0046f5b0(undefined4 *param_1,int param_2,ushort *param_3,undefined4 *param_4,
                           int param_5)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  bool bVar7;
  uint uVar8;
  undefined4 *puVar9;
  ushort *puVar10;
  int iVar11;
  undefined4 *puStack_38;
  undefined4 *puStack_34;
  undefined4 *puStack_30;
  undefined4 *puStack_2c;
  undefined4 *puStack_28;
  int iStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  if (param_1 == (undefined4 *)0x3) {
    uVar8 = param_2 << 0x18;
    *(uint *)((int)param_4 + 0x1c) = *(uint *)(param_5 + (uint)*param_3 * 4) & 0xffffff | uVar8;
    fStack_18 = (float)param_3[1] * 0.00390625;
    fStack_14 = (float)param_3[2] * 0.00390625;
    *(uint *)((int)param_4 + 0x3c) = *(uint *)(param_5 + (uint)param_3[3] * 4) & 0xffffff | uVar8;
    fStack_10 = (float)param_3[4] * 0.00390625;
    fStack_c = (float)param_3[5] * 0.00390625;
    *(uint *)((int)param_4 + 0x5c) = *(uint *)(param_5 + (uint)param_3[6] * 4) & 0xffffff | uVar8;
    fStack_8 = (float)param_3[7] * 0.00390625;
    fStack_4 = (float)param_3[8] * 0.00390625;
    thunk_FUN_00470140(param_4,(int)param_4 + 0x20,(int)param_4 + 0x40,&fStack_18);
    return param_3 + 9;
  }
  bVar7 = false;
  if ((int)param_1 + -3 < 0) {
    return param_3 + 6;
  }
  iStack_1c = (int)param_1 + -2;
  puStack_2c = (undefined4 *)((int)param_4 + 0x54);
  param_1 = (undefined4 *)((int)param_4 + 0x34);
  puStack_30 = (undefined4 *)((int)param_4 + 0x50);
  puStack_34 = (undefined4 *)((int)param_4 + 0x4c);
  puStack_38 = (undefined4 *)((int)param_4 + 0x48);
  puStack_28 = (undefined4 *)((int)param_4 + 0x2c);
  puVar9 = (undefined4 *)((int)param_4 + 0x28);
  iVar11 = (int)param_4;
  param_4 = (undefined4 *)((int)param_4 + 0x30);
  do {
    puVar10 = param_3;
    if (((*(uint *)(iVar11 + 0x58) | *(uint *)(iVar11 + 0x38) | *(uint *)(iVar11 + 0x18)) & 0x10) ==
        0) {
      if (bVar7) {
        DAT_0057cd08 = *(undefined4 *)(iVar11 + 8);
        DAT_0057cd0c = *(undefined4 *)(iVar11 + 0xc);
        DAT_0057cd00 = *(undefined4 *)(iVar11 + 0x10);
        DAT_0057cd04 = *(undefined4 *)(iVar11 + 0x14);
        _DAT_0057cd38 = param_2 << 0x18;
        DAT_0057cd18 = *(uint *)(param_5 + (uint)*puVar10 * 4) & 0xffffff | _DAT_0057cd38;
        uVar1 = puVar10[1];
        uVar2 = puVar10[2];
        _DAT_0057cd48 = *puVar9;
        _DAT_0057cd4c = *puStack_28;
        _DAT_0057cd40 = *param_4;
        _DAT_0057cd44 = *param_1;
        _DAT_0057cd58 = *(uint *)(param_5 + (uint)puVar10[3] * 4) & 0xffffff | _DAT_0057cd38;
        uVar3 = puVar10[4];
        uVar4 = puVar10[5];
        DAT_0057cd28 = *puStack_38;
        DAT_0057cd2c = *puStack_34;
        DAT_0057cd20 = *puStack_30;
        DAT_0057cd24 = *puStack_2c;
        _DAT_0057cd38 = *(uint *)(param_5 + (uint)puVar10[6] * 4) & 0xffffff | _DAT_0057cd38;
        uVar5 = puVar10[7];
        uVar6 = puVar10[8];
      }
      else {
        DAT_0057cd08 = *(undefined4 *)(iVar11 + 8);
        DAT_0057cd0c = *(undefined4 *)(iVar11 + 0xc);
        DAT_0057cd00 = *(undefined4 *)(iVar11 + 0x10);
        DAT_0057cd04 = *(undefined4 *)(iVar11 + 0x14);
        _DAT_0057cd58 = param_2 << 0x18;
        DAT_0057cd18 = *(uint *)(param_5 + (uint)*puVar10 * 4) & 0xffffff | _DAT_0057cd58;
        uVar1 = puVar10[1];
        uVar2 = puVar10[2];
        DAT_0057cd28 = *puVar9;
        DAT_0057cd2c = *puStack_28;
        DAT_0057cd20 = *param_4;
        DAT_0057cd24 = *param_1;
        _DAT_0057cd38 = *(uint *)(param_5 + (uint)puVar10[3] * 4) & 0xffffff | _DAT_0057cd58;
        uVar5 = puVar10[4];
        uVar6 = puVar10[5];
        _DAT_0057cd48 = *puStack_38;
        _DAT_0057cd4c = *puStack_34;
        _DAT_0057cd40 = *puStack_30;
        _DAT_0057cd44 = *puStack_2c;
        _DAT_0057cd58 = *(uint *)(param_5 + (uint)puVar10[6] * 4) & 0xffffff | _DAT_0057cd58;
        uVar3 = puVar10[7];
        uVar4 = puVar10[8];
      }
      _DAT_0057cd54 = (float)uVar4 * 0.00390625;
      _DAT_0057cd50 = (float)uVar3 * 0.00390625;
      _DAT_0057cd34 = (float)uVar6 * 0.00390625;
      _DAT_0057cd30 = (float)uVar5 * 0.00390625;
      DAT_0057cd14 = (float)uVar2 * 0.00390625;
      DAT_0057cd10 = (float)uVar1 * 0.00390625;
      thunk_FUN_0043a3f0(&DAT_0057cd00,3);
    }
    else {
      uVar8 = param_2 << 0x18;
      if (bVar7) {
        *(uint *)(iVar11 + 0x1c) = *(uint *)(param_5 + (uint)*puVar10 * 4) & 0xffffff | uVar8;
        fStack_18 = (float)puVar10[1] * 0.00390625;
        fStack_14 = (float)puVar10[2] * 0.00390625;
        *(uint *)(iVar11 + 0x3c) = *(uint *)(param_5 + (uint)puVar10[3] * 4) & 0xffffff | uVar8;
        fStack_8 = (float)puVar10[4] * 0.00390625;
        fStack_4 = (float)puVar10[5] * 0.00390625;
        *(uint *)(iVar11 + 0x5c) = *(uint *)(param_5 + (uint)puVar10[6] * 4) & 0xffffff | uVar8;
        fStack_10 = (float)puVar10[7] * 0.00390625;
        fStack_c = (float)puVar10[8] * 0.00390625;
        thunk_FUN_00470140(iVar11,iVar11 + 0x40,iVar11 + 0x20,&fStack_18);
      }
      else {
        *(uint *)(iVar11 + 0x1c) = *(uint *)(param_5 + (uint)*puVar10 * 4) & 0xffffff | uVar8;
        fStack_18 = (float)puVar10[1] * 0.00390625;
        fStack_14 = (float)puVar10[2] * 0.00390625;
        *(uint *)(iVar11 + 0x3c) = *(uint *)(param_5 + (uint)puVar10[3] * 4) & 0xffffff | uVar8;
        fStack_10 = (float)puVar10[4] * 0.00390625;
        fStack_c = (float)puVar10[5] * 0.00390625;
        *(uint *)(iVar11 + 0x5c) = *(uint *)(param_5 + (uint)puVar10[6] * 4) & 0xffffff | uVar8;
        fStack_8 = (float)puVar10[7] * 0.00390625;
        fStack_4 = (float)puVar10[8] * 0.00390625;
        thunk_FUN_00470140(iVar11,iVar11 + 0x20,iVar11 + 0x40,&fStack_18);
      }
    }
    puStack_28 = puStack_28 + 0x18;
    puStack_2c = puStack_2c + 0x18;
    puStack_30 = puStack_30 + 0x18;
    puStack_34 = puStack_34 + 0x18;
    puStack_38 = puStack_38 + 0x18;
    param_4 = param_4 + 0x18;
    param_1 = param_1 + 0x18;
    iVar11 = iVar11 + 0x60;
    puVar9 = puVar9 + 0x18;
    bVar7 = (bool)(bVar7 ^ 1);
    iStack_1c = iStack_1c + -1;
    param_3 = puVar10 + 3;
  } while (iStack_1c != 0);
  return puVar10 + 9;
}

