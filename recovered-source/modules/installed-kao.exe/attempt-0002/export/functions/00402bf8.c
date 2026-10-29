/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402bf8 thunk_FUN_00495a20
 * Signature and identifiers may be inferred. Body: 00402bf8-00402bfc
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint thunk_FUN_00495a20(float *param_1,int param_2,int param_3,int param_4)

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
  float *pfVar11;
  int iVar12;
  float *pfVar13;
  float10 extraout_ST0;
  float10 extraout_ST0_00;
  int iStack_c;
  
  DAT_005b459c = DAT_005b459c + 1;
  iVar7 = 1;
  fVar1 = *(float *)(param_2 + 8);
  iVar9 = 0;
  if (1 < param_3) {
    pfVar6 = (float *)(param_2 + 0x28);
    do {
      if (fVar1 < *pfVar6) {
        fVar1 = *pfVar6;
        iVar9 = iVar7;
      }
      iVar7 = iVar7 + 1;
      pfVar6 = pfVar6 + 8;
    } while (iVar7 < param_3);
  }
  do {
    iVar7 = iVar9;
    iVar9 = iVar7 + 1;
    if (iVar9 == param_3) {
      iVar9 = 0;
    }
    fVar1 = *(float *)(iVar9 * 0x20 + 8 + param_2);
  } while (DAT_004de7e8 < fVar1);
  if (fVar1 < DAT_004de7e8) {
    iVar10 = iVar7 * 0x20 + param_2;
    iVar7 = *(int *)(iVar10 + 0x1c);
    fVar4 = (DAT_004de7e8 - fVar1) / (*(float *)(iVar10 + 8) - fVar1);
    iVar12 = param_2 + iVar9 * 0x20;
    iVar8 = *(int *)(iVar12 + 0x1c);
    param_1[2] = DAT_004de7e8;
    param_1[3] = 1.0 / DAT_004de7e8;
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
      param_1[4] = (*(float *)(iVar10 + 0x10) - *(float *)(iVar12 + 0x10)) * fVar4 +
                   *(float *)(iVar12 + 0x10);
      param_1[5] = (*(float *)(iVar10 + 0x14) - *(float *)(iVar12 + 0x14)) * fVar4 +
                   *(float *)(iVar12 + 0x14);
    }
    iStack_c = 1;
    pfVar6 = param_1 + 8;
    *param_1 = (float)(((float10)_DAT_005b45a0 * extraout_ST0) / (float10)DAT_004de7e8 +
                      (float10)_DAT_005b45a8);
    param_1[1] = _DAT_005b45ac - (_DAT_005b45a4 * ((fVar1 - fVar2) * fVar4 + fVar3)) / DAT_004de7e8;
    iVar7 = iStack_c;
  }
  else {
    iStack_c = 0;
    pfVar6 = param_1;
    iVar7 = iStack_c;
  }
  do {
    iStack_c = iVar7;
    iVar8 = iVar9;
    pfVar11 = (float *)(iVar8 * 0x20 + param_2);
    pfVar13 = pfVar6;
    for (iVar9 = 8; iVar9 != 0; iVar9 = iVar9 + -1) {
      *pfVar13 = *pfVar11;
      pfVar11 = pfVar11 + 1;
      pfVar13 = pfVar13 + 1;
    }
    pfVar6 = pfVar6 + 8;
    iVar7 = iStack_c + 1;
    iVar9 = iVar8 + 1;
    if (iVar9 == param_3) {
      iVar9 = 0;
    }
    fVar1 = *(float *)(iVar9 * 0x20 + 8 + param_2);
  } while (fVar1 < DAT_004de7e8);
  if (DAT_004de7e8 < fVar1) {
    iVar8 = iVar8 * 0x20;
    iVar10 = iVar8 + param_2;
    fVar4 = (DAT_004de7e8 - *(float *)(iVar8 + 8 + param_2)) /
            (fVar1 - *(float *)(iVar8 + 8 + param_2));
    iVar8 = *(int *)(iVar10 + 0x1c);
    param_2 = iVar9 * 0x20 + param_2;
    iVar9 = *(int *)(param_2 + 0x1c);
    param_1 = param_1 + iVar7 * 8;
    param_1[2] = DAT_004de7e8;
    param_1[3] = 1.0 / DAT_004de7e8;
    fVar1 = *(float *)(iVar9 + 4);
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
      param_1[4] = (*(float *)(param_2 + 0x10) - *(float *)(iVar10 + 0x10)) * fVar4 +
                   *(float *)(iVar10 + 0x10);
      param_1[5] = (*(float *)(param_2 + 0x14) - *(float *)(iVar10 + 0x14)) * fVar4 +
                   *(float *)(iVar10 + 0x14);
    }
    *param_1 = (float)(((float10)_DAT_005b45a0 * extraout_ST0_00) / (float10)DAT_004de7e8 +
                      (float10)_DAT_005b45a8);
    param_1[1] = _DAT_005b45ac - (_DAT_005b45a4 * ((fVar1 - fVar2) * fVar4 + fVar3)) / DAT_004de7e8;
    return iStack_c + 2U & ((int)(iStack_c + 2U) < 3) - 1;
  }
  pfVar6 = (float *)(iVar9 * 0x20 + param_2);
  pfVar11 = param_1 + iVar7 * 8;
  for (iVar8 = 8; iVar8 != 0; iVar8 = iVar8 + -1) {
    *pfVar11 = *pfVar6;
    pfVar6 = pfVar6 + 1;
    pfVar11 = pfVar11 + 1;
  }
  return iStack_c + 2U & ((int)(iStack_c + 2U) < 3) - 1;
}

