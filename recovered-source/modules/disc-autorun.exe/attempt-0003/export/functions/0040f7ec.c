/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040f7ec FUN_0040f7ec
 * Signature and identifiers may be inferred. Body: 0040f7ec-0040f833
 * Decompiler message: 
 */

void FUN_0040f7ec(undefined4 param_1,undefined4 *param_2,undefined4 param_3)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  byte *local_8;
  
  puStack_14 = &stack0xfffffffc;
  local_8 = (byte *)0x0;
  puStack_18 = &LAB_0040f834;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_0040545c(param_2,(int *)&local_8);
  FUN_0040f7b4(&PTR_reviewed_launcher_0040f888_0040e1e8,local_8,param_3);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0040f83b;
  puStack_18 = (undefined1 *)0x40f833;
  FUN_00403ae8((int *)&local_8);
  return;
}

