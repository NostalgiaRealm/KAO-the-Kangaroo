/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043f2d8 FUN_0043f2d8
 * Signature and identifiers may be inferred. Body: 0043f2d8-0043f330
 * Decompiler message: 
 */

void FUN_0043f2d8(undefined4 *param_1,undefined4 *param_2)

{
  undefined *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined *local_c;
  undefined *local_8;
  
  puStack_18 = &stack0xfffffffc;
  local_8 = (undefined *)0x0;
  local_c = (undefined *)0x0;
  puStack_1c = &LAB_0043f331;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_0043f1dc(param_2,(int *)&local_8);
  puVar1 = local_8;
  FUN_0043f1dc(param_1,(int *)&local_c);
  FUN_0040801c(local_c,puVar1);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0043f338;
  puStack_1c = (undefined1 *)0x43f330;
  FUN_00403b0c((int *)&local_c,2);
  return;
}

