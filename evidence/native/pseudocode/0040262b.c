// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040262b

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00498fa0(float *param_1,float *param_2)

{
  float10 fVar1;
  float10 fVar2;
  
  fVar1 = SQRT((float10)param_2[3] * (float10)param_2[3] +
               (float10)param_2[2] * (float10)param_2[2] +
               (float10)param_2[1] * (float10)param_2[1] + (float10)*param_2 * (float10)*param_2);
  if (fVar1 <= (float10)_DAT_004c7280) {
    fVar2 = (float10)_DAT_004c707c;
  }
  else {
    fVar2 = (float10)fsin(fVar1);
    fVar2 = fVar2 / fVar1;
  }
  *param_1 = (float)(fVar2 * (float10)*param_2);
  param_1[1] = (float)(fVar2 * (float10)param_2[1]);
  param_1[2] = (float)(fVar2 * (float10)param_2[2]);
  fVar1 = (float10)fcos(fVar1);
  param_1[3] = (float)fVar1;
  return;
}


