/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402860 thunk_FUN_00407570
 * Signature and identifiers may be inferred. Body: 00402860-00402864
 * Decompiler message: 
 */

float10 thunk_FUN_00407570(float *param_1,float *param_2)

{
  float10 fVar1;
  
  if (param_2[2] * param_1[2] + *param_1 * *param_2 + param_1[1] * param_2[1] == 0.0) {
    return (float10)0.0;
  }
  fVar1 = (float10)FUN_004b3070();
  fVar1 = fVar1 * (float10)57.29577951308232;
  if (fVar1 == (float10)0.0) {
    return (float10)0.0;
  }
  if ((float10)0.0 < fVar1) {
    if (*param_1 <= *param_2) {
      fVar1 = (float10)180.0 - fVar1;
    }
    if (*param_2 < *param_1) {
      fVar1 = fVar1 + (float10)180.0;
    }
  }
  if (fVar1 < (float10)0.0) {
    if (*param_2 < *param_1) {
      fVar1 = fVar1 + (float10)360.0;
    }
    if (*param_1 <= *param_2) {
      fVar1 = -fVar1;
    }
  }
  return ABS(fVar1);
}

