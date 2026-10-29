// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402090

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0044fcd0(float *param_1,int param_2,int param_3,float param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float *pfVar6;
  int iVar7;
  
  fVar1 = param_4 * param_4 * (float)_DAT_004c7248;
  fVar5 = (float)_DAT_004c7248;
  iVar7 = 3;
  fVar2 = param_4 * param_4 * (float)_DAT_004c7740;
  fVar4 = (float)_DAT_004c76c0;
  fVar3 = (float)_DAT_004c7070;
  pfVar6 = (float *)(param_3 + 4);
  do {
    iVar7 = iVar7 + -1;
    *param_1 = (fVar1 - param_4 * fVar5) * *(float *)((param_2 - param_3) + -4 + (int)(pfVar6 + 1))
               + (param_4 * fVar5 - fVar1) * *pfVar6 +
                 (fVar2 - param_4) * pfVar6[3] +
                 ((fVar2 - param_4 * fVar4) + fVar3) *
                 *(float *)((param_2 - param_3) + 0x18 + (int)pfVar6);
    pfVar6 = pfVar6 + 1;
    param_1 = param_1 + 1;
  } while (iVar7 != 0);
  return;
}


