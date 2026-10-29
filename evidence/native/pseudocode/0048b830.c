// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0048b830

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048b830(uint *param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  float fVar5;
  uint *puVar6;
  float *pfVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  float10 fVar11;
  uint local_14;
  
  puVar6 = param_1;
  param_1[0x22] = param_1[0x22] + 1;
  if (((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] <= (int)param_1[0x25])) {
    (*(code *)param_1[3])(*param_1 * 0x60 + param_1[5],param_1 + 7);
    param_1[0x25] = 0;
    *param_1 = *param_1 + 1;
  }
  param_1[0x25] = param_1[0x25] + 1;
  param_1[0x10] = param_1[7];
  param_1[0x11] = param_1[8];
  param_1[0x12] = param_1[9];
  local_14 = 0;
  fVar11 = (float10)fsin(((float10)(int)param_1[0x22] * (float10)_DAT_004c7a68) /
                         (float10)param_1[0x14]);
  param_1[7] = (uint)(float)(fVar11 * (float10)_DAT_004c7128 + (float10)(float)param_1[10]);
  fVar11 = (float10)fsin((float10)(int)param_1[0x22] * (float10)_DAT_004c7a18);
  param_1[8] = (uint)(float)((fVar11 + (float10)_DAT_004c7070) * (float10)_DAT_004c7108 *
                             (float10)_DAT_004c7030 + (float10)(float)param_1[0xb]);
  fVar11 = (float10)fcos(((float10)(int)param_1[0x22] * (float10)_DAT_004c7a68) /
                         (float10)param_1[0x14]);
  param_1[9] = (uint)(float)(fVar11 * (float10)_DAT_004c7128 + (float10)(float)param_1[0xc]);
  if (*param_1 != 0) {
    iVar10 = 0;
    do {
      pfVar7 = (float *)(iVar10 + puVar6[5]);
      *pfVar7 = pfVar7[3] + *pfVar7;
      pfVar7[1] = pfVar7[4] + pfVar7[1];
      pfVar7[2] = pfVar7[5] + pfVar7[2];
      pfVar7[3] = pfVar7[3] + pfVar7[6];
      pfVar7[4] = pfVar7[4] + pfVar7[7];
      pfVar7[5] = pfVar7[5] + pfVar7[8];
      pfVar7[0x12] = (float)((int)pfVar7[0x12] + 1);
      puVar1 = (undefined4 *)(iVar10 + puVar6[5]);
      param_1 = (uint *)((float)*(int *)(iVar10 + 0x48 + puVar6[5]) / (float)(int)puVar1[0x13]);
      if ((float)_DAT_004c7070 < (float)param_1) {
        param_1 = (uint *)0x3f800000;
      }
      uVar2 = *puVar1;
      uVar3 = puVar1[1];
      fVar5 = ((float)_DAT_004c7070 - (float)param_1) * (float)_DAT_004c74a0 * (float)puVar1[0xf] *
              (float)_DAT_004c79b8;
      uVar4 = puVar1[2];
      if ((float)param_1 < (float)_DAT_004c7470) {
        fVar5 = fVar5 * (float)param_1 * (float)_DAT_004c7460;
      }
      iVar8 = puVar1[0x15];
      *(float *)(iVar8 + 0x1c) = fVar5;
      *(float *)(iVar8 + 0x20) = fVar5;
      iVar8 = *(int *)(iVar10 + puVar6[5] + 0x54);
      iVar9 = (local_14 + *(int *)(iVar10 + 0x48 + puVar6[5]) * 2) * 0x400;
      *(undefined4 *)(iVar8 + 0xc) = uVar2;
      *(short *)(iVar8 + 0x3c) = (short)iVar9;
      *(undefined4 *)(iVar8 + 0x10) = uVar3;
      *(undefined2 *)(iVar8 + 0x38) = 0;
      *(undefined4 *)(iVar8 + 0x14) = uVar4;
      *(undefined2 *)(iVar8 + 0x3a) = 0;
      *(byte *)(iVar8 + 0x3f) = (iVar9 == -0x10000) << 4 | *(byte *)(iVar8 + 0x3f) & 0xef | 0xc;
      iVar8 = __ftol();
      *(uint *)(*(int *)(iVar10 + 0x54 + puVar6[5]) + 0x34) = iVar8 << 0x18 | 0xffffff;
      iVar8 = puVar6[5] + iVar10;
      if (*(int *)(iVar8 + 0x4c) <= *(int *)(iVar8 + 0x48)) {
        (*(code *)puVar6[3])(iVar8,puVar6 + 7);
      }
      local_14 = local_14 + 1;
      iVar10 = iVar10 + 0x60;
    } while (local_14 < *puVar6);
  }
  if (puVar6[0x19] != 0) {
    thunk_FUN_00499f90(puVar6[0x26],puVar6 + 7);
  }
  return;
}


