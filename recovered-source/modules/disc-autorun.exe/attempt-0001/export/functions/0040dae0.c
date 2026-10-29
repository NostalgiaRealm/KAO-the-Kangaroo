/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040dae0 FUN_0040dae0
 * Signature and identifiers may be inferred. Body: 0040dae0-0040db25
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0040dae0(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined1 *puStack_8;
  
  puStack_8 = &stack0xfffffffc;
  puStack_c = &LAB_0040db26;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  _DAT_0047d610 = _DAT_0047d610 + 1;
  if (_DAT_0047d610 == 0) {
    FUN_00403ae8((int *)&PTR_DAT_0047b2f8);
    FUN_00404424((VARIANTARG *)&PTR_s_False_0047b2f0,"\n\x06String\x04\x11@",2);
  }
  *in_FS_OFFSET = uStack_10;
  return;
}

