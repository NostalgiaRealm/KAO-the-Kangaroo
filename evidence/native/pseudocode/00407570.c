// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00407570

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float10 FUN_00407570(float *param_1,float *param_2)

{
  float10 fVar1;
  
  if (param_2[2] * param_1[2] + *param_1 * *param_2 + param_1[1] * param_2[1] == _DAT_004c7084) {
    return (float10)_DAT_004c7084;
  }
  fVar1 = (float10)FUN_004b3070();
  fVar1 = fVar1 * (float10)_DAT_004c70b0;
  if (fVar1 == (float10)_DAT_004c7084) {
    return (float10)_DAT_004c7084;
  }
  if ((float10)_DAT_004c7084 < fVar1) {
    if (*param_1 <= *param_2) {
      fVar1 = (float10)_DAT_004c70a8 - fVar1;
    }
    if (*param_2 < *param_1) {
      fVar1 = fVar1 + (float10)_DAT_004c70a8;
    }
  }
  if (fVar1 < (float10)_DAT_004c7084) {
    if (*param_2 < *param_1) {
      fVar1 = fVar1 + (float10)_DAT_004c7094;
    }
    if (*param_1 <= *param_2) {
      fVar1 = -fVar1;
    }
  }
  return ABS(fVar1);
}


