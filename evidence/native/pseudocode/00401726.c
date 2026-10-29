// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401726

void thunk_FUN_0043ca30(int param_1)

{
  if (((&DAT_0052b384)[param_1 * 100] != -1) && ((&DAT_0052b388)[param_1 * 100] != 0)) {
    if ((&DAT_0052b38c)[param_1 * 100] != 0) {
      (&DAT_0052b38c)[param_1 * 100] = 0;
      (&DAT_0052b388)[param_1 * 100] = 0;
      return;
    }
    thunk_FUN_00479300((&DAT_0052b390)[param_1 * 100],0,0);
    (&DAT_0052b390)[param_1 * 100] = 0xffffffff;
    (&DAT_0052b388)[param_1 * 100] = 0;
  }
  return;
}


