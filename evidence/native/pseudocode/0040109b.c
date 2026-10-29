// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040109b

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float10 thunk_FUN_004078f0(float *param_1,float *param_2)

{
  float10 fVar1;
  
  fVar1 = (float10)fpatan((float10)*param_1 - (float10)*param_2,
                          (float10)param_1[2] - (float10)param_2[2]);
  return fVar1 * (float10)_DAT_004c70b0;
}


