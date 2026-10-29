/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00479c4c FUN_00479c4c
 * Signature and identifiers may be inferred. Body: 00479c4c-00479cd0
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00479c4c(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined1 *puStack_8;
  
  puStack_8 = &stack0xfffffffc;
  puStack_c = &LAB_00479cd1;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  _DAT_0048e630 = _DAT_0048e630 + 1;
  if (_DAT_0048e630 == 0) {
    FUN_00403ae8(&DAT_0048e62c);
    FUN_00404424((VARIANTARG *)&DAT_0048e558,"\x0e\x02.6\f",0x11);
    FUN_00404424((VARIANTARG *)&DAT_0047d930,&DAT_00475b60,0x11);
    FUN_00404424((VARIANTARG *)&PTR_s_undef_0047c574,"\n\x06String\x04\x11@",0x114);
    FUN_00404424((VARIANTARG *)&DAT_0047d8f4,"\n\x06String\x04\x11@",0xe);
  }
  *in_FS_OFFSET = uStack_10;
  return;
}

