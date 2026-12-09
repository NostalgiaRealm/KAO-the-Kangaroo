/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00497ef0 reviewed_ilt_target_00497ef0
 * Signature and identifiers may be inferred. Body: 00497ef0-00498033
 * Decompiler message: 
 */

void reviewed_ilt_target_00497ef0(float *param_1,float *param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  
  fVar3 = param_2[3] * param_2[3] +
          param_2[2] * param_2[2] + param_2[1] * param_2[1] + *param_2 * *param_2;
  if (fVar3 <= 0.0) {
    fVar3 = 0.0;
  }
  else {
    fVar3 = 2.0 / fVar3;
  }
  fVar8 = param_2[1] * fVar3;
  fVar9 = fVar3 * param_2[2];
  fVar10 = *param_2 * fVar3 * param_2[3];
  fVar1 = param_2[3];
  fVar2 = param_2[3];
  fVar11 = *param_2 * fVar3 * *param_2;
  fVar3 = *param_2;
  fVar4 = *param_2;
  fVar5 = param_2[1];
  fVar6 = param_2[1];
  fVar7 = param_2[2];
  param_1[0xf] = 1.0;
  param_1[3] = 0.0;
  param_1[7] = 0.0;
  param_1[0xb] = 0.0;
  param_1[0xc] = 0.0;
  param_1[0xd] = 0.0;
  param_1[0xe] = 0.0;
  *param_1 = 1.0 - (fVar9 * fVar7 + fVar8 * fVar5);
  param_1[1] = fVar8 * fVar3 - fVar9 * fVar2;
  param_1[2] = fVar9 * fVar4 + fVar8 * fVar1;
  param_1[4] = fVar8 * fVar3 + fVar9 * fVar2;
  param_1[5] = 1.0 - (fVar9 * fVar7 + fVar11);
  param_1[6] = fVar9 * fVar6 - fVar10;
  param_1[8] = fVar9 * fVar4 - fVar8 * fVar1;
  param_1[9] = fVar9 * fVar6 + fVar10;
  param_1[10] = 1.0 - (fVar8 * fVar5 + fVar11);
  return;
}

