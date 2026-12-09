/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00416d50 reviewed_launcher_00416d50
 * Signature and identifiers may be inferred. Body: 00416d50-00416d69
 * Decompiler message: 
 */

void reviewed_launcher_00416d50(int param_1)

{
  reviewed_launcher_00416a18(param_1);
  if (*(int *)(param_1 + 0x20) != 0) {
    (**(code **)(**(int **)(param_1 + 0x20) + 0xc))();
  }
  return;
}

