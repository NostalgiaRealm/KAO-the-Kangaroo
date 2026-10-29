// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00403170

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004202d0(int param_1)

{
  float fVar1;
  int iVar2;
  
  fVar1 = (float)_DAT_004c7560;
  iVar2 = *(int *)(param_1 + 0x24c) + 1;
  *(int *)(param_1 + 0x24c) = iVar2;
  if ((*(float *)(param_1 + 0xc) < fVar1) &&
     ((float)_DAT_004c71b0 / *(float *)(param_1 + 0xd4) < (float)iVar2)) {
    *(float *)(param_1 + 0xc) =
         *(float *)(param_1 + 0xd4) * (float)_DAT_004c7108 + *(float *)(param_1 + 0xc);
  }
  if ((float)_DAT_004c7560 <= *(float *)(param_1 + 0xc)) {
    *(undefined1 *)(param_1 + 0x60) = 1;
    *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x84);
    *(undefined4 *)(param_1 + 0x228) = 0;
    *(undefined4 *)(param_1 + 0x34) = 0;
    *(undefined4 *)(param_1 + 0x24c) = 0;
    if ((DAT_004d2d48 != 1) && (DAT_004d2d48 != 2)) {
      if (DAT_004d2d48 != 4) {
        *(undefined4 *)(param_1 + 0x118) = 100;
        return;
      }
      *(undefined4 *)(param_1 + 0x118) = 0x19;
      return;
    }
    *(undefined4 *)(param_1 + 0x118) = 0x14;
  }
  return;
}


