/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00444204 reviewed_launcher_00444204
 * Signature and identifiers may be inferred. Body: 00444204-0044425c
 * Decompiler message: 
 */

void reviewed_launcher_00444204(int param_1)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined *puStack_10;
  undefined1 *puStack_c;
  undefined4 *puStack_8;
  
  puStack_c = &stack0xfffffffc;
  puStack_8 = (undefined4 *)0x0;
  puStack_10 = &UNK_0044425d;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  if ((*(char *)(param_1 + 0x217) == '\x01') && (*(char *)(param_1 + 0x47) != '\0')) {
    FUN_0040545c((undefined4 *)PTR_PTR_0047ca48,(int *)&puStack_8);
    piVar1 = FUN_0040b074((int *)&DAT_0040e188,'\x01',puStack_8);
    FUN_0040359c(piVar1);
  }
  *in_FS_OFFSET = uStack_14;
  puStack_c = &UNK_00444264;
  puStack_10 = (undefined *)0x44425c;
  FUN_00403ae8((int *)&puStack_8);
  return;
}

