// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004030c1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00498400(float *param_1,float *param_2,float *param_3,float param_4)

{
  bool bVar1;
  float fVar2;
  float10 fVar3;
  float10 fVar4;
  float10 fVar5;
  
  fVar2 = param_3[3] * param_2[3] +
          param_2[1] * param_3[1] + param_2[2] * param_3[2] + *param_2 * *param_3;
  bVar1 = fVar2 < (float)_DAT_004c7280;
  if (bVar1) {
    fVar2 = -fVar2;
  }
  if ((float)_DAT_004c7070 - fVar2 <= (float)_DAT_004c7668) {
    fVar5 = (float10)_DAT_004c7070 - (float10)param_4;
    fVar3 = (float10)param_4;
  }
  else {
    fVar3 = (float10)FUN_004b3070();
    fVar4 = (float10)fsin(fVar3);
    fVar5 = (float10)fsin(((float10)_DAT_004c7070 - (float10)param_4) * fVar3);
    fVar5 = fVar5 / fVar4;
    fVar3 = (float10)fsin((float10)param_4 * (float10)(double)fVar3);
    fVar3 = fVar3 / (float10)(double)fVar4;
  }
  if (bVar1) {
    fVar3 = -fVar3;
  }
  *param_1 = (float)((float10)*param_3 * fVar3 + (float10)*param_2 * fVar5);
  param_1[1] = (float)((float10)param_3[1] * fVar3 + (float10)param_2[1] * fVar5);
  param_1[2] = (float)((float10)param_3[2] * fVar3 + (float10)param_2[2] * fVar5);
  fVar5 = (float10)param_2[3] * fVar5 + (float10)param_3[3] * fVar3;
  param_1[3] = (float)fVar5;
  fVar5 = SQRT((float10)*param_1 * (float10)*param_1 +
               fVar5 * fVar5 +
               (float10)param_1[2] * (float10)param_1[2] + (float10)param_1[1] * (float10)param_1[1]
              );
  if (fVar5 <= (float10)_DAT_004c7280) {
    return;
  }
  fVar5 = (float10)_DAT_004c7070 / fVar5;
  *param_1 = (float)(fVar5 * (float10)*param_1);
  param_1[1] = (float)(fVar5 * (float10)param_1[1]);
  param_1[2] = (float)(fVar5 * (float10)param_1[2]);
  param_1[3] = (float)(fVar5 * (float10)param_1[3]);
  return;
}


