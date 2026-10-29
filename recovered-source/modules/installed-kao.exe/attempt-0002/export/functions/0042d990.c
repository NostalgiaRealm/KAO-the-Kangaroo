/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0042d990 reviewed_ilt_target_0042d990
 * Signature and identifiers may be inferred. Body: 0042d990-0042da66
 * Decompiler message: 
 */

void reviewed_ilt_target_0042d990(float *param_1,float *param_2)

{
  float fVar1;
  float fVar2;
  
  fVar1 = *param_2 * *param_2;
  *param_1 = 1.0 - (fVar1 + fVar1);
  param_1[4] = param_2[1] * *param_2 * -2.0;
  param_1[8] = param_2[2] * *param_2 * -2.0;
  param_1[0xc] = *param_2 * param_2[3] * -2.0;
  param_1[1] = param_2[1] * *param_2 * -2.0;
  fVar1 = param_2[1] * param_2[1];
  param_1[5] = 1.0 - (fVar1 + fVar1);
  param_1[9] = param_2[1] * param_2[2] * -2.0;
  param_1[0xd] = param_2[1] * param_2[3] * -2.0;
  param_1[2] = param_2[2] * *param_2 * -2.0;
  param_1[6] = param_2[1] * param_2[2] * -2.0;
  fVar1 = param_2[2] * param_2[2];
  param_1[10] = 1.0 - (fVar1 + fVar1);
  fVar1 = param_2[2];
  fVar2 = param_2[3];
  param_1[0xf] = 1.0;
  param_1[3] = 0.0;
  param_1[7] = 0.0;
  param_1[0xb] = 0.0;
  param_1[0xe] = fVar1 * fVar2 * -2.0;
  return;
}

