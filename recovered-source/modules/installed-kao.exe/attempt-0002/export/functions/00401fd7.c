/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401fd7 thunk_FUN_00417a80
 * Signature and identifiers may be inferred. Body: 00401fd7-00401fdb
 * Decompiler message: 
 */

void thunk_FUN_00417a80(float *param_1,float *param_2,double param_3,float *param_4)

{
  *param_1 = *param_2 - *param_4 * (float)param_3;
  param_1[1] = param_2[1] - param_4[1] * (float)param_3;
  param_1[2] = param_2[2] - param_4[2] * (float)param_3;
  return;
}

