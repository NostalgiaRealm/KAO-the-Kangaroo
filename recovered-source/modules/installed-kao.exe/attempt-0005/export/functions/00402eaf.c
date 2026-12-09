/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402eaf thunk_FUN_00478ef0
 * Signature and identifiers may be inferred. Body: 00402eaf-00402eb3
 * Decompiler message: 
 */

void thunk_FUN_00478ef0(float *param_1,float *param_2,float param_3)

{
  *param_1 = param_3 * *param_2;
  param_1[1] = param_3 * param_2[1];
  param_1[2] = param_3 * param_2[2];
  return;
}

