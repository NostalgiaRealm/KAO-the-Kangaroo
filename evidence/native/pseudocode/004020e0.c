// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004020e0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float10 thunk_FUN_00407250(float param_1,float param_2)

{
  if (ABS(param_1 - param_2) <= (float)_DAT_004c7098 - ABS(param_1 - param_2)) {
    if (param_2 < param_1) {
      return (float10)_DAT_004c7080;
    }
    if (param_1 < param_2) {
      return (float10)_DAT_004c707c;
    }
  }
  else {
    if (param_2 < param_1) {
      return (float10)_DAT_004c707c;
    }
    if (param_1 < param_2) {
      return (float10)_DAT_004c7080;
    }
  }
  return (float10)_DAT_004c7084;
}


