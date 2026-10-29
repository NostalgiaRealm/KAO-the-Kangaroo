/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004028ba reviewed_ilt_target_004073d0
 * Signature and identifiers may be inferred. Body: 004028ba-004028be
 * Decompiler message: 
 */

float10 reviewed_ilt_target_004073d0(float *param_1,float *param_2)

{
  return SQRT(((float10)*param_2 - (float10)*param_1) * ((float10)*param_2 - (float10)*param_1) +
              ((float10)param_2[1] - (float10)param_1[1]) *
              ((float10)param_2[1] - (float10)param_1[1]) +
              ((float10)param_2[2] - (float10)param_1[2]) *
              ((float10)param_2[2] - (float10)param_1[2]));
}

