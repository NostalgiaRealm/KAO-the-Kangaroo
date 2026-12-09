/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00478918 FUN_00478918
 * Signature and identifiers may be inferred. Body: 00478918-00478985
 * Decompiler message: 
 */

void FUN_00478918(int param_1)

{
  char cVar1;
  
  FUN_004783a0(param_1);
  cVar1 = (**(code **)(**(int **)(param_1 + 0x2fc) + 0xb4))();
  if (cVar1 == '\0') {
    (**(code **)(**(int **)(param_1 + 0x2f4) + 0x5c))(*(int **)(param_1 + 0x2f4),1);
  }
  else {
    (**(code **)(**(int **)(param_1 + 0x2f4) + 0xb8))(*(int **)(param_1 + 0x2f4),0);
    (**(code **)(**(int **)(param_1 + 0x2f4) + 0x5c))(*(int **)(param_1 + 0x2f4),0);
  }
  cVar1 = (**(code **)(**(int **)(param_1 + 0x2fc) + 0xb4))();
  if (cVar1 != '\0') {
    (**(code **)(**(int **)(param_1 + 0x3b4) + 0xb8))(*(int **)(param_1 + 0x3b4),0);
  }
  return;
}

