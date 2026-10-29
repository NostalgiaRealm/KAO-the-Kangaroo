// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402207

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00423640(float *param_1,float *param_2,float param_3,float *param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fStack_8;
  
  fVar1 = _DAT_004cf670 * param_2[1] - _DAT_004cf66c * param_2[2];
  fVar4 = _DAT_004cf668 * param_2[2] - _DAT_004cf670 * *param_2;
  fVar3 = _DAT_004cf66c * *param_2 - _DAT_004cf668 * param_2[1];
  fVar2 = SQRT(fVar1 * fVar1 + fVar4 * fVar4 + fVar3 * fVar3);
  if (fVar2 <= _DAT_004c7084) {
    fStack_8 = 0.0;
    fVar3 = _DAT_004c707c;
    fVar1 = _DAT_004c7084;
  }
  else {
    fVar2 = _DAT_004c707c / fVar2;
    fStack_8 = fVar1 * fVar2 * param_2[2] - fVar3 * fVar2 * *param_2;
    fVar3 = fVar3 * fVar2 * param_2[1] - fVar4 * fVar2 * param_2[2];
    fVar1 = fVar4 * fVar2 * *param_2 - fVar1 * fVar2 * param_2[1];
  }
  *param_1 = *param_4;
  param_1[1] = -((*param_2 * *param_4 + param_2[2] * param_4[2] + param_2[3]) / param_2[1]);
  param_1[2] = param_4[2];
  param_3 = param_3 / SQRT(fVar3 * fVar3 + fVar1 * fVar1);
  *param_1 = fVar3 * param_3 + *param_1;
  param_1[1] = fStack_8 * param_3 + param_1[1];
  param_1[2] = fVar1 * param_3 + param_1[2];
  return;
}


