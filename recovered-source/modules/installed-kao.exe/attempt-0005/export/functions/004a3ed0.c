/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004a3ed0 FUN_004a3ed0
 * Signature and identifiers may be inferred. Body: 004a3ed0-004a4060
 * Decompiler message: 
 */

float10 FUN_004a3ed0(float *param_1,int param_2)

{
  int iVar1;
  float fVar2;
  float *pfVar3;
  int iVar4;
  int iVar5;
  int local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  iVar4 = param_2;
  pfVar3 = param_1;
  iVar5 = 0;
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
      iVar1 = iVar5 + 1;
      do {
        thunk_FUN_004a33c0(&local_c,&DAT_005f6410 +
                                    ((iVar5 % *(int *)(&DAT_0061a410 + iVar4 * 4)) * 0x40 + iVar4) *
                                    0x24,
                           &DAT_005f6410 +
                           ((iVar1 % *(int *)(&DAT_0061a410 + iVar4 * 4)) * 0x40 + iVar4) * 0x24,
                           (float)param_2 * 0.05);
        local_8 = pfVar3[1];
        fVar2 = SQRT((*pfVar3 - local_c) * (*pfVar3 - local_c) +
                     (pfVar3[1] - local_8) * (pfVar3[1] - local_8) +
                     (pfVar3[2] - local_4) * (pfVar3[2] - local_4));
        if (fVar2 < (float)param_1) {
          param_1 = (float *)fVar2;
          local_14 = iVar5;
          local_10 = (float)param_2 * 0.05;
        }
        param_2 = param_2 + 1;
      } while (param_2 < 0x14);
      iVar5 = iVar1;
    } while (iVar1 <= *(int *)(&DAT_0061a410 + iVar4 * 4));
  }
  DAT_0061a510 = local_14;
  DAT_0061a514 = local_10;
  return (float10)(float)param_1;
}

