/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00401cd8 FUN_00401cd8
 * Signature and identifiers may be inferred. Body: 00401cd8-00401cf9
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00401cd8(int param_1)

{
  _DAT_0047d420 = _DAT_0047d420 + 1;
  _DAT_0047d424 = _DAT_0047d424 + ((*(uint *)(param_1 + -4) & 0x7ffffffc) - 4);
  FUN_004022cc(param_1);
  return;
}

