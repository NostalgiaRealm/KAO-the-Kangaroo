/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00407420 reviewed_ilt_target_00407420
 * Signature and identifiers may be inferred. Body: 00407420-00407438
 * Decompiler message: 
 */

unkbyte10 reviewed_ilt_target_00407420(float param_1)

{
  unkbyte10 Var1;
  
  Var1 = fpatan(SQRT((float10)1.0 - (float10)param_1 * (float10)param_1) / (float10)param_1,
                (float10)1);
  return Var1;
}

