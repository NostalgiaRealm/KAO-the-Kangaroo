/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00437b78 FUN_00437b78
 * Signature and identifiers may be inferred. Body: 00437b78-00437b95
 * Decompiler message: 
 */

int FUN_00437b78(int param_1)

{
  if (param_1 == -0x1000000) {
    param_1 = 0x20000000;
  }
  else if (param_1 == -1) {
    return 0x1fffffff;
  }
  return param_1;
}

