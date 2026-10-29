/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041f5bc FUN_0041f5bc
 * Signature and identifiers may be inferred. Body: 0041f5bc-0041f620
 * Decompiler message: 
 */

void FUN_0041f5bc(int param_1,char param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 *local_c;
  undefined4 *local_8;
  
  puStack_10 = &stack0xfffffffc;
  local_8 = (undefined4 *)0x0;
  local_c = (undefined4 *)0x0;
  puStack_14 = &LAB_0041f621;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  if (param_2 != *(char *)(param_1 + 0x1c)) {
    if (param_2 == '\0') {
      FUN_0040545c((undefined4 *)PTR_PTR_0047cc04,(int *)&local_c);
      FUN_0041f080(local_c);
    }
    else {
      puStack_10 = &stack0xfffffffc;
      FUN_0040545c((undefined4 *)PTR_PTR_0047cd74,(int *)&local_8);
      FUN_0041f080(local_8);
    }
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0041f628;
  puStack_14 = (undefined1 *)0x41f620;
  FUN_00403b0c((int *)&local_c,2);
  return;
}

