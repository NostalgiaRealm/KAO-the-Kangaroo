/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0044f270 FUN_0044f270
 * Signature and identifiers may be inferred. Body: 0044f270-0044f399
 * Decompiler message: 
 */

void FUN_0044f270(int *param_1,float *param_2,int *param_3)

{
  float *pfVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float *pfVar9;
  float *pfVar10;
  int iVar11;
  
  fVar3 = (float)(*param_3 - *param_1) * 0.5;
  iVar11 = 3;
  fVar2 = (float)((int)*param_2 - *param_1) / fVar3;
  fVar3 = (float)(*param_3 - (int)*param_2) / fVar3;
  fVar6 = ABS(param_2[0xb]);
  fVar7 = (fVar6 + fVar2) - fVar6 * fVar2;
  fVar2 = (fVar6 + fVar3) - fVar6 * fVar3;
  fVar3 = (1.0 - param_2[10]) * 0.5;
  fVar8 = 1.0 - param_2[0xc];
  fVar6 = fVar3 * (1.0 - param_2[0xb]);
  fVar3 = (2.0 - (1.0 - param_2[0xb])) * fVar3;
  pfVar9 = param_2;
  do {
    pfVar10 = pfVar9 + 1;
    pfVar1 = (float *)(((int)param_3 - (int)param_2) + (int)pfVar10);
    iVar11 = iVar11 + -1;
    fVar5 = *pfVar10 - *(float *)((int)pfVar1 + ((int)param_1 - (int)param_3));
    fVar4 = *pfVar1 - *pfVar10;
    pfVar9[4] = fVar5 * fVar6 * (2.0 - fVar8) * fVar7 + fVar4 * fVar3 * fVar8 * fVar7;
    pfVar9[7] = fVar5 * fVar3 * (2.0 - fVar8) * fVar2 + fVar4 * fVar6 * fVar8 * fVar2;
    pfVar9 = pfVar10;
  } while (iVar11 != 0);
  return;
}

