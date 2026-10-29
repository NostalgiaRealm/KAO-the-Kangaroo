// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004990b0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004990b0(float *param_1,float *param_2,float *param_3)

{
  float fVar1;
  float10 fVar2;
  float local_20;
  float local_1c;
  float local_18;
  undefined1 local_10 [16];
  
  thunk_FUN_00498990(local_10,param_2);
  thunk_FUN_00498a30(&local_20,local_10,param_3);
  fVar2 = SQRT((float10)local_20 * (float10)local_20 +
               (float10)local_1c * (float10)local_1c + (float10)local_18 * (float10)local_18);
  fVar1 = (float)fVar2;
  fVar2 = (float10)fpatan(fVar2,(float10)*param_2 * (float10)*param_3 +
                                (float10)param_2[1] * (float10)param_3[1] +
                                (float10)param_2[2] * (float10)param_3[2] +
                                (float10)param_2[3] * (float10)param_3[3]);
  if (fVar1 != (float)_DAT_004c7280) {
    fVar2 = fVar2 / (float10)fVar1;
  }
  param_1[3] = 0.0;
  *param_1 = (float)(fVar2 * (float10)local_20);
  param_1[1] = (float)(fVar2 * (float10)local_1c);
  param_1[2] = (float)(fVar2 * (float10)local_18);
  return;
}


