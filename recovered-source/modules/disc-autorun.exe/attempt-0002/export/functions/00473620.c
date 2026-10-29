/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00473620 FUN_00473620
 * Signature and identifiers may be inferred. Body: 00473620-004736af
 * Decompiler message: 
 */

void FUN_00473620(void)

{
  char cVar1;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int local_c;
  int *local_8;
  
  puStack_1c = &stack0xfffffffc;
  local_8 = (int *)0x0;
  local_c = 0;
  puStack_20 = &LAB_0047379b;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_28 = (undefined1 *)0x473645;
  FUN_00403b80(&local_c,0x4737b0);
  puStack_28 = (undefined1 *)0x473651;
  local_8 = FUN_0044f594((int *)&DAT_0044f510,'\x01',extraout_ECX);
  puStack_2c = &LAB_004736b0;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = &stack0xfffffffc;
  FUN_0044f634((int)local_8,(HKEY)0x80000002);
  cVar1 = FUN_0044f698((int)local_8,0x4737bc,'\0');
  if (cVar1 != '\0') {
    FUN_0044f834((int)local_8,"UninstallString",&local_c);
  }
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_004736b7;
  puStack_2c = (undefined1 *)0x4736a7;
  FUN_0044f604((int)local_8);
  puStack_2c = (undefined1 *)0x4736af;
  FUN_00402e44(local_8);
  return;
}

