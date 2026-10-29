// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040178a

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint thunk_FUN_004a7a50(undefined4 param_1,undefined4 param_2,float param_3,float param_4)

{
  int iVar1;
  int iVar2;
  
  if (param_4 - param_3 < (float)_DAT_004c7020) {
    return 0x3ff;
  }
  iVar1 = __ftol();
  if (iVar1 < 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = 9;
    if (iVar1 < 10) {
      iVar2 = iVar1;
    }
  }
  iVar1 = __ftol();
  if (iVar1 < 0) {
    iVar1 = 0;
  }
  else if (9 < iVar1) {
    iVar1 = 9;
  }
  return (1 << ((char)iVar1 + 1U & 0x1f)) - 1U ^ (1 << ((byte)iVar2 & 0x1f)) - 1U;
}


