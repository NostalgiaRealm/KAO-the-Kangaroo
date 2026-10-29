/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00410528 FUN_00410528
 * Signature and identifiers may be inferred. Body: 00410528-0041056c
 * Decompiler message: 
 */

void FUN_00410528(int *param_1)

{
  char *pcVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined *local_8;
  
  puStack_10 = &stack0xfffffffc;
  local_8 = (undefined *)0x0;
  puStack_14 = &LAB_0041056d;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  (**(code **)(*param_1 + 0x1c))(param_1,&local_8);
  pcVar1 = FUN_00403f2c(local_8);
  FUN_0040892c(pcVar1);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00410574;
  puStack_14 = (undefined1 *)0x41056c;
  FUN_00403ae8((int *)&local_8);
  return;
}

