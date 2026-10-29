/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040b730 FUN_0040b730
 * Signature and identifiers may be inferred. Body: 0040b730-0040b7f0
 * Decompiler message: 
 */

void FUN_0040b730(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 *local_c;
  undefined4 *local_8;
  
  puStack_10 = &stack0xfffffffc;
  local_8 = (undefined4 *)0x0;
  local_c = (undefined4 *)0x0;
  puStack_14 = &LAB_0040b7f1;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  FUN_0040545c((undefined4 *)PTR_PTR_0047cab8,(int *)&local_8);
  DAT_0047d5fc = FUN_0040b074((int *)&DAT_00407408,'\x01',local_8);
  FUN_0040545c((undefined4 *)PTR_PTR_0047cc5c,(int *)&local_c);
  DAT_0047d600 = FUN_0040b074((int *)&DAT_00407890,'\x01',local_c);
  *(undefined1 **)PTR_DAT_0047ca18 = &LAB_0040b2ac;
  *(undefined1 **)PTR_DAT_0047cb44 = &LAB_0040b720;
  *(undefined **)PTR_DAT_0047caa0 = &DAT_004072f0;
  *(undefined1 **)PTR_DAT_0047cb20 = &LAB_0040b474;
  *(undefined1 **)PTR_DAT_0047cb4c = &LAB_0040b654;
  *(undefined1 **)PTR_DAT_0047cc84 = &LAB_0040b3ac;
  *(undefined1 **)PTR_DAT_0047c9fc = &LAB_0040b3c8;
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0040b7f8;
  puStack_14 = (undefined1 *)0x40b7f0;
  FUN_00403b0c((int *)&local_c,2);
  return;
}

