/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042ae9c FUN_0042ae9c
 * Signature and identifiers may be inferred. Body: 0042ae9c-0042af11;0042af19-0042af39
 * Decompiler message: 
 */

void FUN_0042ae9c(void)

{
  int iVar1;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  int *local_10;
  undefined4 *local_c;
  int local_8;
  
  puStack_14 = (undefined1 *)0x42aeac;
  local_c = (undefined4 *)FUN_0040fc20(DAT_0047d788);
  puStack_18 = &LAB_0042af3a;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_14 = &stack0xfffffffc;
  iVar1 = local_c[2] + -1;
  if (-1 < local_c[2] + -1) {
    do {
      local_8 = iVar1;
      puStack_20 = (undefined1 *)0x42aed7;
      local_10 = (int *)FUN_0040f860(local_c,local_8);
      puStack_20 = (undefined1 *)0x42aee2;
      cVar2 = FUN_00417dc0((int)local_10);
      if (cVar2 != '\0') {
        puStack_24 = &LAB_0042af12;
        uStack_28 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_28;
        puStack_20 = &stack0xfffffffc;
        FUN_0042b01c(local_10);
        *in_FS_OFFSET = uStack_28;
        puStack_20 = (undefined1 *)0x42af19;
        puStack_24 = (undefined1 *)0x42af11;
        FUN_00417e1c((int)local_10);
        return;
      }
      local_8 = local_8 + -1;
      iVar1 = local_8;
    } while (local_8 != -1);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0042af41;
  puStack_18 = (undefined1 *)0x42af39;
  FUN_0040fc84(DAT_0047d788);
  return;
}

