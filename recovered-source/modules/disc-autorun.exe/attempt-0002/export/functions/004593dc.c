/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004593dc FUN_004593dc
 * Signature and identifiers may be inferred. Body: 004593dc-00459440
 * Decompiler message: 
 */

void FUN_004593dc(int *param_1)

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
  puStack_1c = &LAB_00459441;
  puStack_20 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_20;
  local_c = *(undefined4 *)(*param_1 + 0x14);
  local_8 = 0;
  puVar3 = &local_c;
  uVar2 = 0;
  FUN_0040545c((undefined4 *)PTR_PTR_0047cc54,(int *)&local_10);
  uVar1 = FUN_0040b0b0((int)&LAB_004593bc,'\x01',local_10,uVar2,puVar3);
  FUN_0040359c(uVar1);
  *in_FS_OFFSET = uVar2;
  puStack_20 = &LAB_00459448;
  FUN_00403ae8((int *)&local_10);
  return;
}

