/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004103dc FUN_004103dc
 * Signature and identifiers may be inferred. Body: 004103dc-00410423
 * Decompiler message: 
 */

void FUN_004103dc(undefined4 param_1,undefined4 *param_2,undefined4 param_3)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  byte *local_8;
  
  puStack_18 = &stack0xfffffffc;
  local_8 = (byte *)0x0;
  puStack_1c = &LAB_00410424;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_0040545c(param_2,(int *)&local_8);
  FUN_004103a4(param_1,local_8,param_3);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0041042b;
  puStack_1c = (undefined1 *)0x410423;
  FUN_00403ae8((int *)&local_8);
  return;
}

