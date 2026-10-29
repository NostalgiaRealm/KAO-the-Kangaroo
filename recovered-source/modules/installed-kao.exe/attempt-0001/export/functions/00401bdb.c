/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401bdb thunk_FUN_00498990
 * Signature and identifiers may be inferred. Body: 00401bdb-00401bdf
 * Decompiler message: 
 */

void thunk_FUN_00498990(float *param_1,float *param_2)

{
  float fVar1;
  
  fVar1 = param_2[3] * param_2[3] +
          param_2[2] * param_2[2] + param_2[1] * param_2[1] + *param_2 * *param_2;
  if (0.0 < fVar1) {
    fVar1 = 1.0 / fVar1;
    *param_1 = -(fVar1 * *param_2);
    param_1[1] = -(fVar1 * param_2[1]);
    param_1[2] = -(fVar1 * param_2[2]);
    param_1[3] = fVar1 * param_2[3];
    return;
  }
  *param_1 = 0.0;
  param_1[1] = 0.0;
  param_1[2] = 0.0;
  param_1[3] = 0.0;
  return;
}

