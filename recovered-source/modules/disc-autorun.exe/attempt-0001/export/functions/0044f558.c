/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044f558 FUN_0044f558
 * Signature and identifiers may be inferred. Body: 0044f558-0044f56b
 * Decompiler message: 
 */

undefined4 FUN_0044f558(char *param_1)

{
  if ((param_1 != (char *)0x0) && (*param_1 == '\\')) {
    return 0;
  }
  return CONCAT31((int3)((uint)param_1 >> 8),1);
}

