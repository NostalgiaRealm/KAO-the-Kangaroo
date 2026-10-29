// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0044fe20

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float10 FUN_0044fe20(float param_1,float param_2,float param_3)

{
  float fVar1;
  float10 fVar2;
  
  fVar1 = param_2 + param_3;
  if (fVar1 == (float)_DAT_004c7280) {
    return (float10)param_1;
  }
  if ((float)_DAT_004c7070 < fVar1) {
    param_2 = param_2 / fVar1;
    param_3 = param_3 / fVar1;
  }
  fVar2 = (float10)_DAT_004c7070 / (((float10)_DAT_004c7170 - (float10)param_2) - (float10)param_3);
  if (param_1 < param_2) {
    return (fVar2 / (float10)param_2) * (float10)param_1 * (float10)param_1;
  }
  if (param_1 < (float)_DAT_004c7070 - param_3) {
    return (((float10)param_1 + (float10)param_1) - (float10)param_2) * fVar2;
  }
  return (float10)_DAT_004c7070 -
         (fVar2 / (float10)param_3) * ((float10)_DAT_004c7070 - (float10)param_1) *
         ((float10)_DAT_004c7070 - (float10)param_1);
}


