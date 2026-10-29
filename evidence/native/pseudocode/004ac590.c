// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004ac590

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004ac590(int param_1)

{
  float *pfVar1;
  int local_c;
  
  local_c = 3;
  pfVar1 = (float *)(param_1 + 0x10);
  do {
    if ((pfVar1[-3] < _DAT_004c7f24) || (_DAT_004c7f20 < *pfVar1)) {
      thunk_FUN_0042ec60(s__s__bndbox_out_of_range____2f____004dfda8,param_1 + 0x98,
                         (double)*(float *)(param_1 + 4),(double)*(float *)(param_1 + 8),
                         (double)*(float *)(param_1 + 0xc),(double)*(float *)(param_1 + 0x10),
                         (double)*(float *)(param_1 + 0x14),(double)*(float *)(param_1 + 0x18));
    }
    pfVar1 = pfVar1 + 1;
    local_c = local_c + -1;
  } while (local_c != 0);
  return;
}


