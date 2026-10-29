// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00481850

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00481850(uint *param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  float fVar6;
  float *pfVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  uint local_10;
  
  param_1[0x22] = param_1[0x22] + 1;
  if (((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] < (int)param_1[0x25])) {
    (*(code *)param_1[3])(*param_1 * 0x60 + param_1[5],param_1 + 7);
    param_1[0x25] = 0;
    *param_1 = *param_1 + 1;
  }
  param_1[0x25] = param_1[0x25] + 1;
  local_10 = 0;
  if (*param_1 != 0) {
    iVar10 = 0;
    do {
      pfVar7 = (float *)(iVar10 + param_1[5]);
      *pfVar7 = pfVar7[3] + *pfVar7;
      pfVar7[1] = pfVar7[4] + pfVar7[1];
      pfVar7[2] = pfVar7[5] + pfVar7[2];
      pfVar7[3] = pfVar7[3] + pfVar7[6];
      pfVar7[4] = pfVar7[4] + pfVar7[7];
      pfVar7[5] = pfVar7[5] + pfVar7[8];
      pfVar7[0x12] = (float)((int)pfVar7[0x12] + 1);
      uVar9 = param_1[5];
      if (*(int *)(iVar10 + 0x4c + uVar9) < *(int *)(iVar10 + 0x48 + uVar9)) {
        (*(code *)param_1[3])(iVar10 + uVar9,param_1 + 7);
      }
      puVar1 = (undefined4 *)(iVar10 + param_1[5]);
      uVar2 = *puVar1;
      uVar3 = puVar1[1];
      uVar4 = puVar1[2];
      iVar5 = puVar1[0x15];
      fVar6 = (float)*(int *)(iVar10 + 0x48 + param_1[5]) * (float)puVar1[0xf] * _DAT_004c7a64 +
              _DAT_004c7118;
      *(float *)(iVar5 + 0x1c) = fVar6;
      *(float *)(iVar5 + 0x20) = fVar6;
      puVar1 = *(undefined4 **)(iVar10 + 0x54 + param_1[5]);
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0;
      iVar5 = *(int *)(param_1[5] + iVar10 + 0x54);
      uVar9 = *(uint *)(param_1[5] + iVar10 + 0x48) & 0x7f;
      *(undefined4 *)(iVar5 + 0xc) = uVar2;
      *(short *)(iVar5 + 0x3c) = (short)uVar9 * 0x200;
      *(undefined4 *)(iVar5 + 0x10) = uVar3;
      *(undefined4 *)(iVar5 + 0x14) = uVar4;
      *(undefined2 *)(iVar5 + 0x38) = 0;
      *(undefined2 *)(iVar5 + 0x3a) = 0;
      *(byte *)(iVar5 + 0x3f) = (uVar9 == 0x7fff80) << 4 | *(byte *)(iVar5 + 0x3f) & 0xef | 0xc;
      uVar9 = *(uint *)(iVar10 + 0x44 + param_1[5]);
      iVar5 = iVar10 + param_1[5];
      iVar8 = __ftol();
      iVar10 = iVar10 + 0x60;
      *(uint *)(*(int *)(iVar5 + 0x54) + 0x34) = uVar9 & 0xffffff | iVar8 << 0x18;
      local_10 = local_10 + 1;
    } while (local_10 < *param_1);
  }
  return;
}


