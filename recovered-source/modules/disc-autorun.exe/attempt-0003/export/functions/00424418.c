/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00424418 FUN_00424418
 * Signature and identifiers may be inferred. Body: 00424418-00424421
 * Decompiler message: 
 */

uint FUN_00424418(int param_1)

{
  return CONCAT31((int3)((uint)param_1 >> 8),(*(byte *)(param_1 + 0x40) & 0x40) != 0) ^ 1;
}

