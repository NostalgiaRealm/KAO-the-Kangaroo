/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402310 thunk_FUN_00425f70
 * Signature and identifiers may be inferred. Body: 00402310-00402314
 * Decompiler message: 
 */

undefined4 thunk_FUN_00425f70(float *param_1,float param_2,float *param_3,float param_4)

{
  if ((param_1[1] - param_3[1]) * (param_1[1] - param_3[1]) +
      (param_1[2] - param_3[2]) * (param_1[2] - param_3[2]) +
      (*param_1 - *param_3) * (*param_1 - *param_3) <= (param_2 + param_4) * (param_2 + param_4)) {
    return 1;
  }
  return 0;
}

