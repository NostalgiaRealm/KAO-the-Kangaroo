// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00422fd0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00422fd0(float *param_1,float *param_2,int param_3,float *param_4,float param_5)

{
  int iVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  bool bVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  float *pfVar9;
  float *pfVar10;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  float local_c;
  float local_8;
  float local_4;
  
  fVar3 = DAT_0052394c;
  fVar2 = DAT_00523944;
  if ((float)_DAT_004c75d8 <= ABS(param_4[1])) {
    iVar7 = 0;
    param_5 = -999999.0;
    pfVar10 = param_2;
    if (param_3 < 1) {
      return;
    }
    do {
      iVar1 = iVar7 + 1;
      local_18 = *pfVar10;
      iVar8 = iVar1 % param_3;
      local_20 = param_2[iVar8 * 3];
      local_14 = pfVar10[2];
      local_1c = param_2[iVar8 * 3 + 2];
      iVar6 = thunk_FUN_00452370(&local_c,&local_18,&local_20);
      if (iVar6 != 0) {
        iVar6 = 0;
        bVar5 = false;
        pfVar9 = param_2;
        do {
          if (((iVar6 != iVar7) && (iVar6 != iVar8)) &&
             ((float)_DAT_004c7020 < local_c * *pfVar9 + local_8 * pfVar9[2] + local_4)) {
            bVar5 = true;
          }
          iVar6 = iVar6 + 1;
          pfVar9 = pfVar9 + 3;
        } while (iVar6 < param_3);
        if (bVar5) {
          local_c = -local_c;
          local_8 = -local_8;
          local_4 = -local_4;
        }
        fVar4 = local_c * fVar2 + local_8 * fVar3 + local_4;
        if (param_5 < fVar4) {
          *param_1 = local_c;
          param_1[2] = local_8;
          param_1[1] = 0.0;
          param_5 = fVar4;
        }
      }
      pfVar10 = pfVar10 + 3;
      iVar7 = iVar1;
    } while (iVar1 < param_3);
    return;
  }
  if (param_5 == 0.0) {
    fVar2 = param_4[2];
  }
  else {
    fVar2 = DAT_0052394c * param_4[2];
    fVar3 = DAT_00523944 * *param_4;
    if ((_DAT_004cf664 + DAT_00523948) * param_4[1] + fVar3 + fVar2 + param_4[3] <
        (float)_DAT_004c7280) {
      iVar7 = -1;
    }
    else {
      iVar7 = 1;
    }
    if ((_DAT_004cf660 + DAT_00523948) * param_4[1] + fVar3 + fVar2 + param_4[3] <
        (float)_DAT_004c7280) {
      iVar7 = iVar7 + -1;
    }
    else {
      iVar7 = iVar7 + 1;
    }
    if ((_DAT_004cf65c + DAT_00523948) * param_4[1] + fVar3 + fVar2 + param_4[3] <
        (float)_DAT_004c7280) {
      iVar7 = iVar7 + -1;
    }
    else {
      iVar7 = iVar7 + 1;
    }
    fVar2 = param_4[2];
    if (iVar7 < 1) {
      fVar2 = -fVar2;
      fVar3 = -*param_4;
      goto LAB_004230c2;
    }
  }
  fVar3 = *param_4;
LAB_004230c2:
  *param_1 = fVar3;
  param_1[1] = 0.0;
  param_1[2] = fVar2;
  fVar2 = SQRT(param_1[2] * param_1[2] + *param_1 * *param_1);
  if (fVar2 <= _DAT_004c7084) {
    return;
  }
  fVar2 = _DAT_004c707c / fVar2;
  param_1[1] = 0.0;
  *param_1 = fVar2 * *param_1;
  param_1[2] = fVar2 * param_1[2];
  return;
}


