/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00407530 reviewed_ilt_target_00407530
 * Signature and identifiers may be inferred. Body: 00407530-0040755a
 * Decompiler message: 
 */

float10 reviewed_ilt_target_00407530(float param_1)

{
  float10 fVar1;
  
  fVar1 = (float10)param_1;
  if (fVar1 < (float10)0.0) {
    fVar1 = fVar1 + (float10)360.0;
  }
  if ((float10)360.0 < fVar1) {
    fVar1 = fVar1 - (float10)360.0;
  }
  return fVar1;
}

