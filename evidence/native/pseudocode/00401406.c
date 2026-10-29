// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401406

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0042d940(float *param_1,float param_2)

{
  float *pfVar1;
  int iVar2;
  int iVar3;
  
  if (param_2 != _DAT_004c707c) {
    iVar3 = 4;
    do {
      iVar2 = 3;
      pfVar1 = param_1;
      do {
        iVar2 = iVar2 + -1;
        *pfVar1 = param_2 * *pfVar1;
        pfVar1 = pfVar1 + 1;
      } while (iVar2 != 0);
      param_1 = param_1 + 4;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return;
}


