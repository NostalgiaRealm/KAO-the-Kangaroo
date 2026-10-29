// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401dcf

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort * thunk_FUN_00471760(int param_1,int param_2,ushort *param_3,uint param_4,int param_5)

{
  ushort uVar1;
  uint uVar2;
  bool bVar3;
  int iVar4;
  ushort *puVar5;
  int iVar6;
  undefined4 *puVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  int iStack_20;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  iVar6 = param_5;
  iVar4 = param_4;
  if (param_1 == 3) {
    uVar10 = param_2 << 0x18;
    iVar4 = (uint)*param_3 * 0x20 + param_4;
    *(uint *)(iVar4 + 0x1c) = *(uint *)(param_5 + (uint)*param_3 * 4) & 0xffffff | uVar10;
    fStack_18 = (float)param_3[1] * _DAT_004c73a4;
    iVar6 = (uint)param_3[3] * 0x20 + param_4;
    fStack_14 = (float)param_3[2] * _DAT_004c73a4;
    *(uint *)(iVar6 + 0x1c) = *(uint *)(param_5 + (uint)param_3[3] * 4) & 0xffffff | uVar10;
    fStack_10 = (float)param_3[4] * _DAT_004c73a4;
    iVar8 = (uint)param_3[6] * 0x20 + param_4;
    fStack_c = (float)param_3[5] * _DAT_004c73a4;
    *(uint *)(iVar8 + 0x1c) = *(uint *)(param_5 + (uint)param_3[6] * 4) & 0xffffff | uVar10;
    fStack_8 = (float)param_3[7] * _DAT_004c73a4;
    fStack_4 = (float)param_3[8] * _DAT_004c73a4;
    thunk_FUN_00470140(iVar4,iVar6,iVar8,&fStack_18);
    return param_3 + 9;
  }
  iStack_20 = param_1 + -2;
  bVar3 = false;
LAB_004718b9:
  uVar10 = *(uint *)((uint)*param_3 * 0x20 + 0x18 + iVar4);
  param_4 = *(uint *)((uint)param_3[3] * 0x20 + 0x18 + iVar4);
  do {
    iStack_20 = iStack_20 + -1;
    if (iStack_20 < 0) {
      return param_3 + 6;
    }
    uVar2 = *(uint *)((uint)param_3[6] * 0x20 + 0x18 + iVar4);
    if (((uVar2 | param_4 | uVar10) & 0x10) == 0) {
      if (!bVar3) break;
      iVar8 = (uint)*param_3 * 0x20 + iVar4;
      _DAT_0057cd38 = param_2 << 0x18;
      DAT_0057cd08 = *(undefined4 *)(iVar8 + 8);
      DAT_0057cd0c = *(undefined4 *)(iVar8 + 0xc);
      DAT_0057cd00 = *(undefined4 *)(iVar8 + 0x10);
      DAT_0057cd04 = *(undefined4 *)(iVar8 + 0x14);
      DAT_0057cd18 = *(uint *)(iVar6 + (uint)*param_3 * 4) & 0xffffff | _DAT_0057cd38;
      DAT_0057cd10 = (float)param_3[1] * _DAT_004c73a4;
      DAT_0057cd14 = (float)param_3[2] * _DAT_004c73a4;
      iVar8 = (uint)param_3[3] * 0x20 + iVar4;
      _DAT_0057cd48 = *(undefined4 *)(iVar8 + 8);
      _DAT_0057cd4c = *(undefined4 *)(iVar8 + 0xc);
      _DAT_0057cd40 = *(undefined4 *)(iVar8 + 0x10);
      _DAT_0057cd44 = *(undefined4 *)(iVar8 + 0x14);
      _DAT_0057cd58 = *(uint *)(iVar6 + (uint)param_3[3] * 4) & 0xffffff | _DAT_0057cd38;
      _DAT_0057cd50 = (float)param_3[4] * _DAT_004c73a4;
      _DAT_0057cd54 = (float)param_3[5] * _DAT_004c73a4;
      iVar8 = (uint)param_3[6] * 0x20 + iVar4;
      DAT_0057cd28 = *(undefined4 *)(iVar8 + 8);
      DAT_0057cd2c = *(undefined4 *)(iVar8 + 0xc);
      DAT_0057cd20 = *(undefined4 *)(iVar8 + 0x10);
      DAT_0057cd24 = *(undefined4 *)(iVar8 + 0x14);
      _DAT_0057cd38 = *(uint *)(iVar6 + (uint)param_3[6] * 4) & 0xffffff | _DAT_0057cd38;
      _DAT_0057cd30 = (float)param_3[7] * _DAT_004c73a4;
      _DAT_0057cd34 = (float)param_3[8] * _DAT_004c73a4;
      thunk_FUN_0043a3f0(&DAT_0057cd00,3);
    }
    else {
      uVar10 = param_2 << 0x18;
      if (bVar3) {
        iVar8 = (uint)*param_3 * 0x20 + iVar4;
        *(uint *)(iVar8 + 0x1c) = *(uint *)(iVar6 + (uint)*param_3 * 4) & 0xffffff | uVar10;
        fStack_18 = (float)param_3[1] * _DAT_004c73a4;
        fStack_14 = (float)param_3[2] * _DAT_004c73a4;
        iVar9 = (uint)param_3[3] * 0x20 + iVar4;
        *(uint *)(iVar9 + 0x1c) = *(uint *)(iVar6 + (uint)param_3[3] * 4) & 0xffffff | uVar10;
        fStack_8 = (float)param_3[4] * _DAT_004c73a4;
        fStack_4 = (float)param_3[5] * _DAT_004c73a4;
        iVar11 = (uint)param_3[6] * 0x20 + iVar4;
        *(uint *)(iVar11 + 0x1c) = *(uint *)(iVar6 + (uint)param_3[6] * 4) & 0xffffff | uVar10;
        fStack_10 = (float)param_3[7] * _DAT_004c73a4;
        fStack_c = (float)param_3[8] * _DAT_004c73a4;
        thunk_FUN_00470140(iVar8,iVar11,iVar9,&fStack_18);
      }
      else {
        iVar8 = (uint)*param_3 * 0x20 + iVar4;
        *(uint *)(iVar8 + 0x1c) = *(uint *)(iVar6 + (uint)*param_3 * 4) & 0xffffff | uVar10;
        fStack_18 = (float)param_3[1] * _DAT_004c73a4;
        fStack_14 = (float)param_3[2] * _DAT_004c73a4;
        iVar9 = (uint)param_3[3] * 0x20 + iVar4;
        *(uint *)(iVar9 + 0x1c) = *(uint *)(iVar6 + (uint)param_3[3] * 4) & 0xffffff | uVar10;
        fStack_10 = (float)param_3[4] * _DAT_004c73a4;
        fStack_c = (float)param_3[5] * _DAT_004c73a4;
        iVar11 = (uint)param_3[6] * 0x20 + iVar4;
        *(uint *)(iVar11 + 0x1c) = *(uint *)(iVar6 + (uint)param_3[6] * 4) & 0xffffff | uVar10;
        fStack_8 = (float)param_3[7] * _DAT_004c73a4;
        fStack_4 = (float)param_3[8] * _DAT_004c73a4;
        thunk_FUN_00470140(iVar8,iVar9,iVar11,&fStack_18);
      }
    }
    param_3 = param_3 + 3;
    bVar3 = (bool)(bVar3 ^ 1);
    uVar10 = param_4;
    param_4 = uVar2;
  } while( true );
  if (param_2 == 0xff) {
    param_5 = 3;
    puVar5 = param_3;
    puVar7 = &DAT_0057cd0c;
    do {
      uVar1 = *puVar5;
      iVar8 = (uint)uVar1 * 0x20 + iVar4;
      puVar7[-1] = *(undefined4 *)(iVar8 + 8);
      *puVar7 = *(undefined4 *)(iVar8 + 0xc);
      puVar7[-3] = *(undefined4 *)(iVar8 + 0x10);
      puVar7[-2] = *(undefined4 *)(iVar8 + 0x14);
      puVar7[3] = *(uint *)(iVar6 + (uint)uVar1 * 4) | 0xff000000;
      puVar7[1] = (float)puVar5[1] * _DAT_004c73a4;
      param_5 = param_5 + -1;
      puVar7[2] = (float)puVar5[2] * _DAT_004c73a4;
      puVar5 = puVar5 + 3;
      puVar7 = puVar7 + 8;
    } while (param_5 != 0);
  }
  else {
    param_5 = 3;
    puVar5 = param_3;
    puVar7 = &DAT_0057cd0c;
    do {
      uVar1 = *puVar5;
      iVar8 = (uint)uVar1 * 0x20 + iVar4;
      puVar7[-1] = *(undefined4 *)(iVar8 + 8);
      *puVar7 = *(undefined4 *)(iVar8 + 0xc);
      puVar7[-3] = *(undefined4 *)(iVar8 + 0x10);
      puVar7[-2] = *(undefined4 *)(iVar8 + 0x14);
      puVar7[3] = *(uint *)(iVar6 + (uint)uVar1 * 4) & 0xffffff | param_2 << 0x18;
      puVar7[1] = (float)puVar5[1] * _DAT_004c73a4;
      param_5 = param_5 + -1;
      puVar7[2] = (float)puVar5[2] * _DAT_004c73a4;
      puVar5 = puVar5 + 3;
      puVar7 = puVar7 + 8;
    } while (param_5 != 0);
  }
  thunk_FUN_0043a3f0(&DAT_0057cd00,3);
  bVar3 = true;
  param_3 = param_3 + 3;
  goto LAB_004718b9;
}


