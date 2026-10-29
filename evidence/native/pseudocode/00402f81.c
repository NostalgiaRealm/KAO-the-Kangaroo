// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402f81

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00425fe0(short *param_1,float *param_2)

{
  short sVar1;
  
  if ((float)_DAT_004c7280 < param_2[2] * param_2[2] + param_2[1] * param_2[1] + *param_2 * *param_2
     ) {
    fpatan((float10)*param_2,(float10)param_2[2]);
    sVar1 = __ftol();
    *param_1 = -0x8000 - sVar1;
  }
  return;
}


