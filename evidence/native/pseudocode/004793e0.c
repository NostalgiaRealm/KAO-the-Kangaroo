// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004793e0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004793e0(float *param_1)

{
  float fVar1;
  float fVar2;
  
  fVar2 = (float)(int)param_1[0x12];
  fVar1 = (fVar2 - _DAT_004c707c) * (float)_DAT_004c7108;
  *param_1 = fVar1 * param_1[6] + fVar2 * param_1[3] + param_1[9];
  param_1[1] = fVar1 * param_1[7] + fVar2 * param_1[4] + param_1[10];
  param_1[2] = fVar1 * param_1[8] + fVar2 * param_1[5] + param_1[0xb];
  fVar2 = (float)__ftol();
  param_1[0x12] = fVar2;
  return;
}


