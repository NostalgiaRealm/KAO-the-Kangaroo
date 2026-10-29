/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00410af8 reviewed_launcher_00410af8
 * Signature and identifiers may be inferred. Body: 00410af8-00410b44
 * Decompiler message: 
 */

void reviewed_launcher_00410af8(int *param_1,int *param_2)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  int iStack_8;
  
  puStack_14 = &stack0xfffffffc;
  iStack_8 = 0;
  puStack_18 = &LAB_00410b45;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  (**(code **)(*param_1 + 0x1c))(param_1,&iStack_8);
  iVar1 = FUN_00403d68(iStack_8);
  FUN_0041140c(param_2,iStack_8,iVar1);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00410b4c;
  puStack_18 = (undefined1 *)0x410b44;
  FUN_00403ae8(&iStack_8);
  return;
}

