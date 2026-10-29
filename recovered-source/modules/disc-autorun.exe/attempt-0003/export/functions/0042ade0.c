/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042ade0 FUN_0042ade0
 * Signature and identifiers may be inferred. Body: 0042ade0-0042ae52;0042ae70-0042ae8f;0042ae97-0042ae9a
 * Decompiler message: 
 */

void FUN_0042ade0(void)

{
  char cVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  int *local_14;
  int local_10;
  undefined4 *local_c;
  int local_8;
  
  puStack_18 = (undefined1 *)0x42adf0;
  local_c = (undefined4 *)FUN_0040fc20(DAT_0047d788);
  puStack_1c = &LAB_0042ae90;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (-1 < local_c[2] + -1) {
    local_8 = 0;
    puStack_18 = &stack0xfffffffc;
    local_10 = local_c[2];
    do {
      puStack_24 = (undefined1 *)0x42ae22;
      local_14 = (int *)FUN_0040f860(local_c,local_8);
      puStack_24 = (undefined1 *)0x42ae2d;
      cVar1 = FUN_00417dc0((int)local_14);
      if (cVar1 != '\0') {
        puStack_28 = &LAB_0042ae69;
        uStack_2c = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_2c;
        puStack_24 = &stack0xfffffffc;
        FUN_0042b01c(local_14);
        FUN_0040363c();
        puStack_24 = (undefined1 *)0x42ae51;
        FUN_0040363c();
        return;
      }
      local_8 = local_8 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = (undefined1 *)0x42ae97;
  puStack_1c = (undefined1 *)0x42ae8f;
  FUN_0040fc84(DAT_0047d788);
  return;
}

