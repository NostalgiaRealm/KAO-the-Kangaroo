// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0044f270

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0044f270(int *param_1,float *param_2,int *param_3)

{
  float *pfVar1;
  float *pfVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float *pfVar11;
  int iVar12;
  
  fVar4 = (float)(*param_3 - *param_1) * (float)_DAT_004c7108;
  iVar12 = 3;
  fVar3 = (float)((int)*param_2 - *param_1) / fVar4;
  fVar4 = (float)(*param_3 - (int)*param_2) / fVar4;
  fVar7 = ABS(param_2[0xb]);
  fVar8 = (fVar7 + fVar3) - fVar7 * fVar3;
  fVar3 = (fVar7 + fVar4) - fVar7 * fVar4;
  fVar4 = ((float)_DAT_004c7070 - param_2[10]) * (float)_DAT_004c7108;
  fVar9 = (float)_DAT_004c7070 - param_2[0xc];
  fVar10 = (float)_DAT_004c7170;
  fVar7 = fVar4 * ((float)_DAT_004c7070 - param_2[0xb]);
  fVar4 = ((float)_DAT_004c7170 - ((float)_DAT_004c7070 - param_2[0xb])) * fVar4;
  pfVar2 = param_2;
  do {
    pfVar11 = pfVar2 + 1;
    pfVar1 = (float *)(((int)param_3 - (int)param_2) + (int)pfVar11);
    iVar12 = iVar12 + -1;
    fVar5 = *pfVar11 - *(float *)((int)pfVar1 + ((int)param_1 - (int)param_3));
    fVar6 = *pfVar1 - *pfVar11;
    pfVar2[4] = fVar5 * fVar7 * (fVar10 - fVar9) * fVar8 + fVar6 * fVar4 * fVar9 * fVar8;
    pfVar2[7] = fVar5 * fVar4 * (fVar10 - fVar9) * fVar3 + fVar6 * fVar7 * fVar9 * fVar3;
    pfVar2 = pfVar11;
  } while (iVar12 != 0);
  return;
}


