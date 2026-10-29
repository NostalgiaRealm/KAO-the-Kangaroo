// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00481da0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00481da0(uint *param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  float fVar5;
  int iVar6;
  uint uVar7;
  float *pfVar8;
  int iVar9;
  int iVar10;
  uint uStack_10;
  
  if (((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] < (int)param_1[0x25])) {
    param_1[0x14] = param_1[0x22];
    (*(code *)param_1[3])(*param_1 * 0x60 + param_1[5],param_1 + 7);
    param_1[0x25] = 0;
    *param_1 = *param_1 + 1;
  }
  param_1[0x25] = param_1[0x25] + 1;
  iVar6 = __ftol();
  if (iVar6 == 0) {
    uVar7 = param_1[0x22] + 1;
  }
  else {
    uVar7 = __ftol();
  }
  param_1[0x22] = uVar7;
  if (0x80 < (int)uVar7) {
    thunk_FUN_004790a0(param_1,1);
    return;
  }
  uStack_10 = 0;
  if (*param_1 != 0) {
    iVar6 = 0;
    do {
      pfVar8 = (float *)(iVar6 + param_1[5]);
      *pfVar8 = pfVar8[3] + *pfVar8;
      pfVar8[1] = pfVar8[4] + pfVar8[1];
      pfVar8[2] = pfVar8[5] + pfVar8[2];
      pfVar8[3] = pfVar8[3] + pfVar8[6];
      pfVar8[4] = pfVar8[4] + pfVar8[7];
      pfVar8[5] = pfVar8[5] + pfVar8[8];
      pfVar8[0x12] = (float)((int)pfVar8[0x12] + 1);
      iVar9 = param_1[5] + iVar6;
      if (*(int *)(iVar9 + 0x4c) < *(int *)(iVar9 + 0x48)) {
        param_1[0x14] = param_1[0x22];
        (*(code *)param_1[3])(iVar9,param_1 + 7);
      }
      puVar1 = (undefined4 *)(iVar6 + param_1[5]);
      uVar2 = *puVar1;
      uVar3 = puVar1[1];
      uVar4 = puVar1[2];
      iVar9 = puVar1[0x15];
      fVar5 = (float)*(int *)(iVar6 + 0x48 + param_1[5]) * (float)puVar1[0xf] * _DAT_004c74f4 +
              _DAT_004c7134;
      *(float *)(iVar9 + 0x1c) = fVar5;
      *(float *)(iVar9 + 0x20) = fVar5;
      puVar1 = *(undefined4 **)(iVar6 + 0x54 + param_1[5]);
      *puVar1 = 0;
      puVar1[1] = 0;
      puVar1[2] = 0;
      iVar9 = *(int *)(param_1[5] + iVar6 + 0x54);
      uVar7 = *(uint *)(param_1[5] + iVar6 + 0x48) & 0x7f;
      *(undefined4 *)(iVar9 + 0xc) = uVar2;
      *(short *)(iVar9 + 0x3c) = (short)uVar7 * 0x200;
      *(undefined4 *)(iVar9 + 0x10) = uVar3;
      *(undefined4 *)(iVar9 + 0x14) = uVar4;
      *(undefined2 *)(iVar9 + 0x38) = 0;
      *(undefined2 *)(iVar9 + 0x3a) = 0;
      *(byte *)(iVar9 + 0x3f) = (uVar7 == 0x7fff80) << 4 | *(byte *)(iVar9 + 0x3f) & 0xef | 0xc;
      uVar7 = *(uint *)(iVar6 + 0x44 + param_1[5]);
      iVar9 = iVar6 + param_1[5];
      iVar10 = __ftol();
      iVar6 = iVar6 + 0x60;
      *(uint *)(*(int *)(iVar9 + 0x54) + 0x34) = uVar7 & 0xffffff | iVar10 << 0x18;
      uStack_10 = uStack_10 + 1;
    } while (uStack_10 < *param_1);
  }
  return;
}


