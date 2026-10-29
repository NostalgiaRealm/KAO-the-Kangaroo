/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004022c5 thunk_FUN_0044ef30
 * Signature and identifiers may be inferred. Body: 004022c5-004022c9
 * Decompiler message: 
 */

void thunk_FUN_0044ef30(float *param_1,int param_2,undefined4 param_3,int param_4,int param_5)

{
  float *pfVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float *pfVar7;
  float *pfVar8;
  float *pfVar9;
  int iVar10;
  int iVar11;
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
    pfVar8 = param_1 + param_2 * 0xf + -0xf;
    pfVar9 = afStack_3c;
    for (iVar10 = 0xf; iVar10 != 0; iVar10 = iVar10 + -1) {
      *pfVar9 = *pfVar8;
      pfVar8 = pfVar8 + 1;
      pfVar9 = pfVar9 + 1;
    }
    afStack_3c[0] = (float)((int)afStack_3c[0] - param_4);
    FUN_0044f270(afStack_3c,param_1,param_1 + 0xf);
    if (1 < param_2 - 1U) {
      iVar10 = param_2 + -2;
      pfVar8 = param_1;
      do {
        FUN_0044f270(pfVar8,pfVar8 + 0xf,pfVar8 + 0x1e);
        iVar10 = iVar10 + -1;
        pfVar8 = pfVar8 + 0xf;
      } while (iVar10 != 0);
    }
    pfVar8 = param_1;
    pfVar9 = afStack_3c;
    for (iVar10 = 0xf; iVar10 != 0; iVar10 = iVar10 + -1) {
      *pfVar9 = *pfVar8;
      pfVar8 = pfVar8 + 1;
      pfVar9 = pfVar9 + 1;
    }
    afStack_3c[0] = (float)((int)afStack_3c[0] + param_4);
    FUN_0044f270(param_1 + (param_2 * 3 + -6) * 5,param_1 + param_2 * 0xf + -0xf,afStack_3c);
    return;
  }
  if (param_2 == 2) {
    pfVar8 = param_1 + 1;
    iVar10 = 3;
    pfVar9 = pfVar8;
    do {
      iVar10 = iVar10 + -1;
      pfVar9[6] = (1.0 - param_1[10]) * (pfVar9[0xf] - *pfVar9);
      pfVar9 = pfVar9 + 1;
    } while (iVar10 != 0);
    iVar10 = 3;
    pfVar9 = param_1 + 0x13;
    do {
      pfVar1 = pfVar8 + 0xf;
      fVar2 = *pfVar8;
      pfVar8 = pfVar8 + 1;
      iVar10 = iVar10 + -1;
      *pfVar9 = (1.0 - param_1[0x19]) * (*pfVar1 - fVar2);
      pfVar9 = pfVar9 + 1;
    } while (iVar10 != 0);
    return;
  }
  fVar2 = *param_1;
  pfVar8 = param_1 + 0xf;
  fVar3 = *pfVar8;
  fVar6 = (float)((int)param_1[0x1e] - (int)fVar2);
  iVar10 = 3;
  pfVar9 = param_1;
  do {
    pfVar7 = pfVar9 + 1;
    pfVar1 = (float *)((int)pfVar7 + ((int)pfVar8 - (int)param_1));
    iVar10 = iVar10 + -1;
    fVar4 = *(float *)((int)pfVar1 + (int)param_1 + (0x78 - (int)pfVar8)) - *pfVar7;
    fVar5 = fVar4 * 0.5;
    pfVar9[7] = (1.0 - param_1[10]) *
                (fVar5 + fVar4 * (0.25 - (float)((int)fVar3 - (int)fVar2) / (fVar6 + fVar6)) +
                         ((*pfVar1 - *pfVar7) - fVar5) * 1.5);
    pfVar9 = pfVar7;
  } while (iVar10 != 0);
  if (1 < param_2 - 1U) {
    iVar10 = param_2 + -2;
    pfVar8 = param_1;
    do {
      FUN_0044f270(pfVar8,pfVar8 + 0xf,pfVar8 + 0x1e);
      iVar10 = iVar10 + -1;
      pfVar8 = pfVar8 + 0xf;
    } while (iVar10 != 0);
  }
  pfVar8 = param_1 + param_2 * 0xf + -0xf;
  iVar10 = param_2 * 3 + -9;
  fVar2 = param_1[(param_2 * 3 + -6) * 5];
  fVar3 = *pfVar8;
  iVar11 = 3;
  fVar6 = (float)((int)fVar3 - (int)param_1[iVar10 * 5]);
  pfVar9 = pfVar8 + 1;
  do {
    fVar4 = *pfVar9 - *(float *)((int)param_1 + (iVar10 * 0x14 - (int)pfVar8) + (int)pfVar9);
    iVar11 = iVar11 + -1;
    fVar5 = fVar4 * 0.5;
    pfVar9[3] = (1.0 - pfVar8[10]) *
                (fVar5 + fVar4 * (0.25 - (float)((int)fVar3 - (int)fVar2) / (fVar6 + fVar6)) +
                         ((*pfVar9 -
                          *(float *)((int)(param_1 + (param_2 * 3 + -6) * 5) + (-4 - (int)pfVar8) +
                                    (int)(pfVar9 + 1))) - fVar5) * 1.5);
    pfVar9 = pfVar9 + 1;
  } while (iVar11 != 0);
  return;
}

