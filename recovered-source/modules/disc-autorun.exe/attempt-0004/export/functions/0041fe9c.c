/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041fe9c FUN_0041fe9c
 * Signature and identifiers may be inferred. Body: 0041fe9c-0041fecc
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0041fe9c(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined1 *puStack_8;
  
  puStack_8 = &stack0xfffffffc;
  puStack_c = &LAB_0041fecd;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  _DAT_0047d6fc = _DAT_0047d6fc + 1;
  if (_DAT_0047d6fc == 0) {
    FUN_00402e44(DAT_0047b618);
  }
  *in_FS_OFFSET = uStack_10;
  return;
}

