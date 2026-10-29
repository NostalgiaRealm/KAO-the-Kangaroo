// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004028fb

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00498f10(float *param_1,float *param_2)

{
  float fVar1;
  float10 fVar2;
  
  if (param_2[3] == (float)_DAT_004c7280) {
    fVar2 = (float10)_DAT_004c778c;
  }
  else {
    fVar2 = (float10)fpatan(SQRT((float10)param_2[3] * (float10)param_2[3] +
                                 (float10)param_2[2] * (float10)param_2[2] +
                                 (float10)param_2[1] * (float10)param_2[1] +
                                 (float10)*param_2 * (float10)*param_2) / (float10)param_2[3],
                            (float10)1);
  }
  *param_1 = (float)(fVar2 * (float10)*param_2);
  param_1[1] = (float)(fVar2 * (float10)param_2[1]);
  fVar1 = param_2[2];
  param_1[3] = 0.0;
  param_1[2] = (float)(fVar2 * (float10)fVar1);
  return;
}


