/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00448cdc FUN_00448cdc
 * Signature and identifiers may be inferred. Body: 00448cdc-00448d0c;00448d27-00448d2d
 * Decompiler message: 
 */

void FUN_00448cdc(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = &stack0xfffffffc;
  if (DAT_0047d7d0 != 0) {
    puStack_18 = &LAB_00448d0d;
    uStack_1c = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_1c;
    FUN_0044ae34(DAT_0047d7d0);
    *in_FS_OFFSET = uStack_1c;
  }
  return;
}

