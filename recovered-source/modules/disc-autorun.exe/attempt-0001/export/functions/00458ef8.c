/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458ef8 FUN_00458ef8
 * Signature and identifiers may be inferred. Body: 00458ef8-00458f66
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00458ef8(void)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined1 *puStack_8;
  
  puStack_8 = &stack0xfffffffc;
  puStack_c = &LAB_00458f67;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  _DAT_0047d890 = _DAT_0047d890 + 1;
  if (_DAT_0047d890 == 0) {
    puVar1 = &stack0xfffffffc;
    if (DAT_0047d894 != (HMODULE)0x0) {
      FreeLibrary(DAT_0047d894);
      puVar1 = puStack_8;
    }
    puStack_8 = puVar1;
    if (DAT_0047d898 != (HMODULE)0x0) {
      FreeLibrary(DAT_0047d898);
    }
    FUN_004043f8(0x47bbac,(int)&DAT_004536e4);
    FUN_004043f8(0x47bba0,(int)&DAT_004536e4);
  }
  *in_FS_OFFSET = uStack_10;
  return;
}

