/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004482b0 FUN_004482b0
 * Signature and identifiers may be inferred. Body: 004482b0-004482f7
 * Decompiler message: 
 */

void FUN_004482b0(int param_1,int param_2)

{
  FUN_0040f9f8(*(int **)(param_1 + 0x44),param_2);
  FUN_0040f9f8(*(int **)(param_1 + 0x40),param_2);
  FUN_0044ac48(DAT_0047d7d0);
  if ((*(int *)(*(int *)(param_1 + 0x44) + 8) == 0) && (*(int *)(DAT_0047d7d0 + 0x74) != 0)) {
    FUN_004337a4(*(int **)(DAT_0047d7d0 + 0x74));
  }
  return;
}

