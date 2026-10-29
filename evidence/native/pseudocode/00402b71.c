// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402b71

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_00452370(float *param_1,float *param_2,float *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  
  *param_1 = param_2[1] - param_3[1];
  fVar3 = -(*param_2 - *param_3);
  param_1[1] = fVar3;
  fVar3 = SQRT(fVar3 * fVar3 + *param_1 * *param_1);
  if (fVar3 == _DAT_004c7084) {
    param_1[2] = 0.0;
    return 0;
  }
  fVar1 = *param_1;
  *param_1 = fVar1 / fVar3;
  fVar2 = param_1[1];
  param_1[1] = fVar2 / fVar3;
  param_1[2] = -((fVar1 / fVar3) * *param_2 + param_2[1] * (fVar2 / fVar3));
  return 1;
}


