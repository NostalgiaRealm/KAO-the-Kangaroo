// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402d60

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint thunk_FUN_00495520(float *param_1,int param_2,int param_3,int param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  undefined1 uVar5;
  float *pfVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  float *pfVar12;
  int iVar13;
  float *pfVar14;
  float10 extraout_ST0;
  float10 extraout_ST0_00;
  int iStack_c;
  
  DAT_005b4598 = DAT_005b4598 + 1;
  iVar7 = 1;
  fVar1 = *(float *)(param_2 + 8);
  iVar10 = 0;
  if (1 < param_3) {
    pfVar6 = (float *)(param_2 + 0x28);
    do {
      if (*pfVar6 < fVar1) {
        fVar1 = *pfVar6;
        iVar10 = iVar7;
      }
      iVar7 = iVar7 + 1;
      pfVar6 = pfVar6 + 8;
    } while (iVar7 < param_3);
  }
  do {
    iVar7 = iVar10;
    iVar10 = iVar7 + 1;
    if (iVar10 == param_3) {
      iVar10 = 0;
    }
    fVar1 = *(float *)(iVar10 * 0x20 + 8 + param_2);
  } while (fVar1 < _DAT_004c7134);
  if (_DAT_004c7134 < fVar1) {
    iVar7 = iVar7 * 0x20;
    iVar11 = iVar7 + param_2;
    fVar4 = (fVar1 - _DAT_004c7134) / (fVar1 - *(float *)(iVar7 + 8 + param_2));
    iVar7 = *(int *)(iVar11 + 0x1c);
    iVar13 = param_2 + iVar10 * 0x20;
    iVar8 = *(int *)(iVar13 + 0x1c);
    param_1[2] = 16.0;
    param_1[3] = 0.0625;
    fVar1 = *(float *)(iVar7 + 4);
    fVar2 = *(float *)(iVar8 + 4);
    fVar3 = *(float *)(iVar8 + 4);
    uVar5 = __ftol();
    *(undefined1 *)((int)param_1 + 0x1a) = uVar5;
    uVar5 = __ftol();
    *(undefined1 *)((int)param_1 + 0x19) = uVar5;
    uVar5 = __ftol();
    *(undefined1 *)(param_1 + 6) = uVar5;
    uVar5 = __ftol();
    *(undefined1 *)((int)param_1 + 0x1b) = uVar5;
    if (param_4 != 0) {
      param_1[4] = (*(float *)(iVar11 + 0x10) - *(float *)(iVar13 + 0x10)) * fVar4 +
                   *(float *)(iVar13 + 0x10);
      param_1[5] = (*(float *)(iVar11 + 0x14) - *(float *)(iVar13 + 0x14)) * fVar4 +
                   *(float *)(iVar13 + 0x14);
    }
    iStack_c = 1;
    pfVar6 = param_1 + 8;
    *param_1 = (float)((float10)_DAT_005b45a0 * extraout_ST0 * (float10)_DAT_004c77dc +
                      (float10)_DAT_005b45a8);
    param_1[1] = _DAT_005b45ac - _DAT_005b45a4 * ((fVar1 - fVar2) * fVar4 + fVar3) * _DAT_004c77dc;
    iVar7 = iStack_c;
  }
  else {
    iStack_c = 0;
    pfVar6 = param_1;
    iVar7 = iStack_c;
  }
  do {
    iStack_c = iVar7;
    iVar8 = iVar10;
    pfVar12 = (float *)(iVar8 * 0x20 + param_2);
    pfVar14 = pfVar6;
    for (iVar10 = 8; iVar10 != 0; iVar10 = iVar10 + -1) {
      *pfVar14 = *pfVar12;
      pfVar12 = pfVar12 + 1;
      pfVar14 = pfVar14 + 1;
    }
    pfVar6 = pfVar6 + 8;
    iVar7 = iStack_c + 1;
    iVar10 = iVar8 + 1;
    if (iVar10 == param_3) {
      iVar10 = 0;
    }
    fVar1 = *(float *)(iVar10 * 0x20 + 8 + param_2);
  } while (_DAT_004c7134 < fVar1);
  if (fVar1 < _DAT_004c7134) {
    iVar8 = iVar8 * 0x20;
    iVar11 = iVar8 + param_2;
    iVar13 = *(int *)(iVar11 + 0x1c);
    iVar9 = iVar10 * 0x20 + param_2;
    fVar4 = (*(float *)(iVar8 + 8 + param_2) - _DAT_004c7134) /
            (*(float *)(iVar8 + 8 + param_2) - fVar1);
    iVar10 = *(int *)(iVar9 + 0x1c);
    param_1 = param_1 + iVar7 * 8;
    param_1[2] = 16.0;
    param_1[3] = 0.0625;
    fVar1 = *(float *)(iVar10 + 4);
    fVar2 = *(float *)(iVar13 + 4);
    fVar3 = *(float *)(iVar13 + 4);
    uVar5 = __ftol();
    *(undefined1 *)((int)param_1 + 0x1a) = uVar5;
    uVar5 = __ftol();
    *(undefined1 *)((int)param_1 + 0x19) = uVar5;
    uVar5 = __ftol();
    *(undefined1 *)(param_1 + 6) = uVar5;
    uVar5 = __ftol();
    *(undefined1 *)((int)param_1 + 0x1b) = uVar5;
    if (param_4 != 0) {
      param_1[4] = (*(float *)(iVar9 + 0x10) - *(float *)(iVar11 + 0x10)) * fVar4 +
                   *(float *)(iVar11 + 0x10);
      param_1[5] = (*(float *)(iVar9 + 0x14) - *(float *)(iVar11 + 0x14)) * fVar4 +
                   *(float *)(iVar11 + 0x14);
    }
    *param_1 = (float)((float10)_DAT_005b45a0 * extraout_ST0_00 * (float10)_DAT_004c77dc +
                      (float10)_DAT_005b45a8);
    param_1[1] = _DAT_005b45ac - _DAT_005b45a4 * ((fVar1 - fVar2) * fVar4 + fVar3) * _DAT_004c77dc;
    return iStack_c + 2U & ((int)(iStack_c + 2U) < 3) - 1;
  }
  pfVar6 = (float *)(iVar10 * 0x20 + param_2);
  pfVar12 = param_1 + iVar7 * 8;
  for (iVar8 = 8; iVar8 != 0; iVar8 = iVar8 + -1) {
    *pfVar12 = *pfVar6;
    pfVar6 = pfVar6 + 1;
    pfVar12 = pfVar12 + 1;
  }
  return iStack_c + 2U & ((int)(iStack_c + 2U) < 3) - 1;
}


