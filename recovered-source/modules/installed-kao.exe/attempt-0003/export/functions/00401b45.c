/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401b45 thunk_FUN_0042cce0
 * Signature and identifiers may be inferred. Body: 00401b45-00401b49
 * Decompiler message: 
 */

void thunk_FUN_0042cce0(float *param_1,float *param_2)

{
  float fVar1;
  
  fVar1 = *param_2;
  *param_1 = fVar1 * *param_1;
  param_1[4] = fVar1 * param_1[4];
  param_1[8] = fVar1 * param_1[8];
  param_1[0xc] = fVar1 * param_1[0xc];
  fVar1 = param_2[1];
  param_1[1] = fVar1 * param_1[1];
  param_1[5] = fVar1 * param_1[5];
  param_1[9] = fVar1 * param_1[9];
  param_1[0xd] = fVar1 * param_1[0xd];
  fVar1 = param_2[2];
  param_1[2] = fVar1 * param_1[2];
  param_1[6] = fVar1 * param_1[6];
  param_1[10] = fVar1 * param_1[10];
  param_1[0xe] = fVar1 * param_1[0xe];
  return;
}

