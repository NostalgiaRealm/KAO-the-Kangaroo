/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045a638 reviewed_launcher_0045a638
 * Signature and identifiers may be inferred. Body: 0045a638-0045a675
 * Decompiler message: 
 */

void reviewed_launcher_0045a638(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined *puStack_10;
  undefined1 *puStack_c;
  int iStack_8;
  
  puStack_c = &stack0xfffffffc;
  iStack_8 = 0;
  puStack_10 = &UNK_0045a676;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  FUN_0040545c((undefined4 *)PTR_PTR_0047ca00,&iStack_8);
  func_0x004593c4(iStack_8);
  *in_FS_OFFSET = uStack_14;
  puStack_c = &UNK_0045a67d;
  puStack_10 = (undefined *)0x45a675;
  FUN_00403ae8(&iStack_8);
  return;
}

