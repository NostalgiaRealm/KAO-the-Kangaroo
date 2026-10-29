// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00497db0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00497db0(float *param_1,float *param_2)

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
  float fVar12;
  
  fVar8 = *param_2 + *param_2;
  fVar10 = param_2[1] + param_2[1];
  fVar11 = param_2[2] + param_2[2];
  fVar9 = fVar8 * *param_2;
  fVar1 = *param_2;
  fVar2 = *param_2;
  fVar3 = param_2[1];
  fVar4 = param_2[1];
  fVar5 = param_2[2];
  fVar8 = fVar8 * param_2[3];
  fVar6 = param_2[3];
  fVar7 = param_2[3];
  fVar12 = (float)_DAT_004c7070;
  param_1[3] = 0.0;
  param_1[7] = 0.0;
  param_1[0xb] = 0.0;
  param_1[0xc] = 0.0;
  *param_1 = fVar12 - (fVar11 * fVar5 + fVar10 * fVar3);
  param_1[0xd] = 0.0;
  param_1[0xe] = 0.0;
  param_1[0xf] = 1.0;
  param_1[1] = fVar10 * fVar1 - fVar11 * fVar7;
  param_1[2] = fVar10 * fVar6 + fVar11 * fVar2;
  param_1[4] = fVar11 * fVar7 + fVar10 * fVar1;
  param_1[5] = (float)_DAT_004c7070 - (fVar11 * fVar5 + fVar9);
  param_1[6] = fVar11 * fVar4 - fVar8;
  param_1[8] = fVar11 * fVar2 - fVar10 * fVar6;
  param_1[9] = fVar8 + fVar11 * fVar4;
  param_1[10] = (float)_DAT_004c7070 - (fVar10 * fVar3 + fVar9);
  return;
}


