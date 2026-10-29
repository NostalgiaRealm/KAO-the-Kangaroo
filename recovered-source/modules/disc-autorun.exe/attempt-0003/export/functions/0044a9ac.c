/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044a9ac FUN_0044a9ac
 * Signature and identifiers may be inferred. Body: 0044a9ac-0044aa5f;0044aa81-0044aaa6
 * Decompiler message: 
 */

void FUN_0044a9ac(int param_1)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 *local_14;
  uint *local_10;
  char local_9;
  int local_8;
  
  puStack_24 = &stack0xfffffffc;
  local_10 = (uint *)0x0;
  local_14 = (undefined4 *)0x0;
  puStack_28 = &LAB_0044aaa7;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_30 = (undefined1 *)0x44a9d6;
  local_8 = param_1;
  piVar1 = FUN_0044a928(param_1);
  if ((*(char *)(local_8 + 0x78) != '\0') && (*(int *)(local_8 + 0x3c) == 0)) {
    puStack_30 = (undefined1 *)0x44a9f2;
    FUN_0044aea4(local_8);
  }
  puStack_30 = (undefined1 *)0x44a9fc;
  FUN_00448c8c((int)piVar1,(int *)&local_14);
  puStack_30 = (undefined1 *)0x44aa07;
  FUN_00429718(local_14,(int *)&local_10);
  puStack_30 = (undefined1 *)0x44aa14;
  FUN_0044ab58(DAT_0047d7d0,local_10);
  local_9 = '\x01';
  puStack_34 = &LAB_0044aa60;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puStack_30 = &stack0xfffffffc;
  if (*(short *)(local_8 + 0xda) != 0) {
    puStack_30 = &stack0xfffffffc;
    (**(code **)(local_8 + 0xd8))(*(undefined4 *)(local_8 + 0xdc),local_8,&local_9);
  }
  if (local_9 != '\0') {
    FUN_0044a8c4();
  }
  *in_FS_OFFSET = uStack_38;
  if (local_9 != '\0') {
    puStack_30 = (undefined1 *)0x44aa8c;
    WaitMessage();
  }
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0044aaae;
  puStack_28 = (undefined1 *)0x44aaa6;
  FUN_00403b0c((int *)&local_14,2);
  return;
}

