/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00406314 FUN_00406314
 * Signature and identifiers may be inferred. Body: 00406314-0040635e
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00406314(void)

{
  CHAR local_10c [264];
  
  GetModuleFileNameA(DAT_0047d4d8,local_10c,0x105);
  _DAT_0047b0b8 = FUN_004050f4(local_10c);
  if (_DAT_0047b0b8 == (HMODULE)0x0) {
    _DAT_0047b0b8 = DAT_0047b0ac;
  }
  FUN_004053dc((undefined4 *)&DAT_0047b0a8);
  return;
}

