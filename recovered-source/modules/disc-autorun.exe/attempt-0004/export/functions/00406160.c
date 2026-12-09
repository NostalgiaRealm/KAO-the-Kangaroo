/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00406160 FUN_00406160
 * Signature and identifiers may be inferred. Body: 00406160-00406247
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00406160(void)

{
  WORD WVar1;
  undefined4 uVar2;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  bool bVar3;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined1 *puStack_8;
  
  puStack_8 = &stack0xfffffffc;
  puStack_c = &LAB_00406248;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  bVar3 = _DAT_0047d428 == 0;
  _DAT_0047d428 = _DAT_0047d428 + -1;
  if (bVar3) {
    DAT_0047d034 = 0;
    DAT_0047d03c = 0;
    _DAT_0047d040 = 0;
    DAT_0047d046 = 2;
    DAT_0047d047 = 2;
    DAT_0047d048 = 3;
    _DAT_0047d3f0 = 0;
    _DAT_0047d400 = 1;
    _DAT_0047d410 = 10;
    _DAT_0047d418 = 0x80020004;
    DAT_0047d3e4 = 0x404888;
    DAT_0047d3e8 = thunk_FUN_00402790;
    _DAT_0047d3ec = 0x404888;
    uVar2 = FUN_00402c7c();
    if ((char)uVar2 != '\0') {
      FUN_00402cac();
    }
    FUN_00402d70();
    FUN_0040578e((undefined4 *)&DAT_0047d04c,"");
    FUN_0040578e((undefined4 *)&DAT_0047d218,"");
    _DAT_0047d02c = GetCommandLineA();
    WVar1 = FUN_00401380();
    DAT_0047d028 = CONCAT22(extraout_var,WVar1);
    _DAT_0047d020 = GetCurrentThreadId();
  }
  *in_FS_OFFSET = uStack_10;
  return;
}

