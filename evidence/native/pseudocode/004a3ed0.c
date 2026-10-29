// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004a3ed0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float10 FUN_004a3ed0(float *param_1,int param_2)

{
  int iVar1;
  float fVar2;
  float fVar3;
  float *pfVar4;
  int iVar5;
  int iVar6;
  int local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  iVar5 = param_2;
  pfVar4 = param_1;
  iVar6 = 0;
  local_14 = 0;
  local_10 = 0.0;
  thunk_FUN_004a33c0(&local_c,&DAT_005f6410 +
                              ((int)(0 % (longlong)*(int *)(&DAT_0061a410 + param_2 * 4)) * 0x40 +
                              param_2) * 0x24,
                     &DAT_005f6410 +
                     ((int)(1 % (longlong)*(int *)(&DAT_0061a410 + param_2 * 4)) * 0x40 + param_2) *
                     0x24,0);
  local_8 = param_1[1];
  param_1 = (float *)SQRT((*param_1 - local_c) * (*param_1 - local_c) +
                          (param_1[1] - local_8) * (param_1[1] - local_8) +
                          (param_1[2] - local_4) * (param_1[2] - local_4));
  if (-1 < *(int *)(&DAT_0061a410 + param_2 * 4)) {
    do {
      param_2 = 0;
      iVar1 = iVar6 + 1;
      do {
        fVar3 = (float)_DAT_004c7290;
        thunk_FUN_004a33c0(&local_c,&DAT_005f6410 +
                                    ((iVar6 % *(int *)(&DAT_0061a410 + iVar5 * 4)) * 0x40 + iVar5) *
                                    0x24,
                           &DAT_005f6410 +
                           ((iVar1 % *(int *)(&DAT_0061a410 + iVar5 * 4)) * 0x40 + iVar5) * 0x24,
                           (float)param_2 * fVar3);
        local_8 = pfVar4[1];
        fVar2 = SQRT((*pfVar4 - local_c) * (*pfVar4 - local_c) +
                     (pfVar4[1] - local_8) * (pfVar4[1] - local_8) +
                     (pfVar4[2] - local_4) * (pfVar4[2] - local_4));
        if (fVar2 < (float)param_1) {
          param_1 = (float *)fVar2;
          local_14 = iVar6;
          local_10 = (float)param_2 * fVar3;
        }
        param_2 = param_2 + 1;
      } while (param_2 < 0x14);
      iVar6 = iVar1;
    } while (iVar1 <= *(int *)(&DAT_0061a410 + iVar5 * 4));
  }
  DAT_0061a510 = local_14;
  DAT_0061a514 = local_10;
  return (float10)(float)param_1;
}


