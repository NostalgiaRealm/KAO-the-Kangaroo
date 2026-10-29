// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00482370

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00482370(uint *param_1)

{
  float fVar1;
  undefined4 *puVar2;
  float fVar3;
  uint uVar4;
  float *pfVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  bool bVar9;
  float10 fVar10;
  float10 fVar11;
  float10 fVar12;
  float10 fVar13;
  uint local_1c;
  float local_c;
  float local_8;
  float local_4;
  
  uVar4 = param_1[0x22];
  param_1[0x22] = uVar4 + 1;
  if ((param_1[0x27] == 0xffffffff) && (param_1[0x14] < uVar4 + 1)) {
    uVar4 = thunk_FUN_0049e620(DAT_0058d124,param_1 + 10,0x41800000,0x44800000,0,0);
    param_1[0x27] = uVar4;
  }
  if (param_1[0x26] != 0xffffffff) {
    uVar4 = param_1[0x22] & 0x80000001;
    bVar9 = uVar4 == 0;
    if ((int)uVar4 < 0) {
      bVar9 = (uVar4 - 1 | 0xfffffffe) == 0xffffffff;
    }
    if (bVar9) {
      fVar10 = (float10)(int)param_1[0x22];
      fVar11 = (float10)param_1[0x16];
      fVar12 = (float10)fcos(fVar10 * (float10)_DAT_004c7af0);
      fVar13 = (float10)fsin(fVar10 * (float10)_DAT_004c7ae0);
      local_c = (float)(fVar13 * fVar12 * fVar11 + (float10)(float)param_1[10]);
      fVar12 = (float10)fsin(fVar10 * (float10)_DAT_004c7ad0);
      fVar13 = (float10)fsin(fVar10 * (float10)_DAT_004c7ac0);
      local_8 = (float)(fVar13 * fVar12 * fVar11 + (float10)(float)param_1[0xb] +
                       (float10)_DAT_004c71b0);
      fVar12 = (float10)fcos(fVar10 * (float10)_DAT_004c7a38);
      fVar10 = (float10)fcos(fVar10 * (float10)_DAT_004c7ab0);
      local_4 = (float)(fVar10 * fVar12 * fVar11 + (float10)(float)param_1[0xc]);
      thunk_FUN_00499f90(param_1[0x26],&local_c);
      uVar4 = *(uint *)(param_1[5] + 0x44);
      thunk_FUN_00499f20(param_1[0x26],(float)(uVar4 >> 0x10 & 0xff),(float)(uVar4 >> 8 & 0xff),
                         (float)(uVar4 & 0xff));
      thunk_FUN_00499f60(param_1[0x26],(float)param_1[0x17]);
      fVar10 = (float10)(int)param_1[0x22];
      fVar11 = (float10)fcos(fVar10 * (float10)_DAT_004c7938);
      fVar12 = (float10)fcos(fVar10 * (float10)_DAT_004c7ae0);
      fVar10 = (float10)fsin(fVar10 * (float10)_DAT_004c7a38);
      thunk_FUN_00499f60(param_1[0x26],
                         (float)((float10)param_1[0x17] *
                                (fVar10 * fVar12 * fVar11 * (float10)_DAT_004c7140 +
                                (float10)_DAT_004c7070)));
    }
  }
  if (((int)*param_1 < (int)param_1[1]) && ((int)param_1[0x24] < (int)param_1[0x25])) {
    (*(code *)param_1[3])(*param_1 * 0x60 + param_1[5],param_1 + 7);
    param_1[0x25] = 0;
    *param_1 = *param_1 + 1;
  }
  param_1[0x25] = param_1[0x25] + 1;
  local_1c = 0;
  if (*param_1 != 0) {
    iVar8 = 0;
    do {
      pfVar5 = (float *)(iVar8 + param_1[5]);
      *pfVar5 = pfVar5[3] + *pfVar5;
      pfVar5[1] = pfVar5[4] + pfVar5[1];
      pfVar5[2] = pfVar5[5] + pfVar5[2];
      pfVar5[3] = pfVar5[3] + pfVar5[6];
      pfVar5[4] = pfVar5[4] + pfVar5[7];
      pfVar5[5] = pfVar5[5] + pfVar5[8];
      pfVar5[0x12] = (float)((int)pfVar5[0x12] + 1);
      iVar6 = param_1[5] + iVar8;
      if (*(int *)(iVar6 + 0x4c) < *(int *)(iVar6 + 0x48)) {
        (*(code *)param_1[3])(iVar6,param_1 + 7);
      }
      pfVar5 = (float *)(iVar8 + param_1[5]);
      local_c = *pfVar5;
      local_8 = pfVar5[1];
      local_4 = pfVar5[2];
      fVar1 = pfVar5[0x15];
      fVar3 = (float)(int)pfVar5[0x12] * (float)_DAT_004c7108 + pfVar5[0xf] * _DAT_004c74f8;
      *(float *)((int)fVar1 + 0x1c) = fVar3;
      *(float *)((int)fVar1 + 0x20) = fVar3;
      puVar2 = *(undefined4 **)(iVar8 + 0x54 + param_1[5]);
      *puVar2 = 0;
      puVar2[1] = 0;
      puVar2[2] = 0;
      thunk_FUN_004991f0();
      iVar7 = __ftol();
      iVar6 = *(int *)(iVar8 + 0x54 + param_1[5]);
      *(float *)(iVar6 + 0xc) = local_c;
      *(float *)(iVar6 + 0x10) = local_8;
      *(short *)(iVar6 + 0x3c) = (short)iVar7;
      *(undefined2 *)(iVar6 + 0x38) = 0;
      *(float *)(iVar6 + 0x14) = local_4;
      *(undefined2 *)(iVar6 + 0x3a) = 0;
      *(byte *)(iVar6 + 0x3f) = (iVar7 == -0x10000) << 4 | *(byte *)(iVar6 + 0x3f) & 0xef | 0xc;
      uVar4 = *(uint *)(iVar8 + 0x44 + param_1[5]);
      iVar6 = iVar8 + param_1[5];
      iVar7 = __ftol();
      iVar8 = iVar8 + 0x60;
      *(uint *)(*(int *)(iVar6 + 0x54) + 0x34) = uVar4 & 0xffffff | iVar7 << 0x18;
      local_1c = local_1c + 1;
    } while (local_1c < *param_1);
  }
  return;
}


