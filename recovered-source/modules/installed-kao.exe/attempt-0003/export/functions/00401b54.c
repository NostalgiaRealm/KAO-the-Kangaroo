/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401b54 thunk_FUN_00417ad0
 * Signature and identifiers may be inferred. Body: 00401b54-00401b58
 * Decompiler message: 
 */

void thunk_FUN_00417ad0(float *param_1,double param_2,float *param_3)

{
  *param_1 = *param_1 - *param_3 * (float)param_2;
  param_1[1] = param_1[1] - param_3[1] * (float)param_2;
  param_1[2] = param_1[2] - param_3[2] * (float)param_2;
  return;
}

