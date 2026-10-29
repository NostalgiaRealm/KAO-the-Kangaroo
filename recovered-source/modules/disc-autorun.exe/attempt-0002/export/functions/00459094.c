/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00459094 FUN_00459094
 * Signature and identifiers may be inferred. Body: 00459094-004590e1
 * Decompiler message: 
 */

void FUN_00459094(int param_1,undefined4 param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  int local_8;
  
  puStack_10 = (undefined1 *)0x4590a6;
  local_8 = param_1;
  FUN_00403f1c(param_1);
  puStack_14 = &LAB_004590e2;
  puStack_18 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_18;
  puStack_10 = &stack0xfffffffc;
  (**(code **)*DAT_0047d8a0)(DAT_0047d8a0,DAT_0047d89c,local_8,param_2,"ERROR");
  *in_FS_OFFSET = param_2;
  puStack_18 = &LAB_004590e9;
  FUN_00403ae8(&local_8);
  return;
}

