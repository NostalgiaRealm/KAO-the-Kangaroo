/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004285d0 FUN_004285d0
 * Signature and identifiers may be inferred. Body: 004285d0-00428629
 * Decompiler message: 
 */

void FUN_004285d0(float param_1,float *param_2,float param_3)

{
  float fVar1;
  
  if (param_1 - *param_2 <= 0.0) {
    if ((param_1 - *param_2 < 0.0) &&
       (fVar1 = *param_2, *param_2 = fVar1 - param_3, fVar1 - param_3 < param_1)) {
      *param_2 = param_1;
    }
  }
  else {
    fVar1 = *param_2;
    *param_2 = param_3 + fVar1;
    if (param_1 < param_3 + fVar1) {
      *param_2 = param_1;
      return;
    }
  }
  return;
}

