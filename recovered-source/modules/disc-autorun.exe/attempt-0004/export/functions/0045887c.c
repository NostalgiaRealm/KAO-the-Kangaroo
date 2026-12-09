/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045887c FUN_0045887c
 * Signature and identifiers may be inferred. Body: 0045887c-004588de
 * Decompiler message: 
 */

void FUN_0045887c(int *param_1,char *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined *local_8;
  
  puStack_18 = &stack0xfffffffc;
  local_8 = (undefined *)0x0;
  puStack_1c = &LAB_004588df;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  (**(code **)(*param_1 + 0xc0))(param_1,&local_8);
  iVar1 = FUN_00403d68((int)local_8);
  iVar2 = FUN_00403d68((int)local_8);
  if (param_3 < iVar2) {
    iVar1 = param_3;
  }
  FUN_004087ac(param_2,local_8,iVar1);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_004588e6;
  puStack_1c = (undefined1 *)0x4588de;
  FUN_00403ae8((int *)&local_8);
  return;
}

