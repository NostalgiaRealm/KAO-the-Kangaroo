/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004031e8 thunk_FUN_00466840
 * Signature and identifiers may be inferred. Body: 004031e8-004031ec
 * Decompiler message: 
 */

void thunk_FUN_00466840(float *param_1,float *param_2,uint param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  uint uVar6;
  
  uVar6 = (param_3 & 0xffff) >> 3;
  fVar1 = (float)(&DAT_0062ac7c)[uVar6];
  fVar2 = (float)(&DAT_00628c7c)[uVar6];
  fVar3 = *param_2;
  fVar4 = param_2[1];
  fVar5 = param_2[2];
  *param_1 = fVar3 * fVar1 + fVar5 * fVar2;
  param_1[1] = fVar4;
  param_1[2] = fVar5 * fVar1 - fVar3 * fVar2;
  return;
}

