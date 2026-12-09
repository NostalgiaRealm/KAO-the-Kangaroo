/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0045e070 reviewed_ilt_target_0045e070
 * Signature and identifiers may be inferred. Body: 0045e070-0045e0bd
 * Decompiler message: 
 */

void reviewed_ilt_target_0045e070
               (float *param_1,float param_2,float param_3,float param_4,uint param_5)

{
  float fVar1;
  float fVar2;
  uint uVar3;
  
  uVar3 = (param_5 & 0xffff) >> 3;
  fVar1 = (float)(&DAT_00628c7c)[uVar3];
  fVar2 = (float)(&DAT_0062ac7c)[uVar3];
  *param_1 = *param_1 - (fVar1 * param_4 + fVar2 * param_2);
  param_1[1] = param_3 + param_1[1];
  param_1[2] = param_1[2] - (fVar2 * param_4 - fVar1 * param_2);
  return;
}

