/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00478ba8 reviewed_launcher_00478ba8
 * Signature and identifiers may be inferred. Body: 00478ba8-00478c97
 * Decompiler message: 
 */

void reviewed_launcher_00478ba8(int param_1)

{
  int iVar1;
  
  iVar1 = FUN_00425ad8(*(int **)(param_1 + 0x300));
  if (iVar1 == 0) {
    (**(code **)(**(int **)(param_1 + 0x304) + 0x5c))(*(int **)(param_1 + 0x304),0);
    (**(code **)(**(int **)(param_1 + 800) + 0x5c))(*(int **)(param_1 + 800),0);
    (**(code **)(**(int **)(param_1 + 0x31c) + 0x5c))(*(int **)(param_1 + 0x31c),0);
  }
  else {
    (**(code **)(**(int **)(param_1 + 0x304) + 0x5c))(*(int **)(param_1 + 0x304),1);
    (**(code **)(**(int **)(param_1 + 800) + 0x5c))(*(int **)(param_1 + 800),1);
    (**(code **)(**(int **)(param_1 + 0x31c) + 0x5c))(*(int **)(param_1 + 0x31c),1);
  }
  (**(code **)(**(int **)(*(int *)(param_1 + 0x304) + 0x1f0) + 0x40))();
  iVar1 = FUN_00425ad8(*(int **)(param_1 + 0x300));
  if ((*(uint *)(iVar1 * 0xc + 0x48e55c) & 2) == 2) {
    func_0x0044da60(*(undefined4 *)(param_1 + 0x31c),1);
  }
  else {
    func_0x0044da60(*(undefined4 *)(param_1 + 0x31c),0);
  }
  iVar1 = FUN_00425ad8(*(int **)(param_1 + 0x300));
  if ((*(uint *)(iVar1 * 0xc + 0x48e55c) & 8) == 8) {
    func_0x0044da60(*(undefined4 *)(param_1 + 800),1);
    return;
  }
  func_0x0044da60(*(undefined4 *)(param_1 + 800),0);
  return;
}

