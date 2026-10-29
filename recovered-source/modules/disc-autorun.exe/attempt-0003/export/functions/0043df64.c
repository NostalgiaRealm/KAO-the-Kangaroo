/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043df64 reviewed_launcher_0043df64
 * Signature and identifiers may be inferred. Body: 0043df64-0043e005;0043e00d-0043e01e
 * Decompiler message: 
 */

undefined4 reviewed_launcher_0043df64(int param_1)

{
  undefined4 uVar1;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined *puStack_20;
  undefined1 *puVar2;
  int iStack_8;
  
  puVar2 = &stack0xfffffffc;
  puStack_20 = (undefined *)0x43df80;
  GetKeyState(0x10);
  puStack_20 = (undefined *)0x43df92;
  GetKeyState(0x11);
  iStack_8 = FUN_0043dcbc(param_1);
  if (iStack_8 == 0) {
    return 0;
  }
  func_0x0041e49c(DAT_0047d7c4,&iStack_8);
  puStack_20 = &UNK_0043e006;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  FUN_0043de10(&iStack_8,0,extraout_ECX,(int)&stack0xfffffffc);
  *in_FS_OFFSET = uStack_24;
  puStack_20 = (undefined *)0x43e005;
  uVar1 = func_0x0041e494(DAT_0047d7c4,uStack_24,puVar2);
  return uVar1;
}

