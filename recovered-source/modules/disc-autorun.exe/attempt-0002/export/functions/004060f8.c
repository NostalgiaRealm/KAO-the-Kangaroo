/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004060f8 FUN_004060f8
 * Signature and identifiers may be inferred. Body: 004060f8-00406155
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004060f8(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined1 *puStack_8;
  
  puStack_8 = &stack0xfffffffc;
  puStack_c = &LAB_00406156;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  _DAT_0047d428 = _DAT_0047d428 + 1;
  if (_DAT_0047d428 == 0) {
    FUN_00405830(&DAT_0047d04c);
    FUN_00405830(&DAT_0047d218);
    FUN_00401b34();
    FUN_00404c8c((VARIANTARG *)&DAT_0047d410);
    FUN_00404c8c((VARIANTARG *)&DAT_0047d400);
    FUN_00404c8c((VARIANTARG *)&DAT_0047d3f0);
  }
  *in_FS_OFFSET = uStack_10;
  return;
}

