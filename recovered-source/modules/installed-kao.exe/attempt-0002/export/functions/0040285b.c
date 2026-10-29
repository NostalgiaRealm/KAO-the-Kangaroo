/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040285b reviewed_ilt_target_004985c0
 * Signature and identifiers may be inferred. Body: 0040285b-0040285f
 * Decompiler message: 
 */

void reviewed_ilt_target_004985c0(float *param_1,float *param_2,float *param_3,float param_4)

{
  float fVar1;
  
  fVar1 = 1.0 - param_4;
  if (param_2[1] * param_3[1] +
      param_2[2] * param_3[2] + param_2[3] * param_3[3] + *param_2 * *param_3 < 0.0) {
    param_4 = -param_4;
  }
  *param_1 = param_4 * *param_3 + fVar1 * *param_2;
  param_1[1] = param_4 * param_3[1] + fVar1 * param_2[1];
  param_1[2] = param_4 * param_3[2] + fVar1 * param_2[2];
  fVar1 = param_4 * param_3[3] + fVar1 * param_2[3];
  param_1[3] = fVar1;
  fVar1 = SQRT(fVar1 * fVar1 +
               param_1[2] * param_1[2] + param_1[1] * param_1[1] + *param_1 * *param_1);
  if (0.0 < fVar1) {
    fVar1 = 1.0 / fVar1;
    *param_1 = fVar1 * *param_1;
    param_1[1] = fVar1 * param_1[1];
    param_1[2] = fVar1 * param_1[2];
    param_1[3] = fVar1 * param_1[3];
    return;
  }
  return;
}

