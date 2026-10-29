// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047fdc0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047fdc0(uint *param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  undefined4 *puVar4;
  int iVar5;
  float fVar6;
  uint *puVar7;
  float *pfVar8;
  int iVar9;
  int iVar10;
  float10 fVar11;
  float10 fVar12;
  float10 fVar13;
  uint uVar14;
  float fVar15;
  uint local_1c;
  
  puVar7 = param_1;
  param_1[0x22] = param_1[0x22] + 1;
  thunk_FUN_00499f90(param_1[0x26],param_1 + 7);
  thunk_FUN_00499f20(param_1[0x26],0x43c80000,0x43800000,0x43280000);
  if ((int)param_1[0x22] < 8) {
    uVar14 = param_1[0x26];
    fVar15 = (float)(int)((8 - param_1[0x22]) * 100);
  }
  else {
    uVar14 = param_1[0x26];
    fVar15 = 0.0;
  }
  thunk_FUN_00499f60(uVar14,fVar15);
  if ((int)param_1[0x21] <= (int)param_1[0x22]) {
    thunk_FUN_004790a0(param_1,1);
    return;
  }
  if (((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] < (int)param_1[0x25])) {
    thunk_FUN_0047fd20(*param_1 * 0x60 + param_1[5],param_1 + 7);
    param_1[0x25] = 0;
    *param_1 = *param_1 + 1;
  }
  param_1[0x25] = param_1[0x25] + 1;
  local_1c = 0;
  if (*param_1 != 0) {
    iVar10 = 0;
    param_1 = (uint *)0x0;
    do {
      pfVar8 = (float *)(iVar10 + puVar7[5]);
      *pfVar8 = pfVar8[3] + *pfVar8;
      pfVar8[1] = pfVar8[4] + pfVar8[1];
      pfVar8[2] = pfVar8[5] + pfVar8[2];
      pfVar8[3] = pfVar8[3] + pfVar8[6];
      pfVar8[4] = pfVar8[4] + pfVar8[7];
      pfVar8[5] = pfVar8[5] + pfVar8[8];
      pfVar8[0x12] = (float)((int)pfVar8[0x12] + 1);
      pfVar8 = (float *)(iVar10 + puVar7[5]);
      fVar15 = *pfVar8;
      fVar1 = pfVar8[1];
      fVar2 = pfVar8[2];
      fVar11 = (float10)(int)pfVar8[0x12];
      fVar12 = (float10)((int)pfVar8[0x12] * 3);
      fVar13 = (float10)fcos(fVar11 * (float10)_DAT_004c7a38);
      fVar11 = (float10)fsin(fVar11 * (float10)_DAT_004c7a78);
      fVar6 = (float)(0x14 - (int)param_1) * pfVar8[0xf] *
              (float)(1 - (int)puVar7[0x22] / (int)puVar7[0x21]);
      fVar3 = pfVar8[0x15];
      *(float *)((int)fVar3 + 0x1c) = fVar6;
      *(float *)((int)fVar3 + 0x20) = fVar6;
      puVar4 = *(undefined4 **)(iVar10 + 0x54 + puVar7[5]);
      *puVar4 = 0;
      puVar4[1] = 0;
      puVar4[2] = 0;
      iVar5 = *(int *)(iVar10 + 0x54 + puVar7[5]);
      *(undefined2 *)(iVar5 + 0x38) = 0;
      *(undefined2 *)(iVar5 + 0x3a) = 0;
      *(undefined2 *)(iVar5 + 0x3c) = 0;
      *(float *)(iVar5 + 0xc) = (float)(fVar13 * fVar12 + (float10)fVar15);
      *(float *)(iVar5 + 0x10) = fVar1;
      *(float *)(iVar5 + 0x14) = (float)(fVar11 * fVar12 + (float10)fVar2);
      *(byte *)(iVar5 + 0x3f) = *(byte *)(iVar5 + 0x3f) | 0x1c;
      uVar14 = *(uint *)(iVar10 + 0x44 + puVar7[5]);
      iVar5 = iVar10 + puVar7[5];
      iVar9 = __ftol();
      iVar10 = iVar10 + 0x60;
      *(uint *)(*(int *)(iVar5 + 0x54) + 0x34) = uVar14 & 0xffffff | iVar9 << 0x18;
      local_1c = local_1c + 1;
      param_1 = (uint *)((int)param_1 + 3);
    } while (local_1c < *puVar7);
  }
  return;
}


