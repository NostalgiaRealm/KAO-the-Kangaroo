// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402284

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0044fc00(float *param_1,int param_2,int param_3,float param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float *pfVar5;
  int iVar6;
  
  fVar1 = param_4 * param_4;
  fVar2 = fVar1 * param_4;
  iVar6 = 3;
  fVar4 = (float)_DAT_004c7740;
  fVar3 = (float)_DAT_004c7070;
  pfVar5 = (float *)(param_3 + 4);
  do {
    iVar6 = iVar6 + -1;
    *param_1 = (((fVar2 + fVar2) - fVar1 * fVar4) + fVar3) *
               *(float *)((param_2 - param_3) + -4 + (int)(pfVar5 + 1)) +
               (fVar1 * fVar4 - (fVar2 + fVar2)) * *pfVar5 +
               (fVar2 - fVar1) * pfVar5[3] +
               ((fVar2 - (fVar1 + fVar1)) + param_4) *
               *(float *)((param_2 - param_3) + 0x18 + (int)pfVar5);
    pfVar5 = pfVar5 + 1;
    param_1 = param_1 + 1;
  } while (iVar6 != 0);
  return;
}


