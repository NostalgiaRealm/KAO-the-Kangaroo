/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040ee2c FUN_0040ee2c
 * Signature and identifiers may be inferred. Body: 0040ee2c-0040ee8b
 * Decompiler message: 
 */

void FUN_0040ee2c(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  byte *local_10;
  undefined4 local_c;
  undefined1 local_8;
  
  puStack_18 = &stack0xfffffffc;
  local_10 = (byte *)0x0;
  puStack_1c = &LAB_0040ee8c;
  puStack_20 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_20;
  local_8 = 0xb;
  puVar3 = &local_c;
  uVar2 = 0;
  local_c = param_1;
  FUN_0040545c((undefined4 *)PTR_PTR_0047cd50,(int *)&local_10);
  uVar1 = FUN_0040b0b0((int)&DAT_0040df08,'\x01',local_10,uVar2,puVar3);
  FUN_0040359c(uVar1);
  *in_FS_OFFSET = uVar2;
  puStack_20 = &LAB_0040ee93;
  FUN_00403ae8((int *)&local_10);
  return;
}

