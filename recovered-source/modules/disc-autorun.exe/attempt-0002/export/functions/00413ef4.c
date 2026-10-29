/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00413ef4 FUN_00413ef4
 * Signature and identifiers may be inferred. Body: 00413ef4-00413f30
 * Decompiler message: 
 */

void FUN_00413ef4(int param_1,undefined4 param_2,uint param_3)

{
  uint extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  int local_8;
  
  puStack_10 = &stack0xfffffffc;
  local_8 = 0;
  puStack_14 = &LAB_00413f31;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  FUN_00413b48(param_1,&local_8,param_3);
  FUN_00413d8c(param_1,extraout_EDX,extraout_ECX);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00413f38;
  puStack_14 = (undefined1 *)0x413f30;
  FUN_00403ae8(&local_8);
  return;
}

