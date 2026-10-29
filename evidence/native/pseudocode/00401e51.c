// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401e51

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float10 thunk_FUN_0042e030(float *param_1,float *param_2)

{
  float fVar1;
  float *pfVar2;
  float *pfVar3;
  int iVar4;
  int iVar5;
  float afStack_60 [6];
  float fStack_48;
  undefined4 uStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  undefined4 uStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  undefined4 uStack_24;
  double dStack_20;
  double dStack_18;
  double dStack_10;
  
  if (param_1 != param_2) {
    pfVar2 = param_2;
    pfVar3 = param_1;
    for (iVar4 = 0x10; iVar4 != 0; iVar4 = iVar4 + -1) {
      *pfVar3 = *pfVar2;
      pfVar2 = pfVar2 + 1;
      pfVar3 = pfVar3 + 1;
    }
  }
  iVar4 = 4;
  pfVar2 = afStack_60;
  do {
    pfVar3 = (float *)(((int)param_2 - (int)afStack_60) + (int)pfVar2);
    iVar4 = iVar4 + -1;
    *pfVar2 = *pfVar3;
    pfVar2[1] = pfVar3[1];
    pfVar2[2] = pfVar3[2];
    pfVar2 = pfVar2 + 4;
  } while (iVar4 != 0);
  afStack_60[3] = 0.0;
  uStack_44 = 0;
  dStack_20 = (double)afStack_60[0];
  uStack_34 = 0;
  uStack_24 = 0x3f800000;
  dStack_10 = (double)afStack_60[1];
  dStack_18 = (double)afStack_60[2];
  FUN_0042e2f0((double)afStack_60[4],(double)fStack_40,(double)fStack_30,(double)afStack_60[5],
               (double)fStack_3c,(double)fStack_2c,(double)fStack_48,(double)fStack_38,
               (double)fStack_28);
  fVar1 = (fStack_3c * afStack_60[4] - fStack_40 * afStack_60[5]) * (float)dStack_18 +
          ((fStack_38 * afStack_60[5] - fStack_3c * fStack_48) * (float)dStack_20 -
          (fStack_38 * afStack_60[4] - fStack_40 * fStack_48) * (float)dStack_10);
  if (ABS(fVar1) < (float)_DAT_004c73f0) {
    return (float10)_DAT_004c7084;
  }
  FUN_0042e360(afStack_60);
  iVar4 = 4;
  pfVar2 = param_1;
  do {
    iVar5 = 3;
    pfVar3 = pfVar2;
    do {
      iVar5 = iVar5 + -1;
      *pfVar3 = *(float *)(((int)afStack_60 - (int)param_1) + (int)pfVar3) / fVar1;
      pfVar3 = pfVar3 + 1;
    } while (iVar5 != 0);
    pfVar2 = pfVar2 + 4;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  return (float10)fVar1;
}


