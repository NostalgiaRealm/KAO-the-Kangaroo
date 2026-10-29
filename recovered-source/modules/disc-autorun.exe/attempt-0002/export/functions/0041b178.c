/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041b178 FUN_0041b178
 * Signature and identifiers may be inferred. Body: 0041b178-0041b1ed;0041b1f5-0041b215
 * Decompiler message: 
 */

void FUN_0041b178(void)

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
  
  puStack_14 = (undefined1 *)0x41b188;
  local_c = (undefined4 *)FUN_0040fc20(DAT_0047b5c4);
  puStack_18 = &LAB_0041b216;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_14 = &stack0xfffffffc;
  iVar1 = local_c[2] + -1;
  if (-1 < local_c[2] + -1) {
    do {
      local_8 = iVar1;
      puStack_20 = (undefined1 *)0x41b1b3;
      local_10 = (int *)FUN_0040f860(local_c,local_8);
      puStack_20 = (undefined1 *)0x41b1be;
      cVar2 = FUN_00417dc0((int)local_10);
      if (cVar2 != '\0') {
        puStack_24 = &LAB_0041b1ee;
        uStack_28 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_28;
        puStack_20 = &stack0xfffffffc;
        FUN_0041b308(local_10);
        *in_FS_OFFSET = uStack_28;
        puStack_20 = (undefined1 *)0x41b1f5;
        puStack_24 = (undefined1 *)0x41b1ed;
        FUN_00417e1c((int)local_10);
        return;
      }
      local_8 = local_8 + -1;
      iVar1 = local_8;
    } while (local_8 != -1);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0041b21d;
  puStack_18 = (undefined1 *)0x41b215;
  FUN_0040fc84(DAT_0047b5c4);
  return;
}

