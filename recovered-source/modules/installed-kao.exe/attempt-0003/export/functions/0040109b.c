/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040109b thunk_FUN_004078f0
 * Signature and identifiers may be inferred. Body: 0040109b-0040109f
 * Decompiler message: 
 */

float10 thunk_FUN_004078f0(float *param_1,float *param_2)

{
  float10 fVar1;
  
  fVar1 = (float10)fpatan((float10)*param_1 - (float10)*param_2,
                          (float10)param_1[2] - (float10)param_2[2]);
  return fVar1 * (float10)57.29577951308232;
}

