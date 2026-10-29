/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004031e3 thunk_FUN_00407920
 * Signature and identifiers may be inferred. Body: 004031e3-004031e7
 * Decompiler message: 
 */

undefined4 thunk_FUN_00407920(float *param_1,float *param_2,float param_3,float param_4)

{
  if ((SQRT((param_2[1] - param_2[1]) * (param_2[1] - param_2[1]) +
            (*param_1 - *param_2) * (*param_1 - *param_2) +
            (param_1[2] - param_2[2]) * (param_1[2] - param_2[2])) < param_4) &&
     (ABS(param_1[1] - param_2[1]) < param_3)) {
    return 1;
  }
  return 0;
}

