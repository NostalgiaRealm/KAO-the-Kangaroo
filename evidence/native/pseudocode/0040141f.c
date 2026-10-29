// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040141f

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004431f0(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 uStack_c;
  float fStack_8;
  undefined4 uStack_4;
  
  fStack_8 = DAT_00578d28 + (float)_DAT_004c72a0;
  uVar3 = 0;
  uStack_c = DAT_00578d24;
  uStack_4 = DAT_00578d2c;
  if (DAT_00635758 != 0) {
    iVar2 = DAT_0063575c + 0x2c;
    do {
      if ((*(char *)(iVar2 + 0x1c) != '\0') &&
         (iVar1 = thunk_FUN_004a61d0(&uStack_c,iVar2 + -0xc,iVar2), iVar1 != 0)) {
        *(undefined1 *)(iVar2 + 0x1d) = 1;
      }
      iVar2 = iVar2 + 0x4c;
      uVar3 = uVar3 + 1;
    } while (uVar3 < DAT_00635758);
  }
  return;
}


