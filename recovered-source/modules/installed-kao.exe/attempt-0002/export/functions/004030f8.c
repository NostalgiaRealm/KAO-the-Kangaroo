/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004030f8 thunk_FUN_0043d090
 * Signature and identifiers may be inferred. Body: 004030f8-004030fc
 * Decompiler message: 
 */

void thunk_FUN_0043d090(float *param_1,float *param_2,float *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = *param_2;
  fVar2 = param_2[1];
  fVar3 = param_2[2];
  *param_1 = fVar1 * *param_3 + fVar2 * param_3[4] + fVar3 * param_3[8] + param_3[0xc];
  param_1[1] = fVar1 * param_3[1] + fVar2 * param_3[5] + fVar3 * param_3[9] + param_3[0xd];
  param_1[2] = fVar1 * param_3[2] + fVar2 * param_3[6] + fVar3 * param_3[10] + param_3[0xe];
  return;
}

