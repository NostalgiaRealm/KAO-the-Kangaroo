/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00498830 reviewed_ilt_target_00498830
 * Signature and identifiers may be inferred. Body: 00498830-004988a1
 * Decompiler message: 
 */

void reviewed_ilt_target_00498830(float *param_1,float *param_2,float *param_3)

{
  float10 fVar1;
  float10 fVar2;
  
  fVar1 = (float10)FUN_004b3070();
  fVar2 = (float10)fsin(fVar1);
  if ((float10)1e-06 < ABS(fVar2)) {
    fVar2 = (float10)1.0 / fVar2;
    *param_1 = (float)(fVar2 * (float10)*param_3);
    param_1[1] = (float)(fVar2 * (float10)param_3[1]);
    param_1[2] = (float)(fVar2 * (float10)param_3[2]);
    *param_2 = (float)(fVar1 + fVar1);
    return;
  }
  *param_1 = 0.0;
  param_1[1] = 0.0;
  param_1[2] = 1.0;
  *param_2 = 0.0;
  return;
}

