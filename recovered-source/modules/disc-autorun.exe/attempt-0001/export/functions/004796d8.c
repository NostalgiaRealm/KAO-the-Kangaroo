/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004796d8 FUN_004796d8
 * Signature and identifiers may be inferred. Body: 004796d8-0047973f
 * Decompiler message: 
 */

void FUN_004796d8(int param_1)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  uint *local_8;
  
  puStack_10 = &stack0xfffffffc;
  local_8 = (uint *)0x0;
  puStack_14 = &LAB_00479740;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  FUN_00408f4c(2,2,1,(int *)&local_8);
  FUN_0042c2ec(*(int *)(param_1 + 0x3a4),local_8);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00479747;
  puStack_14 = (undefined1 *)0x47973f;
  FUN_00403ae8((int *)&local_8);
  return;
}

