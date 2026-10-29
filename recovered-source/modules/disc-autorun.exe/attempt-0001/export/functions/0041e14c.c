/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041e14c FUN_0041e14c
 * Signature and identifiers may be inferred. Body: 0041e14c-0041e196;0041e1b5-0041e1c2
 * Decompiler message: 
 */

void FUN_0041e14c(int param_1)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined *puStack_14;
  undefined4 *local_10;
  undefined4 *local_c;
  int local_8;
  
  local_10 = *(undefined4 **)(param_1 + 4);
  if (local_10 == (undefined4 *)0x0) {
    return;
  }
  puStack_14 = (undefined *)0x41e168;
  local_c = local_10;
  local_8 = param_1;
  FUN_0041df80(param_1);
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  *(undefined4 *)(local_8 + 4) = *local_10;
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &DAT_0041e19e;
  uStack_18 = 0x41e196;
  FUN_0041df8c(local_8);
  return;
}

