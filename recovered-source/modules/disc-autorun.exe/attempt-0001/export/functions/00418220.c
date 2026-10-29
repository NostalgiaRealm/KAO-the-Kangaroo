/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00418220 FUN_00418220
 * Signature and identifiers may be inferred. Body: 00418220-00418269
 * Decompiler message: 
 */

void FUN_00418220(void)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  undefined4 *local_8;
  
  puStack_c = &stack0xfffffffc;
  local_8 = (undefined4 *)0x0;
  puStack_10 = &LAB_0041826a;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  FUN_0040545c((undefined4 *)PTR_PTR_0047ca58,(int *)&local_8);
  piVar1 = FUN_0040b074((int *)&DAT_0040e12c,'\x01',local_8);
  FUN_0040359c(piVar1);
  *in_FS_OFFSET = uStack_14;
  puStack_c = &LAB_00418271;
  puStack_10 = (undefined1 *)0x418269;
  FUN_00403ae8((int *)&local_8);
  return;
}

