// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402518

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0049fe20(float param_1)

{
  int iVar1;
  int *piVar2;
  
  if ((float)_DAT_004c7470 <= param_1) {
    _DAT_004df0d4 = param_1 * (float)_DAT_004c77b0 + (float)_DAT_004c77e8;
  }
  else {
    _DAT_004df0d4 = 0.0;
  }
  piVar2 = &DAT_005e7d70;
  do {
    if (((piVar2[-0xe] != 0) && (iVar1 = *piVar2, iVar1 != -1)) && ((&DAT_005ccf9c)[iVar1 * 9] != 0)
       ) {
      thunk_FUN_0049df90(iVar1,(&DAT_005ccfa4)[iVar1 * 9],1);
    }
    piVar2 = piVar2 + 0x15;
  } while ((int)piVar2 < 0x5edfe0);
  return;
}


