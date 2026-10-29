/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401eb5 thunk_FUN_004986e0
 * Signature and identifiers may be inferred. Body: 00401eb5-00401eb9
 * Decompiler message: 
 */

void thunk_FUN_004986e0(float *param_1)

{
  float fVar1;
  
  fVar1 = SQRT(param_1[3] * param_1[3] +
               param_1[2] * param_1[2] + param_1[1] * param_1[1] + *param_1 * *param_1);
  if (0.0 < fVar1) {
    fVar1 = 1.0 / fVar1;
    *param_1 = fVar1 * *param_1;
    param_1[1] = fVar1 * param_1[1];
    param_1[2] = fVar1 * param_1[2];
    param_1[3] = fVar1 * param_1[3];
    return;
  }
  return;
}

