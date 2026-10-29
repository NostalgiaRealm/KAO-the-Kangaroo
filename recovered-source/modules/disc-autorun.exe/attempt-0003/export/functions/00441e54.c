/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00441e54 FUN_00441e54
 * Signature and identifiers may be inferred. Body: 00441e54-00441eb1
 * Decompiler message: 
 */

void FUN_00441e54(undefined4 param_1,int param_2)

{
  char *pcVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  char *local_c;
  char *local_8;
  
  puStack_18 = &stack0xfffffffc;
  local_8 = (char *)0x0;
  local_c = (char *)0x0;
  puStack_1c = &LAB_00441eb2;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_0043f274(param_2,(int *)&local_8);
  pcVar1 = local_8;
  FUN_00403c90((int *)&local_c,param_1);
  FUN_00407f00(local_c,pcVar1);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00441eb9;
  puStack_1c = (undefined1 *)0x441eb1;
  FUN_00403b0c((int *)&local_c,2);
  return;
}

