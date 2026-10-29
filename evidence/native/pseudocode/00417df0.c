// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00417df0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00417df0(int *param_1,float *param_2,float *param_3,int param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float *pfVar6;
  int iVar7;
  float local_18;
  float local_14;
  float local_10;
  
  if (param_3[1] < _DAT_004c73c8) {
    return 0;
  }
  thunk_FUN_00499de0(&local_18,param_2,param_3);
  if ((float)_DAT_004c7280 < local_14) {
    fVar1 = SQRT(local_10 * local_10 + local_18 * local_18);
    if ((float)_DAT_004c73f0 <= fVar1) {
      fVar1 = local_14 / fVar1;
      if (fVar1 < (float)_DAT_004c7070) {
        local_18 = fVar1 * local_18;
        local_10 = fVar1 * local_10;
      }
      fVar1 = SQRT(local_10 * local_10 + local_14 * local_14 + local_18 * local_18);
      if (_DAT_004c7084 <= fVar1) {
        fVar1 = _DAT_004c707c / fVar1;
        local_18 = fVar1 * local_18;
        local_14 = fVar1 * local_14;
        local_10 = fVar1 * local_10;
      }
    }
    else {
      local_14 = 1.0;
      local_10 = 0.0;
      local_18 = _DAT_004c7084;
    }
    fVar2 = local_18 * _DAT_004c702c + *param_2;
    fVar1 = local_14 * _DAT_004c702c + param_2[1];
    fVar3 = local_10 * _DAT_004c702c + param_2[2];
    fVar4 = fVar1 * param_3[1] + fVar2 * *param_3 + fVar3 * param_3[2] + param_3[3];
    if ((float)_DAT_004c7280 < fVar4) {
      iVar7 = 0;
      if (0 < *param_1) {
        pfVar6 = (float *)(param_4 + 8);
        do {
          fVar5 = pfVar6[-2] * *param_3 + *pfVar6 * param_3[2] + pfVar6[-1] * param_3[1] +
                  param_3[3];
          if (fVar4 <= fVar5) {
            fVar5 = fVar5 - (float)_DAT_004c7070;
            pfVar6[-2] = pfVar6[-2] - *param_3 * fVar5;
            pfVar6[-1] = pfVar6[-1] - param_3[1] * fVar5;
            *pfVar6 = *pfVar6 - param_3[2] * fVar5;
          }
          else {
            fVar5 = fVar5 / (fVar4 - fVar5);
            pfVar6[-2] = (pfVar6[-2] - fVar2) * fVar5 + pfVar6[-2];
            pfVar6[-1] = (pfVar6[-1] - fVar1) * fVar5 + pfVar6[-1];
            *pfVar6 = (*pfVar6 - fVar3) * fVar5 + *pfVar6;
            pfVar6[-2] = pfVar6[-2] + *param_3;
            pfVar6[-1] = pfVar6[-1] + param_3[1];
            *pfVar6 = *pfVar6 + param_3[2];
          }
          pfVar6 = pfVar6 + 4;
          iVar7 = iVar7 + 1;
        } while (iVar7 < *param_1);
      }
      return 1;
    }
    return 0;
  }
  return 0;
}


