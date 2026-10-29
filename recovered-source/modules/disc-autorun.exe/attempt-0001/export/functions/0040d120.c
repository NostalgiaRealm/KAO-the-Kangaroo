/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040d120 FUN_0040d120
 * Signature and identifiers may be inferred. Body: 0040d120-0040d187
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0040d120(void)

{
  undefined4 *in_FS_OFFSET;
  bool bVar1;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined1 *puStack_8;
  
  puStack_8 = &stack0xfffffffc;
  puStack_c = &LAB_0040d188;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  bVar1 = _DAT_0047d5f8 == 0;
  _DAT_0047d5f8 = _DAT_0047d5f8 + -1;
  if (bVar1) {
    FUN_004038d4((int *)&LAB_0040c448);
    FUN_004038f0((int *)&LAB_0040c534);
    if (DAT_0047d4cd != '\0') {
      FUN_00403b3c((int *)&PTR_DAT_0047b12c,(undefined4 *)&LAB_0040d19c);
    }
    FUN_0040b730();
    FUN_0040bda8();
    FUN_0040b868();
    FUN_0040c204();
  }
  *in_FS_OFFSET = uStack_10;
  return;
}

