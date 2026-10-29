// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040220c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a33c0(undefined4 *param_1,undefined4 *param_2,float *param_3,float param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float *pfVar5;
  float *pfVar6;
  int iVar7;
  
  if (param_4 == (float)_DAT_004c7280) {
    *param_1 = *param_2;
    param_1[1] = param_2[1];
    param_1[2] = param_2[2];
    return;
  }
  fVar1 = param_4 * param_4;
  fVar2 = fVar1 * param_4;
  iVar7 = 3;
  fVar4 = (float)_DAT_004c7740;
  fVar3 = (float)_DAT_004c7070;
  pfVar5 = param_3;
  do {
    pfVar6 = pfVar5 + 1;
    iVar7 = iVar7 + -1;
    *(float *)((int)param_1 + (-4 - (int)param_3) + (int)pfVar6) =
         (((fVar2 + fVar2) - fVar1 * fVar4) + fVar3) *
         *(float *)((int)param_2 + (-4 - (int)param_3) + (int)pfVar6) +
         (fVar1 * fVar4 - (fVar2 + fVar2)) * *pfVar5 +
         (fVar2 - fVar1) * pfVar5[3] +
         ((fVar2 - (fVar1 + fVar1)) + param_4) *
         *(float *)((int)param_2 + (0x18 - (int)param_3) + (int)pfVar5);
    pfVar5 = pfVar6;
  } while (iVar7 != 0);
  return;
}


