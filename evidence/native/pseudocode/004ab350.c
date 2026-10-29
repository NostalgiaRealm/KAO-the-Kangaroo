// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004ab350

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004ab350(int param_1)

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
  uint local_7c;
  float local_74;
  float local_70;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  float local_5c;
  float local_58;
  float local_54;
  float local_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  undefined4 local_38;
  undefined4 local_20;
  
  if ((*(uint *)(param_1 + 0x34) & 0x80000) == 0) {
    local_60 = *(undefined4 *)(param_1 + 0x78);
    local_68 = *(undefined4 *)(param_1 + 0x70);
    local_64 = *(undefined4 *)(param_1 + 0x74);
    local_5c = (*(float *)(param_1 + 0x10) + *(float *)(param_1 + 4)) * (float)_DAT_004c7108;
    uVar1 = *(uint *)(param_1 + 0x58);
    local_38 = *(undefined4 *)(param_1 + 0x7c);
    local_58 = *(float *)(param_1 + 8) - (float)_DAT_004c7030;
    local_54 = (*(float *)(param_1 + 0x18) + *(float *)(param_1 + 0xc)) * (float)_DAT_004c7108;
    if (uVar1 < 9) {
      local_7c = 1;
    }
    else {
      local_7c = uVar1 >> 3;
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
          local_74 = (*(float *)(iVar9 + iVar2) + *(float *)(iVar6 + iVar2) + *pfVar5) *
                     _DAT_004c7138;
          local_70 = (*(float *)(iVar9 + 4 + iVar2) + *(float *)(iVar7 + 4) + pfVar5[1]) *
                     _DAT_004c7138;
          local_48 = (*(float *)(iVar9 + iVar2 + 8) + *(float *)(iVar7 + 8) + pfVar5[2]) *
                     _DAT_004c7138;
        }
        else {
          iVar9 = (uint)*(ushort *)(iVar4 + 0x10) * 0x10;
          iVar6 = (uint)*(ushort *)(iVar4 + 0x12) * 0x10;
          iVar7 = iVar6 + iVar2;
          pfVar8 = (float *)((uint)*(ushort *)(iVar4 + 0x14) * 0x10 + iVar2);
          pfVar5 = (float *)((uint)*(ushort *)(iVar4 + 0x16) * 0x10 + iVar2);
          local_74 = (*(float *)(iVar9 + iVar2) + *(float *)(iVar6 + iVar2) + *pfVar8 + *pfVar5) *
                     _DAT_004c736c;
          local_70 = (*(float *)(iVar9 + 4 + iVar2) + *(float *)(iVar7 + 4) + pfVar8[1] + pfVar5[1])
                     * _DAT_004c736c;
          local_48 = (*(float *)(iVar9 + iVar2 + 8) + *(float *)(iVar7 + 8) + pfVar8[2] + pfVar5[2])
                     * _DAT_004c736c;
        }
        local_44 = local_74 - local_5c;
        local_40 = local_70 - local_58;
        local_50 = local_74;
        local_4c = local_70;
        local_3c = local_48 - local_54;
        fVar3 = SQRT(local_44 * local_44 + local_40 * local_40 + local_3c * local_3c);
        if (_DAT_004c7084 < fVar3) {
          fVar3 = _DAT_004c707c / fVar3;
          local_44 = local_44 * fVar3;
          local_40 = local_40 * fVar3;
          local_3c = local_3c * fVar3;
        }
        local_44 = local_44 * _DAT_004c7684;
        local_40 = local_40 * _DAT_004c7684;
        local_3c = local_3c * _DAT_004c7684;
        thunk_FUN_004764e0(0x13,&local_68,0,0);
        uVar10 = uVar10 + local_7c;
        iVar11 = iVar11 + local_7c * 0x20;
      } while (uVar10 < *(uint *)(param_1 + 0x58));
    }
    return;
  }
  local_5c = *(float *)(param_1 + 4);
  local_20 = 0;
  local_50 = *(float *)(param_1 + 0x10);
  local_58 = *(float *)(param_1 + 8);
  local_4c = *(float *)(param_1 + 0x14);
  local_54 = *(float *)(param_1 + 0xc);
  local_48 = *(float *)(param_1 + 0x18);
  thunk_FUN_004764e0(0x1e,&local_68,0,0);
  return;
}


