// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004431f0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004431f0(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 local_c;
  float local_8;
  undefined4 local_4;
  
  local_8 = DAT_00578d28 + (float)_DAT_004c72a0;
  uVar3 = 0;
  local_c = DAT_00578d24;
  local_4 = DAT_00578d2c;
  if (DAT_00635758 != 0) {
    iVar2 = DAT_0063575c + 0x2c;
    do {
      if ((*(char *)(iVar2 + 0x1c) != '\0') &&
         (iVar1 = thunk_FUN_004a61d0(&local_c,iVar2 + -0xc,iVar2), iVar1 != 0)) {
        *(undefined1 *)(iVar2 + 0x1d) = 1;
      }
      iVar2 = iVar2 + 0x4c;
      uVar3 = uVar3 + 1;
    } while (uVar3 < DAT_00635758);
  }
  return;
}


