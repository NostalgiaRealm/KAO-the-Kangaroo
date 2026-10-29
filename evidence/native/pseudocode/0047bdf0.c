// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047bdf0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047bdf0(uint *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  float *pfVar4;
  int iVar5;
  undefined4 *puVar6;
  uint uVar7;
  int iVar8;
  float10 fVar9;
  
  uVar7 = param_1[0x22];
  param_1[0x22] = uVar7 + 1;
  if ((int)param_1[0x21] <= (int)(uVar7 + 1)) {
    thunk_FUN_004790a0(param_1,1);
    return;
  }
  if (((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] < (int)param_1[0x25])) {
    thunk_FUN_0047bd20(*param_1 * 0x60 + param_1[5],param_1 + 7);
    param_1[0x25] = 0;
    *param_1 = *param_1 + 1;
  }
  uVar7 = 0;
  param_1[0x25] = param_1[0x25] + 1;
  if (*param_1 != 0) {
    iVar8 = 0;
    do {
      pfVar4 = (float *)(param_1[5] + iVar8);
      *pfVar4 = pfVar4[3] + *pfVar4;
      pfVar4[1] = pfVar4[4] + pfVar4[1];
      pfVar4[2] = pfVar4[5] + pfVar4[2];
      pfVar4[3] = pfVar4[3] + pfVar4[6];
      pfVar4[4] = pfVar4[4] + pfVar4[7];
      pfVar4[5] = pfVar4[5] + pfVar4[8];
      pfVar4[0x12] = (float)((int)pfVar4[0x12] + 1);
      puVar6 = (undefined4 *)(param_1[5] + iVar8);
      uVar1 = *puVar6;
      uVar2 = puVar6[1];
      uVar3 = puVar6[2];
      fVar9 = (float10)param_1[0x16] * (float10)_DAT_004c7470 * (float10)(int)puVar6[0x12] +
              (float10)(float)puVar6[0xf];
      iVar5 = puVar6[0x15];
      *(float *)(iVar5 + 0x1c) = (float)fVar9;
      *(float *)(iVar5 + 0x20) = (float)fVar9;
      puVar6 = *(undefined4 **)(param_1[5] + 0x54 + iVar8);
      *puVar6 = 0;
      puVar6[1] = 0;
      puVar6[2] = 0;
      iVar5 = *(int *)(param_1[5] + 0x54 + iVar8);
      *(undefined2 *)(iVar5 + 0x38) = 0x3fff;
      *(undefined2 *)(iVar5 + 0x3a) = 0;
      *(undefined2 *)(iVar5 + 0x3c) = 0;
      *(undefined4 *)(iVar5 + 0xc) = uVar1;
      *(undefined4 *)(iVar5 + 0x10) = uVar2;
      *(undefined4 *)(iVar5 + 0x14) = uVar3;
      *(byte *)(iVar5 + 0x3f) = *(byte *)(iVar5 + 0x3f) & 0xe3;
      iVar5 = __ftol();
      iVar8 = iVar8 + 0x60;
      uVar7 = uVar7 + 1;
      *(uint *)(*(int *)((param_1[5] - 0xc) + iVar8) + 0x34) = iVar5 << 0x18 | 0x4b4b50;
    } while (uVar7 < *param_1);
  }
  return;
}


