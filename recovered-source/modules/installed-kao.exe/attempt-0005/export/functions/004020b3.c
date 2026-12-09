/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004020b3 thunk_FUN_00494e60
 * Signature and identifiers may be inferred. Body: 004020b3-004020b7
 * Decompiler message: 
 */

void thunk_FUN_00494e60(float *param_1,float *param_2,float *param_3,int param_4)

{
  for (; param_4 != 0; param_4 = param_4 + -1) {
    *param_1 = param_2[2] * param_3[8] + param_3[4] * param_2[1] + *param_2 * *param_3 +
               param_3[0xc];
    param_1[1] = *param_2 * param_3[1] + param_3[5] * param_2[1] + param_3[9] * param_2[2] +
                 param_3[0xd];
    param_1[2] = *param_2 * param_3[2] + param_3[6] * param_2[1] + param_3[10] * param_2[2] +
                 param_3[0xe];
    param_2 = param_2 + 4;
    param_1 = param_1 + 4;
  }
  return;
}

