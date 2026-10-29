/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043ae5c FUN_0043ae5c
 * Signature and identifiers may be inferred. Body: 0043ae5c-0043aea5
 * Decompiler message: 
 */

void FUN_0043ae5c(int *param_1,int param_2,uint param_3)

{
  short sVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined *local_8;
  
  puStack_14 = &stack0xfffffffc;
  local_8 = (undefined *)0x0;
  puStack_18 = &LAB_0043aea6;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_00413b84(param_2,(int *)&local_8,param_3);
  sVar1 = FUN_0043a49c(local_8);
  FUN_0043c97c(param_1,sVar1);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0043aead;
  puStack_18 = (undefined1 *)0x43aea5;
  FUN_00403ae8((int *)&local_8);
  return;
}

