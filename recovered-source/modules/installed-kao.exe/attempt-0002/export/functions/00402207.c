/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402207 thunk_FUN_00423640
 * Signature and identifiers may be inferred. Body: 00402207-0040220b
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00423640(float *param_1,float *param_2,float param_3,float *param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fStack_8;
  
  fVar2 = _DAT_004cf670 * param_2[1] - _DAT_004cf66c * param_2[2];
  fVar5 = _DAT_004cf668 * param_2[2] - _DAT_004cf670 * *param_2;
  fVar4 = _DAT_004cf66c * *param_2 - _DAT_004cf668 * param_2[1];
  fVar3 = SQRT(fVar2 * fVar2 + fVar5 * fVar5 + fVar4 * fVar4);
  if (fVar3 <= 0.0) {
    fVar1 = 1.0;
    fVar2 = 0.0;
    fStack_8 = 0.0;
  }
  else {
    fVar3 = 1.0 / fVar3;
    fVar1 = fVar4 * fVar3 * param_2[1] - fVar5 * fVar3 * param_2[2];
    fStack_8 = fVar2 * fVar3 * param_2[2] - fVar4 * fVar3 * *param_2;
    fVar2 = fVar5 * fVar3 * *param_2 - fVar2 * fVar3 * param_2[1];
  }
  *param_1 = *param_4;
  param_1[1] = -((*param_2 * *param_4 + param_2[2] * param_4[2] + param_2[3]) / param_2[1]);
  param_1[2] = param_4[2];
  param_3 = param_3 / SQRT(fVar1 * fVar1 + fVar2 * fVar2);
  *param_1 = fVar1 * param_3 + *param_1;
  param_1[1] = fStack_8 * param_3 + param_1[1];
  param_1[2] = fVar2 * param_3 + param_1[2];
  return;
}

