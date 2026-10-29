// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00491230

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00491230(uint *param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  float fVar7;
  uint *puVar8;
  float *pfVar9;
  int iVar10;
  int iVar11;
  uint local_10;
  
  puVar8 = param_1;
  param_1[0x22] = param_1[0x22] + 1;
  if (((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] <= (int)param_1[0x25])) {
    (*(code *)param_1[3])(*param_1 * 0x60 + param_1[5],param_1 + 7);
    param_1[0x25] = 0;
    *param_1 = *param_1 + 1;
  }
  uVar2 = *param_1;
  iVar11 = 0;
  param_1[0x25] = param_1[0x25] + 1;
  param_1 = (uint *)0x0;
  local_10 = 0;
  if (uVar2 != 0) {
    do {
      pfVar9 = (float *)(iVar11 + puVar8[5]);
      *pfVar9 = *pfVar9 + pfVar9[3];
      pfVar9[1] = pfVar9[4] + pfVar9[1];
      pfVar9[2] = pfVar9[5] + pfVar9[2];
      pfVar9[3] = pfVar9[3] + pfVar9[6];
      pfVar9[4] = pfVar9[4] + pfVar9[7];
      pfVar9[5] = pfVar9[5] + pfVar9[8];
      pfVar9[0x12] = (float)((int)pfVar9[0x12] + 1);
      uVar2 = puVar8[5];
      if ((*(int *)(iVar11 + 0x4c + uVar2) < *(int *)(iVar11 + 0x48 + uVar2)) && (puVar8[0x37] == 0)
         ) {
        (*(code *)puVar8[3])(iVar11 + uVar2,puVar8 + 7);
      }
      puVar1 = (undefined4 *)(iVar11 + puVar8[5]);
      uVar3 = *puVar1;
      uVar4 = puVar1[1];
      uVar5 = puVar1[2];
      iVar6 = puVar1[0x12];
      if ((_DAT_004c7070 - (double)iVar6 / (double)(int)puVar1[0x13]) * _DAT_004c74a0 <
          (double)_DAT_004c7084) {
        param_1 = (uint *)((int)param_1 + 1);
      }
      iVar10 = puVar1[0x15];
      fVar7 = (float)iVar6 * (float)_DAT_004c7460 + (float)puVar1[0xf];
      *(short *)(iVar10 + 0x3c) = (short)(iVar6 << 6);
      *(undefined4 *)(iVar10 + 0xc) = uVar3;
      *(undefined4 *)(iVar10 + 0x10) = uVar4;
      *(undefined2 *)(iVar10 + 0x38) = 0;
      *(undefined4 *)(iVar10 + 0x14) = uVar5;
      *(undefined2 *)(iVar10 + 0x3a) = 0;
      *(byte *)(iVar10 + 0x3f) =
           (iVar6 << 6 == -0x10000) << 4 | *(byte *)(iVar10 + 0x3f) & 0xef | 0xc;
      iVar6 = *(int *)(iVar11 + 0x54 + puVar8[5]);
      *(float *)(iVar6 + 0x1c) = fVar7;
      *(float *)(iVar6 + 0x20) = fVar7;
      puVar1 = *(undefined4 **)(iVar11 + 0x54 + puVar8[5]);
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0;
      uVar2 = *(uint *)(iVar11 + 0x44 + puVar8[5]);
      iVar6 = iVar11 + puVar8[5];
      iVar10 = __ftol();
      iVar11 = iVar11 + 0x60;
      *(uint *)(*(int *)(iVar6 + 0x54) + 0x34) = uVar2 & 0xffffff | iVar10 << 0x18;
      local_10 = local_10 + 1;
    } while (local_10 < *puVar8);
  }
  if ((puVar8[0x37] != 0) && (param_1 == (uint *)*puVar8)) {
    puVar8[0x36] = 0;
    thunk_FUN_004790a0(puVar8,1);
  }
  return;
}


