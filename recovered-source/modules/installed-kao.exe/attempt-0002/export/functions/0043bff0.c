/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0043bff0 reviewed_ilt_target_0043bff0
 * Signature and identifiers may be inferred. Body: 0043bff0-0043c02e
 * Decompiler message: 
 */

float10 reviewed_ilt_target_0043bff0(float param_1,float param_2,float param_3)

{
  if (param_3 <= param_1) {
    return (float10)1.0;
  }
  if (param_2 <= param_3) {
    return (float10)0.0;
  }
  return ((float10)param_2 - (float10)param_3) / ((float10)param_2 - (float10)param_1);
}

