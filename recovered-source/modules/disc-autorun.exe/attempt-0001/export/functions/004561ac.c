/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004561ac FUN_004561ac
 * Signature and identifiers may be inferred. Body: 004561ac-004561fd
 * Decompiler message: 
 */

void FUN_004561ac(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  int local_8;
  
  puStack_14 = &stack0xfffffffc;
  local_8 = 0;
  puStack_18 = &LAB_004561fe;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_0042c2bc(param_2,&local_8);
  iVar1 = local_8;
  iVar2 = FUN_00455784(param_2);
  (**(code **)(**(int **)(param_1 + 0x210) + 0x20))(*(int **)(param_1 + 0x210),iVar2,iVar1);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00456205;
  puStack_18 = (undefined1 *)0x4561fd;
  FUN_00403ae8(&local_8);
  return;
}

