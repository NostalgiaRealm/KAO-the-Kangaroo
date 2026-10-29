// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047aba0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047aba0(uint *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  float fVar6;
  float *pfVar7;
  undefined4 *puVar8;
  int iVar9;
  byte bVar10;
  int iVar11;
  uint local_18;
  
  if (((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] < (int)param_1[0x25])) {
    thunk_FUN_0047aac0(*param_1 * 0x60 + param_1[5],param_1 + 7);
    param_1[0x25] = 0;
    *param_1 = *param_1 + 1;
  }
  param_1[0x25] = param_1[0x25] + 1;
  param_1[0x22] = param_1[0x22] + 1;
  local_18 = 0;
  if (*param_1 != 0) {
    iVar11 = 0;
    do {
      pfVar7 = (float *)(param_1[5] + iVar11);
      *pfVar7 = pfVar7[3] + *pfVar7;
      pfVar7[1] = pfVar7[4] + pfVar7[1];
      pfVar7[2] = pfVar7[5] + pfVar7[2];
      pfVar7[3] = pfVar7[3] + pfVar7[6];
      pfVar7[4] = pfVar7[4] + pfVar7[7];
      pfVar7[5] = pfVar7[5] + pfVar7[8];
      pfVar7[0x12] = (float)((int)pfVar7[0x12] + 1);
      uVar1 = param_1[5];
      if (*(int *)(uVar1 + 0x4c + iVar11) <= *(int *)(uVar1 + 0x48 + iVar11)) {
        thunk_FUN_0047aac0(uVar1 + iVar11,param_1 + 7);
      }
      pfVar7 = (float *)(param_1[5] + 0x40 + iVar11);
      if (*(float *)(param_1[5] + 0x40 + iVar11) <= (float)_DAT_004c7230) {
        *pfVar7 = *pfVar7 + (float)_DAT_004c7290;
      }
      else {
        *pfVar7 = 1.0;
      }
      puVar8 = (undefined4 *)(param_1[5] + iVar11);
      uVar2 = *puVar8;
      uVar3 = puVar8[1];
      uVar4 = puVar8[2];
      iVar9 = puVar8[0x15];
      fVar6 = (float)param_1[0x15] *
              ((float)(int)puVar8[0x12] * (float)_DAT_004c78f8 + (float)_DAT_004c71f0) *
              (float)_DAT_004c7180;
      *(float *)(iVar9 + 0x1c) = fVar6;
      *(float *)(iVar9 + 0x20) = fVar6;
      uVar1 = param_1[5];
      uVar5 = *(uint *)(uVar1 + 0x44 + iVar11);
      iVar9 = __ftol();
      *(uint *)(*(int *)(uVar1 + iVar11 + 0x54) + 0x34) = uVar5 & 0xffffff | iVar9 << 0x18;
      bVar10 = (((byte)local_18 & 1) * '\x02' + -1) *
               (char)*(undefined4 *)(param_1[5] + iVar11 + 0x48);
      iVar9 = *(int *)(param_1[5] + iVar11 + 0x54);
      *(ushort *)(iVar9 + 0x3c) = (ushort)bVar10 << 8;
      *(undefined4 *)(iVar9 + 0xc) = uVar2;
      *(undefined4 *)(iVar9 + 0x10) = uVar3;
      *(undefined4 *)(iVar9 + 0x14) = uVar4;
      *(undefined2 *)(iVar9 + 0x38) = 0;
      *(undefined2 *)(iVar9 + 0x3a) = 0;
      *(byte *)(iVar9 + 0x3f) = (bVar10 == 0xffff00) << 4 | *(byte *)(iVar9 + 0x3f) & 0xef | 0xc;
      local_18 = local_18 + 1;
      iVar11 = iVar11 + 0x60;
    } while (local_18 < *param_1);
  }
  return;
}


