/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041191c FUN_0041191c
 * Signature and identifiers may be inferred. Body: 0041191c-0041197e
 * Decompiler message: 
 */

void FUN_0041191c(void)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  byte *local_10;
  undefined4 local_c;
  undefined1 local_8;
  
  puStack_14 = &stack0xfffffffc;
  local_10 = (byte *)0x0;
  puStack_18 = &LAB_0041197f;
  puStack_1c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_1c;
  local_c = *(undefined4 *)(in_stack_00000004 + -4);
  local_8 = 6;
  puVar3 = &local_c;
  uVar2 = 0;
  FUN_0040545c((undefined4 *)PTR_PTR_0047cbd8,(int *)&local_10);
  uVar1 = FUN_0040b0b0((int)&DAT_0040df64,'\x01',local_10,uVar2,puVar3);
  FUN_0040359c(uVar1);
  *in_FS_OFFSET = uVar2;
  puStack_1c = &LAB_00411986;
  FUN_00403ae8((int *)&local_10);
  return;
}

