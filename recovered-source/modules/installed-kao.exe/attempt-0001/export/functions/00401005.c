/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401005 thunk_FUN_0045a3c0
 * Signature and identifiers may be inferred. Body: 00401005-00401009
 * Decompiler message: 
 */

float10 thunk_FUN_0045a3c0(float param_1)

{
  float10 fVar1;
  
  fVar1 = ((float10)param_1 - (float10)0.5) * (float10)0.4;
  if (fVar1 < (float10)0.0) {
    return (float10)0.0;
  }
  if ((float10)1.0 < fVar1) {
    fVar1 = (float10)1.0;
  }
  return fVar1;
}

