/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00441eec FUN_00441eec
 * Signature and identifiers may be inferred. Body: 00441eec-00441f5c
 * Decompiler message: 
 */

void FUN_00441eec(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffd4;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  byte *local_10;
  int local_c;
  undefined1 local_8;
  
  puStack_1c = &stack0xfffffffc;
  local_10 = (byte *)0x0;
  puStack_20 = &LAB_00441f5d;
  puStack_24 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_24;
  piVar1 = FUN_00441ec4(param_1);
  if (piVar1 == (int *)0x0) {
    local_c = param_1[2];
    local_8 = 0xb;
    piVar1 = &local_c;
    in_stack_ffffffd4 = 0;
    FUN_0040545c((undefined4 *)PTR_PTR_0047ccbc,(int *)&local_10);
    uVar2 = FUN_0040b0b0((int)&DAT_0040e188,'\x01',local_10,in_stack_ffffffd4,piVar1);
    FUN_0040359c(uVar2);
  }
  *in_FS_OFFSET = in_stack_ffffffd4;
  puStack_24 = &LAB_00441f64;
  FUN_00403ae8((int *)&local_10);
  return;
}

