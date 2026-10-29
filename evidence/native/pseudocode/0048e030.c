// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0048e030

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048e030(uint *param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  float fVar7;
  uint *puVar8;
  float *pfVar9;
  int iVar10;
  byte bVar11;
  int iVar12;
  uint local_14;
  
  puVar8 = param_1;
  iVar12 = 0;
  if (((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] < (int)param_1[0x25])) {
    thunk_FUN_0048df70(*param_1 * 0x60 + param_1[5],param_1 + 7);
    param_1[0x25] = 0;
    *param_1 = *param_1 + 1;
  }
  uVar2 = *param_1;
  param_1[0x25] = param_1[0x25] + 1;
  param_1[0x22] = param_1[0x22] + 1;
  param_1 = (uint *)0x0;
  local_14 = 0;
  if (uVar2 != 0) {
    do {
      pfVar9 = (float *)(puVar8[5] + iVar12);
      *pfVar9 = *pfVar9 + pfVar9[3];
      pfVar9[1] = pfVar9[4] + pfVar9[1];
      pfVar9[2] = pfVar9[5] + pfVar9[2];
      pfVar9[3] = pfVar9[3] + pfVar9[6];
      pfVar9[4] = pfVar9[4] + pfVar9[7];
      pfVar9[5] = pfVar9[5] + pfVar9[8];
      pfVar9[0x12] = (float)((int)pfVar9[0x12] + 1);
      pfVar9 = (float *)(puVar8[5] + 0x40 + iVar12);
      if (*(float *)(puVar8[5] + 0x40 + iVar12) <= (float)_DAT_004c7230) {
        *pfVar9 = *pfVar9 + (float)_DAT_004c7290;
      }
      else {
        *pfVar9 = 1.0;
      }
      puVar1 = (undefined4 *)(puVar8[5] + iVar12);
      uVar3 = *puVar1;
      uVar4 = puVar1[1];
      uVar5 = puVar1[2];
      fVar7 = ((float)(int)puVar1[0x12] * (float)_DAT_004c78f8 + (float)_DAT_004c71f0) *
              (float)_DAT_004c7108;
      if ((int)puVar1[0x13] <= (int)puVar1[0x12]) {
        param_1 = (uint *)((int)param_1 + 1);
        fVar7 = _DAT_004c7084;
      }
      iVar10 = puVar1[0x15];
      *(float *)(iVar10 + 0x1c) = fVar7;
      *(float *)(iVar10 + 0x20) = fVar7;
      uVar2 = puVar8[5];
      uVar6 = *(uint *)(uVar2 + 0x44 + iVar12);
      iVar10 = __ftol();
      *(uint *)(*(int *)(uVar2 + iVar12 + 0x54) + 0x34) = uVar6 & 0xffffff | iVar10 << 0x18;
      bVar11 = (((byte)local_14 & 1) * '\x02' + -1) *
               (char)*(undefined4 *)(puVar8[5] + iVar12 + 0x48);
      iVar10 = *(int *)(puVar8[5] + iVar12 + 0x54);
      *(ushort *)(iVar10 + 0x3c) = (ushort)bVar11 << 8;
      *(undefined4 *)(iVar10 + 0xc) = uVar3;
      *(undefined4 *)(iVar10 + 0x10) = uVar4;
      *(undefined4 *)(iVar10 + 0x14) = uVar5;
      *(undefined2 *)(iVar10 + 0x38) = 0;
      *(undefined2 *)(iVar10 + 0x3a) = 0;
      iVar12 = iVar12 + 0x60;
      local_14 = local_14 + 1;
      *(byte *)(iVar10 + 0x3f) = (bVar11 == 0xffff00) << 4 | *(byte *)(iVar10 + 0x3f) & 0xef | 0xc;
    } while (local_14 < *puVar8);
  }
  if ((int)*puVar8 <= (int)param_1) {
    thunk_FUN_004790a0(puVar8,1);
  }
  return;
}


