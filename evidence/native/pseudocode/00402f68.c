// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402f68

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004988d0(float *param_1,float *param_2,float param_3)

{
  float fVar1;
  float10 fVar2;
  float10 fVar3;
  
  fVar1 = SQRT(param_2[2] * param_2[2] + param_2[1] * param_2[1] + *param_2 * *param_2);
  if (fVar1 == (float)_DAT_004c7280) {
    param_1[2] = 0.0;
    param_1[1] = 0.0;
    *param_1 = 0.0;
    param_1[3] = 1.0;
    return;
  }
  fVar3 = (float10)_DAT_004c7108;
  fVar2 = (float10)fsin((float10)param_3 * fVar3);
  fVar2 = ((float10)_DAT_004c7070 / (float10)fVar1) * fVar2;
  *param_1 = (float)(fVar2 * (float10)*param_2);
  param_1[1] = (float)(fVar2 * (float10)param_2[1]);
  param_1[2] = (float)(fVar2 * (float10)param_2[2]);
  fVar3 = (float10)fcos((float10)param_3 * fVar3);
  param_1[3] = (float)fVar3;
  return;
}


