/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00454e00 FUN_00454e00
 * Signature and identifiers may be inferred. Body: 00454e00-00454e7c
 * Decompiler message: 
 */

void FUN_00454e00(int param_1,char param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 *local_c;
  undefined1 local_5;
  
  puStack_18 = &stack0xfffffffc;
  local_c = (undefined4 *)0x0;
  puStack_1c = &LAB_00454e7d;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  local_5 = param_2 != *(char *)(param_1 + 0x200);
  if ((bool)local_5) {
    if ((param_2 == '\0') &&
       ((*(char *)(param_1 + 0x20e) == '\x02' || (*(char *)(param_1 + 0x20e) == '\x03')))) {
      FUN_0040545c((undefined4 *)PTR_PTR_0047cd0c,(int *)&local_c);
      FUN_00454400(local_c);
    }
    *(char *)(param_1 + 0x200) = param_2;
    if (param_2 == '\0') {
      *(undefined1 *)(param_1 + 0x20c) = 0;
    }
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00454e84;
  puStack_1c = (undefined1 *)0x454e7c;
  FUN_00403ae8((int *)&local_c);
  return;
}

