/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402b17 thunk_FUN_004abea0
 * Signature and identifiers may be inferred. Body: 00402b17-00402b1b
 * Decompiler message: 
 */

void thunk_FUN_004abea0(float *param_1,float *param_2,float *param_3)

{
  float fVar1;
  
  if (*param_2 <= *param_3) {
    fVar1 = *param_3;
  }
  else {
    fVar1 = *param_2;
  }
  *param_1 = fVar1;
  if (param_2[1] <= param_3[1]) {
    fVar1 = param_3[1];
  }
  else {
    fVar1 = param_2[1];
  }
  param_1[1] = fVar1;
  if (param_3[2] < param_2[2]) {
    param_1[2] = param_2[2];
    return;
  }
  param_1[2] = param_3[2];
  return;
}

