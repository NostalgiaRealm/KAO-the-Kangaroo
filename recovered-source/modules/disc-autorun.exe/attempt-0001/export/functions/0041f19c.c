/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041f19c FUN_0041f19c
 * Signature and identifiers may be inferred. Body: 0041f19c-0041f20e
 * Decompiler message: 
 */

void FUN_0041f19c(int param_1,undefined4 param_2,char *param_3,char *param_4)

{
  undefined4 *in_FS_OFFSET;
  undefined1 uVar1;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  uint *local_c;
  uint *local_8;
  
  puStack_18 = &stack0xfffffffc;
  local_8 = (uint *)0x0;
  local_c = (uint *)0x0;
  uVar1 = 1;
  puStack_1c = &LAB_0041f20f;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_00403ca0((int *)&local_8,param_3);
  FUN_00403e78(*(uint **)(param_1 + 8),local_8);
  if (((bool)uVar1) && (*(int *)(param_1 + 0xc) != 0)) {
    FUN_00403ca0((int *)&local_c,param_4);
    FUN_00403e78(*(uint **)(param_1 + 0xc),local_c);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0041f216;
  puStack_1c = (undefined1 *)0x41f20e;
  FUN_00403b0c((int *)&local_c,2);
  return;
}

