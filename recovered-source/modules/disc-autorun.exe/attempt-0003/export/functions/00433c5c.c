/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00433c5c FUN_00433c5c
 * Signature and identifiers may be inferred. Body: 00433c5c-00433c7f
 * Decompiler message: 
 */

void FUN_00433c5c(int param_1)

{
  bool bVar1;
  
  bVar1 = FUN_00437d5c(param_1);
  if ((bVar1) && (*(int *)(param_1 + 100) != 0)) {
    ImageList_DragLeave(*(HWND *)(param_1 + 100));
    *(undefined4 *)(param_1 + 100) = 0;
  }
  return;
}

