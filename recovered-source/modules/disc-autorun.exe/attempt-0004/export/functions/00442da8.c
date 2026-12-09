/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00442da8 FUN_00442da8
 * Signature and identifiers may be inferred. Body: 00442da8-00442e92;00442e9a-00442e9c
 * Decompiler message: 
 */

void FUN_00442da8(int param_1)

{
  bool bVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  int local_8;
  
  if (*(char *)(param_1 + 0x200) == '\0') {
    puStack_c = (undefined1 *)0x442dc7;
    local_8 = param_1;
    bVar1 = FUN_00432690(param_1);
    if (bVar1) {
      puStack_10 = &LAB_00442e93;
      uStack_14 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_14;
      *(undefined1 *)(local_8 + 0x200) = 1;
      puStack_c = &stack0xfffffffc;
      bVar1 = FUN_0044236c(*(int *)(local_8 + 500));
      if (bVar1) {
        FUN_004429d8(*(int *)(local_8 + 0x1f0));
        FUN_004429d8(*(int *)(local_8 + 500));
      }
      else {
        bVar1 = FUN_0044236c(*(int *)(local_8 + 0x1f0));
        if (bVar1) {
          FUN_004429d8(*(int *)(local_8 + 500));
          FUN_004429d8(*(int *)(local_8 + 0x1f0));
        }
        else {
          FUN_004429d8(*(int *)(local_8 + 500));
          FUN_004429d8(*(int *)(local_8 + 0x1f0));
        }
      }
      *in_FS_OFFSET = uStack_14;
      *(undefined1 *)(local_8 + 0x200) = 0;
      return;
    }
  }
  return;
}

