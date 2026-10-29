/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00426160 reviewed_ilt_target_00426160
 * Signature and identifiers may be inferred. Body: 00426160-00426200
 * Decompiler message: 
 */

float10 reviewed_ilt_target_00426160(float *param_1,float *param_2,float *param_3,float *param_4)

{
  float10 fVar1;
  
  fVar1 = ((float10)*param_3 - (float10)*param_2) * (float10)*param_4 +
          ((float10)param_3[1] - (float10)param_2[1]) * (float10)param_4[1] +
          ((float10)param_3[2] - (float10)param_2[2]) * (float10)param_4[2];
  if (ABS(fVar1) < (float10)1e-06) {
    *param_1 = *param_3;
    param_1[1] = param_3[1];
    param_1[2] = param_3[2];
    return (float10)0.0;
  }
  fVar1 = -(((float10)param_2[1] * (float10)param_4[1] +
             (float10)param_2[2] * (float10)param_4[2] + (float10)*param_2 * (float10)*param_4 +
            (float10)param_4[3]) / fVar1);
  *param_1 = (float)(((float10)*param_3 - (float10)*param_2) * fVar1 + (float10)*param_2);
  param_1[1] = (float)(((float10)param_3[1] - (float10)param_2[1]) * fVar1 + (float10)param_2[1]);
  param_1[2] = (float)(((float10)param_3[2] - (float10)param_2[2]) * fVar1 + (float10)param_2[2]);
  return fVar1;
}

