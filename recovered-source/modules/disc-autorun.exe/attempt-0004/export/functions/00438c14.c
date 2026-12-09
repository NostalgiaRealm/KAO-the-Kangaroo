/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00438c14 FUN_00438c14
 * Signature and identifiers may be inferred. Body: 00438c14-00438c25
 * Decompiler message: 
 */

void FUN_00438c14(int param_1,int param_2)

{
  *(int *)(param_2 + 4) = param_1;
  if (*(int **)(param_1 + 0x40) != (int *)0x0) {
    FUN_0040f704(*(int **)(param_1 + 0x40),param_2);
  }
  return;
}

