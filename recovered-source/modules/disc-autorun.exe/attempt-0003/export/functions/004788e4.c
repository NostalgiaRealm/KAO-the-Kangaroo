/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004788e4 reviewed_launcher_004788e4
 * Signature and identifiers may be inferred. Body: 004788e4-00478916
 * Decompiler message: 
 */

void reviewed_launcher_004788e4(int param_1)

{
  char cVar1;
  
  cVar1 = (**(code **)(**(int **)(param_1 + 0x2f4) + 0xb4))();
  if (cVar1 != '\0') {
    (**(code **)(**(int **)(param_1 + 0x2f8) + 0x5c))(*(int **)(param_1 + 0x2f8),1);
    return;
  }
  (**(code **)(**(int **)(param_1 + 0x2f8) + 0x5c))(*(int **)(param_1 + 0x2f8),0);
  return;
}

