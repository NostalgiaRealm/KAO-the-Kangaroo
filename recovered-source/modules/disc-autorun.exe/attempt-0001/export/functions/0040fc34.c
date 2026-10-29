/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040fc34 FUN_0040fc34
 * Signature and identifiers may be inferred. Body: 0040fc34-0040fc76
 * Decompiler message: 
 */

void FUN_0040fc34(int param_1,int param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x40fc46;
  FUN_0040fc20(param_1);
  puStack_14 = &LAB_0040fc77;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = &stack0xfffffffc;
  FUN_0040f9f8(*(int **)(param_1 + 4),param_2);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0040fc7e;
  puStack_14 = (undefined1 *)0x40fc76;
  FUN_0040fc84(param_1);
  return;
}

