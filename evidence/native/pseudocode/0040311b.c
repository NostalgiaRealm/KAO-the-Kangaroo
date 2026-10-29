// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040311b

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a3260(int param_1,int param_2,int param_3)

{
  float fVar1;
  float fVar2;
  int iVar3;
  float *pfVar4;
  float *pfVar5;
  float *pfVar6;
  float *pfVar7;
  float *pfVar8;
  int iVar9;
  float *pfVar10;
  
  iVar3 = param_3;
  if (1 < param_2) {
    iVar9 = 3;
    pfVar8 = (float *)(param_1 + param_3 * 0x24);
    pfVar4 = (float *)(param_1 + (param_3 * 9 + 0x240) * 4);
    pfVar6 = (float *)(param_1 + (param_2 * 0x40 + -0x40 + param_3) * 0x24);
    pfVar5 = pfVar8;
    pfVar7 = pfVar6;
    pfVar10 = pfVar4;
    do {
      fVar1 = *pfVar7;
      fVar2 = *pfVar10;
      pfVar7 = pfVar7 + 1;
      pfVar10 = pfVar10 + 1;
      iVar9 = iVar9 + -1;
      fVar1 = ((*pfVar5 - fVar1) + (fVar2 - *pfVar5)) * (float)_DAT_004c7108;
      pfVar5[3] = fVar1;
      pfVar5[6] = fVar1;
      pfVar5 = pfVar5 + 1;
    } while (iVar9 != 0);
    if (1 < param_2 + -1) {
      param_3 = param_2 + -2;
      do {
        iVar9 = 3;
        pfVar5 = pfVar4;
        pfVar7 = pfVar4 + 0x240;
        do {
          pfVar10 = pfVar7 + -0x480;
          fVar1 = *pfVar7;
          pfVar7 = pfVar7 + 1;
          iVar9 = iVar9 + -1;
          fVar1 = ((*pfVar5 - *pfVar10) + (fVar1 - *pfVar5)) * (float)_DAT_004c7108;
          pfVar5[3] = fVar1;
          pfVar5[6] = fVar1;
          pfVar5 = pfVar5 + 1;
        } while (iVar9 != 0);
        param_3 = param_3 + -1;
        pfVar4 = pfVar4 + 0x240;
      } while (param_3 != 0);
    }
    iVar9 = 3;
    pfVar4 = (float *)(param_1 + ((param_2 + -2) * 0x40 + iVar3) * 0x24);
    do {
      fVar1 = *pfVar4;
      fVar2 = *pfVar8;
      pfVar4 = pfVar4 + 1;
      pfVar8 = pfVar8 + 1;
      iVar9 = iVar9 + -1;
      fVar1 = ((*pfVar6 - fVar1) + (fVar2 - *pfVar6)) * (float)_DAT_004c7108;
      pfVar6[3] = fVar1;
      pfVar6[6] = fVar1;
      pfVar6 = pfVar6 + 1;
    } while (iVar9 != 0);
  }
  return;
}


