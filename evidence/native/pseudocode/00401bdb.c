// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401bdb

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00498990(float *param_1,float *param_2)

{
  float fVar1;
  
  fVar1 = param_2[3] * param_2[3] +
          param_2[2] * param_2[2] + param_2[1] * param_2[1] + *param_2 * *param_2;
  if ((float)_DAT_004c7280 < fVar1) {
    fVar1 = (float)_DAT_004c7070 / fVar1;
    *param_1 = -(fVar1 * *param_2);
    param_1[1] = -(fVar1 * param_2[1]);
    param_1[2] = -(fVar1 * param_2[2]);
    param_1[3] = fVar1 * param_2[3];
    return;
  }
  *param_1 = 0.0;
  param_1[1] = 0.0;
  param_1[2] = 0.0;
  param_1[3] = 0.0;
  return;
}


