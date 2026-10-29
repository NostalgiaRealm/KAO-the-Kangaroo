// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401edd

uint thunk_FUN_004ac660(int param_1)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = thunk_FUN_00413dd0(*(undefined4 *)(param_1 + 0x18c),*(undefined4 *)(param_1 + 0x104));
  uVar1 = *(uint *)(param_1 + 0x100);
  if (*(int *)(param_1 + 0x8c) == 0) {
    if (uVar1 == iVar2 - 1U) {
      return ~-(uint)((*(uint *)(param_1 + 0x34) & 0x200000) != 0) & uVar1;
    }
    return uVar1 + 1;
  }
  if (uVar1 == 0) {
    if ((*(uint *)(param_1 + 0x34) & 0x200000) != 0) {
      return iVar2 - 1;
    }
    return 0;
  }
  return uVar1 - 1;
}


