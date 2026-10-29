// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401ab9

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_004a7c70(undefined4 param_1,float param_2,float param_3)

{
  int iVar1;
  int iVar2;
  
  if (param_3 - param_2 < (float)_DAT_004c7020) {
    return 0x7ff;
  }
  iVar1 = __ftol();
  if (iVar1 < 0) {
    return 1;
  }
  iVar2 = 10;
  if (iVar1 < 0xb) {
    iVar2 = iVar1;
  }
  return 1 << ((byte)iVar2 & 0x1f);
}


