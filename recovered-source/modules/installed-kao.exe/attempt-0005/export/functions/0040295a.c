/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040295a thunk_FUN_004a3ed0
 * Signature and identifiers may be inferred. Body: 0040295a-0040295e
 * Decompiler message: 
 */

float10 thunk_FUN_004a3ed0(float *param_1,int param_2)

{
  int iVar1;
  float fVar2;
  float *pfVar3;
  int iVar4;
  int iVar5;
  int iStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  iVar4 = param_2;
  pfVar3 = param_1;
  iVar5 = 0;
  iStack_14 = 0;
  fStack_10 = 0.0;
  thunk_FUN_004a33c0(&fStack_c,
                     &DAT_005f6410 +
                     ((int)(0 % (longlong)*(int *)(&DAT_0061a410 + param_2 * 4)) * 0x40 + param_2) *
                     0x24,&DAT_005f6410 +
                          ((int)(1 % (longlong)*(int *)(&DAT_0061a410 + param_2 * 4)) * 0x40 +
                          param_2) * 0x24,0);
  fStack_8 = param_1[1];
  param_1 = (float *)SQRT((*param_1 - fStack_c) * (*param_1 - fStack_c) +
                          (param_1[1] - fStack_8) * (param_1[1] - fStack_8) +
                          (param_1[2] - fStack_4) * (param_1[2] - fStack_4));
  if (-1 < *(int *)(&DAT_0061a410 + param_2 * 4)) {
    do {
      param_2 = 0;
      iVar1 = iVar5 + 1;
      do {
        thunk_FUN_004a33c0(&fStack_c,
                           &DAT_005f6410 +
                           ((iVar5 % *(int *)(&DAT_0061a410 + iVar4 * 4)) * 0x40 + iVar4) * 0x24,
                           &DAT_005f6410 +
                           ((iVar1 % *(int *)(&DAT_0061a410 + iVar4 * 4)) * 0x40 + iVar4) * 0x24,
                           (float)param_2 * 0.05);
        fStack_8 = pfVar3[1];
        fVar2 = SQRT((*pfVar3 - fStack_c) * (*pfVar3 - fStack_c) +
                     (pfVar3[1] - fStack_8) * (pfVar3[1] - fStack_8) +
                     (pfVar3[2] - fStack_4) * (pfVar3[2] - fStack_4));
        if (fVar2 < (float)param_1) {
          param_1 = (float *)fVar2;
          iStack_14 = iVar5;
          fStack_10 = (float)param_2 * 0.05;
        }
        param_2 = param_2 + 1;
      } while (param_2 < 0x14);
      iVar5 = iVar1;
    } while (iVar1 <= *(int *)(&DAT_0061a410 + iVar4 * 4));
  }
  DAT_0061a510 = iStack_14;
  DAT_0061a514 = fStack_10;
  return (float10)(float)param_1;
}

