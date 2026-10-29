// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402905

void thunk_FUN_00474c50(float *param_1,float *param_2,float *param_3)

{
  if (*param_3 < *param_1) {
    *param_1 = *param_3;
  }
  if (param_3[1] < param_1[1]) {
    param_1[1] = param_3[1];
  }
  if (param_3[2] < param_1[2]) {
    param_1[2] = param_3[2];
  }
  if (*param_2 < *param_3) {
    *param_2 = *param_3;
  }
  if (param_2[1] < param_3[1]) {
    param_2[1] = param_3[1];
  }
  if (param_2[2] < param_3[2]) {
    param_2[2] = param_3[2];
  }
  return;
}


