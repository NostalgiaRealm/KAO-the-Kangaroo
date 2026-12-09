/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00478ad8 reviewed_launcher_00478ad8
 * Signature and identifiers may be inferred. Body: 00478ad8-00478b76
 * Decompiler message: 
 */

void reviewed_launcher_00478ad8(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_1 + 0x304);
  (**(code **)(**(int **)(iVar1 + 0x1f0) + 0x40))();
  iVar2 = FUN_00425ad8(*(int **)(param_1 + 0x300));
  if ((*(uint *)(iVar2 * 0xc + 0x48e55c) & 0x10) == 0x10) {
    (**(code **)(**(int **)(iVar1 + 0x1f0) + 0x34))(*(int **)(iVar1 + 0x1f0),&UNK_00478b80);
  }
  iVar2 = FUN_00425ad8(*(int **)(param_1 + 0x300));
  if ((*(uint *)(iVar2 * 0xc + 0x48e55c) & 0x20) == 0x20) {
    (**(code **)(**(int **)(iVar1 + 0x1f0) + 0x34))(*(int **)(iVar1 + 0x1f0),&UNK_00478b90);
  }
  iVar2 = FUN_00425ad8(*(int **)(param_1 + 0x300));
  if ((*(uint *)(iVar2 * 0xc + 0x48e55c) & 0x40) == 0x40) {
    (**(code **)(**(int **)(iVar1 + 0x1f0) + 0x34))(*(int **)(iVar1 + 0x1f0),&UNK_00478ba0);
  }
  return;
}

