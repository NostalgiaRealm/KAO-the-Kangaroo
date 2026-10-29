/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00452410 reviewed_ilt_target_00452410
 * Signature and identifiers may be inferred. Body: 00452410-00452472
 * Decompiler message: 
 */

undefined4 reviewed_ilt_target_00452410(float *param_1,float *param_2,float *param_3)

{
  float fVar1;
  
  fVar1 = *param_2 * param_3[1] - param_2[1] * *param_3;
  if (ABS(fVar1) < 1e-06) {
    return 0;
  }
  fVar1 = 1.0 / fVar1;
  *param_1 = -((param_2[2] * param_3[1] - param_2[1] * param_3[2]) * fVar1);
  param_1[1] = -((param_3[2] * *param_2 - param_2[2] * *param_3) * fVar1);
  return 1;
}

