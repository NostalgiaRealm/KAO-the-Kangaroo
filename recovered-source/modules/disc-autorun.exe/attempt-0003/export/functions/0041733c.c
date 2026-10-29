/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041733c FUN_0041733c
 * Signature and identifiers may be inferred. Body: 0041733c-00417380
 * Decompiler message: 
 */

void FUN_0041733c(int *param_1,byte *param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x41734e;
  FUN_00416a2c((int)param_1);
  puStack_14 = &LAB_00417381;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = &stack0xfffffffc;
  FUN_00416494(DAT_0047d69c,param_1,param_2);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00417388;
  puStack_14 = (undefined1 *)0x417380;
  FUN_00416a3c((int)param_1);
  return;
}

