/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004011e5 reviewed_ilt_target_00498770
 * Signature and identifiers may be inferred. Body: 004011e5-004011e9
 * Decompiler message: 
 */

void reviewed_ilt_target_00498770(float *param_1,float *param_2,float *param_3)

{
  float fVar1;
  float10 fVar2;
  
  fVar1 = SQRT(param_3[2] * param_3[2] + param_3[1] * param_3[1] + *param_3 * *param_3);
  if (1e-06 < fVar1) {
    fVar1 = 1.0 / fVar1;
    *param_1 = fVar1 * *param_3;
    param_1[1] = fVar1 * param_3[1];
    param_1[2] = fVar1 * param_3[2];
    fVar2 = (float10)FUN_004b3070();
    *param_2 = (float)(fVar2 + fVar2);
    return;
  }
  *param_1 = 0.0;
  param_1[1] = 0.0;
  param_1[2] = 1.0;
  *param_2 = 0.0;
  return;
}

