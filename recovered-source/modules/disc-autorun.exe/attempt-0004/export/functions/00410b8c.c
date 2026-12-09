/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00410b8c reviewed_launcher_00410b8c
 * Signature and identifiers may be inferred. Body: 00410b8c-00410bce
 * Decompiler message: 
 */

void reviewed_launcher_00410b8c(int *param_1,char *param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  int iStack_8;
  
  puStack_14 = &stack0xfffffffc;
  iStack_8 = 0;
  puStack_18 = &LAB_00410bcf;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_00403ca0(&iStack_8,param_2);
  (**(code **)(*param_1 + 0x2c))(param_1,iStack_8);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00410bd6;
  puStack_18 = (undefined1 *)0x410bce;
  FUN_00403ae8(&iStack_8);
  return;
}

