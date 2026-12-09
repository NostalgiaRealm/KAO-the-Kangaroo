/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401a5f thunk_FUN_00422fd0
 * Signature and identifiers may be inferred. Body: 00401a5f-00401a63
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00422fd0(float *param_1,float *param_2,int param_3,float *param_4,float param_5)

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
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  fVar3 = DAT_0052394c;
  fVar2 = DAT_00523944;
  if (0.8 <= ABS(param_4[1])) {
    iVar7 = 0;
    param_5 = -999999.0;
    pfVar10 = param_2;
    if (param_3 < 1) {
      return;
    }
    do {
      iVar1 = iVar7 + 1;
      fStack_18 = *pfVar10;
      iVar8 = iVar1 % param_3;
      fStack_20 = param_2[iVar8 * 3];
      fStack_14 = pfVar10[2];
      fStack_1c = param_2[iVar8 * 3 + 2];
      iVar6 = thunk_FUN_00452370(&fStack_c,&fStack_18,&fStack_20);
      if (iVar6 != 0) {
        iVar6 = 0;
        bVar5 = false;
        pfVar9 = param_2;
        do {
          if (((iVar6 != iVar7) && (iVar6 != iVar8)) &&
             (0.001 < fStack_c * *pfVar9 + fStack_8 * pfVar9[2] + fStack_4)) {
            bVar5 = true;
          }
          iVar6 = iVar6 + 1;
          pfVar9 = pfVar9 + 3;
        } while (iVar6 < param_3);
        if (bVar5) {
          fStack_c = -fStack_c;
          fStack_8 = -fStack_8;
          fStack_4 = -fStack_4;
        }
        fVar4 = fStack_c * fVar2 + fStack_8 * fVar3 + fStack_4;
        if (param_5 < fVar4) {
          *param_1 = fStack_c;
          param_1[2] = fStack_8;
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
    if ((_DAT_004cf664 + DAT_00523948) * param_4[1] + fVar3 + fVar2 + param_4[3] < 0.0) {
      iVar7 = -1;
    }
    else {
      iVar7 = 1;
    }
    if ((_DAT_004cf660 + DAT_00523948) * param_4[1] + fVar3 + fVar2 + param_4[3] < 0.0) {
      iVar7 = iVar7 + -1;
    }
    else {
      iVar7 = iVar7 + 1;
    }
    if ((_DAT_004cf65c + DAT_00523948) * param_4[1] + fVar3 + fVar2 + param_4[3] < 0.0) {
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
  if (fVar2 <= 0.0) {
    return;
  }
  fVar2 = 1.0 / fVar2;
  param_1[1] = 0.0;
  *param_1 = fVar2 * *param_1;
  param_1[2] = fVar2 * param_1[2];
  return;
}

