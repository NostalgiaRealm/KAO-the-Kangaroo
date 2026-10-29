/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00407dc0 FUN_00407dc0
 * Signature and identifiers may be inferred. Body: 00407dc0-00407e11
 * Decompiler message: 
 */

void FUN_00407dc0(undefined4 *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  byte *local_8;
  
  puStack_18 = &stack0xfffffffc;
  local_8 = (byte *)0x0;
  puStack_1c = &LAB_00407e12;
  puStack_20 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_20;
  FUN_0040545c(param_1,(int *)&local_8);
  uVar1 = FUN_0040b0b0((int)&DAT_00407948,'\x01',local_8,param_3,param_2);
  FUN_0040359c(uVar1);
  *in_FS_OFFSET = param_3;
  puStack_20 = &LAB_00407e19;
  FUN_00403ae8((int *)&local_8);
  return;
}

