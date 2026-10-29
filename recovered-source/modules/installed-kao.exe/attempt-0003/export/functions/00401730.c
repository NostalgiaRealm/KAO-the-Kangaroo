/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401730 thunk_FUN_00410590
 * Signature and identifiers may be inferred. Body: 00401730-00401734
 * Decompiler message: 
 */

void thunk_FUN_00410590(float *param_1,int param_2)

{
  float fVar1;
  float fVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  
  uVar3 = (ushort)-*(short *)(param_2 + 6) >> 4;
  uVar4 = *(ushort *)(param_2 + 4) >> 4;
  uVar5 = (ushort)-*(short *)(param_2 + 2) >> 4;
  fVar1 = (float)(&DAT_00628c7c)[uVar4];
  fVar2 = (float)(&DAT_0062ac7c)[uVar4];
  fVar8 = (float)(&DAT_0062ac7c)[uVar5] * (float)(&DAT_0062ac7c)[uVar3];
  fVar6 = (float)(&DAT_00628c7c)[uVar5] * (float)(&DAT_0062ac7c)[uVar3];
  fVar7 = (float)(&DAT_0062ac7c)[uVar5] * (float)(&DAT_00628c7c)[uVar3];
  fVar9 = (float)(&DAT_00628c7c)[uVar5] * (float)(&DAT_00628c7c)[uVar3];
  param_1[2] = fVar2 * fVar7 - fVar1 * fVar6;
  param_1[1] = -(fVar1 * fVar8 + fVar2 * fVar9);
  *param_1 = fVar2 * fVar6 - fVar1 * fVar7;
  param_1[3] = fVar2 * fVar8 + fVar1 * fVar9;
  return;
}

