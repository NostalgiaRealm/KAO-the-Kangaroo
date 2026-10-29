/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00419d0c FUN_00419d0c
 * Signature and identifiers may be inferred. Body: 00419d0c-00419d4f;00419d6d-00419d73
 * Decompiler message: 
 */

void FUN_00419d0c(int param_1,uint param_2,int param_3)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)0x419d27;
  FUN_0040f704(*(int **)(param_1 + 4),param_3);
  puStack_20 = &LAB_00419d50;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = &stack0xfffffffc;
  FUN_0040f704(*(int **)(param_1 + 8),param_2 & 0xffff);
  *in_FS_OFFSET = uStack_24;
  return;
}

