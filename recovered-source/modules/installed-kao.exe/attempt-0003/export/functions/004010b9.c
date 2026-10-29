/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004010b9 thunk_FUN_00410820
 * Signature and identifiers may be inferred. Body: 004010b9-004010bd
 * Decompiler message: 
 */

void thunk_FUN_00410820(float *param_1,short *param_2)

{
  float fVar1;
  float fVar2;
  ushort uVar3;
  ushort uVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  
  uVar3 = (ushort)(param_2[4] * -0x40) >> 4;
  uVar4 = (ushort)(*param_2 * -0x40) >> 4;
  fVar1 = (float)(&DAT_0062ac7c)[((ushort)param_2[2] & 0x3ff) * 4];
  fVar2 = (float)(&DAT_00628c7c)[((ushort)param_2[2] & 0x3ff) * 4];
  fVar6 = (float)(&DAT_0062ac7c)[uVar4] * (float)(&DAT_0062ac7c)[uVar3];
  fVar7 = (float)(&DAT_00628c7c)[uVar4] * (float)(&DAT_0062ac7c)[uVar3];
  fVar5 = (float)(&DAT_00628c7c)[uVar3] * (float)(&DAT_0062ac7c)[uVar4];
  fVar8 = (float)(&DAT_00628c7c)[uVar4] * (float)(&DAT_00628c7c)[uVar3];
  param_1[2] = fVar1 * fVar5 - fVar2 * fVar7;
  param_1[1] = -(fVar2 * fVar6 + fVar1 * fVar8);
  *param_1 = fVar1 * fVar7 - fVar2 * fVar5;
  param_1[3] = fVar1 * fVar6 + fVar2 * fVar8;
  return;
}

