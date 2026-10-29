// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004237d0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_004237d0(int param_1,int param_2)

{
  float fVar1;
  
  fVar1 = *(float *)(param_2 + 0x20) - *(float *)(param_1 + 0x20);
  if (fVar1 < _DAT_004c7084) {
    return 0xffffffff;
  }
  if (_DAT_004c7084 < fVar1) {
    return 1;
  }
  return 0;
}


