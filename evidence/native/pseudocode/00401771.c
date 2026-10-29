// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401771

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004ab350(int param_1)

{
  uint uVar1;
  int iVar2;
  float fVar3;
  int iVar4;
  float *pfVar5;
  int iVar6;
  int iVar7;
  float *pfVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  uint uStack_7c;
  float fStack_74;
  float fStack_70;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_20;
  
  if ((*(uint *)(param_1 + 0x34) & 0x80000) == 0) {
    uStack_60 = *(undefined4 *)(param_1 + 0x78);
    uStack_68 = *(undefined4 *)(param_1 + 0x70);
    uStack_64 = *(undefined4 *)(param_1 + 0x74);
    fStack_5c = (*(float *)(param_1 + 0x10) + *(float *)(param_1 + 4)) * (float)_DAT_004c7108;
    uVar1 = *(uint *)(param_1 + 0x58);
    uStack_38 = *(undefined4 *)(param_1 + 0x7c);
    fStack_58 = *(float *)(param_1 + 8) - (float)_DAT_004c7030;
    fStack_54 = (*(float *)(param_1 + 0x18) + *(float *)(param_1 + 0xc)) * (float)_DAT_004c7108;
    if (uVar1 < 9) {
      uStack_7c = 1;
    }
    else {
      uStack_7c = uVar1 >> 3;
    }
    uVar10 = 0;
    if (uVar1 != 0) {
      iVar11 = 0;
      do {
        iVar2 = *(int *)(param_1 + 0x38);
        iVar4 = iVar11 + *(int *)(param_1 + 0x4c);
        if ((*(byte *)(iVar4 + 0x18) & 0x40) == 0) {
          iVar9 = (uint)*(ushort *)(iVar4 + 0x10) * 0x10;
          iVar6 = (uint)*(ushort *)(iVar4 + 0x12) * 0x10;
          iVar7 = iVar6 + iVar2;
          pfVar5 = (float *)((uint)*(ushort *)(iVar4 + 0x14) * 0x10 + iVar2);
          fStack_74 = (*(float *)(iVar9 + iVar2) + *(float *)(iVar6 + iVar2) + *pfVar5) *
                      _DAT_004c7138;
          fStack_70 = (*(float *)(iVar9 + 4 + iVar2) + *(float *)(iVar7 + 4) + pfVar5[1]) *
                      _DAT_004c7138;
          fStack_48 = (*(float *)(iVar9 + iVar2 + 8) + *(float *)(iVar7 + 8) + pfVar5[2]) *
                      _DAT_004c7138;
        }
        else {
          iVar9 = (uint)*(ushort *)(iVar4 + 0x10) * 0x10;
          iVar6 = (uint)*(ushort *)(iVar4 + 0x12) * 0x10;
          iVar7 = iVar6 + iVar2;
          pfVar8 = (float *)((uint)*(ushort *)(iVar4 + 0x14) * 0x10 + iVar2);
          pfVar5 = (float *)((uint)*(ushort *)(iVar4 + 0x16) * 0x10 + iVar2);
          fStack_74 = (*(float *)(iVar9 + iVar2) + *(float *)(iVar6 + iVar2) + *pfVar8 + *pfVar5) *
                      _DAT_004c736c;
          fStack_70 = (*(float *)(iVar9 + 4 + iVar2) + *(float *)(iVar7 + 4) + pfVar8[1] + pfVar5[1]
                      ) * _DAT_004c736c;
          fStack_48 = (*(float *)(iVar9 + iVar2 + 8) + *(float *)(iVar7 + 8) + pfVar8[2] + pfVar5[2]
                      ) * _DAT_004c736c;
        }
        fStack_44 = fStack_74 - fStack_5c;
        fStack_40 = fStack_70 - fStack_58;
        fStack_50 = fStack_74;
        fStack_4c = fStack_70;
        fStack_3c = fStack_48 - fStack_54;
        fVar3 = SQRT(fStack_44 * fStack_44 + fStack_40 * fStack_40 + fStack_3c * fStack_3c);
        if (_DAT_004c7084 < fVar3) {
          fVar3 = _DAT_004c707c / fVar3;
          fStack_44 = fStack_44 * fVar3;
          fStack_40 = fStack_40 * fVar3;
          fStack_3c = fStack_3c * fVar3;
        }
        fStack_44 = fStack_44 * _DAT_004c7684;
        fStack_40 = fStack_40 * _DAT_004c7684;
        fStack_3c = fStack_3c * _DAT_004c7684;
        thunk_FUN_004764e0(0x13,&uStack_68,0,0);
        uVar10 = uVar10 + uStack_7c;
        iVar11 = iVar11 + uStack_7c * 0x20;
      } while (uVar10 < *(uint *)(param_1 + 0x58));
    }
    return;
  }
  fStack_5c = *(float *)(param_1 + 4);
  uStack_20 = 0;
  fStack_50 = *(float *)(param_1 + 0x10);
  fStack_58 = *(float *)(param_1 + 8);
  fStack_4c = *(float *)(param_1 + 0x14);
  fStack_54 = *(float *)(param_1 + 0xc);
  fStack_48 = *(float *)(param_1 + 0x18);
  thunk_FUN_004764e0(0x1e,&uStack_68,0,0);
  return;
}


