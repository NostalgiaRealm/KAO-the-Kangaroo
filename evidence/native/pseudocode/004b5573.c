// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004b5573

undefined4 FUN_004b5573(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = CallDLL(param_1);
  if (iVar1 == 0) {
    iVar1 = CallDLL(param_1);
  }
  else {
    iVar1 = 0;
  }
  if (iVar1 != 0) {
    FUN_004bcb92(iVar1);
    return 0xffffffff;
  }
  return 0;
}


