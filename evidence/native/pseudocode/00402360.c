// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402360

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00450b60(undefined4 *param_1,int param_2,int param_3,float param_4,int param_5)

{
  undefined4 *puVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  int iVar6;
  float *pfVar7;
  float *pfVar8;
  int iVar9;
  float *pfVar10;
  
  FUN_004b49eb((double)param_4);
  iVar6 = __ftol();
  if (iVar6 == param_3 + -1) {
    iVar9 = param_2;
    if (param_5 == 0) {
      puVar1 = (undefined4 *)(param_2 + iVar6 * 0x24);
      *param_1 = *puVar1;
      param_1[1] = puVar1[1];
      param_1[2] = puVar1[2];
      return;
    }
  }
  else {
    iVar9 = param_2 + (iVar6 * 9 + 9) * 4;
  }
  pfVar10 = (float *)(param_2 + iVar6 * 0x24);
  param_4 = param_4 - (float)iVar6;
  iVar6 = 3;
  fVar2 = param_4 * param_4;
  fVar3 = fVar2 * param_4;
  fVar4 = (float)_DAT_004c7740;
  fVar5 = (float)_DAT_004c7070;
  pfVar7 = pfVar10;
  do {
    pfVar8 = pfVar7 + 1;
    iVar6 = iVar6 + -1;
    *(float *)((int)param_1 + (-4 - (int)pfVar10) + (int)pfVar8) =
         (((fVar3 + fVar3) - fVar2 * fVar4) + fVar5) * *pfVar7 +
         (fVar2 * fVar4 - (fVar3 + fVar3)) * *(float *)((iVar9 - (int)pfVar10) + -4 + (int)pfVar8) +
         (param_4 + (fVar3 - (fVar2 + fVar2))) * pfVar7[6] +
         (fVar3 - fVar2) * *(float *)((iVar9 - (int)pfVar10) + 0xc + (int)pfVar7);
    pfVar7 = pfVar8;
  } while (iVar6 != 0);
  return;
}


