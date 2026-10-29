/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00424e50 FUN_00424e50
 * Signature and identifiers may be inferred. Body: 00424e50-00424e74
 * Decompiler message: 
 */

void FUN_00424e50(int *param_1)

{
  FUN_00431994(param_1);
  if (((*(byte *)((int)param_1 + 0x41) & 2) != 0) &&
     (((*(byte *)(param_1 + 8) & 0x10) == 0 || ((*(byte *)(param_1 + 8) & 1) == 0)))) {
    FUN_00424cd8(param_1);
  }
  return;
}

