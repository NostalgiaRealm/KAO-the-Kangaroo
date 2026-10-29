// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004285d0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004285d0(float param_1,float *param_2,float param_3)

{
  float fVar1;
  
  if (param_1 - *param_2 <= _DAT_004c7084) {
    if ((param_1 - *param_2 < _DAT_004c7084) &&
       (fVar1 = *param_2, *param_2 = fVar1 - param_3, fVar1 - param_3 < param_1)) {
      *param_2 = param_1;
    }
  }
  else {
    fVar1 = *param_2;
    *param_2 = param_3 + fVar1;
    if (param_1 < param_3 + fVar1) {
      *param_2 = param_1;
      return;
    }
  }
  return;
}


