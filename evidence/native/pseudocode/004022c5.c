// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004022c5

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0044ef30(float *param_1,int param_2,undefined4 param_3,int param_4,int param_5)

{
  float *pfVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float *pfVar8;
  float *pfVar9;
  float *pfVar10;
  int iVar11;
  int iVar12;
  float afStack_3c [15];
  
  if (param_2 == 1) {
    param_1[4] = 0.0;
    param_1[5] = 0.0;
    param_1[6] = 0.0;
    param_1[7] = 0.0;
    param_1[8] = 0.0;
    param_1[9] = 0.0;
    return;
  }
  if (param_5 != 0) {
    pfVar9 = param_1 + param_2 * 0xf + -0xf;
    pfVar10 = afStack_3c;
    for (iVar11 = 0xf; iVar11 != 0; iVar11 = iVar11 + -1) {
      *pfVar10 = *pfVar9;
      pfVar9 = pfVar9 + 1;
      pfVar10 = pfVar10 + 1;
    }
    afStack_3c[0] = (float)((int)afStack_3c[0] - param_4);
    FUN_0044f270(afStack_3c,param_1,param_1 + 0xf);
    if (1 < param_2 - 1U) {
      iVar11 = param_2 + -2;
      pfVar9 = param_1;
      do {
        FUN_0044f270(pfVar9,pfVar9 + 0xf,pfVar9 + 0x1e);
        iVar11 = iVar11 + -1;
        pfVar9 = pfVar9 + 0xf;
      } while (iVar11 != 0);
    }
    pfVar9 = param_1;
    pfVar10 = afStack_3c;
    for (iVar11 = 0xf; iVar11 != 0; iVar11 = iVar11 + -1) {
      *pfVar10 = *pfVar9;
      pfVar9 = pfVar9 + 1;
      pfVar10 = pfVar10 + 1;
    }
    afStack_3c[0] = (float)((int)afStack_3c[0] + param_4);
    FUN_0044f270(param_1 + (param_2 * 3 + -6) * 5,param_1 + param_2 * 0xf + -0xf,afStack_3c);
    return;
  }
  if (param_2 == 2) {
    pfVar9 = param_1 + 1;
    iVar11 = 3;
    pfVar10 = pfVar9;
    do {
      iVar11 = iVar11 + -1;
      pfVar10[6] = (_DAT_004c707c - param_1[10]) * (pfVar10[0xf] - *pfVar10);
      pfVar10 = pfVar10 + 1;
    } while (iVar11 != 0);
    iVar11 = 3;
    pfVar10 = param_1 + 0x13;
    do {
      pfVar1 = pfVar9 + 0xf;
      fVar2 = *pfVar9;
      pfVar9 = pfVar9 + 1;
      iVar11 = iVar11 + -1;
      *pfVar10 = (_DAT_004c707c - param_1[0x19]) * (*pfVar1 - fVar2);
      pfVar10 = pfVar10 + 1;
    } while (iVar11 != 0);
    return;
  }
  fVar2 = *param_1;
  pfVar9 = param_1 + 0xf;
  fVar3 = *pfVar9;
  fVar6 = (float)((int)param_1[0x1e] - (int)fVar2);
  iVar11 = 3;
  fVar7 = (float)_DAT_004c7140;
  pfVar10 = param_1;
  do {
    pfVar8 = pfVar10 + 1;
    pfVar1 = (float *)((int)pfVar8 + ((int)pfVar9 - (int)param_1));
    iVar11 = iVar11 + -1;
    fVar4 = *(float *)((int)pfVar1 + (int)param_1 + (0x78 - (int)pfVar9)) - *pfVar8;
    fVar5 = fVar4 * _DAT_004c714c;
    pfVar10[7] = (_DAT_004c707c - param_1[10]) *
                 (fVar5 + fVar4 * (fVar7 - (float)((int)fVar3 - (int)fVar2) / (fVar6 + fVar6)) +
                          ((*pfVar1 - *pfVar8) - fVar5) * _DAT_004c749c);
    pfVar10 = pfVar8;
  } while (iVar11 != 0);
  if (1 < param_2 - 1U) {
    iVar11 = param_2 + -2;
    pfVar9 = param_1;
    do {
      FUN_0044f270(pfVar9,pfVar9 + 0xf,pfVar9 + 0x1e);
      iVar11 = iVar11 + -1;
      pfVar9 = pfVar9 + 0xf;
    } while (iVar11 != 0);
  }
  pfVar9 = param_1 + param_2 * 0xf + -0xf;
  iVar11 = param_2 * 3 + -9;
  fVar2 = param_1[(param_2 * 3 + -6) * 5];
  fVar3 = *pfVar9;
  iVar12 = 3;
  fVar6 = (float)((int)fVar3 - (int)param_1[iVar11 * 5]);
  fVar7 = (float)_DAT_004c7140;
  pfVar10 = pfVar9 + 1;
  do {
    fVar4 = *pfVar10 - *(float *)((int)param_1 + (iVar11 * 0x14 - (int)pfVar9) + (int)pfVar10);
    iVar12 = iVar12 + -1;
    fVar5 = fVar4 * _DAT_004c714c;
    pfVar10[3] = (_DAT_004c707c - pfVar9[10]) *
                 (fVar5 + fVar4 * (fVar7 - (float)((int)fVar3 - (int)fVar2) / (fVar6 + fVar6)) +
                          ((*pfVar10 -
                           *(float *)((int)(param_1 + (param_2 * 3 + -6) * 5) + (-4 - (int)pfVar9) +
                                     (int)(pfVar10 + 1))) - fVar5) * _DAT_004c749c);
    pfVar10 = pfVar10 + 1;
  } while (iVar12 != 0);
  return;
}


