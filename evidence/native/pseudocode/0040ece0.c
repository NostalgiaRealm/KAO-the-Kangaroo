// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040ece0

undefined4 FUN_0040ece0(int param_1,int param_2)

{
  if (param_2 == 0) {
    param_1 = param_1 * 0x2e0;
    *(undefined4 *)(param_1 + 0x513aa0) = 0;
    *(undefined4 *)(param_1 + 0x513aa4) = 0;
    if (*(int *)(param_1 + 0x513ad4) != -1) {
      thunk_FUN_0043ca30(*(undefined4 *)(param_1 + 0x513964));
    }
  }
  else {
    param_1 = param_1 * 0x2e0;
    *(uint *)(param_1 + 0x513aa0) = *(uint *)(param_1 + 0x513aa0) | 1;
    if (*(int *)(param_1 + 0x513ad4) != -1) {
      thunk_FUN_0043cac0(*(undefined4 *)(param_1 + 0x513964));
      return 1;
    }
  }
  return 1;
}


