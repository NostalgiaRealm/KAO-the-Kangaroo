/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00459930 FUN_00459930
 * Signature and identifiers may be inferred. Body: 00459930-004599ae;004599b6-004599ba
 * Decompiler message: 
 */

void FUN_00459930(int param_1)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_280;
  undefined1 *puStack_27c;
  undefined1 *puStack_278;
  undefined4 local_270 [42];
  int local_1c8 [2];
  undefined4 local_1c0;
  undefined4 local_15c;
  undefined4 local_158;
  
  if (*(char *)(param_1 + 0x3c) != '\0') {
    puStack_278 = (undefined1 *)0x45994f;
    FUN_00459728(param_1,local_270);
    puStack_27c = &LAB_004599af;
    uStack_280 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_280;
    local_1c0 = 0;
    puStack_278 = &stack0xfffffffc;
    FUN_0045c3fc(local_1c8);
    *(undefined4 *)(param_1 + 0x28) = local_15c;
    *(undefined4 *)(param_1 + 0x2c) = local_158;
    iVar1 = FUN_0045ac00(local_1c8);
    *(bool *)(param_1 + 0x39) = iVar1 != 0;
    *in_FS_OFFSET = uStack_280;
    puStack_278 = (undefined1 *)0x4599b6;
    puStack_27c = (undefined1 *)0x4599ae;
    FUN_00459704((int)local_270);
    return;
  }
  return;
}

