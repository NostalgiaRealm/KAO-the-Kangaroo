/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004020a9 thunk_FUN_004a62d0
 * Signature and identifiers may be inferred. Body: 004020a9-004020ad
 * Decompiler message: 
 */

void thunk_FUN_004a62d0(float *param_1,float *param_2,float *param_3,float *param_4,float *param_5)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float *pfVar4;
  uint uVar5;
  int iVar6;
  float fStack_60;
  float fStack_5c;
  float afStack_58 [3];
  float afStack_4c [19];
  
  uVar5 = 0;
  pfVar4 = afStack_58;
  do {
    if ((uVar5 & 1) == 0) {
      fVar1 = *param_4;
    }
    else {
      fVar1 = *param_3;
    }
    if ((uVar5 & 2) == 0) {
      fVar2 = param_4[1];
    }
    else {
      fVar2 = param_3[1];
    }
    if ((uVar5 & 4) == 0) {
      fVar3 = param_4[2];
    }
    else {
      fVar3 = param_3[2];
    }
    uVar5 = uVar5 + 1;
    pfVar4[-2] = fVar1 * *param_5 + fVar2 * param_5[4] + fVar3 * param_5[8] + param_5[0xc];
    pfVar4[-1] = fVar1 * param_5[1] + fVar2 * param_5[5] + fVar3 * param_5[9] + param_5[0xd];
    *pfVar4 = fVar1 * param_5[2] + fVar2 * param_5[6] + fVar3 * param_5[10] + param_5[0xe];
    pfVar4 = pfVar4 + 3;
  } while ((int)uVar5 < 8);
  *param_1 = fStack_60;
  param_1[1] = fStack_5c;
  param_1[2] = afStack_58[0];
  *param_2 = fStack_60;
  param_2[1] = fStack_5c;
  pfVar4 = afStack_4c;
  param_2[2] = afStack_58[0];
  iVar6 = 7;
  do {
    if (pfVar4[-2] <= *param_1) {
      fVar1 = pfVar4[-2];
    }
    else {
      fVar1 = *param_1;
    }
    *param_1 = fVar1;
    if (pfVar4[-1] <= param_1[1]) {
      fVar1 = pfVar4[-1];
    }
    else {
      fVar1 = param_1[1];
    }
    param_1[1] = fVar1;
    if (*pfVar4 <= param_1[2]) {
      fVar1 = *pfVar4;
    }
    else {
      fVar1 = param_1[2];
    }
    param_1[2] = fVar1;
    if (*param_2 <= pfVar4[-2]) {
      fVar1 = pfVar4[-2];
    }
    else {
      fVar1 = *param_2;
    }
    *param_2 = fVar1;
    if (param_2[1] <= pfVar4[-1]) {
      fVar1 = pfVar4[-1];
    }
    else {
      fVar1 = param_2[1];
    }
    param_2[1] = fVar1;
    if (param_2[2] <= *pfVar4) {
      fVar1 = *pfVar4;
    }
    else {
      fVar1 = param_2[2];
    }
    param_2[2] = fVar1;
    pfVar4 = pfVar4 + 3;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  return;
}

