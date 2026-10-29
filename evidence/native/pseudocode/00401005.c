// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401005

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float10 thunk_FUN_0045a3c0(float param_1)

{
  float10 fVar1;
  
  fVar1 = ((float10)param_1 - (float10)_DAT_004c714c) * (float10)_DAT_004c7794;
  if (fVar1 < (float10)_DAT_004c7084) {
    return (float10)_DAT_004c7084;
  }
  if ((float10)_DAT_004c707c < fVar1) {
    fVar1 = (float10)_DAT_004c707c;
  }
  return fVar1;
}


