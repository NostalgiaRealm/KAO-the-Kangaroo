/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040299b thunk_FUN_00414910
 * Signature and identifiers may be inferred. Body: 0040299b-0040299f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00414910(float *param_1,float *param_2,int param_3,float param_4,int param_5,
                       float param_6,float param_7)

{
  int *piVar1;
  float *pfVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  int iVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  int iVar13;
  float *pfVar14;
  int iVar15;
  float *pfVar16;
  
  iVar15 = (int)param_1;
  iVar9 = *(int *)(param_3 * 0x28 + 0x24 + *(int *)((int)param_1 + 0x38));
  DAT_00647e38 = (uint)ROUND(param_4 - _DAT_004ce1f4);
  piVar1 = (int *)((int)param_1 + 0x38);
  param_4 = param_4 - (float)DAT_00647e38;
  if (DAT_00647e38 == *(int *)(*piVar1 + param_3 * 0x28) - 1U) {
    pfVar16 = (float *)(*(int *)((int)param_1 + 0x4c) + (DAT_00647e38 + iVar9) * 0xc);
    param_1 = (float *)(*(int *)((int)param_1 + 0x4c) + iVar9 * 0xc);
  }
  else {
    pfVar16 = (float *)(*(int *)((int)param_1 + 0x4c) + (DAT_00647e38 + iVar9) * 0xc);
    param_1 = (float *)(*(int *)((int)param_1 + 0x4c) + ((DAT_00647e38 + iVar9) * 3 + 3) * 4);
  }
  iVar9 = *(int *)(param_5 * 0x28 + 0x24 + *piVar1);
  DAT_00647e38 = (uint)ROUND(param_6 - _DAT_004ce1f4);
  param_6 = param_6 - (float)DAT_00647e38;
  if (DAT_00647e38 == *(int *)(param_5 * 0x28 + *(int *)(iVar15 + 0x38)) - 1U) {
    iVar13 = *(int *)(iVar15 + 0x4c);
    iVar15 = iVar9 * 3;
    pfVar14 = (float *)(iVar13 + (DAT_00647e38 + iVar9) * 0xc);
  }
  else {
    iVar13 = *(int *)(iVar15 + 0x4c);
    iVar15 = (iVar9 + DAT_00647e38) * 3 + 3;
    pfVar14 = (float *)(iVar13 + (iVar9 + DAT_00647e38) * 0xc);
  }
  pfVar2 = (float *)(iVar13 + iVar15 * 4);
  fVar10 = (*param_1 - *pfVar16) * param_4 + *pfVar16;
  fVar11 = (param_1[1] - pfVar16[1]) * param_4 + pfVar16[1];
  fVar12 = (param_1[2] - pfVar16[2]) * param_4 + pfVar16[2];
  fVar3 = pfVar2[1];
  fVar4 = pfVar14[1];
  fVar5 = pfVar14[1];
  fVar6 = pfVar2[2];
  fVar7 = pfVar14[2];
  fVar8 = pfVar14[2];
  *param_2 = -((((*pfVar2 - *pfVar14) * param_6 + *pfVar14) - fVar10) * param_7 + fVar10);
  param_2[1] = (((fVar6 - fVar7) * param_6 + fVar8) - fVar12) * param_7 + fVar12;
  param_2[2] = -((((fVar3 - fVar4) * param_6 + fVar5) - fVar11) * param_7 + fVar11);
  return;
}

