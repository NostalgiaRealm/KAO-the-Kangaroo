/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00443784 FUN_00443784
 * Signature and identifiers may be inferred. Body: 00443784-0044384d
 * Decompiler message: 
 */

void FUN_00443784(int *param_1,char param_2)

{
  bool bVar1;
  byte extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  byte local_9;
  int *local_8;
  
  puStack_10 = (undefined1 *)0x44378f;
  local_8 = FUN_004031a4(param_1,param_2);
  local_9 = extraout_DL;
  if ((*(byte *)(local_8 + 8) & 8) == 0) {
    puStack_10 = (undefined1 *)0x4437aa;
    FUN_0040c344(*(int *)PTR_DAT_0047cdb8);
  }
  puStack_14 = &LAB_0044384e;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = &stack0xfffffffc;
  if ((char)local_8[0x87] != '\0') {
    puStack_10 = &stack0xfffffffc;
    (**(code **)(*local_8 + 0xc4))();
  }
  FUN_00445d78((int)local_8,'\0');
  bVar1 = FUN_00432690((int)local_8);
  if (bVar1) {
    (**(code **)(*local_8 + 0x9c))();
  }
  FUN_004482b0(DAT_0047d7d4,(int)local_8);
  FUN_00402e44((int *)local_8[0x88]);
  FUN_00402e44((int *)local_8[0x8a]);
  FUN_0040c3b4(local_8 + 0xb2);
  FUN_00442b58(local_8,local_9 & 0xfc);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00443855;
  puStack_14 = (undefined1 *)0x44384d;
  FUN_0040c390(*(int *)PTR_DAT_0047cdb8);
  return;
}

