// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004024f0

void thunk_FUN_00415c80(int param_1,int param_2)

{
  if (param_2 != 0) {
    *(uint *)(param_1 + 0xa0) = *(uint *)(param_1 + 0xa0) | 1;
    return;
  }
  *(uint *)(param_1 + 0xa0) = *(uint *)(param_1 + 0xa0) & 0xfffffffe;
  return;
}


