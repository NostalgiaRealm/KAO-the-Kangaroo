// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401249

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0046d380(int *param_1)

{
  int iVar1;
  float fVar2;
  uint uVar3;
  
  iVar1 = *param_1;
  *param_1 = iVar1 + 1;
  if (iVar1 + 1 == 4) {
    *param_1 = 0;
    if (*(char *)((int)param_1 + 0x33) != '\0') {
      fVar2 = (float)param_1[0xf] + _DAT_004c707c;
      param_1[0xf] = (int)fVar2;
      if ((float)((&DAT_00565d5c)[DAT_0056594c] + -1) <= fVar2) {
        *(undefined1 *)((int)param_1 + 0x33) = 0;
      }
    }
    if ((param_1[0xb] == 0) ||
       (iVar1 = param_1[10], param_1[10] = iVar1 + 1, iVar1 + 1 != param_1[0xb])) {
      uVar3 = param_1[8] + 1;
      param_1[6] = param_1[6] + 1;
      param_1[8] = uVar3;
    }
    else {
      param_1[0xb] = 0;
      param_1[7] = param_1[9];
      param_1[6] = param_1[8];
      uVar3 = param_1[8] + 1;
      param_1[8] = uVar3;
      param_1[10] = 0;
    }
    if ((uint)(&DAT_00565d5c)[param_1[7]] <= (uint)param_1[6]) {
      param_1[6] = param_1[6] - (&DAT_00565d5c)[param_1[7]];
    }
    if ((uint)(&DAT_00565d5c)[param_1[9]] <= uVar3) {
      param_1[8] = uVar3 - (&DAT_00565d5c)[param_1[9]];
    }
  }
  return;
}


