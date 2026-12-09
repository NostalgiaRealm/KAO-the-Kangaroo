/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00416e58 FUN_00416e58
 * Signature and identifiers may be inferred. Body: 00416e58-00416e9c
 * Decompiler message: 
 */

void FUN_00416e58(int *param_1,byte *param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x416e6a;
  FUN_00416a2c((int)param_1);
  puStack_14 = &LAB_00416e9d;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = &stack0xfffffffc;
  FUN_00416494(DAT_0047d698,param_1,param_2);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00416ea4;
  puStack_14 = (undefined1 *)0x416e9c;
  FUN_00416a3c((int)param_1);
  return;
}

