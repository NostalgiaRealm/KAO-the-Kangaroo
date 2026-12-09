/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402b71 thunk_FUN_00452370
 * Signature and identifiers may be inferred. Body: 00402b71-00402b75
 * Decompiler message: 
 */

undefined4 thunk_FUN_00452370(float *param_1,float *param_2,float *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  
  *param_1 = param_2[1] - param_3[1];
  fVar3 = -(*param_2 - *param_3);
  param_1[1] = fVar3;
  fVar3 = SQRT(fVar3 * fVar3 + *param_1 * *param_1);
  if (fVar3 == 0.0) {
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

