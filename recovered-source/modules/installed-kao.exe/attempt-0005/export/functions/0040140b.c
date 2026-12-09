/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040140b thunk_FUN_0045d570
 * Signature and identifiers may be inferred. Body: 0040140b-0040140f
 * Decompiler message: 
 */

void thunk_FUN_0045d570(float *param_1,float *param_2,float *param_3,float *param_4,float *param_5,
                       float *param_6,uint param_7)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  uint uVar9;
  uint uVar10;
  
  fVar1 = *param_6;
  fVar2 = *param_5;
  fVar8 = param_6[1] - param_5[1];
  fVar3 = param_6[2];
  fVar4 = param_5[2];
  uVar9 = (-param_7 & 0xffff) >> 3;
  uVar10 = (param_7 & 0xffff) >> 3;
  fVar5 = (float)(&DAT_0062ac7c)[uVar9];
  fVar6 = (float)(&DAT_00628c7c)[uVar9];
  fVar7 = fVar5 * (fVar1 - fVar2) + fVar6 * (fVar3 - fVar4);
  param_1[1] = 0.0;
  param_1[2] = 0.0;
  fVar3 = fVar5 * (fVar3 - fVar4) - (fVar1 - fVar2) * fVar6;
  *param_1 = fVar7;
  fVar1 = (float)(&DAT_0062ac7c)[uVar10];
  fVar2 = (float)(&DAT_00628c7c)[uVar10];
  param_1[1] = 0.0;
  *param_1 = fVar7 * fVar1;
  param_1[2] = -(fVar7 * fVar2);
  param_2[1] = fVar8;
  param_2[2] = fVar3;
  *param_2 = 0.0;
  fVar1 = (float)(&DAT_0062ac7c)[uVar10];
  *param_2 = fVar3 * (float)(&DAT_00628c7c)[uVar10];
  param_2[1] = fVar8;
  param_2[2] = fVar3 * fVar1;
  *param_3 = ABS(fVar7);
  *param_4 = SQRT(fVar3 * fVar3 + fVar8 * fVar8);
  return;
}

