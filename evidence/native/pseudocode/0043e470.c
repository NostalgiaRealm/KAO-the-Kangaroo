// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0043e470

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0043e470(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uStack_c;
  float fStack_8;
  undefined4 uStack_4;
  
  iVar1 = DAT_0063575c + param_1 * 0x4c;
  if (*(char *)(DAT_0063575c + 0x48 + param_1 * 0x4c) == '\0') {
    return 0;
  }
  fStack_8 = DAT_00578d28 + (float)_DAT_004c72a0;
  uStack_c = DAT_00578d24;
  uStack_4 = DAT_00578d2c;
  uVar2 = thunk_FUN_004a61d0(&uStack_c,iVar1 + 0x20,iVar1 + 0x2c);
  return uVar2;
}


