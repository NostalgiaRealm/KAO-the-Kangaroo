/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00414a50 reviewed_launcher_00414a50
 * Signature and identifiers may be inferred. Body: 00414a50-00414a67
 * Decompiler message: 
 */

void reviewed_launcher_00414a50(int param_1)

{
  if (*(int *)(param_1 + 0x1c) != 0) {
    (**(code **)(**(int **)(param_1 + 0x1c) + 0x1c))();
    return;
  }
  FUN_00403068();
  return;
}

