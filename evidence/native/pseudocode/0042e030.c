// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0042e030

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float10 FUN_0042e030(float *param_1,float *param_2)

{
  float fVar1;
  float *pfVar2;
  float *pfVar3;
  int iVar4;
  int iVar5;
  float local_60 [6];
  float local_48;
  undefined4 local_44;
  float local_40;
  float local_3c;
  float local_38;
  undefined4 local_34;
  float local_30;
  float local_2c;
  float local_28;
  undefined4 local_24;
  double local_20;
  double local_18;
  double local_10;
  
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
  pfVar2 = local_60;
  do {
    pfVar3 = (float *)(((int)param_2 - (int)local_60) + (int)pfVar2);
    iVar4 = iVar4 + -1;
    *pfVar2 = *pfVar3;
    pfVar2[1] = pfVar3[1];
    pfVar2[2] = pfVar3[2];
    pfVar2 = pfVar2 + 4;
  } while (iVar4 != 0);
  local_60[3] = 0.0;
  local_44 = 0;
  local_20 = (double)local_60[0];
  local_34 = 0;
  local_24 = 0x3f800000;
  local_10 = (double)local_60[1];
  local_18 = (double)local_60[2];
  FUN_0042e2f0((double)local_60[4],(double)local_40,(double)local_30,(double)local_60[5],
               (double)local_3c,(double)local_2c,(double)local_48,(double)local_38,(double)local_28)
  ;
  fVar1 = (local_3c * local_60[4] - local_40 * local_60[5]) * (float)local_18 +
          ((local_38 * local_60[5] - local_3c * local_48) * (float)local_20 -
          (local_38 * local_60[4] - local_40 * local_48) * (float)local_10);
  if (ABS(fVar1) < (float)_DAT_004c73f0) {
    return (float10)_DAT_004c7084;
  }
  FUN_0042e360(local_60);
  iVar4 = 4;
  pfVar2 = param_1;
  do {
    iVar5 = 3;
    pfVar3 = pfVar2;
    do {
      iVar5 = iVar5 + -1;
      *pfVar3 = *(float *)(((int)local_60 - (int)param_1) + (int)pfVar3) / fVar1;
      pfVar3 = pfVar3 + 1;
    } while (iVar5 != 0);
    pfVar2 = pfVar2 + 4;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  return (float10)fVar1;
}


